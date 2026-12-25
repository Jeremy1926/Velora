#pragma once

#include "Delegates/Delegate.h"
#include "UObject/NameTypes.h"
#include "UObject/Object.h"

class UBehaviorTreeComponent;
class UBlackboardComponent;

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

    void UpdateExecutionStatus(UBlackboardComponent* BlackboardComp, EExecutionStatus ExecutionStatus);

    uint16 GetOwnExecutionStatusKeyID() const;

    uint16 GetExecutionStatusKeyID(UBehaviorTreeComponent& OwnerComp, const FName& KeyName) const;

    uint16 GetLocationKeyID(UBehaviorTreeComponent& OwnerComp, const FName& KeyName) const;

    static EExecutionStatus GetExecutionStatus(const UBlackboardComponent* BlackboardComp, uint16 KeyID);

    static void SetExecutionStatus(UBlackboardComponent* BlackboardComp, uint16 KeyID, EExecutionStatus ExecutionStatus);
};
