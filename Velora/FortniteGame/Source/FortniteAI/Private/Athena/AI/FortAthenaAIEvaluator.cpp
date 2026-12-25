#include "pch.h"
#include "Athena/AI/FortAthenaAIEvaluator.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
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
    static auto OnBecomeRelevant = Anchor::VirtualFunction<void (*)(UFortAthenaAIEvaluator*, UBehaviorTreeComponent&)>(TEXT("UFortAthenaAIEvaluator::OnBecomeRelevant Evaluate"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .Find("jmp [r*+0x*]")
        .Or()
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .Find("mov r10, [r*+0x*]")
        .Get(0x8);

    OnBecomeRelevant(this, OwnerComp);
}

void UFortAthenaAIEvaluator::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp)
{
    static auto OnCeaseRelevant = Anchor::VirtualFunction<void (*)(UFortAthenaAIEvaluator*, UBehaviorTreeComponent&)>(TEXT("UFortAthenaAIEvaluator::OnCeaseRelevant Evaluate"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .Find("jmp [r*+0x*]")
        .Or()
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .Find("mov r10, [r*+0x*]")
        .Get(0x10);

    OnCeaseRelevant(this, OwnerComp);
}

void UFortAthenaAIEvaluator::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    static auto Evaluate = Anchor::VirtualFunction<void (*)(UFortAthenaAIEvaluator*, UBehaviorTreeComponent&, uint8, bool)>(TEXT("UFortAthenaAIEvaluator::Evaluate"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .Find("jmp [r*+0x*]")
        .Or()
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .Find("mov r10, [r*+0x*]")
        .Get();

    Evaluate(this, OwnerComp, Reason, bOnSearchStart);
}

FSimpleMulticastDelegate& UFortAthenaAIEvaluator::GetOnRequestEvaluation()
{
    static auto OverrideNavigationFilterClass = StaticClass()->FindPropertyByName(FName(TEXT("OverrideNavigationFilterClass")));

    return *(FSimpleMulticastDelegate*)(OverrideNavigationFilterClass->ContainerPtrToValuePtr<UClass*>(this) + 1);
}
