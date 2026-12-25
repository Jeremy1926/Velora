#pragma once

#include "BehaviorTree/BTService.h"
#include "UObject/NameTypes.h"

class UBTService_BlackboardBase : public UBTService
{
public:
    static UClass* StaticClass();

    const FName& GetSelectedBlackboardKey() const;
};
