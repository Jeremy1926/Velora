#pragma once

#include "Athena/AI/FortAthenaAIBotEvaluator.h"

class UFortAthenaAIBotAimingDigestedSkillSet;
enum class EBlackboardNotificationResult : uint8;

struct FFortAthenaAIBotEvaluator_AimDownSightState
{
    uint16 WeaponKeyID;
    uint16 ThrowableAttacksKeyID;
    uint16 TargetActorKeyID;
    uint16 UrgentMovementKeyID;
    float NextEvaluationTime;
};

class UFortAthenaAIBotEvaluator_AimDownSight : public UFortAthenaAIBotEvaluator
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp);

    void Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart);

    EBlackboardNotificationResult OnExecutionStatusChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID);

    bool ShouldAimDownSight(const UBlackboardComponent* BlackboardComp);

    const FName& GetWeaponKeyName() const;

    const FName& GetThrowableAttacksName() const;

    const FName& GetTargetActorName() const;

    const FName& GetUrgentMovementName() const;

    bool GetbSkipTargetChecks() const;

    UFortAthenaAIBotAimingDigestedSkillSet*& GetCacheAimingDigestedSkillSet();

    FFortAthenaAIBotEvaluator_AimDownSightState& GetState();
};
