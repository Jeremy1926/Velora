#pragma once

#include "Athena/AI/FortAthenaAIEvaluator.h"

class AFortAthenaAIBotController;

class UFortAthenaAIBotEvaluator : public UFortAthenaAIEvaluator
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    AFortAthenaAIBotController* GetCachedBotController() const;

    UBlackboardComponent* GetBotBlackboardComponent() const;
};
