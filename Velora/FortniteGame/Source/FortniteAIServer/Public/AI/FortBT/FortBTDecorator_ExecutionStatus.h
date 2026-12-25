#pragma once

#include "BehaviorTree/Decorators/BTDecorator_BlackboardBase.h"

struct FValueOrBBKey_Bool;

class UFortBTDecorator_ExecutionStatus : public UBTDecorator_BlackboardBase
{
public:
    static UClass* StaticClass();

    void OnNodeActivation(FBehaviorTreeSearchData& SearchData);

    void OnNodeDeactivation(FBehaviorTreeSearchData& SearchData, EBTNodeResult::Type NodeResult);

    const FValueOrBBKey_Bool& GetShouldUpdateExecutionStatus() const;
};
