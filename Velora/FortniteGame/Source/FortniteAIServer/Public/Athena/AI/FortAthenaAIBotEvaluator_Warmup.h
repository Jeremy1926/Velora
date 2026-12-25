#pragma once

#include "Athena/AI/FortAthenaAIBotEvaluator.h"

class UFortAthenaAIBotWarmupDigestedSkillSet;

struct FFortAthenaAIBotEvaluator_WarmupKeyIDs
{
    uint16 WarmupPlayEmoteExecutionStatusKeyID;
    uint16 WarmupLootAndShootExecutionStatusKeyID;
    uint16 WarmupIdleExecutionStatusKeyID;
};

struct FFortAthenaAIBotEvaluator_WarmupWeights
{
    float PlayEmoteWeight;
    float LootAndShootWeight;
    float IdleWeight;
    float TotalWeight;
};

class UFortAthenaAIBotEvaluator_Warmup : public UFortAthenaAIBotEvaluator
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    void Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart);

    const FName& GetWarmupPlayEmoteExecutionStatusKeyName() const;

    const FName& GetWarmupLootAndShootExecutionStatusKeyName() const;

    const FName& GetWarmupIdleExecutionStatusKeyName() const;

    UFortAthenaAIBotWarmupDigestedSkillSet*& GetCacheWarmupDigestedSkillSet();

    FFortAthenaAIBotEvaluator_WarmupKeyIDs& GetKeyIDs();

    FFortAthenaAIBotEvaluator_WarmupWeights& GetWeights();
};
