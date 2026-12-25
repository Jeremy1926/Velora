#include "pch.h"
#include "Athena/AI/FortAthenaBTService_SetExecutionStatus.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaBTService_SetExecutionStatus::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaBTService_SetExecutionStatus"));

    return Class;
}

void UFortAthenaBTService_SetExecutionStatus::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_SetExecutionStatus, OnBecomeRelevant, Anchor::Hook()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("bSetExecutionStatusOnBecomeRelevant"))))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_SetExecutionStatus"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_SetExecutionStatus"), -0x28)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_SetExecutionStatus"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (GetSetExecutionStatusOnBecomeRelevant())
        SetExecutionStatus(OwnerComp);
}

void UFortAthenaBTService_SetExecutionStatus::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_SetExecutionStatus, OnCeaseRelevant, Anchor::Hook()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("bSetExecutionStatusOnBecomeRelevant"))))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_SetExecutionStatus"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_SetExecutionStatus"), -0x20)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_SetExecutionStatus"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!GetSetExecutionStatusOnBecomeRelevant())
        SetExecutionStatus(OwnerComp);
}

void UFortAthenaBTService_SetExecutionStatus::SetExecutionStatus(UBehaviorTreeComponent& OwnerComp)
{
    static auto ExecutionStatus = StaticClass()->FindPropertyByName(FName(TEXT("ExecutionStatus")));

    if (auto BlackboardComp = OwnerComp.GetBlackboardComponent())
        BlackboardComp->SetValueAsEnum(GetSelectedBlackboardKey(), *ExecutionStatus->ContainerPtrToValuePtr<uint8>(this));
}

bool UFortAthenaBTService_SetExecutionStatus::GetSetExecutionStatusOnBecomeRelevant() const
{
    static auto bSetExecutionStatusOnBecomeRelevant = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bSetExecutionStatusOnBecomeRelevant")));

    return bSetExecutionStatusOnBecomeRelevant->GetPropertyValue_InContainer(this);
}
