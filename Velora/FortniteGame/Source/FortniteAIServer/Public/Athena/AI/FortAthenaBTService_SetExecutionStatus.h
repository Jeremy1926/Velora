#pragma once

#include "BehaviorTree/Services/BTService_BlackboardBase.h"

class UFortAthenaBTService_SetExecutionStatus : public UBTService_BlackboardBase
{
public:
    static UClass* StaticClass();

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void SetExecutionStatus(UBehaviorTreeComponent& OwnerComp);

    bool GetSetExecutionStatusOnBecomeRelevant() const;
};
