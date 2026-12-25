#pragma once

#include "Components/ActorComponent.h"
#include "Math/Vector.h"

class UFortVehicleAimingWeaponComp : public UActorComponent
{
public:
    static UClass* StaticClass();

    void ServerSetAnimatedMuzzleLocation_Implementation(const TGameValue<FVector>& NewValue);
};
