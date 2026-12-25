#pragma once

#include "Athena/AI/FortAthenaAIEvaluator.h"

class UFortAthenaAIEvaluator_Movement : public UFortAthenaAIEvaluator
{
public:
    static UClass* StaticClass();

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp);

    void OnMovementPartialSuccess();

    void OnAgentOffNavMesh();

    void OnAgentBlocked();

    void OnIsolatedIsland();

    UBehaviorTreeComponent* GetCachedOwnerComp() const;
};
