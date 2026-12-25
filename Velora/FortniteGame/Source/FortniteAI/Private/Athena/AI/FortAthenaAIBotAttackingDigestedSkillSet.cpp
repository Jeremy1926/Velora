#include "pch.h"
#include "Athena/AI/FortAthenaAIBotAttackingDigestedSkillSet.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"

UClass* UFortAthenaAIBotAttackingDigestedSkillSet::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotAttackingDigestedSkillSet"));

    return Class;
}

UFortAthenaAIBotAttackingDigestedSkillSet* UFortAthenaAIBotAttackingDigestedSkillSet::Get(AFortAthenaAIBotController* BotController)
{
    static auto AttackingSkillSetClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotAttackingSkillSet"));

    return (UFortAthenaAIBotAttackingDigestedSkillSet*)GetSkillSet(BotController, AttackingSkillSetClass, StaticClass());
}
