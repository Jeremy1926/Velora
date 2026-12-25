#pragma once

#include "Athena/AI/FortAthenaAIBotDigestedSkillSet.h"

class UFortAthenaAIBotAttackingDigestedSkillSet : public UFortAthenaAIBotDigestedSkillSet
{
public:
    static UClass* StaticClass();

    static UFortAthenaAIBotAttackingDigestedSkillSet* Get(AFortAthenaAIBotController* BotController);
};
