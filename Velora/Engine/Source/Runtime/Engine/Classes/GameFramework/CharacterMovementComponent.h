#pragma once

#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "Math/Vector.h"

class UCharacterMovementComponent : public UActorComponent
{
public:
    void SetMovementMode(EMovementMode NewMovementMode, uint8 NewCustomMode = 0);

    bool GetCheatFlying() const;

    void SetCheatFlying(bool bInCheatFlying);

    EMovementMode GetMovementMode() const;

    uint8 GetCustomMovementMode() const;

    bool IsFalling() const;

    float GetMaxFlySpeed() const;

    void SetMaxFlySpeed(float InMaxFlySpeed);

    FVector GetVelocity() const;
};
