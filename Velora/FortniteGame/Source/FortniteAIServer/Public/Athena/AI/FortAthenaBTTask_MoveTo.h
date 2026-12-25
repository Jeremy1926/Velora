#pragma once

#include "BehaviorTree/Tasks/BTTask_MoveTo.h"
#include "UObject/NameTypes.h"

enum class EBotMovementState : uint8
{
    None,
    InProgress,
    Failed_NoPathFound,
    Failed_Aborted,
    Failed_AgentOffNavmesh,
    Failed_GoalOffNavmesh,
    Failed_Blocked,
    Failed_OffPath,
    Failed_Falling,
    Success,
    Success_Partial,
    Success_AlreadyAtGoal,
};

struct FFortAthenaBTTask_MoveToKeyIDs
{
    uint16 MovementResultKeyID;
    uint16 ExecutionStatusKeyID;
};

class UFortAthenaBTTask_MoveTo : public UBTTask_MoveTo
{
public:
    static UClass* StaticClass();

    EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult);

    EBotMovementState GetMovementStateFromFailure(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const;

    const FName& GetMovementResultKeyName() const;

    const FName& GetExecutionStatusKeyName() const;

    FFortAthenaBTTask_MoveToKeyIDs& GetKeyIDs();
};
