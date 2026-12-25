#pragma once

#include "BehaviorTree/BTNode.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "Math/Vector.h"
#include "UObject/WeakObjectPtr.h"

class UAITask_MoveTo;

struct FBTMoveToTaskMemory
{
    int32 MoveRequestID;
    uint64 BBObserverDelegateHandle;
    TGameValue<FVector> TargetLocation;
    TWeakObjectPtr<UAITask_MoveTo> Task;
};

class UBTTask_MoveTo : public UBTNode
{
public:
    static UClass* StaticClass();

    EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult);

    const FBlackboardKeySelector& GetBlackboardKey() const;
};
