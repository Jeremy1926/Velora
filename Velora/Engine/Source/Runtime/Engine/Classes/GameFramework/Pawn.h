#pragma once

#include "GameFramework/Actor.h"

class AController;
class APlayerState;
class UActorComponent;

class APawn : public AActor
{
public:
    static UClass* StaticClass();

    AController* GetController() const;

    APlayerState* GetPlayerState() const;

    UActorComponent* GetMovementComponent() const;

    void AddMovementInput(const FVector& WorldDirection, float ScaleValue = 1.0f, bool bForce = false);
};
