#include "pch.h"
#include "DynamicCapsuleComponent.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UDynamicCapsuleComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/DynamicCapsuleCodeRuntime.DynamicCapsuleComponent"));

    return Class;
}

bool UDynamicCapsuleComponent::ApplyDynamicCapsuleWithLocationAdjust(const FGameplayTag& Tag, float CapsuleRadius, float CapsuleHalfHeight, double NewRelativeMeshHeight)
{
    static auto ApplyDynamicCapsuleWithLocationAdjust = Anchor::Function<bool (*)(UDynamicCapsuleComponent*, const FGameplayTag&, float, float, double)>(TEXT("UDynamicCapsuleComponent::ApplyDynamicCapsuleWithLocationAdjust"))
        .Native(TEXT("/Script/DynamicCapsuleCodeRuntime.DynamicCapsuleComponent:ApplyDynamicCapsuleWithLocationAdjust"))
        .Get();

    return ApplyDynamicCapsuleWithLocationAdjust(this, Tag, CapsuleRadius, CapsuleHalfHeight, NewRelativeMeshHeight);
}

bool UDynamicCapsuleComponent::RemoveDynamicCapsule(const FGameplayTag& Tag)
{
    static auto RemoveDynamicCapsule = Anchor::Function<bool (*)(UDynamicCapsuleComponent*, const FGameplayTag&)>(TEXT("UDynamicCapsuleComponent::RemoveDynamicCapsule"))
        .Native(TEXT("/Script/DynamicCapsuleCodeRuntime.DynamicCapsuleComponent:RemoveDynamicCapsule"))
        .Get();

    return RemoveDynamicCapsule(this, Tag);
}

void UDynamicCapsuleComponent::ServerApplyDynamicCapsule_Implementation(const FGameplayTag& Tag, float CapsuleRadius, float CapsuleHalfHeight, double NewRelativeMeshHeight)
{
    DETOUR(UDynamicCapsuleComponent, ServerApplyDynamicCapsule_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/DynamicCapsuleCodeRuntime.DynamicCapsuleComponent:ServerApplyDynamicCapsule"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/DynamicCapsuleCodeRuntime.Default__DynamicCapsuleComponent"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/DynamicCapsuleCodeRuntime.Default__DynamicCapsuleComponent")));

    ApplyDynamicCapsuleWithLocationAdjust(Tag, CapsuleRadius, CapsuleHalfHeight, NewRelativeMeshHeight);
}

void UDynamicCapsuleComponent::ServerRemoveDynamicCapsule_Implementation(const FGameplayTag& Tag)
{
    DETOUR(UDynamicCapsuleComponent, ServerRemoveDynamicCapsule_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/DynamicCapsuleCodeRuntime.DynamicCapsuleComponent:ServerRemoveDynamicCapsule"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/DynamicCapsuleCodeRuntime.Default__DynamicCapsuleComponent"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/DynamicCapsuleCodeRuntime.Default__DynamicCapsuleComponent")));

    RemoveDynamicCapsule(Tag);
}
