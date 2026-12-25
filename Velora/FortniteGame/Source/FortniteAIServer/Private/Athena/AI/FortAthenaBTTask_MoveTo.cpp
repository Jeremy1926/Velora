#include "pch.h"
#include "Athena/AI/FortAthenaBTTask_MoveTo.h"
#include "AI/Navigation/NavAgentInterface.h"
#include "AIController.h"
#include "Athena/AI/FortAthenaAIEvaluator.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NavigationSystem.h"
#include "Pawns/FortPawn.h"
#include "Tasks/AITask_MoveTo.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"
#include <cfloat>

UClass* UFortAthenaBTTask_MoveTo::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaBTTask_MoveTo"));

    return Class;
}

EBTNodeResult::Type UFortAthenaBTTask_MoveTo::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTTask_MoveTo, ExecuteTask, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/AIModule.Default__BTTask_MoveTo"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov qword ptr [r8+0x*], 0x0; test byte ptr [rcx+0x*], 0x2"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTTask_MoveTo"), -0x20)
        .Is("mov eax, 0x1; ret")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!OwnerComp.GetWorld() || !BlackboardComp)
        return EBTNodeResult::Failed;

    auto& KeyIDs = GetKeyIDs();

    if (KeyIDs.MovementResultKeyID == 0xFFFF && GetMovementResultKeyName() != FName(NAME_None))
        KeyIDs.MovementResultKeyID = BlackboardComp->GetKeyID(GetMovementResultKeyName());

    if (KeyIDs.ExecutionStatusKeyID == 0xFFFF && GetExecutionStatusKeyName() != FName(NAME_None))
        KeyIDs.ExecutionStatusKeyID = BlackboardComp->GetKeyID(GetExecutionStatusKeyName());

    BlackboardComp->SetValue<UBlackboardKeyType_Enum>(KeyIDs.MovementResultKeyID, (uint8)EBotMovementState::None);

    auto AIController = Cast<AAIController>(OwnerComp.GetOwner());

    if (!AIController || !AIController->GetPawn())
        return EBTNodeResult::Failed;

    BlackboardComp->SetValue<UBlackboardKeyType_Enum>(KeyIDs.ExecutionStatusKeyID, (uint8)EExecutionStatus::ExecutionPending);

    auto Result = UBTTask_MoveTo::ExecuteTask(OwnerComp, NodeMemory);

    if (Result == EBTNodeResult::InProgress)
        BlackboardComp->SetValue<UBlackboardKeyType_Enum>(KeyIDs.MovementResultKeyID, (uint8)EBotMovementState::InProgress);

    return Result;
}

void UFortAthenaBTTask_MoveTo::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
    DETOUR(UFortAthenaBTTask_MoveTo, OnTaskFinished, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/AIModule.Default__BTTask_MoveTo"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov qword ptr [r8+0x*], 0x0; test byte ptr [rcx+0x*], 0x2"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTTask_MoveTo"), 0x0)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!NodeMemory || !BlackboardComp)
    {
        UBTTask_MoveTo::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
        return;
    }

    auto MovementState = EBotMovementState::None;

    if (auto MoveTask = ((FBTMoveToTaskMemory*)NodeMemory)->Task.Get())
    {
        switch (MoveTask->GetMoveResult())
        {
        case EPathFollowingResult::Success:
            MovementState = MoveTask->WasMovePartial() ? EBotMovementState::Success_Partial : EBotMovementState::Success;
            break;
        case EPathFollowingResult::Blocked:
            MovementState = EBotMovementState::Failed_Blocked;
            break;
        case EPathFollowingResult::OffPath:
            MovementState = EBotMovementState::Failed_OffPath;
            break;
        case EPathFollowingResult::Aborted:
            MovementState = EBotMovementState::Failed_Aborted;
            break;
        case EPathFollowingResult::Invalid:
            MovementState = GetMovementStateFromFailure(OwnerComp, NodeMemory);
            break;
        default:
            break;
        }
    }
    else
    {
        switch (TaskResult)
        {
        case EBTNodeResult::Succeeded:
            MovementState = EBotMovementState::Success;
            break;
        case EBTNodeResult::Failed:
            MovementState = GetMovementStateFromFailure(OwnerComp, NodeMemory);
            break;
        case EBTNodeResult::Aborted:
            MovementState = EBotMovementState::Failed_Aborted;
            break;
        case EBTNodeResult::InProgress:
            MovementState = EBotMovementState::InProgress;
            break;
        default:
            break;
        }
    }

    UBTTask_MoveTo::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);

    auto& KeyIDs = GetKeyIDs();

    BlackboardComp->SetValue<UBlackboardKeyType_Enum>(KeyIDs.MovementResultKeyID, (uint8)MovementState);

    if (BlackboardComp->GetValue<UBlackboardKeyType_Enum>(KeyIDs.ExecutionStatusKeyID) == (uint8)EExecutionStatus::ExecutionPending && MovementState != EBotMovementState::InProgress)
        BlackboardComp->SetValue<UBlackboardKeyType_Enum>(KeyIDs.ExecutionStatusKeyID, (uint8)(MovementState == EBotMovementState::Success ? EExecutionStatus::ExecutionSuccess : EExecutionStatus::ExecutionError));
}

EBotMovementState UFortAthenaBTTask_MoveTo::GetMovementStateFromFailure(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
    auto NavigationSystem = UNavigationSystemV1::GetCurrent(OwnerComp.GetWorld());
    auto AIController = Cast<AAIController>(OwnerComp.GetOwner());
    auto NavAgent = INavAgentInterface::Get(AIController);

    if (!NavigationSystem || !NavAgent)
        return EBotMovementState::Failed_NoPathFound;

    auto GoalLocation = ((FBTMoveToTaskMemory*)NodeMemory)->TargetLocation.Get();

    if (GoalLocation.X == FLT_MAX && GoalLocation.Y == FLT_MAX && GoalLocation.Z == FLT_MAX)
    {
        auto GoalActor = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValue<UBlackboardKeyType_Object>(GetBlackboardKey().GetSelectedKeyID()));

        if (!GoalActor || GoalActor->IsPendingKill())
            return EBotMovementState::Failed_GoalOffNavmesh;

        GoalLocation = GoalActor->GetActorLocation();
    }

    if (!NavigationSystem->ProjectPointToNavigation(GoalLocation, NavAgent->GetNavAgentPropertiesRef()))
        return EBotMovementState::Failed_GoalOffNavmesh;

    auto Pawn = Cast<AFortPawn>(AIController->GetPawn());
    auto MovementComponent = Pawn ? Pawn->GetCharacterMovement() : nullptr;

    if (MovementComponent && (MovementComponent->GetMovementMode() == MOVE_Falling || MovementComponent->GetMovementMode() == MOVE_Flying))
        return EBotMovementState::Failed_Falling;

    if (!NavigationSystem->ProjectPointToNavigation(NavAgent->GetNavAgentLocation(), NavAgent->GetNavAgentPropertiesRef()))
        return EBotMovementState::Failed_AgentOffNavmesh;

    return EBotMovementState::Failed_NoPathFound;
}

const FName& UFortAthenaBTTask_MoveTo::GetMovementResultKeyName() const
{
    static auto MovementResultKeyName = StaticClass()->FindPropertyByName(FName(TEXT("MovementResultKeyName")));

    return *MovementResultKeyName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaBTTask_MoveTo::GetExecutionStatusKeyName() const
{
    static auto ExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("ExecutionStatusKeyName")));

    return *ExecutionStatusKeyName->ContainerPtrToValuePtr<FName>(this);
}

FFortAthenaBTTask_MoveToKeyIDs& UFortAthenaBTTask_MoveTo::GetKeyIDs()
{
    static auto ExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("ExecutionStatusKeyName")));

    return *(FFortAthenaBTTask_MoveToKeyIDs*)((uint8*)ExecutionStatusKeyName->ContainerPtrToValuePtr<void>(this) + ExecutionStatusKeyName->GetSize());
}
