#pragma once

#include "Delegates/Delegate.h"
#include "UObject/Object.h"

class UBehaviorTreeComponent;

enum class EExecutionStatus : uint8
{
    ExecutionError,
    ExecutionDenied,
    ExecutionSuccess,
    ExecutionPending,
    ExecutionAllowed,
};

class UFortAthenaAIEvaluator : public UObject
{
public:
    static UClass* StaticClass();

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp);

    void Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart);

    FSimpleMulticastDelegate& GetOnRequestEvaluation();
};
