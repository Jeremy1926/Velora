#include "pch.h"
#include "UObject/UObjectBaseUtility.h"
#include "UObject/Class.h"
#include "Scanner.h"

uint32 UObjectBase::GetUniqueID() const
{
    static auto Index = Anchor::Field<int32>(TEXT("UObjectBase::InternalIndex"))
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("* e*, [rdx+0x*]*")
        .Decoded()
        .Or()
        .String(TEXT("Removing object (0x%016llx) at index %d but the index points to a different object (0x%016llx)!"))
        .Start()
        .Has("mov r*, 0x3fff00000000")
        .Find("* r*, [rdx+0x*]*")
        .Decoded()
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp e*, e*; jnl 0x*")
        .Last("mov *, [r*+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("cmp r*, e*; jnl 0x*")
        .Last("mov *, [r*+0x*]")
        .Decoded()
        .Get();

    return (uint32)(Index ? Index(this) : InternalIndex);
}

UClass* UObjectBase::GetClass() const
{
    static auto Class = Anchor::Field<UClass*>(TEXT("UObjectBase::ClassPrivate"))
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.GameplayStatics:GetObjectClass"))
        .Find("test rax, rax; jz 0x*; mov r*, [rax+0x*]")
        .Find("mov r*, [rax+0x*]")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Has("bt eax, 0xa; jb 0x*")
        .Find("mov r*, [r*+0x*]; cmp eax, [r*+0x38]; jnle 0x*")
        .Get();

    return Class ? Class(this) : ClassPrivate;
}

UObject* UObjectBase::GetOuter() const
{
    static auto Outer = Anchor::Field<UObject*>(TEXT("UObjectBase::OuterPrivate"))
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:GetOuterObject"))
        .Find("test rax, rax; jz 0x*; mov r*, [rax+0x*]")
        .Find("mov r*, [rax+0x*]")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Has("bt eax, 0xa; jb 0x*")
        .Find("mov r*, [r*+0x*]; cmp eax, [r*+0x38]; jnle 0x*")
        .Find("mov r*, [r*+0x*]; test r*, r*; jnz 0x*")
        .Get();

    return Outer ? Outer(this) : OuterPrivate;
}

FName UObjectBase::GetFName() const
{
    static auto Name = Anchor::Field<NAME_INDEX>(TEXT("UObjectBase::NamePrivate"))
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Has("bt eax, 0xa; jb 0x*")
        .Find("lea rax, [0x*]; mov [*+0x*], rax")
        .Find("mov r*d, [r*+0x*]")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Has("lea e*, [r*-0x1]; xor e*, e*")
        .Find("movsxd r*, dword ptr [r*+0x*]")
        .Find("mov *, [r*+0x*]")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Has("lea e*, [r*-0x1]; ror e*, 0x*")
        .Find("movsxd r*, dword ptr [r*+0x*]")
        .Find("mov *, [r*+0x*]")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("lea rcx, [r*+0x*]; mov edx, [r*+0x*]; call 0x*")
        .Find("mov edx, [r*+0x*]")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov edx, [r*+0x*]; lea rcx, [r*+0x*]; call 0x*")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("bt eax, 0xa; jb 0x*")
        .Find("jb 0x*")
        .Target()
        .Is("mov e*, [r*+0x*]")
        .Get();

    return TGameLayout<FName>::Load(Name ? (const uint8*)this + Name.Offset : (const uint8*)&NamePrivate);
}

EObjectFlags UObjectBase::GetFlags() const
{
    static auto Flags = Anchor::Field<EObjectFlags>(TEXT("UObjectBase::ObjectFlags"))
        .If(FField::IsClassEncoded())
        .Pattern("40 53 48 83 EC 20 48 8D 59 ? 48 83 3B 00 74 ? 8B 41 ? 33 D2 0F BA E0 1C")
        .Find("mov eax, [rcx+0x*]")
        .Or()
        .If(FField::IsClassEncoded())
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("mov r*d, [r*+0x*]; mov r*, [r*]; bt r*, 0x35")
        .Or()
        .If(FField::IsClassEncoded())
        .String(TEXT("(garbage) "))
        .Last("mov e*, [r*+0x*]; mov [rsp+0x*], e*; mov r*, [rsp+0x*]; mov e*, [r*+0x*]; mov [rsp+0x*], e*")
        .Find("mov e*, [r*+0x*]")
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmp *, e*; jnl 0x*")
        .Find("mov r*, [0x*]")
        .Decoded()
        .Find("mov e*, [r*+0x*]; mov [rsp+0x*], e*; mov e*, [r*+0x*]")
        .Find("mov e*, [r*+0x*]")
        .Or()
        .String(TEXT("(garbage) "))
        .Last("mov r*, [r*]; bt r*, 0x*")
        .Last("mov e*, [r*+0x*]")
        .Get();

    return Flags ? Flags(this) : ObjectFlags;
}

bool UObjectBaseUtility::IsA(const UClass* SomeBase) const
{
    return GetClass()->IsChildOf(SomeBase);
}

UObject* UObjectBaseUtility::GetOutermost() const
{
    static auto GetOutermost = Anchor::Optional<UObject* (*)(const UObjectBaseUtility*)>(TEXT("UObjectBaseUtility::GetOutermost"))
        .Pattern("40 53 48 83 EC 20 48 8D 59 20 48 83 3B 00 74 ? 33 C0 F7 41 08 00 00 00 10 75 ? 48 8B C8 48 85 C9 75 ? 48 8B 0B EB ? 48 8B C1 48 83 C4 20 5B C3")
        .Or()
        .Pattern("40 53 48 83 EC 20 48 8D 59 20 48 83 3B 00 74 ? 33 C0 F7 41 08 00 00 00 10 74 ? E8 ? ? ? ? 48 8B C8 48 85 C9 75 ? 48 8B 0B EB ? 48 8B C1 48 83 C4 20 5B C3")
        .Or()
        .Pattern("40 53 48 83 EC 20 48 8D 59 20 48 83 3B 00 74 ? 8B 41 08 33 D2 0F BA E0 1C 0F 82 ? ? ? ? 48 8B CA 48 85 C9 75 ? 48 8B 0B EB ? 48 8B C1 48 83 C4 20 5B C3")
        .Or()
        .Pattern("40 53 48 83 EC 20 48 8D 59 20 48 83 3B 00 74 ? 8B 41 08 33 D2 0F BA E0 1C 73 ? E8 ? ? ? ? 48 8B D0 48 8B CA 48 85 C9 75 ? 48 8B 0B EB ? 48 8B C1 48 83 C4 20 5B C3")
        .Or()
        .Pattern("40 53 48 83 EC 20 48 8D 59 ? 48 83 3B 00 74 ? 8B 41 ? 33 D2 0F BA E0 1C 73 ? E8 ? ? ? ? 48 8B D0 48 8B CA 48 85 C9 75 ? 48 8B 0B EB ? 48 8B C1 48 83 C4 20 5B C3")
        .Or()
        .Pattern("83 3B 00 74 16 ? ? ? ? ? 0F BA E0 1C 73 08 E8 ? ? ? ? ? 8B D0 ? 8B CA ? 85 C9 75 05 ? 8B 0B EB D6 ? ? ? ? ? ? ? 5B C3")
        .Start()
        .Get();

    if (GetOutermost)
        return GetOutermost(this);

    static auto GetObjectExternalPackageThreadSafe = Anchor::Function<UObject* (*)(const UObjectBaseUtility*)>(TEXT("GetObjectExternalPackageThreadSafe"))
        .Pattern("48 89 5C 24 08 48 89 74 24 10 57 48 83 EC ? 48 8B F1 E8 ? ? ? ? 80 3D ? ? ? ? 00 48 8B F8 74 ? E8 ? ? ? ? 84 C0 74 ? 33 DB EB ? 48 8B CF 48 8B DF FF 15")
        .Or()
        .Pattern("48 89 5C 24 08 48 89 74 24 10 57 48 83 EC ? 48 8B F1 E8 ? ? ? ? 80 3D ? ? ? ? 00 48 8B F8 74 ? 80 3D ? ? ? ? 00 74 ? 65 48 8B 14 25 58 00 00 00")
        .Or()
        .Pattern("48 8B CF 48 8B DF FF 15 ? ? ? ? 48 8B CE 48 C1 E9 04")
        .Start()
        .Or()
        .String(TEXT("Object %s ExternalPackage is invalid: RF_HasExternalPackage is set, but ExternalPackage is nullptr."))
        .Start()
        .Is("push *")
        .Get();

    for (const UObjectBaseUtility* Top = this;; Top = Top->GetOuter())
    {
        if (!Top->GetOuter())
            return (UObject*)Top;

        if (Top->GetFlags() & RF_HasExternalPackage)
        {
            if (auto Package = GetObjectExternalPackageThreadSafe(Top))
                return Package;
        }
    }
}

void* UObjectBaseUtility::GetInterfaceAddress(UClass* InterfaceClass)
{
    static auto GetInterfaceAddress = Anchor::Function<void* (*)(UObjectBaseUtility*, UClass*)>(TEXT("UObjectBaseUtility::GetInterfaceAddress"))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveFortItemFromPlayer"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rax; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_McpItem_PostAdd"))
        .Last("mov rdx, rax; mov rcx, *; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:GetAbilitySystemComponent"))
        .Find("mov rdx, rax; mov rcx, *; call 0x*; mov rcx, rax; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:GetAbilitySystemComponent"))
        .Find("mov rdx, [0x*]; mov rcx, *; call 0x*; mov rcx, rax; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:GetAbilitySystemComponent"))
        .Find("mov rdx, [0x*]; mov rcx, *; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:GetAbilitySystemComponent"))
        .Find("ret")
        .Last("call 0x*")
        .Call()
        .Find("jmp 0x*")
        .Target()
        .Call(2)
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:GetAbilitySystemComponent"))
        .Find("mov rdx, rax; mov rcx, *; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:GetAbilitySystemComponent"))
        .Find("ret")
        .Last("call 0x*")
        .Call()
        .Call(2)
        .Or()
        .String(TEXT("STAT_McpItem_PostAdd"))
        .Last("mov rcx, *; mov rdx, rax; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:GetAbilitySystemComponent"))
        .Find("mov rcx, *; mov rdx, rax; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetInterfaceAddress(this, InterfaceClass);
}
