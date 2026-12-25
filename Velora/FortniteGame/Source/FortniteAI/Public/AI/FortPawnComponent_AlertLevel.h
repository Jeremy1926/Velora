#pragma once

#include "Components/ActorComponent.h"
#include "Delegates/Delegate.h"
#include "Math/Vector.h"

class UFortPawnComponent_AlertLevel : public UActorComponent
{
public:
    static UClass* StaticClass();

    uint8 GetCurrentAlertLevel() const;

    TMulticastDelegate<void, uint8, uint8>& GetOnAlertLevelChangeEvent();

    TMulticastDelegate<void, const TGameValue<FVector>&, uint8, float>& GetOnLastKnownPositionChangeEvent();
};
