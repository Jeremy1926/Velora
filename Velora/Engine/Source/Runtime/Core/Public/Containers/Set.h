#pragma once

#include "HAL/Platform.h"
#include "Containers/SparseArray.h"
#include "Containers/ContainerAllocationPolicies.h"
#include "Templates/TypeHash.h"
#include "Templates/UnrealTemplate.h"

namespace UE::CompactSet
{
    bool IsEnabled();
}

class FSetElementId
{
public:
    FORCEINLINE FSetElementId()
        : Index(-1)
    {
    }

    FORCEINLINE FSetElementId(int32 InIndex)
        : Index(InIndex)
    {
    }

    FORCEINLINE bool IsValidId() const
    {
        return Index != -1;
    }

    FORCEINLINE operator int32() const
    {
        return Index;
    }

private:
    int32 Index;
};

template<typename ElementType>
struct DefaultKeyFuncs
{
    typedef const ElementType& KeyInitType;
    typedef const ElementType& ElementInitType;

    static FORCEINLINE KeyInitType GetSetKey(ElementInitType Element)
    {
        return Element;
    }

    static FORCEINLINE bool Matches(KeyInitType A, KeyInitType B)
    {
        return A == B;
    }

    static FORCEINLINE uint32 GetKeyHash(KeyInitType Key)
    {
        return GetTypeHash(Key);
    }
};

template<typename InElementType>
class TSetElement
{
public:
    InElementType Value;
    mutable FSetElementId HashNextId;
    mutable int32 HashIndex;
};

template<typename InElementType, typename KeyFuncs = DefaultKeyFuncs<InElementType>>
class TSparseSet
{
public:
    typedef InElementType ElementType;
    typedef typename KeyFuncs::KeyInitType KeyInitType;

    FORCEINLINE TSparseSet()
        : HashSize(0)
    {
    }

    FORCEINLINE int32 Num() const
    {
        return Elements.Num();
    }

    FORCEINLINE int32 GetMaxIndex() const
    {
        return Elements.GetMaxIndex();
    }

    FORCEINLINE bool IsValidId(FSetElementId Id) const
    {
        return Elements.IsAllocated(Id);
    }

    FORCEINLINE ElementType& operator[](FSetElementId Id)
    {
        return Elements[Id].Value;
    }

    FORCEINLINE const ElementType& operator[](FSetElementId Id) const
    {
        return Elements[Id].Value;
    }

    FSetElementId Add(InElementType&& InElement)
    {
        FSparseArrayAllocationInfo ElementAllocation = Elements.AddUninitialized();
        TSetElement<InElementType>& Element = *new(ElementAllocation) TSetElement<InElementType>{ MoveTemp(InElement) };
        FSetElementId ElementId(ElementAllocation.Index);

        if (Elements.Num() != 1)
        {
            FSetElementId ExistingId = FindId(KeyFuncs::GetSetKey(Element.Value));

            if (ExistingId.IsValidId())
            {
                Elements[ExistingId].Value.~InElementType();
                memmove((void*)&Elements[ExistingId].Value, (void*)&Element.Value, sizeof(InElementType));
                Elements.RemoveAtUninitialized(ElementId);

                return ExistingId;
            }
        }

        if (!ConditionalRehash(Elements.Num()))
        {
            HashElement(ElementId, Element);
        }

        return ElementId;
    }

    FSetElementId FindId(KeyInitType Key) const
    {
        if (Elements.Num())
        {
            for (FSetElementId ElementId = GetTypedHash(KeyFuncs::GetKeyHash(Key)); ElementId.IsValidId(); ElementId = Elements[ElementId].HashNextId)
            {
                if (KeyFuncs::Matches(KeyFuncs::GetSetKey(Elements[ElementId].Value), Key))
                {
                    return ElementId;
                }
            }
        }

        return FSetElementId();
    }

    void Remove(FSetElementId ElementId)
    {
        if (Elements.Num())
        {
            const auto& ElementBeingRemoved = Elements[ElementId];

            for (FSetElementId* NextElementId = &GetTypedHash(ElementBeingRemoved.HashIndex); NextElementId->IsValidId(); NextElementId = &Elements[*NextElementId].HashNextId)
            {
                if (*NextElementId == ElementId)
                {
                    *NextElementId = ElementBeingRemoved.HashNextId;
                    break;
                }
            }
        }

        Elements.RemoveAt(ElementId);
    }

    int32 Remove(KeyInitType Key)
    {
        int32 NumRemovedElements = 0;

        if (Elements.Num())
        {
            FSetElementId* NextElementId = &GetTypedHash(KeyFuncs::GetKeyHash(Key));

            while (NextElementId->IsValidId())
            {
                auto& Element = Elements[*NextElementId];

                if (KeyFuncs::Matches(KeyFuncs::GetSetKey(Element.Value), Key))
                {
                    Remove(*NextElementId);
                    NumRemovedElements++;
                    break;
                }
                else
                {
                    NextElementId = &Element.HashNextId;
                }
            }
        }

        return NumRemovedElements;
    }

    void Reset()
    {
        Elements.Reset();

        for (int32 HashIndex = 0, LocalHashSize = HashSize; HashIndex < LocalHashSize; ++HashIndex)
        {
            GetTypedHash(HashIndex) = FSetElementId();
        }
    }

private:
    FORCEINLINE FSetElementId& GetTypedHash(int32 HashIndex) const
    {
        return Hash.GetAllocation()[HashIndex & (HashSize - 1)];
    }

    static FORCEINLINE uint32 GetNumberOfHashBuckets(uint32 NumHashedElements)
    {
        if (NumHashedElements >= 4)
        {
            return FMath::RoundUpToPowerOfTwo(NumHashedElements / 2 + 8);
        }

        return 1;
    }

    FORCEINLINE void HashElement(FSetElementId ElementId, const TSetElement<InElementType>& Element) const
    {
        Element.HashIndex = KeyFuncs::GetKeyHash(KeyFuncs::GetSetKey(Element.Value)) & (HashSize - 1);
        Element.HashNextId = GetTypedHash(Element.HashIndex);
        GetTypedHash(Element.HashIndex) = ElementId;
    }

    FORCEINLINE bool ConditionalRehash(int32 NumHashedElements, bool bAllowShrinking = false) const
    {
        const int32 DesiredHashSize = GetNumberOfHashBuckets(NumHashedElements);

        if (NumHashedElements > 0 && (!HashSize || HashSize < DesiredHashSize || (HashSize > DesiredHashSize && bAllowShrinking)))
        {
            HashSize = DesiredHashSize;
            Rehash();

            return true;
        }

        return false;
    }

    void Rehash() const
    {
        Hash.ResizeAllocation(0, 0, sizeof(FSetElementId));

        int32 LocalHashSize = HashSize;

        if (LocalHashSize)
        {
            Hash.ResizeAllocation(0, LocalHashSize, sizeof(FSetElementId));

            for (int32 HashIndex = 0; HashIndex < LocalHashSize; ++HashIndex)
            {
                GetTypedHash(HashIndex) = FSetElementId();
            }

            for (int32 Index = 0; Index < Elements.GetMaxIndex(); Index++)
            {
                if (Elements.IsAllocated(Index))
                {
                    HashElement(FSetElementId(Index), Elements[Index]);
                }
            }
        }
    }

    TSparseArray<TSetElement<InElementType>> Elements;
    mutable TInlineAllocator<1>::ForElementType<FSetElementId> Hash;
    mutable int32 HashSize;
};

class FCompactHashTable
{
public:
    FORCEINLINE FCompactHashTable(uint8* InData, int32 InMaxElements)
        : Data(InData)
        , MaxElements(InMaxElements)
        , TypeShift(GetTypeShift(InMaxElements))
    {
    }

    static FORCEINLINE SIZE_T GetAllocationSize(int32 NumElements)
    {
        return sizeof(uint32) + (((SIZE_T)NumElements * 2 + GetNumberOfHashBuckets(NumElements)) << GetTypeShift(NumElements));
    }

    FORCEINLINE void Initialize()
    {
        GetHashSize() = GetNumberOfHashBuckets(MaxElements);
        Reset();
    }

    FORCEINLINE void Reset()
    {
        FMemory::Memset(GetIndices() + ((SIZE_T)MaxElements * 2 << TypeShift), 0xFF, (SIZE_T)GetHashSize() << TypeShift);
    }

    FORCEINLINE int32 GetFirst(uint32 KeyHash) const
    {
        return GetIndex(GetBucketSlot(KeyHash));
    }

    FORCEINLINE int32 GetNext(int32 Index) const
    {
        return GetIndex(Index);
    }

    void Add(int32 Index, uint32 KeyHash)
    {
        const int64 BucketSlot = GetBucketSlot(KeyHash);

        SetIndex(Index, GetIndex(BucketSlot));
        SetIndex((int64)MaxElements + Index, KeyHash & (GetHashSize() - 1));
        SetIndex(BucketSlot, Index);
    }

    void Remove(int32 Index, int32 LastIndex)
    {
        Relink(Index, GetNext(Index));

        if (Index != LastIndex)
        {
            Relink(LastIndex, Index);
            SetIndex(Index, GetNext(LastIndex));
            SetIndex((int64)MaxElements + Index, GetIndex((int64)MaxElements + LastIndex));
        }
    }

private:
    static FORCEINLINE int32 GetTypeShift(int32 NumElements)
    {
        return (NumElements > 0xFF) + (NumElements > 0xFFFF);
    }

    static FORCEINLINE uint32 GetNumberOfHashBuckets(int32 NumElements)
    {
        return NumElements < 8 ? 4 : FMath::RoundUpToPowerOfTwo(NumElements / 2 + 1);
    }

    FORCEINLINE uint32& GetHashSize() const
    {
        return *(uint32*)Data;
    }

    FORCEINLINE uint8* GetIndices() const
    {
        return Data + sizeof(uint32);
    }

    FORCEINLINE int64 GetBucketSlot(uint32 KeyHash) const
    {
        return (int64)MaxElements * 2 + (KeyHash & (GetHashSize() - 1));
    }

    FORCEINLINE int32 GetIndex(int64 Slot) const
    {
        if (TypeShift == 0)
            return GetIndices()[Slot] == 0xFF ? INDEX_NONE : GetIndices()[Slot];

        if (TypeShift == 1)
            return ((const uint16*)GetIndices())[Slot] == 0xFFFF ? INDEX_NONE : ((const uint16*)GetIndices())[Slot];

        return ((const int32*)GetIndices())[Slot];
    }

    FORCEINLINE void SetIndex(int64 Slot, int32 Index)
    {
        if (TypeShift == 0)
            GetIndices()[Slot] = (uint8)Index;
        else if (TypeShift == 1)
            ((uint16*)GetIndices())[Slot] = (uint16)Index;
        else
            ((int32*)GetIndices())[Slot] = Index;
    }

    void Relink(int32 Index, int32 NewIndex)
    {
        int64 Slot = (int64)MaxElements * 2 + GetIndex((int64)MaxElements + Index);

        while (GetIndex(Slot) != Index)
            Slot = GetIndex(Slot);

        SetIndex(Slot, NewIndex);
    }

    uint8* Data;
    int32 MaxElements;
    int32 TypeShift;
};

template<typename InElementType, typename KeyFuncs = DefaultKeyFuncs<InElementType>>
class TCompactSet
{
public:
    typedef InElementType ElementType;
    typedef typename KeyFuncs::KeyInitType KeyInitType;

    FORCEINLINE ~TCompactSet()
    {
        DestructElements();

        if (Elements)
        {
            FMemory::Free(Elements);
        }
    }

    FORCEINLINE int32 Num() const
    {
        return NumElements;
    }

    FORCEINLINE int32 GetMaxIndex() const
    {
        return NumElements;
    }

    FORCEINLINE bool IsValidId(FSetElementId Id) const
    {
        return Id >= 0 && Id < NumElements;
    }

    FORCEINLINE ElementType& operator[](FSetElementId Id)
    {
        return Elements[Id];
    }

    FORCEINLINE const ElementType& operator[](FSetElementId Id) const
    {
        return Elements[Id];
    }

    FSetElementId Add(InElementType&& InElement)
    {
        const uint32 KeyHash = KeyFuncs::GetKeyHash(KeyFuncs::GetSetKey(InElement));
        FSetElementId ElementId = FindIdByHash(KeyHash, KeyFuncs::GetSetKey(InElement));

        if (ElementId.IsValidId())
        {
            Elements[ElementId].~InElementType();
            new((void*)&Elements[ElementId]) InElementType(MoveTemp(InElement));

            return ElementId;
        }

        if (NumElements == MaxElements)
        {
            ResizeAllocation(CalculateSlackGrow(NumElements + 1));
        }

        ElementId = NumElements++;
        new((void*)&Elements[ElementId]) InElementType(MoveTemp(InElement));
        GetHashTable().Add(ElementId, KeyHash);

        return ElementId;
    }

    FORCEINLINE FSetElementId FindId(KeyInitType Key) const
    {
        return NumElements ? FindIdByHash(KeyFuncs::GetKeyHash(Key), Key) : FSetElementId();
    }

    void Remove(FSetElementId ElementId)
    {
        const int32 LastIndex = NumElements - 1;

        GetHashTable().Remove(ElementId, LastIndex);
        Elements[ElementId].~InElementType();

        if (ElementId != LastIndex)
        {
            memmove((void*)&Elements[ElementId], (void*)&Elements[LastIndex], sizeof(InElementType));
        }

        NumElements = LastIndex;
    }

    int32 Remove(KeyInitType Key)
    {
        const FSetElementId ElementId = FindId(Key);

        if (!ElementId.IsValidId())
            return 0;

        Remove(ElementId);

        return 1;
    }

    void Reset()
    {
        DestructElements();
        NumElements = 0;

        if (MaxElements)
        {
            GetHashTable().Reset();
        }
    }

private:
    static FORCEINLINE SIZE_T GetHashTableOffset(int32 Count)
    {
        return ((SIZE_T)Count * sizeof(InElementType) + alignof(uint32) - 1) & ~(SIZE_T)(alignof(uint32) - 1);
    }

    static FORCEINLINE SIZE_T GetAllocationSize(int32 Count)
    {
        return GetHashTableOffset(Count) + FCompactHashTable::GetAllocationSize(Count);
    }

    static FORCEINLINE uint32 GetAllocationAlignment()
    {
        return FMath::Max((uint32)alignof(InElementType), (uint32)alignof(uint32));
    }

    FORCEINLINE FCompactHashTable GetHashTable() const
    {
        return FCompactHashTable((uint8*)Elements + GetHashTableOffset(MaxElements), MaxElements);
    }

    int32 CalculateSlackGrow(int32 Count) const
    {
        const SIZE_T Size = GetAllocationSize(Count);
        const SIZE_T QuantizedSize = FMemory::QuantizeSize(MaxElements ? Size + Size / 4 : Size, GetAllocationAlignment());

        while (GetAllocationSize(Count + 1) <= QuantizedSize)
            Count++;

        return Count;
    }

    void ResizeAllocation(int32 NewMaxElements)
    {
        Elements = (InElementType*)FMemory::Realloc(Elements, GetAllocationSize(NewMaxElements), GetAllocationAlignment());
        MaxElements = NewMaxElements;

        FCompactHashTable HashTable = GetHashTable();
        HashTable.Initialize();

        for (int32 Index = 0; Index < NumElements; Index++)
        {
            HashTable.Add(Index, KeyFuncs::GetKeyHash(KeyFuncs::GetSetKey(Elements[Index])));
        }
    }

    FSetElementId FindIdByHash(uint32 KeyHash, KeyInitType Key) const
    {
        if (NumElements)
        {
            const FCompactHashTable HashTable = GetHashTable();

            for (int32 Index = HashTable.GetFirst(KeyHash); Index != INDEX_NONE; Index = HashTable.GetNext(Index))
            {
                if (KeyFuncs::Matches(KeyFuncs::GetSetKey(Elements[Index]), Key))
                    return Index;
            }
        }

        return FSetElementId();
    }

    FORCEINLINE void DestructElements()
    {
        for (int32 Index = 0; Index < NumElements; Index++)
        {
            Elements[Index].~InElementType();
        }
    }

    InElementType* Elements;
    int32 NumElements;
    int32 MaxElements;
};

template<typename InElementType, typename KeyFuncs = DefaultKeyFuncs<InElementType>>
class TSet
{
public:
    typedef InElementType ElementType;
    typedef typename KeyFuncs::KeyInitType KeyInitType;

    class TConstIterator
    {
    public:
        FORCEINLINE TConstIterator(const TSet& InSet, int32 InIndex)
            : Set(InSet)
            , Index(InIndex)
        {
            Skip();
        }

        FORCEINLINE TConstIterator& operator++()
        {
            ++Index;
            Skip();

            return *this;
        }

        FORCEINLINE const ElementType& operator*() const
        {
            return Set[Index];
        }

        FORCEINLINE const ElementType* operator->() const
        {
            return &Set[Index];
        }

        FORCEINLINE bool operator!=(const TConstIterator& Other) const
        {
            return Index != Other.Index;
        }

    private:
        FORCEINLINE void Skip()
        {
            while (Index < Set.GetMaxIndex() && !Set.IsValidId(Index))
                ++Index;
        }

        const TSet& Set;
        int32 Index;
    };

    FORCEINLINE TSet()
        : Sparse()
    {
    }

    FORCEINLINE ~TSet()
    {
        if (UE::CompactSet::IsEnabled())
            Compact.~TCompactSet();
        else
            Sparse.~TSparseSet();
    }

    FORCEINLINE int32 Num() const
    {
        return UE::CompactSet::IsEnabled() ? Compact.Num() : Sparse.Num();
    }

    FORCEINLINE int32 GetMaxIndex() const
    {
        return UE::CompactSet::IsEnabled() ? Compact.GetMaxIndex() : Sparse.GetMaxIndex();
    }

    FORCEINLINE bool IsValidId(FSetElementId Id) const
    {
        return UE::CompactSet::IsEnabled() ? Compact.IsValidId(Id) : Sparse.IsValidId(Id);
    }

    FORCEINLINE ElementType& operator[](FSetElementId Id)
    {
        return UE::CompactSet::IsEnabled() ? Compact[Id] : Sparse[Id];
    }

    FORCEINLINE const ElementType& operator[](FSetElementId Id) const
    {
        return UE::CompactSet::IsEnabled() ? Compact[Id] : Sparse[Id];
    }

    FSetElementId Add(const InElementType& InElement)
    {
        return Add(InElementType(InElement));
    }

    FSetElementId Add(InElementType&& InElement)
    {
        return UE::CompactSet::IsEnabled() ? Compact.Add(MoveTemp(InElement)) : Sparse.Add(MoveTemp(InElement));
    }

    FORCEINLINE TConstIterator begin() const
    {
        return TConstIterator(*this, 0);
    }

    FORCEINLINE TConstIterator end() const
    {
        return TConstIterator(*this, GetMaxIndex());
    }

    FORCEINLINE FSetElementId FindId(KeyInitType Key) const
    {
        return UE::CompactSet::IsEnabled() ? Compact.FindId(Key) : Sparse.FindId(Key);
    }

    FORCEINLINE ElementType* Find(KeyInitType Key)
    {
        FSetElementId ElementId = FindId(Key);

        return ElementId.IsValidId() ? &(*this)[ElementId] : nullptr;
    }

    FORCEINLINE const ElementType* Find(KeyInitType Key) const
    {
        FSetElementId ElementId = FindId(Key);

        return ElementId.IsValidId() ? &(*this)[ElementId] : nullptr;
    }

    FORCEINLINE bool Contains(KeyInitType Key) const
    {
        return FindId(Key).IsValidId();
    }

    void Remove(FSetElementId ElementId)
    {
        if (UE::CompactSet::IsEnabled())
            Compact.Remove(ElementId);
        else
            Sparse.Remove(ElementId);
    }

    int32 Remove(KeyInitType Key)
    {
        return UE::CompactSet::IsEnabled() ? Compact.Remove(Key) : Sparse.Remove(Key);
    }

    void Reset()
    {
        if (UE::CompactSet::IsEnabled())
            Compact.Reset();
        else
            Sparse.Reset();
    }

private:
    union
    {
        TSparseSet<InElementType, KeyFuncs> Sparse;
        TCompactSet<InElementType, KeyFuncs> Compact;
    };
};

template<typename ElementType, typename KeyFuncs>
struct TGameLayout<TSet<ElementType, KeyFuncs>>
{
    static FORCEINLINE int32 Size()
    {
        return UE::CompactSet::IsEnabled() ? (int32)sizeof(TCompactSet<uint8>) : (int32)sizeof(TSparseSet<uint8>);
    }
};

struct FScriptSetLayout
{
    int32 HashNextIdOffset;
    int32 Size;
};

class FScriptSet
{
public:
    FScriptSet() = delete;

    static FORCEINLINE FScriptSetLayout GetScriptLayout(int32 ElementSize, int32 ElementAlignment)
    {
        const int32 HashNextIdOffset = (ElementSize + (int32)alignof(FSetElementId) - 1) & ~((int32)alignof(FSetElementId) - 1);

        if (UE::CompactSet::IsEnabled())
            return FScriptSetLayout{ HashNextIdOffset, (ElementSize + ElementAlignment - 1) & ~(ElementAlignment - 1) };

        const int32 Alignment = FMath::Max(ElementAlignment, (int32)alignof(FSetElementId));

        return FScriptSetLayout{ HashNextIdOffset, (HashNextIdOffset + (int32)sizeof(FSetElementId) + (int32)sizeof(int32) + Alignment - 1) & ~(Alignment - 1) };
    }

    FORCEINLINE int32 Num() const
    {
        return UE::CompactSet::IsEnabled() ? Elements.Num() : Elements.Num() - NumFreeIndices;
    }

    FORCEINLINE int32 GetMaxIndex() const
    {
        return Elements.Num();
    }

    FORCEINLINE bool IsValidIndex(int32 Index) const
    {
        return Elements.IsValidIndex(Index) && (UE::CompactSet::IsEnabled() || AllocationFlags[Index]);
    }

    FORCEINLINE uint8* GetData(int32 Index, const FScriptSetLayout& Layout) const
    {
        return Elements.GetData() + (SIZE_T)Index * Layout.Size;
    }

    template<typename PredicateType>
    int32 FindIndex(const FScriptSetLayout& Layout, uint32 KeyHash, const PredicateType& Matches) const
    {
        if (!Num())
            return INDEX_NONE;

        if (UE::CompactSet::IsEnabled())
        {
            const SIZE_T HashTableOffset = ((SIZE_T)Elements.Max() * Layout.Size + alignof(uint32) - 1) & ~(SIZE_T)(alignof(uint32) - 1);
            const FCompactHashTable HashTable(Elements.GetData() + HashTableOffset, Elements.Max());

            for (int32 Index = HashTable.GetFirst(KeyHash); Index != INDEX_NONE; Index = HashTable.GetNext(Index))
            {
                if (Matches(GetData(Index, Layout)))
                    return Index;
            }

            return INDEX_NONE;
        }

        for (FSetElementId ElementId = Hash.GetAllocation()[KeyHash & (HashSize - 1)]; ElementId.IsValidId(); ElementId = *(const FSetElementId*)(GetData(ElementId, Layout) + Layout.HashNextIdOffset))
        {
            if (Matches(GetData(ElementId, Layout)))
                return ElementId;
        }

        return INDEX_NONE;
    }

private:
    TArray<uint8> Elements;
    TBitArray<> AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    TInlineAllocator<1>::ForElementType<FSetElementId> Hash;
    int32 HashSize;
};
