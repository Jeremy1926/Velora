#include "pch.h"
#include "Athena/AI/FortAthenaAIBotAimingDigestedSkillSet.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"

UClass* UFortAthenaAIBotAimingDigestedSkillSet::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotAimingDigestedSkillSet"));

    return Class;
}

UFortAthenaAIBotAimingDigestedSkillSet* UFortAthenaAIBotAimingDigestedSkillSet::Get(AFortAthenaAIBotController* BotController)
{
    static auto AimingSkillSetClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotAimingSkillSet"));

    return (UFortAthenaAIBotAimingDigestedSkillSet*)GetSkillSet(BotController, AimingSkillSetClass, StaticClass());
}
