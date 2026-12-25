#pragma once

#include "Athena/AI/FortAthenaAIBotEvaluator.h"

class UFortAthenaAIBotEvaluator_ReloadWeapon : public UFortAthenaAIBotEvaluator
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    void Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart);

    void EvaluateReload(UBlackboardComponent* BlackboardComp);

    const FName& GetWeaponKeyName() const;

    uint16& GetWeaponKeyID();

    bool GetbCanReloadWeaponsInInventory() const;
};
