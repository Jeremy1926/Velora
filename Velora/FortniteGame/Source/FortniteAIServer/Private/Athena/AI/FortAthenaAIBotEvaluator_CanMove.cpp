#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator_CanMove.h"
#include "AI/Navigation/NavAgentInterface.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Actor.h"
#include "NavigationSystem.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaAIBotEvaluator_CanMove::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_CanMove"));

    return Class;
}

void UFortAthenaAIBotEvaluator_CanMove::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_CanMove, OnInit, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_CanMove"), -0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    UFortAthenaAIBotEvaluator::OnInit(OwnerComp);

    if (GetCanMoveKeyID() == 0xFFFF)
        GetCanMoveKeyID() = GetExecutionStatusKeyID(OwnerComp, GetCanMoveKeyName());
}

void UFortAthenaAIBotEvaluator_CanMove::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    DETOUR(UFortAthenaAIBotEvaluator_CanMove, Evaluate, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_CanMove"), 0x0)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto NavigationSystem = UNavigationSystemV1::GetCurrent(GetWorld());
    auto NavAgent = INavAgentInterface::Get(OwnerComp.GetOwner());
    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (NavigationSystem && NavAgent && BlackboardComp)
        BlackboardComp->SetValue<UBlackboardKeyType_Enum>(GetCanMoveKeyID(), (uint8)(NavigationSystem->ProjectPointToNavigation(NavAgent->GetNavAgentLocation(), NavAgent->GetNavAgentPropertiesRef()) ? EExecutionStatus::ExecutionAllowed : EExecutionStatus::ExecutionDenied));
}

const FName& UFortAthenaAIBotEvaluator_CanMove::GetCanMoveKeyName() const
{
    static auto CanMoveKeyName = StaticClass()->FindPropertyByName(FName(TEXT("CanMoveKeyName")));

    return *CanMoveKeyName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaAIBotEvaluator_CanMove::GetCanMoveKeyID()
{
    static auto CanMoveKeyName = StaticClass()->FindPropertyByName(FName(TEXT("CanMoveKeyName")));

    return *(uint16*)((uint8*)CanMoveKeyName->ContainerPtrToValuePtr<void>(this) + CanMoveKeyName->GetSize());
}
