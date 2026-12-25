#pragma once

#include "Athena/AI/FortAthenaAIBotDigestedSkillSet.h"

class UFortAthenaAIBotWarmupDigestedSkillSet : public UFortAthenaAIBotDigestedSkillSet
{
public:
    static UClass* StaticClass();

    static UFortAthenaAIBotWarmupDigestedSkillSet* Get(AFortAthenaAIBotController* BotController);

    float GetWarmupPlayEmoteBehaviorWeight() const;

    float GetWarmupLootAndShootBehaviorWeight() const;

    float GetWarmupIdleBehaviorWeight() const;
};
