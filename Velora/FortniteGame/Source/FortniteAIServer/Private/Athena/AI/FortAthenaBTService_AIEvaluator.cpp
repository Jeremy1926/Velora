#include "pch.h"
#include "Athena/AI/FortAthenaBTService_AIEvaluator.h"
#include "Athena/AI/FortAthenaAIEvaluator.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaBTService_AIEvaluator::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaBTService_AIEvaluator"));

    return Class;
}

void UFortAthenaBTService_AIEvaluator::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_AIEvaluator, OnBecomeRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), -0x28)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto Memory = (FFortAthenaBTService_AIEvaluatorMemory*)NodeMemory;

    if (Memory && !Memory->bIsRelevant)
        Memory->bIsRelevant = true;

    if (auto Evaluator = GetOrCreateEvaluator(OwnerComp, NodeMemory))
    {
        Evaluator->GetOnRequestEvaluation().AddUObject(this, &UFortAthenaBTService_AIEvaluator::OnEvaluationRequested, TWeakObjectPtr<UBehaviorTreeComponent>(&OwnerComp));
        Evaluator->OnBecomeRelevant(OwnerComp);
    }
}

void UFortAthenaBTService_AIEvaluator::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_AIEvaluator, OnCeaseRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), -0x20)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto Memory = (FFortAthenaBTService_AIEvaluatorMemory*)NodeMemory;

    if (auto Evaluator = Memory ? Memory->Evaluator.Get() : nullptr)
    {
        Evaluator->GetOnRequestEvaluation().RemoveAll(this);
        Evaluator->OnCeaseRelevant(OwnerComp);
    }

    if (Memory && Memory->bIsRelevant)
    {
        Memory->bIsRelevant = false;
        Memory->Evaluator = nullptr;
    }
}

void UFortAthenaBTService_AIEvaluator::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    DETOUR(UFortAthenaBTService_AIEvaluator, TickNode, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), -0x18)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    ScheduleNextTick(OwnerComp, NodeMemory);

    auto Memory = (FFortAthenaBTService_AIEvaluatorMemory*)NodeMemory;
    auto Evaluator = Memory ? Memory->Evaluator.Get() : nullptr;

    if (Evaluator && Memory->bIsRelevant)
        Evaluator->Evaluate(OwnerComp, 3, false);
}

void UFortAthenaBTService_AIEvaluator::OnSearchStart(FBehaviorTreeSearchData& SearchData)
{
    DETOUR(UFortAthenaBTService_AIEvaluator, OnSearchStart, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), -0x8)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    EvaluateOnSearchStart(SearchData, SearchData.OwnerComp.GetNodeMemory(this, SearchData.OwnerComp.GetActiveInstanceIdx()));
}

void UFortAthenaBTService_AIEvaluator::OnEvaluationRequested(TWeakObjectPtr<UBehaviorTreeComponent> OwnerComp)
{
    auto BehaviorComp = OwnerComp.Get();

    if (!BehaviorComp)
        return;

    if (auto NodeMemory = BehaviorComp->GetNodeMemory(this, BehaviorComp->FindInstanceContainingNode(this)))
        SetNextTickTime(NodeMemory, 0.0f);
}

void UFortAthenaBTService_AIEvaluator::EvaluateOnSearchStart(FBehaviorTreeSearchData& SearchData, uint8* NodeMemory)
{
    static auto EvaluateOnSearchStart = Anchor::VirtualFunction<void (*)(UFortAthenaBTService_AIEvaluator*, FBehaviorTreeSearchData&, uint8*)>(TEXT("UFortAthenaBTService_AIEvaluator::EvaluateOnSearchStart"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .Get();

    EvaluateOnSearchStart(this, SearchData, NodeMemory);
}

UFortAthenaAIEvaluator* UFortAthenaBTService_AIEvaluator::GetOrCreateEvaluator(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    static auto GetOrCreateEvaluator = Anchor::Function<UFortAthenaAIEvaluator* (*)(UFortAthenaBTService_AIEvaluator*, UBehaviorTreeComponent&, uint8*)>(TEXT("UFortAthenaBTService_AIEvaluator::GetOrCreateEvaluator"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .Find("call 0x*; test rax, rax")
        .Target()
        .Get();

    return GetOrCreateEvaluator(this, OwnerComp, NodeMemory);
}
