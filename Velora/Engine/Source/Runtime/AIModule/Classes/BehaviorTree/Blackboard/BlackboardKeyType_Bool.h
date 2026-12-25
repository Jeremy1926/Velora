#pragma once

#include "BehaviorTree/BlackboardComponent.h"

class UBlackboardKeyType_Bool
{
public:
    typedef bool FDataType;
};

template<>
bool UBlackboardComponent::GetValue<UBlackboardKeyType_Bool>(uint16 KeyID) const;
