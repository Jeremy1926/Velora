#include "pch.h"
#include "UObject/NameTypes.h"
#include "Misc/EngineVersion.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

FName::FName(EName N)
{
    auto& Version = FEngineVersion::Current();

    if (Version.GetMajor() == 4 && Version.GetMinor() < 24)
    {
        ComparisonIndex = N;
        Number = 0;
        return;
    }

    if (Version.GetMajor() > 4 || Version.GetMinor() >= 25)
    {
        static auto FromValidEName = Anchor::Optional<void (*)(NAME_INDEX*, EName)>(TEXT("FNameEntryId::FromValidEName"))
            .String(TEXT("RecordReplay: failed to create demo net driver!"))
            .Last("mov edx, 0x11e")
            .Find("call 0x*")
            .Target()
            .Or()
            .Pattern("48 89 5C 24 08 57 48 83 EC 20 48 63 DA 48 8B F9 E8 ? ? ? ? 8B 84 98 ? ? ? ? 48 8B 5C 24 30 89 07 48 8B C7")
            .Or()
            .Pattern("48 89 5C 24 08 57 48 83 EC 20 8B DA 48 8B F9 E8 ? ? ? ? 8B 84 98 ? ? ? ? 48 8B 5C 24 30 89 07 48 8B C7")
            .Or()
            .Pattern("48 89 5C 24 08 57 48 83 EC 20 80 3D ? ? ? ? 00 48 8B D9 48 8D 0D ? ? ? ? 8B FA 75 ? E8 ? ? ? ? 48 8B C8 C6 05 ? ? ? ? 01 8B 8C B9 ? ? ? ? 48 8B C3 89 0B")
            .Or()
            .Pattern("48 89 5C 24 08 57 ? 83 ? ? ? 8B F9 8B DA E8 ? ? ? ? ? 81 ? ? ? ? ? 48 8D 0C 98 ? 8B D7 E8")
            .Or()
            .Pattern("48 89 5C 24 08 57 ? 83 ? ? ? 8B F9 8B DA E8 ? ? ? ? ? 8B D7 ? 81 ? ? ? ? ? 48 8D 0C 98 E8")
            .Or()
            .Pattern("48 89 5C 24 08 57 ? 83 ? ? 8B DA ? 8B F9 E8 ? ? ? ? ? 81 ? ? ? ? ? 48 8D 0C 98 ? 8B D7 E8")
            .Or()
            .Pattern("48 89 5C 24 08 57 ? 83 ? ? 8B DA ? 8B F9 E8 ? ? ? ? ? 81 ? ? ? ? ? ? 8B D7 48 8D 0C 98 E8")
            .Or()
            .Pattern("48 89 5C 24 08 57 ? 83 ? ? ? 8B F9 8B DA E8 ? ? ? ? ? 81 ? ? ? ? ? ? 8B D7 48 8D 0C 98 E8")
            .Or()
            .Pattern("48 89 5C 24 08 57 ? 83 ? ? 8B DA ? 8B F9 E8 ? ? ? ? ? 8B D7 ? 81 ? ? ? ? ? 48 8D 0C 98 E8")
            .Get();

        static auto NamePoolEntries = Anchor::Offset(TEXT("FNamePool::ENameToEntry"))
            .At((const void*)FromValidEName)
            .Find("mov e*, [r*+r**4+0x*]; test e*, e*; jz 0x*")
            .Optional()
            .Disp();

        static auto NamePool = Anchor::Optional<const uint8*>(TEXT("NamePoolData"))
            .If(NamePoolEntries > 0)
            .At((const void*)FromValidEName)
            .Find("mov e*, [r*+r**4+0x*]; test e*, e*; jz 0x*")
            .Last("lea r*, [0x*]")
            .Target()
            .Get();

        if (NamePool)
        {
            NAME_INDEX DecodedEntry = NAME_None;
            FromValidEName(&DecodedEntry, N);

            ComparisonIndex = N == NAME_None ? NAME_None : ((const NAME_INDEX*)(NamePool + NamePoolEntries))[N];
            Number = 0;

            return;
        }

        static auto DemoNetDriverName = Anchor::Optional<const NAME_INDEX*>(TEXT("FNamePool::ENameToEntry[NAME_DemoNetDriver]"))
            .If(!FromValidEName)
            .String(TEXT("RecordReplay: failed to create demo net driver!"))
            .Start()
            .Find("mov e*, [0x*]; mov e*, 0x*; sub e*, e*; cmovz e*, e*; test e*, e*; cmovz e*, e*")
            .Target()
            .Or()
            .If(!FromValidEName)
            .String(TEXT("RecordReplay: failed to create demo net driver!"))
            .Start()
            .Find("mov e*, [0x*]; imul e*, e*, 0x*; xor r*d, r*d; cmp e*, 0x*; cmovnz r*d, e*; test e*, e*")
            .Target()
            .Get();

        if (DemoNetDriverName)
        {
            ComparisonIndex = N == NAME_None ? NAME_None : DemoNetDriverName[(int32)N - NAME_DemoNetDriver];
            Number = 0;

            return;
        }

        static auto ToUnstableInt = Anchor::Optional<NAME_INDEX* (*)(const NAME_INDEX*, NAME_INDEX*)>(TEXT("FNameEntryId::ToUnstableInt"))
            .String(TEXT("RecordReplay: failed to create demo net driver!"))
            .Last("lea rcx, [rax+0x*]")
            .Find("call 0x*")
            .Target()
            .Is("mov ecx, [rcx]; test ecx, ecx; jnz 0x*")
            .Get();

        static auto FromUnstableInt = Anchor::Optional<NAME_INDEX* (*)(NAME_INDEX*, uint32)>(TEXT("FNameEntryId::FromUnstableInt"))
            .If(!!ToUnstableInt)
            .String(TEXT("RecordReplay: failed to create demo net driver!"))
            .Last("lea rcx, [rax+0x*]")
            .Find("call 0x*", 2)
            .Target()
            .Is("test edx, edx; jnz 0x*")
            .Get();

        static auto bDecodesEntry = Anchor::Exists()
            .At((const void*)FromValidEName)
            .Find("lea rcx, [rax+rbx*4]")
            .Find("call 0x*")
            .Target()
            .Is("mov ecx, [rcx]; test ecx, ecx; jnz 0x*")
            .Get();

        static auto bEncodesEntry = Anchor::Exists()
            .If(bDecodesEntry && FromUnstableInt)
            .At((const void*)FromValidEName)
            .FindCall((const void*)ToUnstableInt)
            .Get();

        NAME_INDEX Entry = NAME_None;
        Number = 0;

        if (N != NAME_None && FromValidEName && (!bDecodesEntry || bEncodesEntry))
            FromValidEName(&Entry, N);

        ComparisonIndex = Entry;

        if (bEncodesEntry)
            FromUnstableInt(&ComparisonIndex, (uint32)Entry);

        if (N == NAME_None || ComparisonIndex != NAME_None)
            return;

        static auto GetNamePool = Anchor::Optional<const uint8* (*)()>(TEXT("GetNamePool"))
            .If(!!FromUnstableInt)
            .String(TEXT("RecordReplay: failed to create demo net driver!"))
            .Last("lea rcx, [rax+0x*]")
            .Last("call 0x*")
            .Target()
            .Get();

        static auto DemoNetDriverEntry = Anchor::Offset(TEXT("FNamePool::ENameToEntry[NAME_DemoNetDriver]"))
            .If(!!GetNamePool)
            .String(TEXT("RecordReplay: failed to create demo net driver!"))
            .Last("lea rcx, [rax+0x*]")
            .Optional()
            .Disp();

        if (!DemoNetDriverEntry)
            return;

        ToUnstableInt((const NAME_INDEX*)(GetNamePool() + DemoNetDriverEntry + (N - NAME_DemoNetDriver) * (int32)sizeof(NAME_INDEX)), &Entry);
        FromUnstableInt(&ComparisonIndex, (uint32)Entry);

        return;
    }

    static auto Constructor = Anchor::Function<void (*)(FName*, EName)>(TEXT("FName::FName(EName)"))
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Last("mov edx, 0x11e")
        .Find("call 0x*")
        .Target()
        .Get();

    Constructor(this, N);
}

FName::FName(const WIDECHAR* Name, EFindName FindType)
{
    CompositeComparisonValue = 0;

    static auto MakeDetectNumber = Anchor::Optional<FName* (*)(FName*, const void*, EFindName)>(TEXT("FNameHelper::MakeDetectNumber"))
        .String(TEXT("OnlineSubsystemUtils"), "lea rcx, [0x*]; lea rdx, [rsp+0x*]; mov [rsp+0x20], rcx; call 0x*; mov [rsp+0x28], eax")
        .Find("mov r8d, 0x1; movdqa [*], xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (MakeDetectNumber)
    {
        struct
        {
            const WIDECHAR* Data;
            int32 Len;
            bool bIsWide;
        } View { Name, 0, false };

        uint32 Chars = 0;

        while (Name && Name[View.Len])
            Chars |= Name[View.Len++];

        View.bIsWide = (Chars & 0xFFFFFF80) != 0;

        MakeDetectNumber(this, &View, FindType);

        return;
    }

    static auto Constructor = Anchor::Optional<void (*)(FName*, const WIDECHAR*, EFindName)>(TEXT("FName::FName"))
        .String(TEXT("OnlineSubsystemUtils"), "lea rdx, [0x*]; lea rcx, [0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Illegal call to StaticFindObject() while collecting garbage!"))
        .Start()
        .Find("mov r8d, 0x1")
        .Call()
        .Or()
        .String(TEXT("ClientOnConnected"), "lea rdx, [0x*]; lea rcx, [0x*]; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("ClientOnConnected"), "lea rdx, [0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("48 89 5C 24 08 57 48 83 EC 30 45 33 C9 48 89 54 24 20 41 8B F8 4C 8B D2 48 8B D9 48 85 D2 74 ? 0F B7 02 66 85 C0 74")
        .Get();

    if (Constructor)
    {
        Constructor(this, Name, FindType);
        return;
    }

    static auto ParseNumber = Anchor::Function<uint32 (*)(const WIDECHAR*, int32&)>(TEXT("FNameHelper::ParseNumber"))
        .String(TEXT("OnlineSubsystemUtils"), "lea r8, [0x*]; mov edx, *; mov [rsp+0x*], r8")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto MakeWithNumber = Anchor::Function<FName* (*)(FName*, const void*, EFindName, uint32)>(TEXT("FNameHelper::MakeWithNumber"))
        .String(TEXT("OnlineSubsystemUtils"), "lea r8, [0x*]; mov edx, *; mov [rsp+0x*], r8")
        .Find("mov r8d, 0x1; movdqa [*], xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    struct
    {
        const void* Data;
        int32 Len;
        bool bIsWide;
    } View { Name, 0, false };

    uint32 Chars = 0;

    while (Name && Name[View.Len])
        Chars |= Name[View.Len++];

    View.bIsWide = (Chars & 0xFFFFFF80) != 0;

    const uint32 InternalNumber = View.Len ? ParseNumber(Name, View.Len) : 0;

    if (!View.Len)
    {
        ComparisonIndex = NAME_None;
        Number = 0;
        return;
    }

    ANSICHAR AnsiName[1024];

    if (!View.bIsWide)
    {
        for (int32 Index = 0; Index < View.Len && Index < 1024; Index++)
            AnsiName[Index] = (ANSICHAR)Name[Index];

        View.Data = AnsiName;
    }

    MakeWithNumber(this, &View, FindType, InternalNumber);
}

uint32 GetTypeHash(FNameEntryId Id)
{
    static auto ToUnstableInt = Anchor::Optional<FNameEntryId* (*)(const FNameEntryId*, FNameEntryId*)>(TEXT("FNameEntryId::ToUnstableInt"))
        .String(TEXT("STAT_NetConnection_CreateChannelByName"))
        .Start()
        .Find("imul *, *, 0x80001")
        .Last("call 0x*")
        .Target()
        .Is("mov ecx, [rcx]; test ecx, ecx; jnz 0x*")
        .Or()
        .If(FField::IsClassEncoded())
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Find("mov rcx, [rcx+0x*]; mov [rax+0x8], edx; mov r8d, 0x1; call 0x*")
        .Call()
        .Find("call 0x*; movzx e*, word ptr [*]; mov e*, [*]")
        .Call()
        .Is("mov ecx, [rcx]; test ecx, ecx; jnz 0x*")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Last("lea rcx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Is("mov ecx, [rcx]; test ecx, ecx; jnz 0x*")
        .Get();

    static auto Value = Anchor::Field<NAME_INDEX>(TEXT("FNameEntryId::Value"))
        .If(!ToUnstableInt)
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov r*d, [r*]; test r*d, r*d; jz 0x*")
        .Decoded()
        .Or()
        .If(!ToUnstableInt)
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov r*d, [rcx]; mov r*d, 0x*; sub r*d, r*d")
        .Decoded()
        .Or()
        .If(!ToUnstableInt)
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov r*d, [rcx]; xor e*, e*; test r*d, r*d; setz *")
        .Decoded()
        .Get();

    static auto ValueKey = (uint32)Anchor::Offset(TEXT("FNameEntryId::Value key"))
        .If(!ToUnstableInt && !Value)
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov r*d, [r*]; mov r*d, 0x*; sub r*d, r*d; cmovz r*d, r*d; test r*d, r*d; cmovz r*d, r*d")
        .Find("mov r*d, 0x*")
        .Optional()
        .Imm();

    if (ToUnstableInt)
        ToUnstableInt(&Id, &Id);
    else if (Value)
        Id = FNameEntryId::FromUnstableInt(Value(&Id));
    else if (ValueKey && Id.ToUnstableInt() && Id.ToUnstableInt() != ValueKey)
        Id = FNameEntryId::FromUnstableInt(ValueKey - Id.ToUnstableInt());

    static auto bHashCombineFast = Anchor::Exists()
        .Exec(TEXT("/Script/Engine.DataTableFunctionLibrary:DoesDataTableRowExist"))
        .Find("add e*, 0x9e3779b9; xor e*, e*")
        .Get();

    if (bHashCombineFast)
    {
        static auto bMurmurFinalize32 = Anchor::Exists()
            .Exec(TEXT("/Script/Engine.DataTableFunctionLibrary:DoesDataTableRowExist"))
            .Find("add e*, 0x9e3779b9; xor e*, e*; call 0x*")
            .Find("call 0x*")
            .Target()
            .Is("mov eax, ecx; shr eax, 0x10")
            .Get();

        const uint32 Index = Id.ToUnstableInt();
        const uint32 Hash = Index ^ (Index + 0x9e3779b9 + (Index << 6) + (Index >> 2));

        return bMurmurFinalize32 ? MurmurFinalize32(Hash) : Hash;
    }

    const uint32 Block = Id.ToUnstableInt() >> 16;
    const uint32 Offset = Id.ToUnstableInt() & 0xFFFF;

    return (Block << 19) + Block + (Offset << 16) + Offset + (Offset >> 4);
}

uint32 GetTypeHash(const FName N)
{
    auto& Version = FEngineVersion::Current();

    if (Version.GetMajor() == 4 && Version.GetMinor() < 24)
        return N.ComparisonIndex + N.Number;

    return GetTypeHash(N.GetComparisonIndex()) + (FName::IsOutlineNumber() ? 0 : N.Number);
}

FString FName::ToString() const
{
    static auto ToString = Anchor::Function<void (*)(const FName*, FString&)>(TEXT("FName::ToString"))
        .Exec(TEXT("/Script/Engine.KismetStringLibrary:Conv_NameToString"))
        .Find("mov [rbp+0x*], eax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Failed to find function %s in %s"))
        .Is("call 0x*")
        .Last("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetStringLibrary:Conv_NameToString"))
        .Find("mov [rbp+0x*], rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetStringLibrary:Conv_NameToString"))
        .Find("add [*+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetStringLibrary:Conv_NameToString"))
        .Find("mov [rsp+0x*], eax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("48 89 5C 24 10 48 89 74 24 18 57 48 83 EC 20 8B 09 48 8B DA E8 ? ? ? ? 48 8B F0 0F B7 00 83 F8 40 72")
        .Or()
        .String(TEXT("Failed to find function %s in %s"))
        .Start()
        .Call(3)
        .Or()
        .Exec(TEXT("/Script/Engine.KismetStringLibrary:Conv_NameToString"))
        .Find("mov [rsp+0x*], eax; add [*+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetStringLibrary:Conv_NameToString"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call 0x*")
        .Target()
        .Get();

    FString Out;

    ToString(this, Out);

    return Out;
}

bool FName::IsOutlineNumber()
{
    static auto bOutlineNumber = []
    {
        auto PrimaryAssetType = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CoreUObject.PrimaryAssetType"));

        return PrimaryAssetType && PrimaryAssetType->GetPropertiesSize() < (int32)sizeof(FName);
    }();

    return bOutlineNumber;
}
