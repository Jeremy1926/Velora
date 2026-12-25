#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator_JumpOffBus.h"
#include "AI/FortAthenaAIBotController.h"
#include "Athena/AI/FortAthenaAIBotMovementDigestedSkillSet.h"
#include "Athena/AI/FortControllerComponent_AIJoinAircraftPhase.h"
#include "Athena/FortAthenaAircraft.h"
#include "Athena/FortPlayerStateAthena.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/FortControllerComponent_Aircraft.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"
#include "Math/Rotator.h"
#include "Math/UnrealMathUtility.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"
#include <cfloat>

UClass* UFortAthenaAIBotEvaluator_JumpOffBus::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_JumpOffBus"));

    return Class;
}

void UFortAthenaAIBotEvaluator_JumpOffBus::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_JumpOffBus, OnInit, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_JumpOffBus"), -0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto BotEnableDeterministic = IConsoleManager::Get().FindConsoleVariable(TEXT("Phoebe.BotEnableDeterministic"));

    UFortAthenaAIBotEvaluator::OnInit(OwnerComp);

    if (GetJumpOffBusDestinationKeyID() == 0xFFFF)
        GetJumpOffBusDestinationKeyID() = GetLocationKeyID(OwnerComp, GetJumpOffBusDestinationName());

    auto MovementDigestedSkillSet = UFortAthenaAIBotMovementDigestedSkillSet::Get(GetCachedBotController());

    GetCacheMovementDigestedSkillSet() = MovementDigestedSkillSet;

    if (!MovementDigestedSkillSet)
        return;

    const bool bDeterministic = BotEnableDeterministic && BotEnableDeterministic->GetInt();

    GetTiming().JumpOffAngleCosine = cosf(bDeterministic ? 1.5707964f : MovementDigestedSkillSet->GetRandomJumpOffAngle());
    GetTiming().JumpOffTimeOffset = bDeterministic ? 0.0f : MovementDigestedSkillSet->GetRandomJumpOffTimeOffset();
}

void UFortAthenaAIBotEvaluator_JumpOffBus::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_JumpOffBus, OnBecomeRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_JumpOffBus"), 0x8)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = GetBotBlackboardComponent();

    if (!BlackboardComp)
        return;

    GetJumpOffBusDestination() = FVector(FLT_MAX, FLT_MAX, FLT_MAX);
    GetTiming().JumpOffTime = -1.0f;

    if (CalculateJumpOffDestination())
        BlackboardComp->SetValue<UBlackboardKeyType_Vector>(GetJumpOffBusDestinationKeyID(), GetJumpOffBusDestination().Get());

    UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionDenied);
}

void UFortAthenaAIBotEvaluator_JumpOffBus::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    DETOUR(UFortAthenaAIBotEvaluator_JumpOffBus, Evaluate, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_JumpOffBus"), 0x0)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto CurrentAircraft = UFortControllerComponent_Aircraft::StaticClass()->FindPropertyByName(FName(TEXT("CurrentAircraft")));
    static auto FlightStartRotation = FAircraftFlightInfo::StaticStruct()->FindPropertyByName(FName(TEXT("FlightStartRotation")));
    static auto JumpOffBusBasedOnTime = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.Athena.AI.Bot.JumpOffBusBasedOnTime"));
    static auto EarlyJumpOffOnOrientation = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.Athena.AI.Bot.EarlyJumpOffOnOrientation"));

    auto BotController = GetCachedBotController();
    auto World = BotController ? BotController->GetWorld() : nullptr;
    auto BlackboardComp = OwnerComp.GetBlackboardComponent();
    auto AircraftComponent = World && BlackboardComp ? BotController->FindComponentByClass<UFortControllerComponent_Aircraft>() : nullptr;

    if (!AircraftComponent || !(Reason & 2) || !CanJumpFromAircraft(AircraftComponent))
        return;

    const FVector Destination = GetJumpOffBusDestination().Get();

    if (Destination.X == FLT_MAX && Destination.Y == FLT_MAX && Destination.Z == FLT_MAX)
    {
        if (!CalculateJumpOffDestination())
            return;

        BlackboardComp->SetValue<UBlackboardKeyType_Vector>(GetJumpOffBusDestinationKeyID(), GetJumpOffBusDestination().Get());
    }

    if (!Cast<AFortPlayerStateAthena>(BotController->GetPlayerState()))
        return;

    auto Aircraft = Cast<AFortAthenaAircraft>(*CurrentAircraft->ContainerPtrToValuePtr<AActor*>(AircraftComponent));

    if (!Aircraft)
        return;

    if (JumpOffBusBasedOnTime && !JumpOffBusBasedOnTime->GetInt())
    {
        if (!IsFacingJumpOffDestination(Aircraft, FlightStartRotation->ContainerPtrToValuePtr<TGameValue<FRotator>>(&Aircraft->GetFlightInfo())->Get().Vector()))
            JumpOffBus();

        return;
    }

    if (GetTiming().JumpOffTime < 0.0f)
    {
        GetTiming().JumpOffTime = CalculateJumpOffTime(Aircraft);
        return;
    }

    if (GetTiming().JumpOffTime <= World->GetTimeSeconds())
        JumpOffBus();
    else if ((!EarlyJumpOffOnOrientation || EarlyJumpOffOnOrientation->GetInt()) && !IsFacingJumpOffDestination(Aircraft, Aircraft->GetActorRotation().Vector()))
        JumpOffBus();
}

bool UFortAthenaAIBotEvaluator_JumpOffBus::CalculateJumpOffDestination()
{
    static auto GetAIServicePlayerBots = Anchor::Function<UObject* (*)(UWorld*, bool, bool)>(TEXT("UAthenaAIServicePlayerBots::Get"))
        .Exec(TEXT("/Script/FortniteAI.AthenaAIBlueprintLibrary:GetAIServicePlayerBots"))
        .Find("xor edx, edx; mov r8b, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();
    static auto GetSquadLeader = Anchor::Function<AFortAthenaAIBotController* (*)(AFortAthenaAIBotController*)>(TEXT("AFortAthenaAIBotController::GetSquadLeader"))
        .Native(TEXT("/Script/FortniteAI.FortAthenaAIBotController:IsSquadLeader"))
        .Get();
    static auto SetLocationMarker = Anchor::Function<void (*)(AFortAthenaAIBotController*, const TGameValue<FVector>&)>(TEXT("AFortAthenaAIBotController::SetLocationMarker"))
        .String(TEXT("AFortAthenaAIBotController::SetLocationMarker trying to set a marker an Invalid Location - can cause NaN calculation, not setting the value."))
        .Start()
        .Get();

    auto BotController = GetCachedBotController();

    if (!BotController || !GetAIServicePlayerBots(BotController->GetWorld(), false, true))
        return false;

    auto JoinAircraftPhase = BotController->FindComponentByClass<UFortControllerComponent_AIJoinAircraftPhase>();
    FVector LandingLocation;

    if (!JoinAircraftPhase || !JoinAircraftPhase->GetLandingLocation(LandingLocation))
        return false;

    GetJumpOffBusDestination() = LandingLocation;

    if (GetSquadLeader(BotController) == BotController)
        SetLocationMarker(BotController, GetJumpOffBusDestination());

    return true;
}

float UFortAthenaAIBotEvaluator_JumpOffBus::CalculateJumpOffTime(AFortAthenaAircraft* Aircraft)
{
    static auto FlightStartLocation = FAircraftFlightInfo::StaticStruct()->FindPropertyByName(FName(TEXT("FlightStartLocation")));
    static auto FlightStartRotation = FAircraftFlightInfo::StaticStruct()->FindPropertyByName(FName(TEXT("FlightStartRotation")));
    static auto FlightSpeed = FAircraftFlightInfo::StaticStruct()->FindPropertyByName(FName(TEXT("FlightSpeed")));
    static auto TimeTillDropStart = FAircraftFlightInfo::StaticStruct()->FindPropertyByName(FName(TEXT("TimeTillDropStart")));
    static auto TimeTillDropEnd = FAircraftFlightInfo::StaticStruct()->FindPropertyByName(FName(TEXT("TimeTillDropEnd")));
    static auto DropStartTimeProperty = AFortAthenaAircraft::StaticClass()->FindPropertyByName(FName(TEXT("DropStartTime")));
    static auto DropEndTimeProperty = AFortAthenaAircraft::StaticClass()->FindPropertyByName(FName(TEXT("DropEndTime")));

    auto FlightInfo = &Aircraft->GetFlightInfo();
    const FVector FlightStart = FlightStartLocation->ContainerPtrToValuePtr<TGameValue<FVector>>(FlightInfo)->Get();
    const FVector Direction = FlightStartRotation->ContainerPtrToValuePtr<TGameValue<FRotator>>(FlightInfo)->Get().Vector();
    const float Speed = *FlightSpeed->ContainerPtrToValuePtr<float>(FlightInfo);
    const FVector DropStart = FlightStart + Direction * Speed * *TimeTillDropStart->ContainerPtrToValuePtr<float>(FlightInfo);
    const FVector DropEnd = FlightStart + Direction * Speed * *TimeTillDropEnd->ContainerPtrToValuePtr<float>(FlightInfo);
    const float DropLength = (DropEnd - DropStart).Size();
    const float DropStartTime = *DropStartTimeProperty->ContainerPtrToValuePtr<float>(Aircraft);
    const float DropEndTime = *DropEndTimeProperty->ContainerPtrToValuePtr<float>(Aircraft);
    const float Alpha = DropLength > 0.0f ? (Direction * ((GetJumpOffBusDestination().Get() - DropStart) | Direction)).Size() / DropLength : 0.0f;

    return FMath::Max(FMath::Min((DropEndTime - DropStartTime) * Alpha + DropStartTime + GetTiming().JumpOffTimeOffset, DropEndTime), DropStartTime);
}

bool UFortAthenaAIBotEvaluator_JumpOffBus::IsFacingJumpOffDestination(AFortAthenaAircraft* Aircraft, const FVector& Direction)
{
    return GetTiming().JumpOffAngleCosine < (Direction | (GetJumpOffBusDestination().Get() - Aircraft->GetActorLocation()).GetSafeNormal());
}

void UFortAthenaAIBotEvaluator_JumpOffBus::JumpOffBus()
{
    auto BlackboardComp = GetBotBlackboardComponent();

    if (BlackboardComp && GetExecutionStatus(BlackboardComp, GetOwnExecutionStatusKeyID()) != EExecutionStatus::ExecutionSuccess)
        UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionAllowed);
}

bool UFortAthenaAIBotEvaluator_JumpOffBus::CanJumpFromAircraft(UFortControllerComponent_Aircraft* AircraftComponent)
{
    static auto CanJumpFromAircraft = Anchor::Function<bool (*)(UFortControllerComponent_Aircraft*)>(TEXT("UFortControllerComponent_Aircraft::CanJumpFromAircraft"))
        .Native(TEXT("/Script/FortniteAI.FortControllerComponent_AIJoinAircraftPhase:OnEnterAircraft"))
        .Find("mov rcx, r*; mov rdx, rsi; call 0x*; mov rcx, rbx; call 0x*; test al, al")
        .Find("mov rcx, rbx; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteAI.FortControllerComponent_AIJoinAircraftPhase:OnEnterAircraft"))
        .Find("mov rcx, r*; mov rdx, rsi; call 0x*; mov rcx, rbx; call 0x*; test al, al")
        .Find("mov rcx, rbx; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Get();

    return CanJumpFromAircraft(AircraftComponent);
}

const FName& UFortAthenaAIBotEvaluator_JumpOffBus::GetJumpOffBusDestinationName() const
{
    static auto JumpOffBusDestinationName = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffBusDestinationName")));

    return *JumpOffBusDestinationName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaAIBotEvaluator_JumpOffBus::GetJumpOffBusDestinationKeyID()
{
    static auto JumpOffBusDestinationName = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffBusDestinationName")));

    return *(uint16*)((uint8*)JumpOffBusDestinationName->ContainerPtrToValuePtr<void>(this) + JumpOffBusDestinationName->GetSize());
}

TGameValue<FVector>& UFortAthenaAIBotEvaluator_JumpOffBus::GetJumpOffBusDestination()
{
    return *((TGameValue<FVector>*)&GetCacheMovementDigestedSkillSet() - 1);
}

UFortAthenaAIBotMovementDigestedSkillSet*& UFortAthenaAIBotEvaluator_JumpOffBus::GetCacheMovementDigestedSkillSet()
{
    static auto CacheMovementDigestedSkillSet = StaticClass()->FindPropertyByName(FName(TEXT("CacheMovementDigestedSkillSet")));

    return *CacheMovementDigestedSkillSet->ContainerPtrToValuePtr<UFortAthenaAIBotMovementDigestedSkillSet*>(this);
}

FFortAthenaAIBotEvaluator_JumpOffBusTiming& UFortAthenaAIBotEvaluator_JumpOffBus::GetTiming()
{
    return *(FFortAthenaAIBotEvaluator_JumpOffBusTiming*)(&GetCacheMovementDigestedSkillSet() + 1);
}
