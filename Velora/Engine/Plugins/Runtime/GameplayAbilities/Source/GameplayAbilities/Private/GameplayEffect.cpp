#include "pch.h"
#include "GameplayEffect.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

bool FGameplayEffectAttributeCaptureSpec::AttemptCalculateAttributeMagnitudeWithBase(const FAggregatorEvaluateParameters& InEvalParams, float InBaseValue, float& OutMagnitude) const
{
    static auto AttemptCalculateAttributeMagnitudeWithBase = Anchor::Function<bool (*)(const FGameplayEffectAttributeCaptureSpec*, const FAggregatorEvaluateParameters&, float, float&)>(TEXT("FGameplayEffectAttributeCaptureSpec::AttemptCalculateAttributeMagnitudeWithBase"))
        .Pattern("48 8B 59 40 49 8B F9 0F 29 74 24 20 0F 28 F2 48 85 DB")
        .Start()
        .Or()
        .Pattern("48 8B 59 40 4D 8B F1 0F 29 74 24 20 0F 28 F2 48 8B EA 48 85 DB")
        .Start()
        .Or()
        .Pattern("40 53 48 83 EC 20 48 8B 49 40 49 8B D9 48 85 C9 74 ? 4C 8B C2 0F 28 CA E8")
        .Start()
        .Or()
        .Pattern("48 8B 59 40 4D 8B F1 0F 29 70 D8 0F 28 F2 48 85 DB 0F 84")
        .Start()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EvaluateAttributeValueWithTagsAndBase"))
        .Find("movaps xmm2, *")
        .Find("call 0x*")
        .Target()
        .Get();

    return AttemptCalculateAttributeMagnitudeWithBase(this, InEvalParams, InBaseValue, OutMagnitude);
}

void FGameplayEffectSpec::SetSetByCallerMagnitude(FName DataName, float Magnitude)
{
    static auto SetSetByCallerMagnitude = Anchor::Function<void (*)(FGameplayEffectSpec*, FName, float)>(TEXT("FGameplayEffectSpec::SetSetByCallerMagnitude"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:AssignSetByCallerMagnitude"))
        .Has("movaps xmm6, xmm2")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:AssignSetByCallerMagnitude"))
        .Call()
        .Get();

    SetSetByCallerMagnitude(this, DataName, Magnitude);
}

void FGameplayEffectSpec::SetSetByCallerMagnitude(FGameplayTag DataTag, float Magnitude)
{
    static auto AssignTagSetByCallerMagnitude = Anchor::Optional<void* (*)(void*, void*, FGameplayTag, float)>(TEXT("UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:AssignTagSetByCallerMagnitude"))
        .Find("mov rcx, [rdx]; test rcx, rcx; jz 0x*; mov [rsp+0x*], r8d; test r8d, r8d; jz 0x*; movaps xmm6, xmm3; add rcx, 0x*; lea rdx, [rsp+0x*]; call 0x*; movss [rax], xmm6")
        .Start()
        .Get();

    if (AssignTagSetByCallerMagnitude)
    {
        FGameplayEffectSpec* SpecHandle[2] = { this, nullptr };
        FGameplayEffectSpec* ReturnValue[2] = {};

        AssignTagSetByCallerMagnitude(ReturnValue, SpecHandle, DataTag, Magnitude);

        return;
    }

    static auto SetSetByCallerMagnitude = Anchor::Function<void (*)(FGameplayEffectSpec*, FGameplayTag, float)>(TEXT("FGameplayEffectSpec::SetSetByCallerMagnitude(FGameplayTag)"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:AssignTagSetByCallerMagnitude"))
        .Find("mov edx, r8d; movaps xmm2, xmm3; call 0x*")
        .Call()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:AssignTagSetByCallerMagnitude"))
        .Is("test edx, edx; jz 0x*")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:AssignTagSetByCallerMagnitude"))
        .Call()
        .Get();

    SetSetByCallerMagnitude(this, DataTag, Magnitude);
}

UScriptStruct* FActiveGameplayEffect::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.ActiveGameplayEffect"));

    return Struct;
}

FGameplayEffectSpec& FActiveGameplayEffect::GetSpec()
{
    static auto Spec = StaticStruct()->FindPropertyByName(FName(TEXT("Spec")));

    return *Spec->ContainerPtrToValuePtr<FGameplayEffectSpec>(this);
}
