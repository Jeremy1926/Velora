#include "pch.h"
#include "UObject/Object.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

void FObjectInitializer::AssertIfInConstructor(UObject* Outer, const TCHAR* ErrorMessage)
{
    static auto AssertIfInConstructor = Anchor::Function<void (*)(UObject*, const TCHAR*)>(TEXT("FObjectInitializer::AssertIfInConstructor"))
        .String(TEXT("NewObject with empty name can't be used to create default subobjects (inside of UObject derived class constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> instead."))
        .FirstOf("call 0x*", "jmp 0x*")
        .Is("call 0x*")
        .Call()
        .Or()
        .String(TEXT("NewObject with empty name can't be used to create default subobjects (inside of UObject derived class constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> instead."), "lea rdx, [0x*]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("NewObject with empty name can't be used to create default subobjects (inside of UObject derived class constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSubobject<> instead."), "lea rdx, [0x*]; mov rcx, rbx; call 0x*")
        .Call()
        .Or()
        .String(TEXT("NewObject with empty name can't be used to create default subobjects (inside of UObject derived class constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSubobject<> instead."), "lea rdx, [0x*]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("NewObject with empty name can't be used to create default subobjects (inside of UObject derived class constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSubobject<> instead."))
        .Start()
        .Get();

    AssertIfInConstructor(Outer, ErrorMessage);
}

UObject* GetTransientPackage()
{
    static auto GObjTransientPkg = Anchor::Data<UObject**>(TEXT("GObjTransientPkg"))
        .String(TEXT("/Engine/Transient"))
        .Find("mov [0x*], rax")
        .Target()
        .Or()
        .String(TEXT("/Engine/Transient"))
        .Find("mov r*, rax; cmp [r*+0x*], r*; jnz 0x*")
        .Find("mov [0x*], r*")
        .Target()
        .Get();

    return *GObjTransientPkg;
}

UObject* StaticFindObject(UClass* ObjectClass, UObject* InObjectPackage, const TCHAR* OrigInName, bool ExactClass)
{
    static auto StaticFindObject = Anchor::Function<UObject* (*)(UClass*, UObject*, const void*, bool)>(TEXT("StaticFindObject"))
        .String(TEXT("Illegal call to StaticFindObject() while collecting garbage!"), "lea rax, [0x*]; mov r9d, 0x1; mov edx, 0x*; mov [rsp+0x20], rax; call 0x*; lea r9, [0x*]; mov r8d, 0x*; lea rdx, [0x*]; lea rcx, [0x*]; call 0x*; cmp *, 0xffffffffffffffff")
        .Start()
        .Or()
        .String(TEXT("Illegal call to StaticFindObject() while collecting garbage!"), "lea rsi, [0x*]; mov r9d, 0x1; mov [rbp+0x*], rax; lea r8, [rbp+0x*]; mov [rsp+0x20], rsi; mov edx, 0x*; lea rcx, [0x*]; call 0x*; mov r9, rsi; lea rdx, [0x*]; mov r8d, 0x*; lea rcx, [0x*]; call 0x*; cmp *, 0xffffffffffffffff")
        .Start()
        .Or()
        .String(TEXT("Illegal call to StaticFindObject() while collecting garbage!"), "lea rax, [0x*]; mov r9d, 0x1; lea r8, [0x*]; mov [rsp+0x20], rax; mov edx, 0x*; lea rcx, [0x*]; call 0x*; call 0x*; cmp *, 0xffffffffffffffff")
        .Start()
        .Or()
        .String(TEXT("Illegal call to StaticFindObject() while collecting garbage!"))
        .Start()
        .Or()
        .Pattern("45 33 F6 4C 8B E1 45 0F B6 E9 49 8B F8 41 8B C6 41 8B CE 48 83 FA FF 0F 84")
        .Start()
        .Or()
        .String(TEXT("GlobalUMGSequenceTickManager"), "lea r8, [0x*]; mov rdx, rbx; mov rcx, rax; add rsp, 0x*; pop rbx; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("GlobalUMGSequenceTickManager"))
        .Find("mov dword ptr [rsp+0x*], 0x1c; mov [rsp+0x*], *")
        .Find("lea r8, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GlobalUMGSequenceTickManager"))
        .Find("mov [r*], rax; mov dword ptr [r*+0x8], 0x1c")
        .Find("mov r8, r*; xor r9d, r9d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GlobalUMGSequenceTickManager"))
        .Find("call 0x*")
        .Target()
        .Get();

    static auto bNameView = Anchor::Exists()
        .String(TEXT("GlobalUMGSequenceTickManager"))
        .Find("mov [r8], rax; mov dword ptr [r8+0x8], 0x1c")
        .Or()
        .String(TEXT("GlobalUMGSequenceTickManager"))
        .Find("mov dword ptr [rsp+0x*], 0x1c; mov [rsp+0x*], *")
        .Or()
        .String(TEXT("GlobalUMGSequenceTickManager"))
        .Find("mov [r*], rax; mov dword ptr [r*+0x8], 0x1c")
        .Get();

    struct
    {
        const TCHAR* Data;
        int32 Size;
    } NameView { OrigInName, OrigInName ? (int32)wcslen(OrigInName) : 0 };

    auto Object = StaticFindObject(ObjectClass, InObjectPackage, bNameView ? (const void*)&NameView : OrigInName, ExactClass);

    if (!Object && OrigInName && FString(OrigInName).StartsWith(TEXT("/Script/FortniteGame.")))
    {
        FString MovedName(TEXT("/Script/FortniteAI."));
        MovedName += OrigInName + wcslen(TEXT("/Script/FortniteGame."));

        NameView = { *MovedName, MovedName.Len() };

        Object = StaticFindObject(ObjectClass, InObjectPackage, bNameView ? (const void*)&NameView : *MovedName, ExactClass);
    }

    return Object;
}

UObject* StaticLoadObject(UClass* Class, UObject* InOuter, const TCHAR* Name, const TCHAR* Filename, uint32 LoadFlags, UPackageMap* Sandbox, bool bAllowObjectReconciliation, FUObjectSerializeContext* InSerializeContext)
{
    static auto StaticLoadObject = Anchor::Function<UObject* (*)(UClass*, UObject*, const TCHAR*, const TCHAR*, uint32, UPackageMap*, bool, FUObjectSerializeContext*)>(TEXT("StaticLoadObject"))
        .Pattern("41 0F 10 01 ? 89 ? 24 38 ? 8D ? 24 50 41 0F 10 08 C6 44 24 30 01")
        .Start()
        .Or()
        .Pattern("C6 44 24 30 01 48 89 44 24 28 44 89 7C 24 20 48 89 55 ? 44 89 7C 24 ? 44 89 6D ? E8 ? ? ? ? 48 89 85 ? ? ? ? 4C 8B E0")
        .Start()
        .Or()
        .String(TEXT("Failed to find object '{ClassName} {OuterName}.{ObjectName}'"))
        .Start()
        .Or()
        .String(TEXT("Failed to find object '{ObjectPath}'"))
        .Start()
        .Get();

    static auto bNameView = Anchor::Exists()
        .At((const void*)StaticLoadObject)
        .Find("movups xmm0, [r9]; lea r9, [rsp+0x*]; movaps [r9], xmm0")
        .Or()
        .At((const void*)StaticLoadObject)
        .Find("movups xmm0, [r9]; *; lea r9, [*]; movups xmm1, [r8]")
        .Get();

    if (bNameView)
    {
        struct FNameView
        {
            const TCHAR* Data;
            int32 Size;
        };

        FNameView NameView { Name, Name ? (int32)wcslen(Name) : 0 };
        FNameView FilenameView { Filename, Filename ? (int32)wcslen(Filename) : 0 };

        return StaticLoadObject(Class, InOuter, (const TCHAR*)&NameView, (const TCHAR*)&FilenameView, LoadFlags, Sandbox, bAllowObjectReconciliation, InSerializeContext);
    }

    return StaticLoadObject(Class, InOuter, Name, Filename, LoadFlags, Sandbox, bAllowObjectReconciliation, InSerializeContext);
}

UObject* StaticConstructObject_Internal(UClass* Class, UObject* InOuter, FName Name, EObjectFlags SetFlags, EInternalObjectFlags InternalSetFlags, UObject* Template, bool bCopyTransientsFromClassDefaults, FObjectInstancingGraph* InstanceGraph, bool bAssumeTemplateIsArchetype)
{
    static auto StaticConstructObject_InternalWithParams = Anchor::Optional<UObject* (*)(const void*)>(TEXT("StaticConstructObject_Internal(FStaticConstructObjectParameters)"))
        .String(TEXT("STAT_ConstructObject"))
        .Start()
        .Find("mov *, [rcx]; lea rax, [0x*]; mov *, [rcx+0x8]")
        .Start()
        .Or()
        .String(TEXT("STAT_ConstructObject"), "lea rax, [0x*]; mov *, [rcx+0x8]")
        .Start()
        .Or()
        .String(TEXT("STAT_ConstructObject"), "lea *, [0x*]; mov *, [rcx+0x8]")
        .Start()
        .Or()
        .String(TEXT("STAT_ConstructObject"), "lea *, [0x*]; mov eax, [rcx+0x80]; mov *, [rcx]")
        .Start()
        .Or()
        .Exec(TEXT("/Script/Engine.GameplayStatics:SpawnObject"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("mov r9d, 0x1000000; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r*; call 0x*; mov *, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("4C 8B 39 48 8D 05 ? ? ? ? 44 8B 71 70")
        .Start()
        .Or()
        .String(TEXT("STAT_ConstructObject"), "lea *, [0x*]; mov *, rcx; mov *, [rcx]; mov *, [rcx+0x8]")
        .Start()
        .Or()
        .String(TEXT("STAT_ConstructObject"), "lea *, [0x*]; lea *, [0x*]; mov *, [rcx]; mov *, rcx; mov *, [rcx+0x8]")
        .Start()
        .Or()
        .String(TEXT("STAT_ConstructObject"), "lea *, [0x*]; mov *, [rcx+0x14]; lea *, [0x*]")
        .Start()
        .Or()
        .String(TEXT("STAT_ConstructObject"), "lea *, [0x*]; mov *, [rcx]; cmp [0x*], *")
        .Start()
        .Or()
        .Pattern("8B 81 80 00 00 00 33 DB ? 8B 51 08 ? 8B 29 48 8B F1 ? 8B 79 14 ? 8B 61 20")
        .Start()
        .Or()
        .Pattern("33 DB 8B 81 80 00 00 00 ? 8B 51 08 ? 8B 29 48 8B F1 ? 8B 79 14 ? 8B 61 20")
        .Start()
        .Or()
        .Pattern("33 DB 48 8B F1 8B 81 80 00 00 00 ? 8B 51 08 8D 53 2A ? 8B 29 8D 7B 01 ? 8B 79 14 ? 8B 61 20")
        .Start()
        .Or()
        .Pattern("8B 81 80 00 00 00 ? 8B F1 33 DB ? 8B 51 08 ? 8B 29 ? 8B 79 14 ? 8B 61 20")
        .Start()
        .Or()
        .Pattern("8B 81 80 00 00 00 33 DB ? 8B 51 08 ? 8B 29 ? 8D 4B 2A ? 8B 79 14 ? 8B F1 ? 8B 61 20")
        .Start()
        .Or()
        .Exec(TEXT("/Script/Engine.GameplayStatics:SpawnObject"))
        .Find("mov rdx, *; lea rcx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov dword ptr [rsp+0x*], 0x1000000; mov byte ptr [rsp+0x*], 0x0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (StaticConstructObject_InternalWithParams)
    {
        auto ConstructWithParams = [&](auto GameName)
        {
            struct
            {
                UClass* Class;
                UObject* Outer;
                decltype(GameName) Name;
                EObjectFlags SetFlags;
                EInternalObjectFlags InternalSetFlags;
                bool bCopyTransientsFromClassDefaults;
                bool bAssumeTemplateIsArchetype;
                UObject* Template;
                FObjectInstancingGraph* InstanceGraph;
                void* ExternalPackage;
                alignas(16) uint8 PropertyInitCallback[0x40];
                void* SubobjectOverrides;
            } Params { Class, InOuter, GameName, SetFlags, InternalSetFlags, bCopyTransientsFromClassDefaults, bAssumeTemplateIsArchetype, Template, InstanceGraph, nullptr };

            return StaticConstructObject_InternalWithParams(&Params);
        };

        if (!FName::IsOutlineNumber())
            return ConstructWithParams(Name);

        NAME_INDEX OutlineName = 0;
        TGameLayout<FName>::Store(&OutlineName, Name);

        return ConstructWithParams(OutlineName);
    }

    static auto NewObject = Anchor::Optional<UObject* (*)(UObject*, UClass*, NAME_INDEX, EObjectFlags, UObject*)>(TEXT("NewObject"))
        .Exec(TEXT("/Script/Engine.GameplayStatics:SpawnObject"))
        .Find("lea rcx, [rsp+0x*]; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r9d, 0x1000000")
        .Find("call 0x*")
        .Target()
        .FindCallToString(TEXT("NewObject with empty name can't be used to create default subobjects (inside of UObject derived class constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSubobject<> instead."))
        .Start()
        .Or()
        .Exec(TEXT("/Script/Engine.GameplayStatics:SpawnObject"))
        .Find("mov rdx, *; lea rcx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r9d, 0x1000000")
        .Find("call 0x*")
        .Target()
        .FindCallToString(TEXT("NewObject with empty name can't be used to create default subobjects (inside of UObject derived class constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSubobject<> instead."))
        .Start()
        .Or()
        .Exec(TEXT("/Script/Engine.GameplayStatics:SpawnObject"))
        .Find("mov rdx, *; lea rcx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r9d, 0x1000000")
        .Find("call 0x*")
        .Target()
        .Get();

    if (NewObject && FName::IsOutlineNumber() && InternalSetFlags == EInternalObjectFlags::None && !bCopyTransientsFromClassDefaults && !InstanceGraph && !bAssumeTemplateIsArchetype)
    {
        NAME_INDEX OutlineName = 0;
        TGameLayout<FName>::Store(&OutlineName, Name);

        return NewObject(InOuter, Class, OutlineName, SetFlags, Template);
    }

    static auto StaticConstructObject_Internal = Anchor::Function<UObject* (*)(UClass*, UObject*, FName, EObjectFlags, EInternalObjectFlags, UObject*, bool, FObjectInstancingGraph*, bool)>(TEXT("StaticConstructObject_Internal"))
        .String(TEXT("NewObject with empty name can't be used to create default subobjects (inside of UObject derived class constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> instead."))
        .FirstOf("call 0x*", "jmp 0x*")
        .Is("call 0x*")
        .Call(2)
        .Or()
        .String(TEXT("STAT_ConstructObject"))
        .Start()
        .Or()
        .String(TEXT("NewObject with empty name can't be used to create default subobjects (inside of UObject derived class constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> instead."), "lea rdx, [0x*]; call 0x*")
        .Call(2)
        .Get();

    return StaticConstructObject_Internal(Class, InOuter, Name, SetFlags, InternalSetFlags, Template, bCopyTransientsFromClassDefaults, InstanceGraph, bAssumeTemplateIsArchetype);
}

bool UObject::CallRemoteFunction(UFunction* Function, void* Parms, FOutParmRec* OutParms, FFrame* Stack)
{
    static auto CallRemoteFunction = Anchor::VirtualFunction<bool (*)(UObject*, UFunction*, void*, FOutParmRec*, FFrame*)>(TEXT("UObject::CallRemoteFunction"))
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Is("mov edx, [0x*]; mov rcx, *; call 0x*; mov r9, [*]; mov rcx, *; mov rdx, rax")
        .Find("call [r9+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("call [*+0x*]; *; mov *, eax; test *, 0x1; jz 0x*")
        .Find("jz 0x*")
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("NotifyEventTriggered: Unable to find function '%s'"))
        .Start()
        .Find("call [*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("call [*+0x*]; mov *, eax; test al, 0x1; jnz *")
        .Find("jnz 0x*")
        .Target()
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("NotifyEventTriggered: Unable to find function '%s'"))
        .Start()
        .Find("call [*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("test dword ptr [*], 0x400")
        .Find("call [*+0x*]", 2)
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Find("mov r*, [r*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("call [*+0x*]; mov *, eax; test al, 0x1; jnz *")
        .Find("jnz 0x*")
        .Target()
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Find("mov r*, [r*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("call [*+0x*]; mov *, eax; test r*, al; jnz *")
        .Find("jnz 0x*")
        .Target()
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Find("mov r*, [r*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("test dword ptr [*], 0x400")
        .Find("call [*+0x*]", 2)
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Find("mov rax, [rcx]; mov *, rcx; mov edx, [0x*]")
        .Find("mov r*, [rax+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("call [*+0x*]; mov *, eax; test al, 0x1; jnz *")
        .Find("jnz 0x*")
        .Target()
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Find("jmp [r*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("call [*+0x*]; mov *, eax; test al, 0x1; jnz *")
        .Find("jnz 0x*")
        .Target()
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Find("jmp [r*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("test dword ptr [*], 0x400; mov *, 0x1; jz *")
        .Find("call [*+0x*]", 2)
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Find("jmp [r*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("test dword ptr [*], 0x400; jz *")
        .Find("call [*+0x*]", 2)
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Find("mov r*, [rax+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("test dword ptr [*], 0x400")
        .Find("call [*+0x*]", 2)
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Find("jmp [r*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("test dword ptr [*], 0x400; *; jz *")
        .Find("call [*+0x*]", 2)
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Find("call [r9+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("test dword ptr [*], 0x400; jz *")
        .Find("call [*+0x*]", 2)
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Is("mov edx, [0x*]; mov rcx, *; call 0x*; mov rcx, [*]; xor r8d, r8d; mov rdx, rax; mov r9, [rcx+0x*]; mov rcx, *; call r9")
        .Find("mov r9, [rcx+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Object"))
        .Find("test dword ptr [*], 0x400; jz *")
        .Find("call [*+0x*]", 2)
        .Get();

    return CallRemoteFunction(this, Function, Parms, OutParms, Stack);
}
