#pragma once

#include "Components/ActorComponent.h"
#include "Math/Vector.h"

class UFortControllerComponent_AIJoinAircraftPhase : public UActorComponent
{
public:
    static UClass* StaticClass();

    bool GetLandingLocation(FVector& OutLandingLocation) const;
};
