#pragma once

#include "HAL/Platform.h"
#include "UObject/NameTypes.h"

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

    const FName& GetSelectedKeyName() const;

    uint16 GetSelectedKeyID() const;
};
