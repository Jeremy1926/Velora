#pragma once

#include "BehaviorTree/BlackboardComponent.h"

class UBlackboardKeyType_Object
{
public:
    typedef UObject* FDataType;
};

template<>
UObject* UBlackboardComponent::GetValue<UBlackboardKeyType_Object>(uint16 KeyID) const;

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Object>(uint16 KeyID, UObject* Value);
