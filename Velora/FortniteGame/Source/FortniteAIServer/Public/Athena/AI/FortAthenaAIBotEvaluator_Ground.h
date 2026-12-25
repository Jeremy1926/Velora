#pragma once

#include "Athena/AI/FortAthenaAIBotEvaluator.h"

class UFortAthenaAIBotEvaluator_Ground : public UFortAthenaAIBotEvaluator
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);
};
