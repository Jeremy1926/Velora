#pragma once

#include "Components/ActorComponent.h"

class UFortWeaponComponent_TargetModeSelector : public UActorComponent
{
public:
    static UClass* StaticClass();

    void ServerSetTargetMode_Implementation(int32 NewTargetMode);
};
