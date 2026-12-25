#pragma once

#include "BehaviorTree/BTNode.h"

class UBTAuxiliaryNode : public UBTNode
{
public:
    void SetNextTickTime(uint8* NodeMemory, float RemainingTime) const;
};
