#include "pch.h"
#include "GameplayEffectTypes.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"

FActiveGameplayEffectHandle::FActiveGameplayEffectHandle()
{
    FMemory::Memzero(this, sizeof(FActiveGameplayEffectHandle));

    *(int32*)(Data + GetHandleOffset()) = INDEX_NONE;
}

bool FActiveGameplayEffectHandle::IsValid() const
{
    static auto HandleValue = StaticStruct()->FindPropertyByName(FName(TEXT("HandleValue")));

    return HandleValue ? *HandleValue->ContainerPtrToValuePtr<int32>(this) != 0 : *(const int32*)(Data + GetHandleOffset()) != INDEX_NONE;
}

bool FActiveGameplayEffectHandle::operator==(const FActiveGameplayEffectHandle& Other) const
{
    static auto HandleValue = StaticStruct()->FindPropertyByName(FName(TEXT("HandleValue")));
    static auto Owner = StaticStruct()->FindPropertyByName(FName(TEXT("Owner")));

    if (HandleValue)
        return *HandleValue->ContainerPtrToValuePtr<int32>(this) == *HandleValue->ContainerPtrToValuePtr<int32>(&Other) && *Owner->ContainerPtrToValuePtr<FWeakObjectPtr>(this) == *Owner->ContainerPtrToValuePtr<FWeakObjectPtr>(&Other);

    return *(const int32*)(Data + GetHandleOffset()) == *(const int32*)(Other.Data + GetHandleOffset());
}

const void* FActiveGameplayEffectHandle::AsArgument() const
{
    return GetTypeSize() > (int32)sizeof(void*) ? this : *(const void* const*)Data;
}

UScriptStruct* FActiveGameplayEffectHandle::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.ActiveGameplayEffectHandle"));

    return Struct;
}

int32 FActiveGameplayEffectHandle::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

int32 FActiveGameplayEffectHandle::GetHandleOffset()
{
    static auto HandleOffset = StaticStruct()->FindPropertyByName(FName(TEXT("Handle")))->GetOffset_ForInternal();

    return HandleOffset;
}

const FHitResult* FGameplayEffectContext::GetHitResult() const
{
    static auto GetHitResult = Anchor::VirtualFunction<const FHitResult* (*)(const FGameplayEffectContext*)>(TEXT("FGameplayEffectContext::GetHitResult"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EffectContextGetHitResult"))
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EffectContextGetHitResult"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EffectContextGetHitResult"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .Get();

    return GetHitResult(this);
}

void FGameplayEffectContext::AddInstigator(AActor* InInstigator, AActor* InEffectCauser)
{
    static auto AddInstigator = Anchor::VirtualFunction<void (*)(FGameplayEffectContext*, AActor*, AActor*)>(TEXT("FGameplayEffectContext::AddInstigator"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeEffectContext"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"))
        .Find("mov r9, [rcx]; mov rdx, rax; mov r8, r*; call [r9+0x*]")
        .Find("call [r9+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeEffectContext"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"))
        .Find("mov rcx, [rsi+0x*]; test rcx, rcx; jz 0x*; mov rax, [rcx]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    AddInstigator(this, InInstigator, InEffectCauser);
}

void FGameplayEffectContext::AddSourceObject(const UObject* NewSourceObject)
{
    static auto AddSourceObject = Anchor::VirtualFunction<void (*)(FGameplayEffectContext*, const UObject*)>(TEXT("FGameplayEffectContext::AddSourceObject"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EffectContextAddHitResult"))
        .Find("mov rax, [rcx]; lea rdx, [rsp+0x*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get(-3 * (int64)sizeof(void*));

    AddSourceObject(this, NewSourceObject);
}

void FGameplayEffectContext::AddHitResult(const FHitResult& InHitResult, bool bReset)
{
    static auto AddHitResult = Anchor::VirtualFunction<void (*)(FGameplayEffectContext*, const FHitResult&, bool)>(TEXT("FGameplayEffectContext::AddHitResult"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EffectContextAddHitResult"))
        .Find("mov rax, [rcx]; lea rdx, [rsp+0x*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    AddHitResult(this, InHitResult, bReset);
}

UScriptStruct* FScalableFloat::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.ScalableFloat"));

    return Struct;
}

float FScalableFloat::GetValueAtLevel(float Level, const FString* ContextString) const
{
    static auto GetValueAtLevel = Anchor::Function<float (*)(const FScalableFloat*, float, const FString*)>(TEXT("FScalableFloat::GetValueAtLevel"))
        .Pattern("48 89 5C 24 08 48 89 74 24 10 57 48 83 EC ? 65 48 8B 04 25 58 00 00 00 48 8D 35 ? ? ? ? 48 8B F9 0F 29 74 24 ? B9 ? ? ? ? 49 8B D8 0F 28 F1")
        .Or()
        .String(TEXT("FGameplayAbilitySpec::FGameplayAbilitySpec for %s from %s"))
        .Start()
        .Find("cvtsi2ss xmm1, *; lea r*, [rsp+0x*]; mov rcx, *; mov r8, *; call 0x*")
        .Call()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortScalableFloatUtils:GetValueAtLevel"))
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Or()
        .Smallest(TEXT("FScalableFloat::GetValueAtLevel"))
        .Start()
        .Or()
        .String(TEXT("FScalableFloat::GetValueAtLevel"))
        .Start()
        .Or()
        .Pattern("48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 40 65 48 8B 04 25 58 00 00 00 48 8D 35 ? ? ? ? 48 8B F9 0F 29 74 24 30 B9 ? ? ? ? 49 8B D8 0F 28 F1")
        .Get();

    return GetValueAtLevel(this, Level, ContextString);
}

bool FScalableFloat::AsBool(float Level) const
{
    return GetValueAtLevel(Level) > 0.0f;
}

bool FGameplayTagCountContainer::UpdateTagMap_Internal(const FGameplayTag& Tag, int32 CountDelta, bool bDeferParentTagsOnRemove)
{
    static auto UpdateTagMap_Internal = Anchor::Function<bool (*)(FGameplayTagCountContainer*, const FGameplayTag&, int32, bool)>(TEXT("FGameplayTagCountContainer::UpdateTagMap_Internal"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:RemoveLooseGameplayTags"))
        .Find("or r8d, 0xffffffff")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test al, al; jz *")
        .Target()
        .Has("xor r9d, r9d")
        .Has("lea r9, [rsp+0x20]")
        .FindCallToString(TEXT("Attempted to remove tag: %s from tag count container, but it is not explicitly in the container!"))
        .Start()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:RemoveLooseGameplayTags"))
        .Find("or r8d, 0xffffffff")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test al, al; jz *; mov rax, [*]")
        .Target()
        .Has("xor r9d, r9d")
        .Has("lea r9, [rsp+0x20]")
        .FindCallToString(TEXT("Attempted to remove tag: %s from tag count container, but it is not explicitly in the container!"))
        .Start()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:RemoveLooseGameplayTags"))
        .Find("or r8d, 0xffffffff")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test al, al; jz *; mov rax, [*]")
        .Target()
        .Call(2)
        .Has("xor r9d, r9d")
        .Has("lea r9, [rsp+0x20]")
        .FindCallToString(TEXT("Attempted to remove tag: %s from tag count container, but it is not explicitly in the container!"))
        .Start()
        .Or()
        .String(TEXT("Attempted to remove tag: %s from tag count container, but it is not explicitly in the container!"))
        .Start()
        .Reference("call 0x*; test al, al; jz 0x*; and qword ptr [rsp+0x20], 0x0; lea r9, [rsp+0x20]")
        .Start()
        .Has("xor r9d, r9d")
        .Or()
        .String(TEXT("Attempted to remove tag: %s from tag count container, but it is not explicitly in the container!"))
        .Start()
        .Has("mov r*b, r9b")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:RemoveLooseGameplayTags"))
        .Find("or r8d, 0xffffffff")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test al, al; jz *; *; *; *; *; call [rax+0x*]")
        .Target()
        .Or()
        .String(TEXT("Attempted to remove tag: %s from tag count container, but it is not explicitly in the container!"))
        .Start()
        .Get();

    return UpdateTagMap_Internal(this, Tag, CountDelta, bDeferParentTagsOnRemove);
}
