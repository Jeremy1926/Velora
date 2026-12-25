#pragma once

#include "HAL/Platform.h"

class AActor;
class UScriptStruct;

enum class EPerceptionState : uint8
{
    Threat_Seeing,
    Threat_LKP,
    Threat_Alerted,
    ObstacleIncoming,
    ObstacleBlockedBy,
    ObstacleDetectedTrap,
    Unknown,
};

struct FFortBotTargetInfo
{
    static UScriptStruct* StaticStruct();

    AActor* GetSourceActor() const;

    EPerceptionState GetPerceptionState() const;

    float GetSightAlpha(float CurrentTime, const float* SightRates) const;
};

struct FFortBotTargetHandler
{
    static UScriptStruct* StaticStruct();

    FFortBotTargetInfo* FindTargetInfo(const AActor* TargetActor);
};
