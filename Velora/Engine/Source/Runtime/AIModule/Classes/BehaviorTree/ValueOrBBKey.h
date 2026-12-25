#pragma once

#include "HAL/Platform.h"

class UBehaviorTreeComponent;

struct FValueOrBBKey_Bool
{
    bool GetValue(const UBehaviorTreeComponent& BehaviorComp) const;
};

struct FValueOrBBKey_Enum
{
    uint8 GetValue(const UBehaviorTreeComponent& BehaviorComp) const;
};
