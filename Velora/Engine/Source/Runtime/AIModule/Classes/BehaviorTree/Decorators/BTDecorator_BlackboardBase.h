#pragma once

#include "BehaviorTree/BTDecorator.h"

class UBTDecorator_BlackboardBase : public UBTDecorator
{
public:
    static UClass* StaticClass();

    const FBlackboardKeySelector& GetBlackboardKey() const;
};
