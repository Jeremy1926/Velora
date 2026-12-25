#pragma once

#include "BehaviorTree/BTNode.h"
#include "BehaviorTree/BehaviorTreeTypes.h"

class UBehaviorTreeComponent;

class UBTTaskNode : public UBTNode
{
public:
    void FinishLatentTask(UBehaviorTreeComponent& OwnerComp, EBTNodeResult::Type TaskResult) const;
};
