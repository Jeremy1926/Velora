#pragma once

#include "RiderComponent.h"

struct FRidingControlInputStateReliable
{
    uint8 bIsJumping : 1;
    uint8 bIsUsingAbility : 1;
    uint8 bIsUsingSecondaryAbility : 1;
    uint8 bIsUsingTertiaryAbility : 1;
    uint8 bIsPetting : 1;
};

struct FRidingControlInputStateUnreliable
{
    uint8 RightAlphaQuantized;
    uint8 ForwardAlphaQuantized;
};

class UControllingRiderComponent : public URiderComponent
{
public:
    static UClass* StaticClass();

    void CancelSprint();

    void OnSprintCanceled_Implementation();

    void ServerUpdateControlInputStateReliable_Implementation(FRidingControlInputStateReliable InputState);

    void ServerUpdateControlInputStateUnreliable_Implementation(FRidingControlInputStateUnreliable InputState);
};
