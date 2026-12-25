#pragma once

#include "UObject/Object.h"

class AFortAthenaAIBotController;

class UFortAthenaAIBotDigestedSkillSet : public UObject
{
public:
    static UFortAthenaAIBotDigestedSkillSet* GetSkillSet(AFortAthenaAIBotController* BotController, UClass* SkillSetClass, UClass* DigestedSkillSetClass);
};
