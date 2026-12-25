#include "pch.h"
#include "UObject/UObjectArray.h"
#include "UObject/Field.h"
#include "Scanner.h"

FUObjectArray& GUObjectArray = *(FUObjectArray*)(Anchor::Data<uint8_t*>(TEXT("GUObjectArray.ObjObjects"))
    .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
    .Start()
    .Has("mov r*, 0x3fff00000000")
    .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
    .Start()
    .Has("lock xadd [rcx+0x*], e*")
    .CallSite()
    .Last("lea rcx, [0x*]")
    .Target()
    .Or()
    .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
    .Last("cmp *, [0x*]")
    .Find("mov *, [0x*]")
    .Target()
    .Or()
    .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
    .Start()
    .Find("cmp *, [0x*]; jnl *")
    .Find("mov *, [0x*]")
    .Target()
    .Or()
    .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
    .Start()
    .Find("cmp e*, e*; jnl 0x*")
    .Find("mov r*, [0x*]")
    .Decoded()
    .Target()
    .Or()
    .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
    .Start()
    .Find("cmp r*, e*; jnl 0x*")
    .Find("mov r*, [0x*]")
    .Decoded()
    .Target()
    .Get() - offsetof(FUObjectArray, ObjObjects));

int32 FUObjectArray::GetObjectArrayNum() const
{
    static auto NumElements = Anchor::Field<int32>(TEXT("FChunkedFixedUObjectArray::NumElements"))
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp e*, e*; jnl 0x*")
        .Last("* e*, [r*+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp r*, e*; jnl 0x*")
        .Last("* e*, [r*+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Last("mov *, [0x*]")
        .Decoded()
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp r*, e*; jnl 0x*")
        .Last("mov *, [0x*]")
        .Decoded()
        .Get(&ObjObjects);

    if (NumElements)
        return NumElements(&ObjObjects);

    auto& Version = FEngineVersion::Current();

    return Version.GetMajor() > 4 || Version.GetMinor() >= 21 ? ((const FChunkedFixedUObjectArray&)ObjObjects).Num() : ObjObjects.Num();
}

FUObjectItem* FUObjectArray::IndexToObject(int32 Index)
{
    static auto Objects = Anchor::Field<FUObjectItem**>(TEXT("FChunkedFixedUObjectArray::Objects"))
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp e*, e*; jnl 0x*")
        .Find("* r*, [r*]")
        .Decoded()
        .Or()
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp r*, e*; jnl 0x*")
        .Find("* r*, [r*]")
        .Decoded()
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp r*, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Get(&ObjObjects);

    static auto ChunkShift = Anchor::Offset(TEXT("FChunkedFixedUObjectArray::NumElementsPerChunk shift"))
        .If(!!Objects)
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp e*, e*; jnl 0x*")
        .Find("shr *, 0x*")
        .Or()
        .If(!!Objects)
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp r*, e*; jnl 0x*")
        .Find("shr *, 0x*")
        .Or()
        .If(!!Objects)
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("mov r*, [0x*]; mov *, e*; shl r*, 0x20")
        .Decoded()
        .Find("or r*, r*")
        .Find("shr r*, 0x*")
        .Or()
        .If(!!Objects)
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp r*, e*; jnl 0x*")
        .Find("mov r*, [0x*]; mov e*, e*; mov e*, r*; shl r*, 0x20")
        .Decoded()
        .Find("or r*, r*")
        .Find("shr r*, 0x*")
        .Or()
        .If(!!Objects)
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("shr r*, 0x*")
        .Or()
        .If(!!Objects)
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp r*, e*; jnl 0x*")
        .Find("shr r*, 0x*")
        .Optional()
        .Imm();

    static auto ItemSize = Anchor::Offset(TEXT("sizeof(FUObjectItem)"))
        .If(!!Objects)
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp e*, e*; jnl 0x*")
        .Find("movzx *, *")
        .Or()
        .If(!!Objects)
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp r*, e*; jnl 0x*")
        .Find("movzx *, *")
        .Or()
        .If(!!Objects)
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("movzx *, *")
        .Or()
        .If(!!Objects)
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp r*, e*; jnl 0x*")
        .Find("movzx *, *")
        .Optional()
        .Stride();

    static auto PackedItemSize = Anchor::Offset(TEXT("sizeof(FUObjectItem)"))
        .If(!Objects)
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp e*, [0x*]; jnl 0x*")
        .Find("movzx e*, *; shr r*, 0x10; lea r*, [r*+r*4]; mov r*, [0x*]; mov r*, [r*+r*8]; lea r*, [r*+r*4]")
        .Optional()
        .Stride();
    if (Index >= GetObjectArrayNum())
        return nullptr;

    if (Objects && ChunkShift && ItemSize)
        return (FUObjectItem*)((uint8*)Objects(&ObjObjects)[Index >> ChunkShift] + (Index & ((1 << ChunkShift) - 1)) * ItemSize);

    if (PackedItemSize)
        return (FUObjectItem*)((uint8*)((const FChunkedFixedUObjectArray&)ObjObjects).Objects[Index >> 16] + (Index & 0xFFFF) * PackedItemSize);
    auto& Version = FEngineVersion::Current();

    return const_cast<FUObjectItem*>(Version.GetMajor() > 4 || Version.GetMinor() >= 21 ? &((const FChunkedFixedUObjectArray&)ObjObjects)[Index] : &ObjObjects[Index]);
}

int32 FUObjectArray::AllocateSerialNumber(int32 Index)
{
    static auto AllocateSerialNumber = Anchor::Optional<int32 (*)(void*, int32)>(TEXT("FUObjectArray::AllocateSerialNumber"))
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Has("lock xadd [rcx+0x*], e*")
        .Get();

    if (AllocateSerialNumber)
        return AllocateSerialNumber(&ObjObjects, Index);

    static auto MasterSerialNumber = Anchor::Data<volatile long*>(TEXT("FUObjectArray::MasterSerialNumber"))
        .Pattern("F0 0F C1 0D ? ? ? ? FF C1 89 4D ? 81 F9 E8 03 00 00")
        .Target()
        .Or()
        .Pattern("F0 0F C1 1D ? ? ? ? FF C3 81 FB E8 03 00 00")
        .Target()
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("lock xadd [0x*], e*")
        .Target()
        .Get();

    static auto SerialNumberField = Anchor::Field<int32>(TEXT("FUObjectItem::SerialNumber"))
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Last("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*+0x*]; test e*, e*; jnz 0x*; mov e*, 0x1; lock xadd [0x*], e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*+0x*]; test e*, e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Last("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*+0x*]; test e*, e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*]; test e*, e*")
        .Or()
        .Smallest(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("mov e*, [r*+0x*]; test e*, e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp r*, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*]; test e*, e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp e*, [0x*]; jnl 0x*")
        .Find("movzx e*, *; shr r*, 0x10; lea r*, [r*+r*4]; mov r*, [0x*]; mov r*, [r*+r*8]; lea r*, [r*+r*4]")
        .Find("mov e*, [r*+0x*]; test e*, e*")
        .Get();

    auto SerialNumberPtr = (volatile long*)((uint8*)IndexToObject(Index) + (SerialNumberField ? SerialNumberField.Offset : (int32)offsetof(FUObjectItem, SerialNumber)));
    auto SerialNumber = (int32)*SerialNumberPtr;

    if (!SerialNumber && MasterSerialNumber)
    {
        SerialNumber = _InterlockedIncrement(MasterSerialNumber);

        if (auto ValueWas = _InterlockedCompareExchange(SerialNumberPtr, SerialNumber, 0))
            SerialNumber = ValueWas;
    }

    return SerialNumber;
}

int32 FUObjectItem::GetSerialNumber() const
{
    static auto SerialNumberField = Anchor::Field<int32>(TEXT("FUObjectItem::SerialNumber"))
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Last("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*+0x*]; test e*, e*; jnz 0x*; mov e*, 0x1; lock xadd [0x*], e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*+0x*]; test e*, e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Last("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*+0x*]; test e*, e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*]; test e*, e*")
        .Or()
        .Smallest(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Find("mov e*, [r*+0x*]; test e*, e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp r*, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*]; test e*, e*")
        .Or()
        .String(TEXT("UObject serial numbers overflowed (trying to allocate serial number %d)."))
        .Start()
        .Find("cmp e*, [0x*]; jnl 0x*")
        .Find("movzx e*, *; shr r*, 0x10; lea r*, [r*+r*4]; mov r*, [0x*]; mov r*, [r*+r*8]; lea r*, [r*+r*4]")
        .Find("mov e*, [r*+0x*]; test e*, e*")
        .Get();

    return SerialNumberField ? SerialNumberField(this) : SerialNumber;
}

int32 FUObjectItem::GetFlagsOffset()
{
    static auto FlagsAndRefCount = Anchor::Field<uint64>(TEXT("FUObjectItem::FlagsAndRefCount"))
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp e*, e*; jnl 0x*")
        .Find("xor e*, e*")
        .Find("mov r*, [r*]")
        .Or()
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp r*, e*; jnl 0x*")
        .Find("xor e*, e*")
        .Find("mov r*, [r*]")
        .Get();

    if (FlagsAndRefCount)
        return FlagsAndRefCount.Offset + (int32)sizeof(int32);
    static auto PackedFlagsField = Anchor::Field<int32>(TEXT("FUObjectItem::FlagsAndRefCount"))
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("and edx, 0x3fff")
        .Last("mov ?dx, [r*")
        .Or()
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("and eax, 0x3fff")
        .Last("mov ?ax, [r*")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Start()
        .Find("mov ecx, [r*+0x*]; mov eax, [r*]; and ecx, 0x3fff")
        .Get();

    static auto bRefCountFirst = Anchor::Exists()
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("and edx, 0x3fff")
        .Last("mov ?dx, [r*")
        .Is("mov r*")
        .Or()
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("and eax, 0x3fff")
        .Last("mov ?ax, [r*")
        .Is("mov r*")
        .Get();

    if (PackedFlagsField)
        return PackedFlagsField.Offset + (bRefCountFirst ? (int32)sizeof(int32) : 0);

    static auto FlagsField = Anchor::Field<int32>(TEXT("FUObjectItem::Flags"))
        .If(FField::IsClassEncoded())
        .String(TEXT("(garbage) "))
        .Last("mov e*, [r*+0x*]; mov [rsp+0x*], e*; mov r*, [rsp+0x*]; mov e*, [r*+0x*]; mov [rsp+0x*], e*")
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmp *, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*+0x*]; mov [rsp+0x*], e*; mov e*, [r*+0x*]")
        .Get();

    return FlagsField ? FlagsField.Offset : (int32)offsetof(FUObjectItem, Flags);
}

UObjectBase* FUObjectItem::GetObject() const
{
    static auto ObjectPtrLow = Anchor::Field<uint32>(TEXT("FUObjectItem::ObjectPtrLow"))
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp e*, e*; jnl 0x*")
        .Find("xor e*, e*")
        .Find("* e*, [r*+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("cmp r*, e*; jnl 0x*")
        .Find("xor e*, e*")
        .Find("* e*, [r*+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("and edx, 0x3fff")
        .Last("mov eax, [r*")
        .Decoded()
        .Or()
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("and eax, 0x3fff")
        .Last("mov edx, [r*")
        .Decoded()
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Start()
        .Find("mov ecx, [r*+0x*]; mov eax, [r*]; and ecx, 0x3fff")
        .Find("mov eax, [r*]")
        .Get();

    if (ObjectPtrLow)
        return (UObjectBase*)(((uint64)(*(const uint32*)((const uint8*)this + GetFlagsOffset()) & 0x3FFF) << 32 | ObjectPtrLow(this)) << 3);

    static auto ObjectField = Anchor::Field<UObjectBase*>(TEXT("FUObjectItem::Object"))
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("test e*, e*; js 0x*; mov *, [r*")
        .Find("mov *, [r*")
        .Decoded()
        .Or()
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("cmp e*, 0x*; js 0x*; mov *, [r*")
        .Find("mov *, [r*")
        .Decoded()
        .Or()
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("xor e*, *; jl 0x*; mov *, [r*]")
        .Find("mov *, [r*")
        .Decoded()
        .Or()
        .String(TEXT("'{Message}': Bad or missing property '{PropertyName}' when trying to call {FunctionName}"))
        .Start()
        .Find("add e*, 0x*; js 0x*; mov *, [r*]")
        .Find("mov *, [r*")
        .Decoded()
        .Get();

    return ObjectField ? ObjectField(this) : Object;
}

int32 FUObjectItem::GetFlags() const
{
    return *(const int32*)((const uint8*)this + GetFlagsOffset());
}

void FUObjectItem::SetRootSet()
{
    *(int32*)((uint8*)this + GetFlagsOffset()) |= int32(EInternalObjectFlags::RootSet);
}

bool FUObjectItem::IsPendingKill() const
{
    static auto RefCountedBit = Anchor::Offset(TEXT("EInternalObjectFlags::RefCounted bit"))
        .Pattern("F0 FF 41 14 8B 41 08 0F BA E0 ?")
        .Find("bt eax, 0x*")
        .Or()
        .Pattern("0F BA ? ? 73 ? 8B ? 08 85 C0 74 ? 0F BA ? ?")
        .Or()
        .Pattern("0F BA ? ? 73 ? 8B ? 85 C0 74 ? 0F BA ? ?")
        .Or()
        .Pattern("0F BA ? ? 73 ? 8B ? 10 85 C0 74 ? 0F BA ? ?")
        .Or()
        .Pattern("0F BA ? ? 73 ? 8B ? 0C 85 C0 74 ? 0F BA ? ?")
        .Or()
        .Pattern("0F BA ? ? 73 ? 8B ? 14 85 C0 74 ? 0F BA ? ?")
        .Or()
        .Pattern("0F BA ? ? 73 ? 8B ? 04 85 C0 74 ? 0F BA ? ?")
        .Optional()
        .Imm();

    return !!(GetFlags() & int32(EInternalObjectFlags::PendingKill) & ~(RefCountedBit ? 1 << RefCountedBit : 0));
}
