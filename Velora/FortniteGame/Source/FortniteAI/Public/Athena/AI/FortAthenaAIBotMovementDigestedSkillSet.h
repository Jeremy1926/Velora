#pragma once

#include "Athena/AI/FortAthenaAIBotDigestedSkillSet.h"

class UFortAthenaAIBotMovementDigestedSkillSet : public UFortAthenaAIBotDigestedSkillSet
{
public:
    static UClass* StaticClass();

    static UFortAthenaAIBotMovementDigestedSkillSet* Get(AFortAthenaAIBotController* BotController);

    float GetRandomJumpOffAngle() const;

    float GetRandomJumpOffTimeOffset() const;

    float GetSlidingAllowResumeFocusOnTargetTriggerChance() const;
};
