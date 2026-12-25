#pragma once

#include "Components/ActorComponent.h"

class URiderComponent;

class UControllableRidableComponent : public UActorComponent
{
public:
    static UClass* StaticClass();

    URiderComponent* GetPrimaryRider() const;

    void ServerDoJumpExit_Implementation();
};
