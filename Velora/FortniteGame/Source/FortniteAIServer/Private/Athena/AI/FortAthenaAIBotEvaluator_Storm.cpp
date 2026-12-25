#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator_Storm.h"
#include "AI/FortAthenaAIBotController.h"
#include "Athena/AI/AthenaAIServicePlayerBots.h"
#include "Athena/FortGameModeAthena.h"
#include "Athena/FortGameStateAthena.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "Athena/FortSafeZoneIndicator.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Engine/World.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"
#include <cfloat>

UClass* UFortAthenaAIBotEvaluator_Storm::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_Storm"));

    return Class;
}

void UFortAthenaAIBotEvaluator_Storm::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnInit, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), -0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    UFortAthenaAIBotEvaluator_Movement::OnInit(OwnerComp);

    GetCachedBTComp() = &OwnerComp;

    if (GetStormDestinationKeyID() == 0xFFFF)
        GetStormDestinationKeyID() = GetLocationKeyID(OwnerComp, GetStormDestinationName());

    GetSafezoneStateChangedHandle() = AFortSafeZoneIndicator::GetOnSafeZoneStateChanged().AddUObject(this, &UFortAthenaAIBotEvaluator_Storm::OnSafezoneStateChanged);

    GetCacheAthenaGameMode() = Cast<AFortGameModeAthena>(GetWorld()->GetAuthGameMode());
}

void UFortAthenaAIBotEvaluator_Storm::OnDeinit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnDeinit, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), -0x8)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (GetSafezoneStateChangedHandle().IsValid())
    {
        AFortSafeZoneIndicator::GetOnSafeZoneStateChanged().RemoveAll(this);
        GetSafezoneStateChangedHandle().Reset();
    }
}

void UFortAthenaAIBotEvaluator_Storm::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, Evaluate, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x0)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if ((Reason & 1) || bOnSearchStart)
        EvaluateEscapeStorm(false);
}

void UFortAthenaAIBotEvaluator_Storm::OnPathNotFound()
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnPathNotFound, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x40)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    EvaluateEscapeStorm(true);
}

void UFortAthenaAIBotEvaluator_Storm::OnFalling()
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnFalling, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x0)
        .Is("ret*")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x48)
        .Optional()
        .InChildVTables(StaticClass()));

    EvaluateEscapeStorm(true);
}

void UFortAthenaAIBotEvaluator_Storm::OnOffPath()
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnOffPath, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x0)
        .Is("ret*")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x50)
        .Optional()
        .InChildVTables(StaticClass()));

    EvaluateEscapeStorm(true);
}

void UFortAthenaAIBotEvaluator_Storm::OnMovementSuccess()
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnMovementSuccess, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x58)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    UpdateExecutionStatus(GetCachedOwnerComp()->GetBlackboardComponent(), EExecutionStatus::ExecutionSuccess);
    EvaluateEscapeStorm(true);
}

void UFortAthenaAIBotEvaluator_Storm::OnGoalOffNavMesh()
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnGoalOffNavMesh, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x68)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    EvaluateEscapeStorm(true);
}

void UFortAthenaAIBotEvaluator_Storm::OnAgentOffNavMesh()
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnAgentOffNavMesh, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x70)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    UFortAthenaAIBotEvaluator_Movement::OnAgentOffNavMesh();
}

void UFortAthenaAIBotEvaluator_Storm::OnAgentBlocked()
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnAgentBlocked, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x78)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    UFortAthenaAIBotEvaluator_Movement::OnAgentBlocked();
}

void UFortAthenaAIBotEvaluator_Storm::OnIsolatedIsland()
{
    DETOUR(UFortAthenaAIBotEvaluator_Storm, OnIsolatedIsland, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x80)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    UFortAthenaAIBotEvaluator_Movement::OnIsolatedIsland();
}

void UFortAthenaAIBotEvaluator_Storm::OnSafezoneStateChanged(EFortSafeZoneState NewState)
{
    auto BotController = GetCachedBotController();

    if (GetCachedBTComp() && BotController && BotController->GetReachLocationValidationMode() == EReachLocationValidationMode::Storm)
        EvaluateEscapeStorm(false);
}

void UFortAthenaAIBotEvaluator_Storm::EvaluateEscapeStorm(bool bForceEvaluation)
{
    auto BotController = GetCachedBotController();
    auto OwnerComp = GetCachedOwnerComp();
    auto BlackboardComp = OwnerComp ? OwnerComp->GetBlackboardComponent() : nullptr;

    if (!BotController || !GetCacheAthenaGameMode() || !BlackboardComp)
        return;

    auto Pawn = Cast<AFortPlayerPawnAthena>(BotController->GetPawn());
    auto AIServicePlayerBots = GetCachedAIServicePlayerBots();

    if (!Pawn || !AIServicePlayerBots)
        return;

    if (!ShouldEscapeStorm())
    {
        UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionDenied);
        return;
    }

    auto& State = GetState();
    const bool bIsExecuting = GetExecutionStatus(BlackboardComp, GetOwnExecutionStatusKeyID()) > EExecutionStatus::ExecutionSuccess;
    const int32 SafeZonePhase = GetSafeZonePhaseIndex();

    if (!bForceEvaluation && bIsExecuting && State.SafeZonePhase == SafeZonePhase)
        return;

    State.SafeZonePhase = SafeZonePhase;

    const FVector Destination = AIServicePlayerBots->GetSafeZoneLocation(Pawn->GetActorLocation(), BotController);

    if (Destination.X == FLT_MAX && Destination.Y == FLT_MAX && Destination.Z == FLT_MAX)
    {
        UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionDenied);
        return;
    }

    State.StormDestination = Destination;

    if (GetStormDestinationKeyID() != 0xFFFF)
        BlackboardComp->SetValue<UBlackboardKeyType_Vector>(GetStormDestinationKeyID(), Destination);

    UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionAllowed);
}

bool UFortAthenaAIBotEvaluator_Storm::ShouldEscapeStorm()
{
    static auto ShouldEscapeStorm = Anchor::Function<bool (*)(UFortAthenaAIBotEvaluator_Storm*)>(TEXT("UFortAthenaAIBotEvaluator_Storm::ShouldEscapeStorm"))
        .String("Trying to evaluate if bot should escape storm, but BotController reach location validation mode is not set to storm! (Controller=%ls Pawn=%ls Bot Name=%ls)")
        .Start()
        .Get();

    return ShouldEscapeStorm(this);
}

int32 UFortAthenaAIBotEvaluator_Storm::GetSafeZonePhaseIndex() const
{
    static auto GetSafeZonePhaseIndex = Anchor::Function<int32 (*)(const UObject*, int32)>(TEXT("UFortAthenaAIBotEvaluator_Storm::GetSafeZonePhaseIndex"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x48)
        .Is("jmp 0x*")
        .Target()
        .Find("xor edx, edx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x48)
        .Find("jmp [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x0)
        .Find("xor edx, edx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetSafeZonePhaseIndex(this, 0);
}

const FName& UFortAthenaAIBotEvaluator_Storm::GetStormDestinationName() const
{
    static auto StormDestinationName = StaticClass()->FindPropertyByName(FName(TEXT("StormDestinationName")));

    return *StormDestinationName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaAIBotEvaluator_Storm::GetStormDestinationKeyID()
{
    static auto StormDestinationName = StaticClass()->FindPropertyByName(FName(TEXT("StormDestinationName")));

    return *(uint16*)((uint8*)StormDestinationName->ContainerPtrToValuePtr<void>(this) + StormDestinationName->GetSize());
}

FDelegateHandle& UFortAthenaAIBotEvaluator_Storm::GetSafezoneStateChangedHandle()
{
    return *((FDelegateHandle*)&GetCacheAthenaGameMode() - 1);
}

AFortGameModeAthena*& UFortAthenaAIBotEvaluator_Storm::GetCacheAthenaGameMode()
{
    static auto CacheAthenaGameMode = StaticClass()->FindPropertyByName(FName(TEXT("CacheAthenaGameMode")));

    return *CacheAthenaGameMode->ContainerPtrToValuePtr<AFortGameModeAthena*>(this);
}

UBehaviorTreeComponent*& UFortAthenaAIBotEvaluator_Storm::GetCachedBTComp()
{
    static auto CachedBTComp = StaticClass()->FindPropertyByName(FName(TEXT("CachedBTComp")));

    return *CachedBTComp->ContainerPtrToValuePtr<UBehaviorTreeComponent*>(this);
}

FFortAthenaAIBotEvaluator_StormState& UFortAthenaAIBotEvaluator_Storm::GetState()
{
    return *(FFortAthenaAIBotEvaluator_StormState*)(&GetCachedBTComp() + 1);
}
