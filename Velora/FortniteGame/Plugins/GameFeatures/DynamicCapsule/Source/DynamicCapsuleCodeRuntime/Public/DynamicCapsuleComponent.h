#pragma once

#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"

class UDynamicCapsuleComponent : public UActorComponent
{
public:
    static UClass* StaticClass();

    bool ApplyDynamicCapsuleWithLocationAdjust(const FGameplayTag& Tag, float CapsuleRadius, float CapsuleHalfHeight, double NewRelativeMeshHeight);

    bool RemoveDynamicCapsule(const FGameplayTag& Tag);

    void ServerApplyDynamicCapsule_Implementation(const FGameplayTag& Tag, float CapsuleRadius, float CapsuleHalfHeight, double NewRelativeMeshHeight);

    void ServerRemoveDynamicCapsule_Implementation(const FGameplayTag& Tag);
};
