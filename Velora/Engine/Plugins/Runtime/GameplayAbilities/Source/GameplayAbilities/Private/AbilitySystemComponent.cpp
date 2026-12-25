#include "pch.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UAbilitySystemComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.AbilitySystemComponent"));

    return Class;
}

bool UAbilitySystemComponent::HasAttributeSetForAttribute(FGameplayAttribute Attribute) const
{
    static auto HasAttributeSetForAttribute = Anchor::Function<bool (*)(const UAbilitySystemComponent*, FGameplayAttribute)>(TEXT("UAbilitySystemComponent::HasAttributeSetForAttribute"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EvaluateAttributeValueWithTagsAndBase"))
        .Find("movss [rsp+0x20], xmm*")
        .Call()
        .Find("call 0x*; test al, al; jz 0x*")
        .Call()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EvaluateAttributeValueWithTagsAndBase"))
        .Find("call 0x*; test al, al; jz 0x*")
        .Call()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EvaluateAttributeValueWithTagsAndBase"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*", 2)
        .Target()
        .Find("call 0x*; test al, al; jz 0x*")
        .Call()
        .Get();

    return HasAttributeSetForAttribute(this, Attribute);
}

void UAbilitySystemComponent::CaptureAttributeForGameplayEffect(FGameplayEffectAttributeCaptureSpec& OutCaptureSpec)
{
    static auto CaptureAttributeForGameplayEffect = Anchor::Function<void (*)(UAbilitySystemComponent*, FGameplayEffectAttributeCaptureSpec&)>(TEXT("UAbilitySystemComponent::CaptureAttributeForGameplayEffect"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EvaluateAttributeValueWithTagsAndBase"))
        .Find("movdqa [*], xmm0; call 0x*")
        .Call()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EvaluateAttributeValueWithTagsAndBase"))
        .Find("call 0x*; test al, al; jz 0x*")
        .Find("call 0x*; lea rdx, [*]; mov rcx, *; call 0x*")
        .Call(2)
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EvaluateAttributeValueWithTagsAndBase"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*", 2)
        .Target()
        .Find("movdqa [*], xmm0; call 0x*")
        .Call()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:EvaluateAttributeValueWithTagsAndBase"))
        .Find("call 0x*; test al, al; jz 0x*")
        .Find("call 0x*; mov rcx, *; lea rdx, [*]; call 0x*")
        .Call(2)
        .Get();

    CaptureAttributeForGameplayEffect(this, OutCaptureSpec);
}

FGameplayEffectContextHandle UAbilitySystemComponent::MakeEffectContext() const
{
    static auto VirtualMakeEffectContext = Anchor::VirtualFunction<FGameplayEffectContextHandle* (*)(const UAbilitySystemComponent*, FGameplayEffectContextHandle*)>(TEXT("UAbilitySystemComponent::MakeEffectContext"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeEffectContext"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeEffectContext"))
        .Find("setnz *")
        .Find("mov [*+0x20], *")
        .Find("call *")
        .Is("call [*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeEffectContext"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Optional()
        .Get();

    FGameplayEffectContextHandle Context;

    if (VirtualMakeEffectContext)
    {
        VirtualMakeEffectContext(this, &Context);

        return Context;
    }

    static auto MakeEffectContext = Anchor::Function<FGameplayEffectContextHandle* (*)(const UAbilitySystemComponent*, FGameplayEffectContextHandle*)>(TEXT("UAbilitySystemComponent::MakeEffectContext"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeEffectContext"))
        .Find("setnz *")
        .Find("mov [*+0x20], *")
        .Find("call *")
        .Is("call 0x*")
        .Target()
        .Get();

    MakeEffectContext(this, &Context);

    return Context;
}

FGameplayEffectSpecHandle UAbilitySystemComponent::MakeOutgoingSpec(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level, FGameplayEffectContextHandle Context) const
{
    static auto VirtualMakeOutgoingSpec = Anchor::VirtualFunction<FGameplayEffectSpecHandle* (*)(const UAbilitySystemComponent*, FGameplayEffectSpecHandle*, UClass*, float, FGameplayEffectContextHandle)>(TEXT("UAbilitySystemComponent::MakeOutgoingSpec"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("setnz *")
        .Find("add [*+0x20], *; mov rax, [*]; mov rbx, [rax+0x*]")
        .Find("mov rbx, [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("setnz *")
        .Find("mov [*+0x20], *")
        .Find("call *")
        .Is("call [*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov r9, [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("setnz *; add r*, r*")
        .Find("mov r9, [rax+0x*]")
        .Optional()
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [rsp+0x20], *; lea rdx, [*]; mov rcx, *; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *; lea r8, [*]; lea rdx, [*]; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [rsp+0x20], *; mov rcx, *; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; *; mov rcx, *; mov [rsp+0x20], *; lea rdx, [*]; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *; lea r8, [*]; lea rdx, [*]; mov rcx, *; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *; lea r8, [*]; mov rcx, *; lea rdx, [*]; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; *; *; *; mov [rsp+0x20], *; lea rdx, [*]; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; lea rdx, [*]; *; mov [rsp+0x20], *; mov rcx, *; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *; mov rcx, *; lea r8, [*]; lea rdx, [*]; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [rsp+0x20], *; lea rdx, [*]; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *; movaps xmm3, *; lea r8, [*]; lea rdx, [*]; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov rcx, *; movaps xmm3, *; mov [rsp+0x20], *; lea rdx, [*]; call *")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *")
        .Find("call *")
        .Last("* r8, *")
        .Is("lea r8, [rbp*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("mov [rsp+0x20], *")
        .Find("call *")
        .Last("* r8, *")
        .Is("lea r8, [rsp*]")
        .Get();

    FGameplayEffectSpecHandle SpecHandle;

    if (VirtualMakeOutgoingSpec && bClassByAddress)
    {
        VirtualMakeOutgoingSpec.As<FGameplayEffectSpecHandle* (*)(const UAbilitySystemComponent*, FGameplayEffectSpecHandle*, const TSubclassOf<UGameplayEffect>*, float, FGameplayEffectContextHandle)>()(this, &SpecHandle, &GameplayEffectClass, Level, MoveTemp(Context));

        return SpecHandle;
    }

    if (VirtualMakeOutgoingSpec)
    {
        VirtualMakeOutgoingSpec(this, &SpecHandle, GameplayEffectClass, Level, MoveTemp(Context));

        return SpecHandle;
    }

    static auto MakeOutgoingSpec = Anchor::Function<FGameplayEffectSpecHandle* (*)(const UAbilitySystemComponent*, FGameplayEffectSpecHandle*, UClass*, float, FGameplayEffectContextHandle)>(TEXT("UAbilitySystemComponent::MakeOutgoingSpec"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:MakeOutgoingSpec"))
        .Find("setnz *")
        .Find("mov [*+0x20], *")
        .Find("call *")
        .Is("call 0x*")
        .Target()
        .Get();

    MakeOutgoingSpec(this, &SpecHandle, GameplayEffectClass, Level, MoveTemp(Context));

    return SpecHandle;
}

FActiveGameplayEffectHandle UAbilitySystemComponent::ApplyGameplayEffectSpecToSelf(const FGameplayEffectSpec& Spec, FPredictionKey PredictionKey)
{
    static auto VirtualApplyGameplayEffectSpecToSelf = Anchor::VirtualFunction<FActiveGameplayEffectHandle* (*)(UAbilitySystemComponent*, FActiveGameplayEffectHandle*, const FGameplayEffectSpec&, FPredictionKey)>(TEXT("UAbilitySystemComponent::ApplyGameplayEffectSpecToSelf"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectSpecToSelf"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectSpecToSelf"))
        .Find("call *")
        .Is("call [*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectSpecToSelf"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectSpecToSelf"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .Optional()
        .Get();

    FActiveGameplayEffectHandle ActiveGameplayEffectHandle;

    if (VirtualApplyGameplayEffectSpecToSelf)
    {
        VirtualApplyGameplayEffectSpecToSelf(this, &ActiveGameplayEffectHandle, Spec, PredictionKey);

        return ActiveGameplayEffectHandle;
    }

    static auto ApplyGameplayEffectSpecToSelf = Anchor::Function<FActiveGameplayEffectHandle* (*)(UAbilitySystemComponent*, FActiveGameplayEffectHandle*, const FGameplayEffectSpec&, FPredictionKey)>(TEXT("UAbilitySystemComponent::ApplyGameplayEffectSpecToSelf"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectSpecToSelf"))
        .Find("call *")
        .Is("call 0x*")
        .Target()
        .Get();

    ApplyGameplayEffectSpecToSelf(this, &ActiveGameplayEffectHandle, Spec, PredictionKey);

    return ActiveGameplayEffectHandle;
}

FActiveGameplayEffectHandle UAbilitySystemComponent::BP_ApplyGameplayEffectToTarget(TSubclassOf<UGameplayEffect> GameplayEffectClass, UAbilitySystemComponent* Target, float Level, FGameplayEffectContextHandle Context)
{
    static auto ApplyGameplayEffectToTarget = Anchor::Optional<FActiveGameplayEffectHandle* (*)(UAbilitySystemComponent*, FActiveGameplayEffectHandle*, UGameplayEffect*, UAbilitySystemComponent*, float, FGameplayEffectContextHandle, FPredictionKey)>(TEXT("UAbilitySystemComponent::ApplyGameplayEffectToTarget"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov dl, 0x1; mov rcx, *; call 0x*")
        .Find("movss [rsp+0x20], xmm*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov dl, 0x1; sbb rcx, rcx; and rcx, *; call 0x*")
        .Find("movss [rsp+0x20], xmm*; movsd [rsp+0x*], xmm*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (ApplyGameplayEffectToTarget)
    {
        FActiveGameplayEffectHandle ActiveGameplayEffectHandle;

        if (!Target || !GameplayEffectClass)
            return ActiveGameplayEffectHandle;

        if (!Context.IsValid())
            Context = MakeEffectContext();

        ApplyGameplayEffectToTarget(this, &ActiveGameplayEffectHandle, GameplayEffectClass.GetDefaultObject(), Target, Level, MoveTemp(Context), FPredictionKey());

        return ActiveGameplayEffectHandle;
    }

    static auto BP_ApplyGameplayEffectToTarget = Anchor::Function<FActiveGameplayEffectHandle* (*)(UAbilitySystemComponent*, FActiveGameplayEffectHandle*, UClass*, UAbilitySystemComponent*, float, FGameplayEffectContextHandle)>(TEXT("UAbilitySystemComponent::BP_ApplyGameplayEffectToTarget"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; lea rdx, [*]; movss [rsp+0x20], xmm*; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; lea rdx, [*]; movss [rsp+0x20], xmm*; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("movss [rsp+0x20], xmm*; lea r8, [*]; lea rdx, [*]; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov r9, *; movss [rsp+0x20], xmm*; lea rdx, [*]; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; movss [rsp+0x20], xmm*; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov r9, *; mov [rsp+0x28], *; lea rdx, [*]; movss [rsp+0x20], xmm*; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov rcx, *; movss [rsp+0x20], xmm*; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; lea rdx, [*]; movss [rsp+0x20], xmm*; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [rsp+0x28], *; lea rdx, [*]; movss [rsp+0x20], xmm*; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [rsp+0x28], *; lea rdx, [*]; movss [rsp+0x20], xmm*; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("add [*+0x20], *")
        .Find("movss [rsp+0x20], xmm*")
        .Find("call 0x*")
        .Last("* r8, *")
        .Is("lea r8, [rbp*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToTarget"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("movss [rsp+0x20], xmm*")
        .Find("call 0x*")
        .Last("* r8, *")
        .Is("lea r8, [rsp*]")
        .Get();

    FActiveGameplayEffectHandle ActiveGameplayEffectHandle;

    if (bClassByAddress)
    {
        ((FActiveGameplayEffectHandle* (*)(UAbilitySystemComponent*, FActiveGameplayEffectHandle*, const TSubclassOf<UGameplayEffect>*, UAbilitySystemComponent*, float, FGameplayEffectContextHandle))BP_ApplyGameplayEffectToTarget)(this, &ActiveGameplayEffectHandle, &GameplayEffectClass, Target, Level, MoveTemp(Context));

        return ActiveGameplayEffectHandle;
    }

    BP_ApplyGameplayEffectToTarget(this, &ActiveGameplayEffectHandle, GameplayEffectClass, Target, Level, MoveTemp(Context));

    return ActiveGameplayEffectHandle;
}

FActiveGameplayEffectHandle UAbilitySystemComponent::BP_ApplyGameplayEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level, FGameplayEffectContextHandle EffectContext)
{
    static auto BP_ApplyGameplayEffectToSelf = Anchor::Function<FActiveGameplayEffectHandle* (*)(UAbilitySystemComponent*, FActiveGameplayEffectHandle*, UClass*, float, FGameplayEffectContextHandle)>(TEXT("UAbilitySystemComponent::BP_ApplyGameplayEffectToSelf"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [rsp+0x20], *; lea rdx, [*]; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [rsp+0x20], *; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [rsp+0x20], *; movaps xmm3, *; mov rcx, *; lea rdx, [*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; lea rdx, [*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [rsp+0x20], *; lea rdx, [*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; lea rdx, [*]; lea rax, [*]; movaps xmm3, *; mov [rsp+0x20], *; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov rcx, *; mov [rsp+0x20], *; lea rdx, [*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov rcx, *; movaps xmm3, *; mov [rsp+0x20], *; lea rdx, [*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; lea rdx, [*]; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov rcx, *; lea rdx, [*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; movaps xmm3, *; mov [rsp+0x20], *; lea rdx, [*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("movaps xmm3, *; lea r8, [*]; mov [rsp+0x20], *; mov rcx, *; lea rdx, [*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *")
        .Find("call 0x*")
        .Last("* r8, *")
        .Is("lea r8, [rbp*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:BP_ApplyGameplayEffectToSelf"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("mov [rsp+0x20], *")
        .Find("call 0x*")
        .Last("* r8, *")
        .Is("lea r8, [rsp*]")
        .Get();

    FActiveGameplayEffectHandle ActiveGameplayEffectHandle;

    if (bClassByAddress)
    {
        ((FActiveGameplayEffectHandle* (*)(UAbilitySystemComponent*, FActiveGameplayEffectHandle*, const TSubclassOf<UGameplayEffect>*, float, FGameplayEffectContextHandle))BP_ApplyGameplayEffectToSelf)(this, &ActiveGameplayEffectHandle, &GameplayEffectClass, Level, MoveTemp(EffectContext));

        return ActiveGameplayEffectHandle;
    }

    BP_ApplyGameplayEffectToSelf(this, &ActiveGameplayEffectHandle, GameplayEffectClass, Level, MoveTemp(EffectContext));

    return ActiveGameplayEffectHandle;
}

void UAbilitySystemComponent::SetActiveGameplayEffectLevel(FActiveGameplayEffectHandle ActiveHandle, int32 NewLevel)
{
    static auto SetActiveGameplayEffectLevel = Anchor::VirtualFunction<void (*)(UAbilitySystemComponent*, const void*, int32)>(TEXT("UAbilitySystemComponent::SetActiveGameplayEffectLevel"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:SetActiveGameplayEffectLevel"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:SetActiveGameplayEffectLevel"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:SetActiveGameplayEffectLevel"))
        .Find("setnz *; add r*, r*; mov [*+0x20], r*")
        .Find("call [rax+0x*]")
        .Get();

    SetActiveGameplayEffectLevel(this, ActiveHandle.AsArgument(), NewLevel);
}

FActiveGameplayEffect* UAbilitySystemComponent::GetActiveGameplayEffect(const FActiveGameplayEffectHandle Handle)
{
    static auto ActiveGameplayEffects = StaticClass()->FindPropertyByName(FName(TEXT("ActiveGameplayEffects")));
    static auto GameplayEffects_Internal = (UArrayProperty*)((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.ActiveGameplayEffectsContainer")))->FindPropertyByName(FName(TEXT("GameplayEffects_Internal")));

    auto& GameplayEffects = *GameplayEffects_Internal->ContainerPtrToValuePtr<TArray<uint8>>(ActiveGameplayEffects->ContainerPtrToValuePtr<void>(this));

    for (int32 Index = 0; Index < GameplayEffects.Num(); Index++)
    {
        auto Effect = (FActiveGameplayEffect*)(GameplayEffects.GetData() + Index * GameplayEffects_Internal->GetInner()->GetSize());

        if (Effect->Handle == Handle)
            return Effect;
    }

    return nullptr;
}

void UAbilitySystemComponent::UpdateTagMap(const FGameplayTag& BaseTag, int32 CountDelta)
{
    static auto UpdateTagMap = Anchor::Optional<void (*)(UAbilitySystemComponent*, const TArray<FGameplayTag>*, int32, uint8)>(TEXT("UAbilitySystemComponent::UpdateTagMap"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:AddLooseGameplayTags"))
        .Find("cmp dword ptr [rsi+0x8], 0x0")
        .Find("mov rcx, *; mov rdx, rsi; mov r8d, 0x1; mov r9d, ebx; call 0x*")
        .Call()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:AddLooseGameplayTags"))
        .Find("cmp dword ptr [rsi+0x8], 0x0")
        .Find("lea r9d, [r*+r*2]; mov rcx, *; mov rdx, rsi; mov r8d, 0x1; call 0x*")
        .Call()
        .Get();

    if (UpdateTagMap)
    {
        TArray<FGameplayTag> Tags[2];
        Tags[0].Add(BaseTag);

        UpdateTagMap(this, Tags, CountDelta, 0);
        return;
    }

    if (GetGameplayTagCountContainer().UpdateTagCount(BaseTag, CountDelta))
        OnTagUpdated(BaseTag, CountDelta > 0);
}

void UAbilitySystemComponent::OnTagUpdated(const FGameplayTag& Tag, bool TagExists)
{
    static auto OnTagUpdated = Anchor::VirtualFunction<void (*)(UAbilitySystemComponent*, const FGameplayTag&, bool)>(TEXT("UAbilitySystemComponent::OnTagUpdated"))
        .String(TEXT("UFortAbilitySystemComponent::OnTagUpdated is updating the HealthRegenDelay tag. bTagExists: %s"))
        .Start()
        .Log(TEXT("UFortAbilitySystemComponent::OnTagUpdated"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortAbilitySystemComponent"))
        .Get();

    OnTagUpdated(this, Tag, TagExists);
}

void UAbilitySystemComponent::ExecuteGameplayCue(const FGameplayTag GameplayCueTag, FGameplayEffectContextHandle EffectContext)
{
    static auto ExecuteGameplayCue = Anchor::Optional<void (*)(UAbilitySystemComponent*, FGameplayTag, FGameplayEffectContextHandle)>(TEXT("UAbilitySystemComponent::ExecuteGameplayCue"))
        .Exec(TEXT("/Script/GameplayAbilities.GameplayAbility:K2_ExecuteGameplayCue"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/GameplayAbilities.Default__GameplayAbility"))
        .Find("lea r8, [rsp+0x*]; mov rcx, *; mov edx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (ExecuteGameplayCue)
        ExecuteGameplayCue(this, GameplayCueTag, std::move(EffectContext));
}

void UAbilitySystemComponent::RemoveGameplayCue(const FGameplayTag GameplayCueTag)
{
    RemoveGameplayCue_Internal(GameplayCueTag, GetActiveGameplayCues());
}

void UAbilitySystemComponent::RemoveGameplayCue_Internal(const FGameplayTag GameplayCueTag, FActiveGameplayCueContainer& GameplayCueContainer)
{
    static auto VirtualRemoveGameplayCue_Internal = Anchor::VirtualFunction<void (*)(UAbilitySystemComponent*, FGameplayTag, FActiveGameplayCueContainer&)>(TEXT("UAbilitySystemComponent::RemoveGameplayCue_Internal"))
        .Exec(TEXT("/Script/GameplayAbilities.GameplayAbility:K2_RemoveGameplayCue"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UGameplayAbility::K2_RemoveGameplayCue"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__GameplayAbility"))
        .FindEither("lea r8, [*+0x*]; call *", "lea r8, [*+0x*]; mov rdx, *; call *")
        .Find("call *")
        .Is("call [*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.GameplayAbility:K2_RemoveGameplayCue"))
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UGameplayAbility::K2_RemoveGameplayCue"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__GameplayAbility"))
        .FindEither("lea r8, [*+0x*]; call *", "lea r8, [*+0x*]; mov rdx, *; call *")
        .Find("call *")
        .Is("call [*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.GameplayAbility:K2_RemoveGameplayCue"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UGameplayAbility::K2_RemoveGameplayCue"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__GameplayAbility"))
        .Find("mov edx, *; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("mov rax, [rcx]; lea r8, [rcx+0x*]; jmp [rax+0x*]")
        .Find("jmp [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.GameplayAbility:K2_RemoveGameplayCue"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UGameplayAbility::K2_RemoveGameplayCue"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__GameplayAbility"))
        .Find("mov rcx, rax; mov edx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("mov rax, [rcx]; lea r8, [rcx+0x*]; jmp [rax+0x*]")
        .Find("jmp [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.GameplayAbility:K2_RemoveGameplayCue"))
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("UGameplayAbility::K2_RemoveGameplayCue"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__GameplayAbility"))
        .Find("mov r8, rax; add r8, 0x*; mov r9, [rax]; mov rcx, rax; mov edx, *; call [r9+0x*]")
        .Find("call [r9+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.GameplayAbility:K2_RemoveGameplayCue"))
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("UGameplayAbility::K2_RemoveGameplayCue"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__GameplayAbility"))
        .Find("lea r8, [*]; shl rcx, 0x3; mov rax, [*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Optional()
        .Get();

    if (VirtualRemoveGameplayCue_Internal)
        return VirtualRemoveGameplayCue_Internal(this, GameplayCueTag, GameplayCueContainer);

    static auto RemoveGameplayCue_Internal = Anchor::Function<void (*)(UAbilitySystemComponent*, FGameplayTag, FActiveGameplayCueContainer&)>(TEXT("UAbilitySystemComponent::RemoveGameplayCue_Internal"))
        .Exec(TEXT("/Script/GameplayAbilities.GameplayAbility:K2_RemoveGameplayCue"))
        .Find("call [*+0x*]")
        .Entry(TEXT("/Script/GameplayAbilities.Default__GameplayAbility"))
        .FindEither("lea r8, [*+0x*]; call *", "lea r8, [*+0x*]; mov rdx, *; call *")
        .Find("call *")
        .Is("call 0x*")
        .Target()
        .Get();

    RemoveGameplayCue_Internal(this, GameplayCueTag, GameplayCueContainer);
}

FActiveGameplayCueContainer& UAbilitySystemComponent::GetActiveGameplayCues()
{
    static auto ActiveGameplayCues = GetClass()->FindPropertyByName(FName(TEXT("ActiveGameplayCues")));

    return *ActiveGameplayCues->ContainerPtrToValuePtr<FActiveGameplayCueContainer>(this);
}

FGameplayTagCountContainer& UAbilitySystemComponent::GetGameplayTagCountContainer()
{
    static auto GameplayTagCountContainer = Anchor::Offset(TEXT("UAbilitySystemComponent::GameplayTagCountContainer"))
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .FindEither("lea rcx, [*+0x*]; * r8d, 0xffffffff", "lea rcx, [*+0x*]; mov *, *; lea rdx, [*+0x*]; lea r8d, [r9-0x1]")
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Find("lea rcx, [*+0x*]; or r8d, 0xffffffff")
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("or r8d, 0xffffffff; mov rdx, *; lea rcx, [*+0x*]")
        .Find("lea rcx, [*+0x*]")
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("lea rcx, [*+0x*]; cmp dword ptr [*+0x*], 0x0; jz *; or r8d, 0xffffffff")
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("or r8d, 0xffffffff; lea rdx, [*+0x*]; lea rcx, [*+0x*]")
        .Find("lea rcx, [*+0x*]")
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Find("lea rcx, [*+0x*]; lea rdx, [*+0x*]; or r8d, 0xffffffff")
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Find("lea rdx, [*+0x*]; or r8d, 0xffffffff; lea rcx, [*+0x*]")
        .Find("lea rcx, [*+0x*]")
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("or r8d, 0xffffffff; lea rcx, [*+0x*]; call 0x*")
        .Find("lea rcx, [*+0x*]")
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("or r8d, 0xffffffff; lea rcx, [*+0x*]; lea rdx, [*+0x*]; call 0x*")
        .Find("lea rcx, [*+0x*]")
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:RemoveLooseGameplayTags"))
        .Find("or r8d, 0xffffffff")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [r*+0x???]")
        .Disp();

    return *(FGameplayTagCountContainer*)((uint8_t*)this + GameplayTagCountContainer);
}

const FGameplayTagContainer& UAbilitySystemComponent::GetOwnedGameplayTags()
{
    static auto GameplayTagAssetInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayTags.GameplayTagAssetInterface"));
    static auto ExplicitTags = Anchor::Offset(TEXT("UAbilitySystemComponent::ExplicitTags"))
        .Virtual(Scanner::FindVTable(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"), TEXT("/Script/GameplayTags.GameplayTagAssetInterface")), [](const Anchor::FCode& Entry) { return Entry.Has("mov dword ptr [r*+0x18], 0x0"); })
        .Find("mov dword ptr [r*+0x18], 0x0")
        .Find("add r*, 0x*")
        .Imm();

    return *(const FGameplayTagContainer*)((uint8*)GetInterfaceAddress(GameplayTagAssetInterface) + ExplicitTags);
}

TMulticastDelegate<void, FGameplayTag, int32>& UAbilitySystemComponent::RegisterGenericGameplayTagEvent()
{
    return *((TMulticastDelegate<void, FGameplayTag, int32>*)&GetOwnedGameplayTags() - 1);
}
