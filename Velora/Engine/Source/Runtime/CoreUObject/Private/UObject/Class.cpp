#include "pch.h"
#include "UObject/Class.h"
#include "Containers/UnrealString.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

bool UStruct::GetChildProperties(FField*& OutProperty) const
{
    static auto ChildProperties = Anchor::Field<FField*>(TEXT("UStruct::ChildProperties"))
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:SetIntPropertyByName"))
        .Find("sbb r*, 0xffffffffffffffff")
        .FirstOf("mov r*, [r*+0x*]; test ?l, 0x1", "call 0x*")
        .Is("mov *")
        .Decoded()
        .Or()
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:SetIntPropertyByName"))
        .Find("sbb r*, 0xffffffffffffffff")
        .FirstOf("mov r*, [r*+0x*]; mov r*, r*; and r*, 0xfffffffffffffffe", "call 0x*")
        .Is("mov *")
        .Decoded()
        .Or()
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:SetIntPropertyByName"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [r*+0x*]; test ?l, 0x1")
        .Decoded()
        .Get();

    if (!ChildProperties)
        return false;

    OutProperty = ChildProperties(this);

    return true;
}

UProperty* UStruct::FindPropertyByName(FName InName) const
{
    FField* Property = nullptr;

    if (GetChildProperties(Property))
    {
        for (auto Struct = this; Struct; Struct = Struct->GetSuperStruct())
        {
            for (Struct->GetChildProperties(Property); Property; Property = Property->GetNext())
            {
                if (Property->GetFName() == InName)
                    return (UProperty*)Property;
            }
        }

        return nullptr;
    }

    auto& Version = FEngineVersion::Current();

    static auto FindPropertyByName = Anchor::Optional<UProperty* (*)(const UStruct*, FName)>(TEXT("UStruct::FindPropertyByName"))
        .If(FField::StaticClass())
        .Pattern("48 8B 49 70 48 85 C9 74 ? 4C 8B CA 49 C1 E9 20 48 8B 41 28")
        .Or()
        .If(FField::StaticClass())
        .Pattern("48 8B 41 70 48 85 C0 74 ? 0F 1F 80 00 00 00 00 48 39 50 28 74 ? 48 8B 40 58 48 85 C0 75 ? 33 C0 C3")
        .Or()
        .If(FField::StaticClass())
        .Pattern("48 8B 41 70 EB ? 48 39 50 28 74 ? 48 8B 40 58 48 85 C0 75 ? C3")
        .Or()
        .If(FField::StaticClass())
        .Pattern("48 8B 41 70 48 85 C0 74 ? 39 50 28 74 ? 48 8B 40 50 EB ? C3")
        .Or()
        .If(FField::StaticClass())
        .Pattern("48 8B 41 70 48 85 C0 74 ? 48 39 50 28 74 ? 48 8B 40 58 EB ? C3")
        .Or()
        .If(!FField::StaticClass() && Version.GetMajor() <= 4 && Version.GetMinor() >= 22)
        .Pattern("48 8B 41 68 48 89 54 24 10 48 85 C0 74 ? 44 8B 54 24 14")
        .Or()
        .If(Version.GetMajor() <= 4 && Version.GetMinor() < 22)
        .Pattern("48 8B 41 58 48 85 C0 74 ? 0F 1F 80 00 00 00 00 48 39 50 18 74 ? 48 8B 40 50 48 85 C0 75 ? 33 C0 C3")
        .Or()
        .If(FField::StaticClass())
        .Pattern("48 8B 41 70 48 85 C0 74 ? 39 50 20 74 ? 48 8B 40 40 EB ? C3")
        .Or()
        .If(FField::StaticClass())
        .Pattern("48 89 5C 24 08 57 48 83 EC 20 48 8B 79 70 8B DA 48 85 FF 74 ? 48 8D 15 ? ? ? ? 48 8B CF E8 ? ? ? ? 84 C0 74 ? 8B 47 20 3B C3 74 ? 48 8B 7F 40 EB")
        .Or()
        .If(FField::StaticClass())
        .String(TEXT("InitialBenchmarkState"))
        .Find("call 0x*; mov rcx, *; mov edx, [rax]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FField::StaticClass())
        .String(TEXT("InitialBenchmarkState"))
        .Find("call 0x*; mov edx, [rax]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FField::StaticClass())
        .String(TEXT("InitialBenchmarkState"))
        .Find("mov edx, [rsp+0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FField::StaticClass())
        .String(TEXT("InitialBenchmarkState"))
        .Find("mov edx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FField::StaticClass())
        .String(TEXT("InitialBenchmarkState"))
        .Find("mov rcx, *; mov edx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (FindPropertyByName)
        return FindPropertyByName(this, InName);

    static auto NamePrivate = Anchor::Offset(TEXT("FField::NamePrivate"))
        .String(TEXT("InitialBenchmarkState"))
        .Find("cmp [*+0x*], e*; jz 0x*; mov *, [*+0x*]")
        .Disp();

    static auto PropertyLinkNext = Anchor::Offset(TEXT("FProperty::PropertyLinkNext"))
        .String(TEXT("InitialBenchmarkState"))
        .Find("cmp [*+0x*], e*; jz 0x*; mov *, [*+0x*]")
        .Find("mov *, [*+0x*]")
        .Disp();

    for (auto Property = GetPropertyLink(); Property; Property = *(UProperty* const*)((const uint8*)Property + PropertyLinkNext))
    {
        if (TGameLayout<FName>::Load((const uint8*)Property + NamePrivate) == InName)
            return Property;
    }

    return nullptr;
}

UStruct* UStruct::GetSuperStruct() const
{
    static auto SuperStructOffset = Anchor::Offset(TEXT("UStruct::SuperStruct"))
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:SetIntPropertyByName"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("test al, al; jz 0x*; mov e*, [r*+0x*]")
        .FirstOf("call 0x*", "call [r*+0x*]")
        .Is("call [*")
        .Entry(TEXT("/Script/CoreUObject.Default__Class"))
        .Is("mov rax, [rcx+0x*]; ret")
        .Or()
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.KismetSystemLibrary:SetIntPropertyByName"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("test al, al; jz 0x*; mov e*, [r*+0x*]")
        .FirstOf("call 0x*", "call [r*+0x*]")
        .Is("call 0x*")
        .Target()
        .Find("call [r*+0x*]")
        .Entry(TEXT("/Script/CoreUObject.Default__Class"))
        .Is("mov rax, [rcx+0x*]; ret")
        .Optional()
        .Disp();

    return SuperStructOffset ? *(UStruct* const*)((const uint8*)this + SuperStructOffset) : GetStruct()->SuperStruct;
}

int32 UStruct::GetPropertiesSize() const
{
    static auto PropertiesSize = Anchor::Field<int32>(TEXT("UStruct::PropertiesSize"))
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmovl r8d, e*")
        .Last("mov e*, [r*+0x*]; mov e*, e*; xor e*, 0x*")
        .Decoded()
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmovl r8d, e*")
        .Last("mov *, [r*+0x*]")
        .Last("mov *, [r*+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmovl r8d, e*")
        .Last("mov *, [r*+0x*]; xor *, 0x*")
        .Decoded()
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmovl r8d, e*")
        .Last("mov *, [r*+0x*]; ror *, 0x*")
        .Decoded()
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("movsx e*, word ptr [r*+0x*]; mov e*, 0x4; cmp e*, e*; cmovl e*, e*")
        .Last("mov *, [r*+0x*]; xor *, 0x*")
        .Decoded()
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("movsx e*, word ptr [r*+0x*]; cmp e*, e*; cmovl e*, e*")
        .Last("mov *, [r*+0x*]; ror *, 0x*")
        .Decoded()
        .Or()
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .Find("movsx e*, word ptr [r*+0x*]; mov e*, 0x*; * e*, [r*+0x*]")
        .Find("* e*, [r*+0x*]")
        .Decoded()
        .Or()
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .Find("mov e*, 0x*; add e*, [r*+0x*]; movsx e*, word ptr [r*+0x*]")
        .Find("add e*, [r*+0x*]")
        .Decoded()
        .Or()
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .Find("movsx e*, word ptr [r*+0x*]; mov e*, [r*+0x*]")
        .Find("mov e*, [r*+0x*]")
        .Decoded()
        .Or()
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .Find("movsx e*, word ptr [r*+0x*]; imul e*, [r*+0x*], 0x*")
        .Find("imul e*, [r*+0x*], 0x*")
        .Decoded()
        .Get();

    static auto AlignedBias = Anchor::Offset(TEXT("UStruct::PropertiesSize aligned bias"))
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .Find("movsx e*, word ptr [r*+0x*]")
        .Find("add e*, e*; add e*, 0x*")
        .Find("add e*, 0x*")
        .Optional()
        .Value();

    if (PropertiesSize)
        return PropertiesSize(this) + (AlignedBias ? (int32)AlignedBias + 1 : 0);

    static auto NegatedSize = Anchor::Offset(TEXT("UStruct::PropertiesSize"))
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .Find("movsx e*, word ptr [r*+0x*]; mov e*, e*; sub e*, [r*+0x*]; add e*, 0x*")
        .Find("sub e*, [r*+0x*]; add e*, 0x*")
        .Optional()
        .Disp();

    if (NegatedSize)
    {
        static auto NegatedBias = Anchor::Offset(TEXT("UStruct::PropertiesSize negated bias"))
            .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
            .Find("sbb r*, 0xffffffffffffffff")
            .Find("call 0x*")
            .Target()
            .Find("sub e*, [r*+0x*]; add e*, 0x*")
            .Find("add e*, 0x*")
            .Value();

        return (int32)NegatedBias + 1 - *(const int32*)((const uint8*)this + NegatedSize);
    }

    return FField::StaticClass() ? ((const UStruct*)((const uint8*)GetStruct() + sizeof(FField*)))->PropertiesSize : GetStruct()->PropertiesSize;
}

int32 UStruct::GetMinAlignment() const
{
    static auto ShortMinAlignment = Anchor::Field<int16>(TEXT("UStruct::MinAlignment"))
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("movsx *, word ptr [r*+0x*]; *; cmp *, e*; cmovl *, e*")
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("movsx *, word ptr [r*+0x*]; cmp *, e*; cmovl *, e*")
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("movsx *, word ptr [r*+0x*]; lea e*, [r*+0x4]; *; cmp *, e*")
        .Get();

    if (ShortMinAlignment)
        return ShortMinAlignment(this);

    static auto PackedAlignment = Anchor::Offset(TEXT("UStruct::MinAlignment"))
        .If(FField::IsClassEncoded())
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .Find("movsx e*, word ptr [r*+0x*]")
        .Optional()
        .Disp();

    if (PackedAlignment)
        return *(const int16*)((const uint8*)this + PackedAlignment);

    static auto MinAlignment = Anchor::Field<int32>(TEXT("UStruct::MinAlignment"))
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmovl r8d, e*")
        .Last("mov *, [r*+0x*]")
        .Last("mov *, [r*+0x*]")
        .Decoded()
        .Find("mov *, [r*+0x*]")
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmovl r8d, e*")
        .Last("mov *, [r*+0x*]; xor *, 0x*")
        .Decoded()
        .Find("cmovl r8d, e*")
        .Last("mov r8d, [r*+0x*]")
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmovl r8d, e*")
        .Last("mov *, [r*+0x*]; ror *, 0x*")
        .Decoded()
        .Find("cmovl r8d, e*")
        .Last("mov r8d, [r*+0x*]")
        .Or()
        .String(TEXT("STAT_AllocateObject"))
        .Start()
        .Find("cmovl r8d, e*")
        .Last("mov e*, [r*+0x*]; mov e*, e*; xor e*, 0x*")
        .Decoded()
        .Find("cmovl r8d, e*")
        .Last("mov r8d, [r*+0x*]")
        .Get();

    if (MinAlignment)
        return MinAlignment(this);

    return FField::StaticClass() ? ((const UStruct*)((const uint8*)GetStruct() + sizeof(FField*)))->MinAlignment : GetStruct()->MinAlignment;
}

UProperty* UStruct::GetPropertyLink() const
{
    static auto PropertyLink = Anchor::Field<UProperty*>(TEXT("UStruct::PropertyLink"))
        .String(TEXT("InitialBenchmarkState"))
        .Find("call 0x*; mov rcx, *; mov edx, [rax]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Decoded()
        .Or()
        .String(TEXT("InitialBenchmarkState"))
        .Find("call 0x*; mov edx, [rax]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Decoded()
        .Or()
        .String(TEXT("InitialBenchmarkState"))
        .Find("call 0x*; mov edx, [rax]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [rcx+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("InitialBenchmarkState"))
        .Find("mov edx, [rsp+0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [rcx+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("InitialBenchmarkState"))
        .Find("mov edx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [rcx+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("InitialBenchmarkState"))
        .Find("mov rcx, *; mov edx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [rcx+0x*]")
        .Decoded()
        .Or()
        .String(TEXT("InitialBenchmarkState"))
        .Find("mov edx, [r*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [rcx+0x*]; mov r*, r*; and r*, 0xfffffffffffffffe")
        .Decoded()
        .Get();

    if (PropertyLink)
        return PropertyLink(this);

    FField* Property = nullptr;

    if (GetChildProperties(Property))
    {
        for (auto Struct = GetSuperStruct(); Struct && !Property; Struct = Struct->GetSuperStruct())
            Struct->GetChildProperties(Property);

        return (UProperty*)Property;
    }

    return FField::StaticClass() ? ((const UStruct*)((const uint8*)GetStruct() + sizeof(FField*)))->PropertyLink : GetStruct()->PropertyLink;
}

void UStruct::InitializeStruct(void* Dest, int32 ArrayDim) const
{
    static auto InitializeStruct = Anchor::VirtualFunction<void (*)(const UStruct*, void*, int32)>(TEXT("UStruct::InitializeStruct"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r9, [rcx+0x*]; mov r8d, 0x1")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r8d, 0x1")
        .Find("call [*+0x*]")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r9, [*]; mov r8d, *; mov rdx, rax")
        .Find("call [*+0x*]")
        .Or()
        .Pattern("4C 8B 0B 41 B8 01 00 00 00 48 8B D0 48 8B CB 48 8B F0 41 FF 91 ? ? ? ? 4C 8B 45 ? 41 B9 01 00 00 00 48 8B D6 48 8B CB E8")
        .Find("call [*+0x*]")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r9, [*]; mov r8d, *; mov rcx, *; call [r9+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r8d, r*; mov r9, [*]; *; *; mov rcx, *; call [r9+0x*]")
        .Find("call [r9+0x*]")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("movsxd rcx, dword ptr [rcx+0x8]; call 0x*")
        .Find("call [r9+0x*]")
        .Get();

    InitializeStruct(this, Dest, ArrayDim);
}

void UStruct::DestroyStruct(void* Dest, int32 ArrayDim) const
{
    static auto InstancedStructDestroyStruct = Anchor::VirtualFunction<void (*)(const UStruct*, void*, int32)>(TEXT("UStruct::DestroyStruct"))
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("add [*+0x20], *")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov r8d, 0x1")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("add [*+0x20], *")
        .Find("mov rax, [rcx]; mov r8d, *; mov rdx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.BlueprintInstancedStructLibrary:Reset"))
        .Find("mov r*, [r*+0x*]; lea r*, [0x*]; cmp r*, r*; jnz 0x*; mov rdx, *; mov r8d, 0x1; call 0x*")
        .Optional()
        .Get();
    static auto DestroyStruct = InstancedStructDestroyStruct ? InstancedStructDestroyStruct : Anchor::VirtualFunction<void (*)(const UStruct*, void*, int32)>(TEXT("UStruct::InitializeStruct"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r9, [rcx+0x*]; mov r8d, 0x1")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r8d, 0x1")
        .Find("call [*+0x*]")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r9, [*]; mov r8d, *; mov rdx, rax")
        .Find("call [*+0x*]")
        .Or()
        .Pattern("4C 8B 0B 41 B8 01 00 00 00 48 8B D0 48 8B CB 48 8B F0 41 FF 91 ? ? ? ? 4C 8B 45 ? 41 B9 01 00 00 00 48 8B D6 48 8B CB E8")
        .Find("call [*+0x*]")
        .Get(sizeof(void*));

    DestroyStruct(this, Dest, ArrayDim);
}

void UScriptStruct::CopyScriptStruct(void* Dest, void const* Src, int32 ArrayDim) const
{
    static auto CopyScriptStruct = Anchor::Function<void (*)(const UScriptStruct*, void*, void const*, int32)>(TEXT("UScriptStruct::CopyScriptStruct"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r9d, 0x1")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r9, [*]; mov r8d, *; mov rdx, rax")
        .Find("call [*+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("4C 8B 0B 41 B8 01 00 00 00 48 8B D0 48 8B CB 48 8B F0 41 FF 91 ? ? ? ? 4C 8B 45 ? 41 B9 01 00 00 00 48 8B D6 48 8B CB E8")
        .Find("mov r9d, 0x1")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r9, [*]; mov r8d, *; mov rcx, *; call [r9+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("mov r8d, r*; mov r9, [*]; *; *; mov rcx, *; call [r9+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:FilterTargetData"))
        .Find("movsxd rcx, dword ptr [rcx+0x8]; call 0x*")
        .Find("call [r9+0x*]")
        .Find("call 0x*")
        .Target()
        .Get();

    CopyScriptStruct(this, Dest, Src, ArrayDim);
}

Native UFunction::GetNativeFunc() const
{
    static auto Func = Anchor::Offset(TEXT("UFunction::Func"))
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("bt e*, 0xa; jb 0x*; lea r*, [0x*]; mov [r*+0x*], r*")
        .Find("mov [r*+0x*], r*")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov [*+0x*], rax; lea r11, [rsp+0x*]")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov rax, [rax+0x8]; mov [*+0x*], rax")
        .Find("mov [*+0x*], rax")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("lea rax, [0x*]; mov [*+0x*], rax")
        .Find("mov [*+0x*], rax")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("lea rax, [0x*]; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Is("mov [*+0x*], rax")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov [*+0x*], rax")
        .Disp();

    return *(Native*)((uint8_t*)this + Func);
}

void UFunction::SetNativeFunc(Native InFunc)
{
    static auto Func = Anchor::Offset(TEXT("UFunction::Func"))
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("bt e*, 0xa; jb 0x*; lea r*, [0x*]; mov [r*+0x*], r*")
        .Find("mov [r*+0x*], r*")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov [*+0x*], rax; lea r11, [rsp+0x*]")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov rax, [rax+0x8]; mov [*+0x*], rax")
        .Find("mov [*+0x*], rax")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("lea rax, [0x*]; mov [*+0x*], rax")
        .Find("mov [*+0x*], rax")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("lea rax, [0x*]; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Is("mov [*+0x*], rax")
        .Or()
        .String(TEXT("Failed to bind native function %s.%s"))
        .Start()
        .Find("mov [*+0x*], rax")
        .Disp();

    *(Native*)((uint8_t*)this + Func) = InFunc;
}

EFunctionFlags UFunction::GetFunctionFlags() const
{
    static auto FunctionFlags = Anchor::Offset(TEXT("UFunction::FunctionFlags"))
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("mov eax, [r*+0x*]; test al, al")
        .Or()
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("mov edx, [r*+0x*]; mov ecx, edx; and ecx, 0x80")
        .Or()
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("test byte ptr [r*+0x*], 0x80")
        .Or()
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("mov e*, [r*+0x*]; mov e*, e*; shr e*, 0x7")
        .Disp();

    return *(const EFunctionFlags*)((const uint8_t*)this + FunctionFlags);
}

int64 UEnum::GetValueByName(FName InName) const
{
    static auto SplitValues = Anchor::Offset(TEXT("UEnum::ValueData"))
        .If(FField::IsClassEncoded())
        .String(TEXT("Action Router - Player [%d]: Input Type[%s]"))
        .Last("call 0x*")
        .Target()
        .Find("mov r*, [rcx+0x*]; and r*, 0xfffffffffffffffe")
        .Optional()
        .Disp();

    if (SplitValues)
    {
        static auto SplitNames = Anchor::Offset(TEXT("UEnum::NameData"))
            .String(TEXT("Action Router - Player [%d]: Input Type[%s]"))
            .Last("call 0x*")
            .Target()
            .Find("call 0x*")
            .Target()
            .Find("mov r*, [rcx+0x*]; and r*, 0xfffffffffffffffe")
            .Or()
            .String(TEXT("Action Router - Player [%d]: Input Type[%s]"))
            .Last("call 0x*")
            .Target()
            .Find("mov r*, [rcx+0x*]; and r*, 0xfffffffffffffffe")
            .Find("mov r*, [rcx+0x*]; and r*, 0xfffffffffffffffe")
            .Disp();

        static auto NumValues = Anchor::Offset(TEXT("UEnum::NumValues"))
            .String(TEXT("Action Router - Player [%d]: Input Type[%s]"))
            .Last("call 0x*")
            .Target()
            .Find("mov e*, [rcx+0x*]")
            .Disp();

        auto NameData = (const uint8*)(*(const UPTRINT*)((const uint8*)this + SplitNames) & ~(UPTRINT)1);
        auto ValueData = (const int64*)(*(const UPTRINT*)((const uint8*)this + SplitValues) & ~(UPTRINT)1);

        for (int32 Index = 0; Index < *(const int32*)((const uint8*)this + NumValues); Index++)
        {
            if (TGameLayout<FName>::Load(NameData + Index * TGameLayout<FName>::Size()) == InName)
                return ValueData[Index];
        }

        return -1;
    }

    static auto NamesOffset = Anchor::Offset(TEXT("UEnum::Names"))
        .If(FField::IsClassEncoded())
        .String(TEXT("Action Router - Player [%d]: Input Type[%s]"))
        .Last("call 0x*")
        .Target()
        .Find("mov r*, [rcx+0x*]")
        .Optional()
        .Disp();

    for (auto& Kvp : NamesOffset ? *(const TArray<TPair<FName, int64>>*)((const uint8*)this + NamesOffset) : Names)
    {
        if (TGameLayout<FName>::Load(&Kvp.Key) == InName)
            return Kvp.Value;
    }

    return -1;
}

FString UEnum::GetNameStringByValue(int64 InValue) const
{
    static auto GetNameStringByValue = Anchor::Function<FString* (*)(const UEnum*, FString*, int64)>(TEXT("UEnum::GetNameStringByValue"))
        .String(TEXT("Action Router - Player [%d]: Input Type[%s]"))
        .Last("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Action Router - Player [%d]: Input Type[%s]"))
        .Start()
        .CallSite()
        .Last("call 0x*")
        .Target()
        .Get();

    FString Result;
    GetNameStringByValue(this, &Result, InValue);

    return Result;
}

UObject* UClass::GetDefaultObject(bool bCreateIfNeeded) const
{
    static auto ClassDefaultObject = Anchor::Offset(TEXT("UClass::ClassDefaultObject"))
        .String(TEXT("Tried to UFortAIGoalProvider_EnvQuery::GetAssociatedPawnDefaultObject() on an unloaded pawn class '%s' in query '%s'."))
        .Start()
        .Find("call [rax+0x*]; mov *, [*+0x*]")
        .Find("mov *, [*+0x*]")
        .Or()
        .String(TEXT("Tried to UFortAIGoalProvider_EnvQuery::GetAssociatedPawnDefaultObject() on an unloaded pawn class '%s' in query '%s'."))
        .Start()
        .Find("mov dl, 0x1; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov *, [*+0x*]")
        .Or()
        .String(TEXT("Tried to UFortAIGoalProvider_EnvQuery::GetAssociatedPawnDefaultObject() on an unloaded pawn class '%s' in query '%s'."))
        .Start()
        .Find("mov dl, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov *, [*+0x*]")
        .Or()
        .String(TEXT("Tried to UFortAIGoalProvider_EnvQuery::GetAssociatedPawnDefaultObject() on an unloaded pawn class '%s' in query '%s'."))
        .Start()
        .Find("mov dl, r15b; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov *, [*+0x*]")
        .Disp();

    if (*(UObject**)((uint8_t*)this + ClassDefaultObject) == nullptr && bCreateIfNeeded)
    {
        InternalCreateDefaultObjectWrapper();
    }

    return *(UObject**)((uint8_t*)this + ClassDefaultObject);
}

UObject* UClass::InternalCreateDefaultObjectWrapper() const
{
    static auto CreateDefaultObject = Anchor::VirtualFunction<UObject* (*)(const UClass*)>(TEXT("UClass::CreateDefaultObject"))
        .String(TEXT("Tried to UFortAIGoalProvider_EnvQuery::GetAssociatedPawnDefaultObject() on an unloaded pawn class '%s' in query '%s'."))
        .Start()
        .Find("call [rax+0x*]; mov *, [*+0x*]")
        .Or()
        .String(TEXT("Tried to UFortAIGoalProvider_EnvQuery::GetAssociatedPawnDefaultObject() on an unloaded pawn class '%s' in query '%s'."))
        .Start()
        .Find("mov dl, 0x1; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("Tried to UFortAIGoalProvider_EnvQuery::GetAssociatedPawnDefaultObject() on an unloaded pawn class '%s' in query '%s'."))
        .Start()
        .Find("mov dl, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("Tried to UFortAIGoalProvider_EnvQuery::GetAssociatedPawnDefaultObject() on an unloaded pawn class '%s' in query '%s'."))
        .Start()
        .Find("mov dl, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("jmp [rax+0x*]")
        .Or()
        .String(TEXT("Tried to UFortAIGoalProvider_EnvQuery::GetAssociatedPawnDefaultObject() on an unloaded pawn class '%s' in query '%s'."))
        .Start()
        .Find("mov dl, r15b; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Get();

    return CreateDefaultObject(this);
}

UClass* UClass::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CoreUObject.Class"));

    return Class;
}

UFunction* UClass::FindFunctionByName(FName InName) const
{
    for (auto Struct = (const UStruct*)this; Struct; Struct = Struct->GetSuperStruct())
    {
        if (auto Function = (UFunction*)StaticFindObject(nullptr, (UObject*)Struct, *InName.ToString()))
            return Function;
    }

    return nullptr;
}
