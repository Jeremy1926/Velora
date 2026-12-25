#include "pch.h"
#include "Athena/AI/FortAthenaAIBotWarmupDigestedSkillSet.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UClass* UFortAthenaAIBotWarmupDigestedSkillSet::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotWarmupDigestedSkillSet"));

    return Class;
}

UFortAthenaAIBotWarmupDigestedSkillSet* UFortAthenaAIBotWarmupDigestedSkillSet::Get(AFortAthenaAIBotController* BotController)
{
    static auto WarmupSkillSetClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotWarmupSkillSet"));

    return (UFortAthenaAIBotWarmupDigestedSkillSet*)GetSkillSet(BotController, WarmupSkillSetClass, StaticClass());
}

float UFortAthenaAIBotWarmupDigestedSkillSet::GetWarmupPlayEmoteBehaviorWeight() const
{
    static auto WarmupPlayEmoteBehaviorWeight = StaticClass()->FindPropertyByName(FName(TEXT("WarmupPlayEmoteBehaviorWeight")));

    return *WarmupPlayEmoteBehaviorWeight->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotWarmupDigestedSkillSet::GetWarmupLootAndShootBehaviorWeight() const
{
    static auto WarmupLootAndShootBehaviorWeight = StaticClass()->FindPropertyByName(FName(TEXT("WarmupLootAndShootBehaviorWeight")));

    return *WarmupLootAndShootBehaviorWeight->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotWarmupDigestedSkillSet::GetWarmupIdleBehaviorWeight() const
{
    static auto WarmupIdleBehaviorWeight = StaticClass()->FindPropertyByName(FName(TEXT("WarmupIdleBehaviorWeight")));

    return *WarmupIdleBehaviorWeight->ContainerPtrToValuePtr<float>(this);
}
