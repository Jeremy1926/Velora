#pragma once

#include "BrainComponent.h"

class UBTNode;

class UBehaviorTreeComponent : public UBrainComponent
{
public:
    int32 FindInstanceContainingNode(const UBTNode* Node) const;

    uint8* GetNodeMemory(const UBTNode* Node, int32 InstanceIdx) const;

    int32 GetActiveInstanceIdx() const;
};
