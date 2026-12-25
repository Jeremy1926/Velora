#pragma once

#include "HAL/Platform.h"

class UBehaviorTreeComponent;
class UScriptStruct;

namespace EBTNodeResult
{
    enum Type
    {
        Succeeded,
        Failed,
        Aborted,
        InProgress,
    };
}

struct FBehaviorTreeSearchData
{
    UBehaviorTreeComponent& OwnerComp;
};

struct FBlackboardKeySelector
{
    static UScriptStruct* StaticStruct();

    uint16 GetSelectedKeyID() const;
};
