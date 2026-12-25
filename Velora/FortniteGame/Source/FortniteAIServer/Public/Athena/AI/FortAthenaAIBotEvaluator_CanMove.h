#pragma once

#include "Athena/AI/FortAthenaAIBotEvaluator.h"

class UFortAthenaAIBotEvaluator_CanMove : public UFortAthenaAIBotEvaluator
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    void Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart);

    const FName& GetCanMoveKeyName() const;

    uint16& GetCanMoveKeyID();
};
