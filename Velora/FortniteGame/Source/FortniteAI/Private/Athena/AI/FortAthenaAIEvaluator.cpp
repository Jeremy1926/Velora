#include "pch.h"
#include "Athena/AI/FortAthenaAIEvaluator.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortAthenaAIEvaluator::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIEvaluator"));

    return Class;
}

void UFortAthenaAIEvaluator::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp)
{
    static auto OnBecomeRelevant = Anchor::VirtualFunction<void (*)(UFortAthenaAIEvaluator*, UBehaviorTreeComponent&)>(TEXT("UFortAthenaAIEvaluator::OnBecomeRelevant"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator"), 0x8)
        .Get();

    OnBecomeRelevant(this, OwnerComp);
}

void UFortAthenaAIEvaluator::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp)
{
    static auto OnCeaseRelevant = Anchor::VirtualFunction<void (*)(UFortAthenaAIEvaluator*, UBehaviorTreeComponent&)>(TEXT("UFortAthenaAIEvaluator::OnCeaseRelevant"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator"), 0x10)
        .Get();

    OnCeaseRelevant(this, OwnerComp);
}

void UFortAthenaAIEvaluator::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    static auto Evaluate = Anchor::VirtualFunction<void (*)(UFortAthenaAIEvaluator*, UBehaviorTreeComponent&, uint8, bool)>(TEXT("UFortAthenaAIEvaluator::Evaluate"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator"), 0x0)
        .Get();

    Evaluate(this, OwnerComp, Reason, bOnSearchStart);
}

FSimpleMulticastDelegate& UFortAthenaAIEvaluator::GetOnRequestEvaluation()
{
    static auto OverrideNavigationFilterClass = StaticClass()->FindPropertyByName(FName(TEXT("OverrideNavigationFilterClass")));

    return *(FSimpleMulticastDelegate*)(OverrideNavigationFilterClass->ContainerPtrToValuePtr<UClass*>(this) + 1);
}

uint16 UFortAthenaAIEvaluator::GetExecutionStatusKeyID(UBehaviorTreeComponent& OwnerComp, const FName& KeyName) const
{
    static auto GetExecutionStatusKeyID = Anchor::Function<uint16* (*)(const UFortAthenaAIEvaluator*, uint16*, UBehaviorTreeComponent&, const FName&, bool)>(TEXT("UFortAthenaAIEvaluator::GetExecutionStatusKeyID"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator"), -0x10)
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Get();

    uint16 KeyID = 0xFFFF;

    return *GetExecutionStatusKeyID(this, &KeyID, OwnerComp, KeyName, false);
}

uint16 UFortAthenaAIEvaluator::GetLocationKeyID(UBehaviorTreeComponent& OwnerComp, const FName& KeyName) const
{
    static auto GetLocationKeyID = Anchor::Function<uint16* (*)(const UFortAthenaAIEvaluator*, uint16*, UBehaviorTreeComponent&, const FName&, uint8)>(TEXT("UFortAthenaAIEvaluator::GetLocationKeyID"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIBotEvaluator_Loot"), -0x10)
        .Find("mov byte ptr [rsp+0x20], 0x0")
        .Find("call 0x*")
        .Target()
        .Get();

    uint16 KeyID = 0xFFFF;

    return *GetLocationKeyID(this, &KeyID, OwnerComp, KeyName, 1);
}

void UFortAthenaAIEvaluator::UpdateExecutionStatus(UBlackboardComponent* BlackboardComp, EExecutionStatus ExecutionStatus)
{
    static auto UpdateExecutionStatus = Anchor::VirtualFunction<void (*)(UFortAthenaAIEvaluator*, UBlackboardComponent*, EExecutionStatus)>(TEXT("UFortAthenaAIEvaluator::UpdateExecutionStatus"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator"), 0x20)
        .Get();

    UpdateExecutionStatus(this, BlackboardComp, ExecutionStatus);
}

uint16 UFortAthenaAIEvaluator::GetOwnExecutionStatusKeyID() const
{
    static auto ExecutionStatusKeyID = Anchor::Offset(TEXT("UFortAthenaAIEvaluator::ExecutionStatusKeyID"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator"), -0x10)
        .Find("cmp word ptr [r*+0x*], 0xffff")
        .Disp();

    return *(const uint16*)((const uint8*)this + ExecutionStatusKeyID);
}

EExecutionStatus UFortAthenaAIEvaluator::GetExecutionStatus(const UBlackboardComponent* BlackboardComp, uint16 KeyID)
{
    return KeyID == 0xFFFF ? EExecutionStatus::ExecutionError : (EExecutionStatus)BlackboardComp->GetValue<UBlackboardKeyType_Enum>(KeyID);
}

void UFortAthenaAIEvaluator::SetExecutionStatus(UBlackboardComponent* BlackboardComp, uint16 KeyID, EExecutionStatus ExecutionStatus)
{
    if (KeyID == 0xFFFF)
        return;

    if (ExecutionStatus == EExecutionStatus::ExecutionAllowed && GetExecutionStatus(BlackboardComp, KeyID) == EExecutionStatus::ExecutionPending)
        return;

    BlackboardComp->SetValue<UBlackboardKeyType_Enum>(KeyID, (uint8)ExecutionStatus);
}
