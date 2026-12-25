#pragma once

#include "Components/ActorComponent.h"

class URiderComponent : public UActorComponent
{
public:
    static UClass* StaticClass();

    bool IsExitRidingFromInputPrevented() const;

    bool StopRidingActor(bool bLaunchRider, bool bFindDismountLocation, bool bIsJumpExit, bool bIgnoreOutro = false);

    void ServerRidingExit_Implementation();

    void ServerRidingExitWithParams_Implementation(bool bLaunchRider, bool bFindDismountLocation, bool bInIsJumpExit, bool bIgnoreOutro);
};
