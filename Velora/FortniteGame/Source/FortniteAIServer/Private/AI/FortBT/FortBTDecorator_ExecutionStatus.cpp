#include "pch.h"
#include "AI/FortBT/FortBTDecorator_ExecutionStatus.h"
#include "Athena/AI/FortAthenaAIEvaluator.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/ValueOrBBKey.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortBTDecorator_ExecutionStatus::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortBTDecorator_ExecutionStatus"));

    return Class;
}

void UFortBTDecorator_ExecutionStatus::OnNodeActivation(FBehaviorTreeSearchData& SearchData)
{
    DETOUR(UFortBTDecorator_ExecutionStatus, OnNodeActivation, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortBTDecorator_ExecutionStatus"), [](const ::Anchor::FCode& Entry) { return Entry.Is("mov rdx, [rdx+0x*]; test rdx, rdx; jnz 0x*; xor eax, eax; ret"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortBTDecorator_ExecutionStatus"), -0x18)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortBTDecorator_ExecutionStatus"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = SearchData.OwnerComp.GetBlackboardComponent();

    if (GetShouldUpdateExecutionStatus().GetValue(SearchData.OwnerComp) && BlackboardComp)
        BlackboardComp->SetValue<UBlackboardKeyType_Enum>(GetBlackboardKey().GetSelectedKeyID(), (uint8)EExecutionStatus::ExecutionPending);
}

void UFortBTDecorator_ExecutionStatus::OnNodeDeactivation(FBehaviorTreeSearchData& SearchData, EBTNodeResult::Type NodeResult)
{
    DETOUR(UFortBTDecorator_ExecutionStatus, OnNodeDeactivation, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortBTDecorator_ExecutionStatus"), [](const ::Anchor::FCode& Entry) { return Entry.Is("mov rdx, [rdx+0x*]; test rdx, rdx; jnz 0x*; xor eax, eax; ret"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortBTDecorator_ExecutionStatus"), -0x10)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortBTDecorator_ExecutionStatus"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = SearchData.OwnerComp.GetBlackboardComponent();
    auto KeyID = GetBlackboardKey().GetSelectedKeyID();

    if (GetShouldUpdateExecutionStatus().GetValue(SearchData.OwnerComp) && BlackboardComp && BlackboardComp->GetValue<UBlackboardKeyType_Enum>(KeyID) == (uint8)EExecutionStatus::ExecutionPending)
        BlackboardComp->SetValue<UBlackboardKeyType_Enum>(KeyID, (uint8)(NodeResult == EBTNodeResult::Succeeded ? EExecutionStatus::ExecutionSuccess : EExecutionStatus::ExecutionError));
}

const FValueOrBBKey_Bool& UFortBTDecorator_ExecutionStatus::GetShouldUpdateExecutionStatus() const
{
    static auto ShouldUpdateExecutionStatus = StaticClass()->FindPropertyByName(FName(TEXT("ShouldUpdateExecutionStatus")));

    return *ShouldUpdateExecutionStatus->ContainerPtrToValuePtr<FValueOrBBKey_Bool>(this);
}
