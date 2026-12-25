#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator.h"
#include "AI/FortAthenaAIBotController.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortAthenaAIBotEvaluator::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotEvaluator"));

    return Class;
}

void UFortAthenaAIBotEvaluator::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    static auto OnInit = Anchor::Function<void (*)(UFortAthenaAIBotEvaluator*, UBehaviorTreeComponent&)>(TEXT("UFortAthenaAIBotEvaluator::OnInit"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIBotEvaluator"), -0x10)
        .Get();

    OnInit(this, OwnerComp);
}

AFortAthenaAIBotController* UFortAthenaAIBotEvaluator::GetCachedBotController() const
{
    static auto CachedBotController = StaticClass()->FindPropertyByName(FName(TEXT("CachedBotController")));

    return *CachedBotController->ContainerPtrToValuePtr<AFortAthenaAIBotController*>(this);
}

UBlackboardComponent* UFortAthenaAIBotEvaluator::GetBotBlackboardComponent() const
{
    static auto Blackboard = AAIController::StaticClass()->FindPropertyByName(FName(TEXT("Blackboard")));

    auto BotController = GetCachedBotController();

    return BotController ? *Blackboard->ContainerPtrToValuePtr<UBlackboardComponent*>(BotController) : nullptr;
}
