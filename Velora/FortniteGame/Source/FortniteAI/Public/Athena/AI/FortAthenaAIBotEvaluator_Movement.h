#pragma once

#include "Athena/AI/FortAthenaAIEvaluator_Movement.h"

class AFortAthenaAIBotController;
class UAthenaAIServicePlayerBots;

class UFortAthenaAIBotEvaluator_Movement : public UFortAthenaAIEvaluator_Movement
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    AFortAthenaAIBotController* GetCachedBotController() const;

    UAthenaAIServicePlayerBots* GetCachedAIServicePlayerBots() const;
};
