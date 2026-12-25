#pragma once

#include "BehaviorTree/BTAuxiliaryNode.h"

class UBehaviorTreeComponent;

class UBTService : public UBTAuxiliaryNode
{
public:
    void ScheduleNextTick(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);
};
