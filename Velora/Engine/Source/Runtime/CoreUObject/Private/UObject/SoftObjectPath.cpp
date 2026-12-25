#include "pch.h"
#include "UObject/SoftObjectPath.h"
#include "UObject/AssetPtr.h"
#include "UObject/Object.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "Scanner.h"

FSoftObjectPath::FSoftObjectPath()
    : AssetPathName(NAME_None)
    , SubPathString()
{
    if (HasInlineSubPath())
        SubPathString[sizeof(SubPathString) - 1] = sizeof(SubPathString);
}

FSoftObjectPath::FSoftObjectPath(const FSoftObjectPath& Other)
    : FSoftObjectPath()
{
    *this = Other;
}

FSoftObjectPath::~FSoftObjectPath()
{
    FreeSubPath();
}

FSoftObjectPath& FSoftObjectPath::operator=(const FSoftObjectPath& Other)
{
    if (this == &Other)
        return *this;

    AssetPathName = Other.AssetPathName;

    if (!HasInlineSubPath())
    {
        if (HasUtf8SubPath())
            *(TArray<uint8>*)SubPathString = *(const TArray<uint8>*)Other.SubPathString;
        else
            *(FString*)SubPathString = *(const FString*)Other.SubPathString;

        return *this;
    }

    FreeSubPath();
    memcpy(SubPathString, Other.SubPathString, sizeof(SubPathString));

    if (Other.IsSubPathAllocated())
    {
        const int32 Num = ((const TArray<uint8>*)Other.SubPathString)->Num();
        auto Data = Num ? FMemory::Realloc(nullptr, Num) : nullptr;

        if (Data)
            memcpy(Data, *(void* const*)Other.SubPathString, Num);

        *(void**)SubPathString = Data;
        *(uint32*)(SubPathString + sizeof(void*) + sizeof(int32)) = (uint32)Num | 0x80000000;
    }

    return *this;
}

bool FSoftObjectPath::HasUtf8SubPath()
{
    static auto SoftObjectPath = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CoreUObject.SoftObjectPath"));
    static auto SubPathStringProperty = SoftObjectPath ? SoftObjectPath->FindPropertyByName(FName(TEXT("SubPathString"))) : nullptr;
    static auto InString = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.KismetSystemLibrary:PrintString")))->FindPropertyByName(FName(TEXT("InString")));
    static auto bUtf8SubPath = FField::StaticClass() && SubPathStringProperty && InString && ((const FField*)SubPathStringProperty)->GetClass() != ((const FField*)InString)->GetClass();

    return bUtf8SubPath;
}

bool FSoftObjectPath::HasInlineSubPath()
{
    static auto bInlineSubPath = Anchor::Exists()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("cmp byte ptr [r*+0x1f], 0xbf")
        .Get();

    return bInlineSubPath;
}

void FSoftObjectPath::FreeSubPath()
{
    if (HasInlineSubPath() ? (SubPathString[sizeof(SubPathString) - 1] & 0xC0) == 0x80 : *(void**)SubPathString != nullptr)
        FMemory::Free(*(void**)SubPathString);
}

FString FSoftObjectPath::GetSubPathString() const
{
    if (!HasInlineSubPath() && !HasUtf8SubPath())
        return *(const FString*)SubPathString;

    if (!IsSubPathAllocated())
        return SubPathString[sizeof(SubPathString) - 1] < sizeof(SubPathString) ? FString((const ANSICHAR*)SubPathString) : FString();

    return ((const TArray<uint8>*)SubPathString)->Num() ? FString(*(const ANSICHAR* const*)SubPathString) : FString();
}

FName FSoftObjectPath::GetAssetFName() const
{
    static auto TopLevelAssetPath = FName::IsOutlineNumber() ? (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CoreUObject.TopLevelAssetPath")) : nullptr;
    static auto AssetName = TopLevelAssetPath ? TopLevelAssetPath->FindPropertyByName(FName(TEXT("AssetName"))) : nullptr;

    return AssetName ? AssetName->GetPropertyValue_InContainer<FName>(this) : FName(NAME_None);
}

FString FSoftObjectPath::GetAssetPathString() const
{
    FString AssetPathString = AssetPathName.ToString();
    const FName AssetName = GetAssetFName();

    if (AssetName != NAME_None)
    {
        AssetPathString += TEXT(".");
        AssetPathString += AssetName.ToString();
    }

    return AssetPathString;
}

FString FSoftObjectPath::ToString() const
{
    if (!IsValid())
        return FString();

    FString FullPathString = GetAssetPathString();
    const FString SubPath = GetSubPathString();

    if (!SubPath.IsEmpty())
    {
        FullPathString += TEXT(":");
        FullPathString += SubPath;
    }

    return FullPathString;
}

FString FSoftObjectPath::GetLongPackageName() const
{
    FString PathName = GetAssetPathString();
    FString PackageName;

    if (auto Delimiter = wcschr(*PathName, TEXT('.')))
        PackageName.AppendChars(*PathName, (int32)(Delimiter - *PathName));

    return PackageName;
}

UObject* FSoftObjectPath::TryLoad() const
{
    UObject* LoadedObject = nullptr;

    if (IsValid())
        LoadedObject = LoadObject<UObject>(nullptr, *ToString());

    return LoadedObject;
}

FSoftObjectPath FSoftObjectPath::GetOrCreateIDForObject(const UObject* Object)
{
    static auto Construct = Anchor::Function<FSoftObjectPath* (*)(FSoftObjectPath*, const UObject*)>(TEXT("FSoftObjectPath::FSoftObjectPath"))
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:GetSoftObjectPath"))
        .Find("add [*+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("mov rdx, *; lea rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("test rbx, rbx; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("mov rdx, *; lea rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("add [*+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, *; lea rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Call()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:GetSoftObjectPath"))
        .Find("sbb r*, 0xffffffffffffffff; mov [r*+0x20], r*")
        .Find("call 0x*")
        .Target()
        .Get();

    FSoftObjectPath Result;
    Construct(&Result, Object);

    return Result;
}

int32 FSoftObjectPath::GetCurrentTag()
{
    static auto CurrentTag = Anchor::Data<volatile long*>(TEXT("FSoftObjectPath::CurrentTag"))
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("lock cmpxchg [0x*], *")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("test rbx, rbx; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("lock cmpxchg [0x*], *")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("add [*+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lock cmpxchg [0x*], *")
        .Target()
        .Get();

    return _InterlockedCompareExchange(CurrentTag, 0, 0);
}

template<>
bool TPersistentObjectPtr<FSoftObjectPath>::HasTagAtLastTest()
{
    static auto Conversion = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"));
    static auto ReturnValue = Conversion ? Conversion->FindPropertyByName(FName(TEXT("ReturnValue"))) : nullptr;
    static auto bTagAtLastTest = !Anchor::Exists()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("add [*+0x20], *; call 0x*; mov rcx, [rax]; lea rdx, [rax+0x8]")
        .Or()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("lea rcx, [rsi+0x10]; *; *; mov [rsi+0x8], r*; call 0x*")
        .Or()
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Find("lea rcx, [rsi+0x10]")
        .Find("mov [rsi+0x8], r*")
        .Or()
        .If(ReturnValue && ReturnValue->GetSize() < (int32)sizeof(TPersistentObjectPtr))
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:Conv_ObjectToSoftObjectReference"))
        .Get();

    return bTagAtLastTest;
}
