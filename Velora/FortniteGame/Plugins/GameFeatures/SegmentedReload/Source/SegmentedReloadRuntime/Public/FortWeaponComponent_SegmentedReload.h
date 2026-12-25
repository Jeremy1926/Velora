#pragma once

#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"

class UFortWeaponComponent_SegmentedReload : public UActorComponent
{
public:
    static UClass* StaticClass();

    void ServerNotifyCheckpointReached_Implementation(FGameplayTag NewCheckpoint);
};
