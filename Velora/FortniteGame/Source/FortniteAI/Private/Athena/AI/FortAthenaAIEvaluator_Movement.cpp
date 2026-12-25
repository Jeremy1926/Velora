#include "pch.h"
#include "Athena/AI/FortAthenaAIEvaluator_Movement.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortAthenaAIEvaluator_Movement::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIEvaluator_Movement"));

    return Class;
}

void UFortAthenaAIEvaluator_Movement::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp)
{
    static auto OnBecomeRelevant = Anchor::Function<void (*)(UFortAthenaAIEvaluator_Movement*, UBehaviorTreeComponent&)>(TEXT("UFortAthenaAIEvaluator_Movement::OnBecomeRelevant"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator_Movement"), 0x8)
        .Get();

    OnBecomeRelevant(this, OwnerComp);
}

void UFortAthenaAIEvaluator_Movement::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp)
{
    static auto OnCeaseRelevant = Anchor::Function<void (*)(UFortAthenaAIEvaluator_Movement*, UBehaviorTreeComponent&)>(TEXT("UFortAthenaAIEvaluator_Movement::OnCeaseRelevant"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator_Movement"), 0x10)
        .Get();

    OnCeaseRelevant(this, OwnerComp);
}

void UFortAthenaAIEvaluator_Movement::OnMovementPartialSuccess()
{
    static auto OnMovementPartialSuccess = Anchor::Function<void (*)(UFortAthenaAIEvaluator_Movement*)>(TEXT("UFortAthenaAIEvaluator_Movement::OnMovementPartialSuccess"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator_Movement"), 0x60)
        .Get();

    OnMovementPartialSuccess(this);
}

void UFortAthenaAIEvaluator_Movement::OnAgentOffNavMesh()
{
    static auto OnAgentOffNavMesh = Anchor::Function<void (*)(UFortAthenaAIEvaluator_Movement*)>(TEXT("UFortAthenaAIEvaluator_Movement::OnAgentOffNavMesh"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator_Movement"), 0x70)
        .Get();

    OnAgentOffNavMesh(this);
}

void UFortAthenaAIEvaluator_Movement::OnAgentBlocked()
{
    static auto OnAgentBlocked = Anchor::Function<void (*)(UFortAthenaAIEvaluator_Movement*)>(TEXT("UFortAthenaAIEvaluator_Movement::OnAgentBlocked"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator_Movement"), 0x78)
        .Get();

    OnAgentBlocked(this);
}

void UFortAthenaAIEvaluator_Movement::OnIsolatedIsland()
{
    static auto OnIsolatedIsland = Anchor::Function<void (*)(UFortAthenaAIEvaluator_Movement*)>(TEXT("UFortAthenaAIEvaluator_Movement::OnIsolatedIsland"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator_Movement"), 0x80)
        .Get();

    OnIsolatedIsland(this);
}

UBehaviorTreeComponent* UFortAthenaAIEvaluator_Movement::GetCachedOwnerComp() const
{
    static auto CachedOwnerComp = UFortAthenaAIEvaluator::StaticClass()->FindPropertyByName(FName(TEXT("CachedOwnerComp")));

    return *CachedOwnerComp->ContainerPtrToValuePtr<UBehaviorTreeComponent*>(this);
}
