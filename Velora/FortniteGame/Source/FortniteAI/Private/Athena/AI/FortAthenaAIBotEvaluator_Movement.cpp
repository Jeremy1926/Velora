#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator_Movement.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortAthenaAIBotEvaluator_Movement::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotEvaluator_Movement"));

    return Class;
}

void UFortAthenaAIBotEvaluator_Movement::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    static auto OnInit = Anchor::Function<void (*)(UFortAthenaAIBotEvaluator_Movement*, UBehaviorTreeComponent&)>(TEXT("UFortAthenaAIBotEvaluator_Movement::OnInit"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIBotEvaluator_Movement"), -0x10)
        .Get();

    OnInit(this, OwnerComp);
}

AFortAthenaAIBotController* UFortAthenaAIBotEvaluator_Movement::GetCachedBotController() const
{
    static auto CachedBotController = StaticClass()->FindPropertyByName(FName(TEXT("CachedBotController")));

    return *CachedBotController->ContainerPtrToValuePtr<AFortAthenaAIBotController*>(this);
}

UAthenaAIServicePlayerBots* UFortAthenaAIBotEvaluator_Movement::GetCachedAIServicePlayerBots() const
{
    static auto CachedAIServicePlayerBots = StaticClass()->FindPropertyByName(FName(TEXT("CachedAIServicePlayerBots")));

    return *CachedAIServicePlayerBots->ContainerPtrToValuePtr<UAthenaAIServicePlayerBots*>(this);
}
