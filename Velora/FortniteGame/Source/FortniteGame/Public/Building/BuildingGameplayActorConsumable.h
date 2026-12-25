#pragma once

#include "Building/BuildingActor.h"

class AFortPlayerPawn;
struct FTimerHandle;

class ABuildingGameplayActorConsumable : public ABuildingActor
{
public:
    bool GetSpawnerCalculateRandomRotation() const;
};

class ABuildingGameplayActorLockOnConsumable : public ABuildingGameplayActorConsumable
{
public:
    static UClass* StaticClass();

    void ClearInteractingPawn();

    AFortPlayerPawn*& GetInteractingPawn();

    FTimerHandle& GetInteractingPawnTimerHandle();
};
