#pragma once

#include "Math/Vector.h"
#include "UObject/Object.h"

class AFortAthenaAIBotController;

class UAthenaAIServicePlayerBots : public UObject
{
public:
    FVector GetSafeZoneLocation(const FVector& Location, AFortAthenaAIBotController* BotController);
};
