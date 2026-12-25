#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator_AimDownSight.h"
#include "AI/FortAthenaAIBotController.h"
#include "Athena/AI/FortAthenaAIBotAimingDigestedSkillSet.h"
#include "Athena/AI/FortBotTargetHandler.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Bool.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "Engine/World.h"
#include "Math/UnrealMathUtility.h"
#include "Math/Vector.h"
#include "Pawns/FortPlayerPawn.h"
#include "Templates/Casts.h"
#include "Weapons/FortWeapon.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaAIBotEvaluator_AimDownSight::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_AimDownSight"));

    return Class;
}

void UFortAthenaAIBotEvaluator_AimDownSight::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_AimDownSight, OnInit, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_AimDownSight"), -0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!IsA(StaticClass()))
    {
        Original(OwnerComp);
        return;
    }

    UFortAthenaAIBotEvaluator::OnInit(OwnerComp);

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();
    auto& State = GetState();

    if (BlackboardComp && State.WeaponKeyID == 0xFFFF)
        State.WeaponKeyID = BlackboardComp->GetKeyID(GetWeaponKeyName());

    if (State.ThrowableAttacksKeyID == 0xFFFF)
        State.ThrowableAttacksKeyID = GetExecutionStatusKeyID(OwnerComp, GetThrowableAttacksName());

    if (BlackboardComp && State.TargetActorKeyID == 0xFFFF)
        State.TargetActorKeyID = BlackboardComp->GetKeyID(GetTargetActorName());

    if (BlackboardComp && State.UrgentMovementKeyID == 0xFFFF)
        State.UrgentMovementKeyID = BlackboardComp->GetKeyID(GetUrgentMovementName());

    GetCacheAimingDigestedSkillSet() = UFortAthenaAIBotAimingDigestedSkillSet::Get(GetCachedBotController());
}

void UFortAthenaAIBotEvaluator_AimDownSight::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_AimDownSight, OnBecomeRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_AimDownSight"), 0x8)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!IsA(StaticClass()))
    {
        Original(OwnerComp);
        return;
    }

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!BlackboardComp)
        return;

    UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionDenied);
    BlackboardComp->RegisterObserver(GetOwnExecutionStatusKeyID(), this, FOnBlackboardChangeNotification::CreateUObject(this, &UFortAthenaAIBotEvaluator_AimDownSight::OnExecutionStatusChanged));
}

void UFortAthenaAIBotEvaluator_AimDownSight::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_AimDownSight, OnCeaseRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_AimDownSight"), 0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!IsA(StaticClass()))
    {
        Original(OwnerComp);
        return;
    }

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!BlackboardComp)
        return;

    BlackboardComp->UnregisterObserversFrom(this);
    UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionDenied);
}

void UFortAthenaAIBotEvaluator_AimDownSight::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    DETOUR(UFortAthenaAIBotEvaluator_AimDownSight, Evaluate, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_AimDownSight"), 0x0)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!IsA(StaticClass()))
    {
        Original(OwnerComp, Reason, bOnSearchStart);
        return;
    }

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();
    auto BotController = GetCachedBotController();

    if (!(Reason & 2) || !BlackboardComp || !BotController || !GetCacheAimingDigestedSkillSet())
        return;

    if (GetExecutionStatus(BlackboardComp, GetState().ThrowableAttacksKeyID) >= EExecutionStatus::ExecutionAllowed)
        return;

    auto World = BotController->GetWorld();

    if (!World || GetState().NextEvaluationTime > World->GetTimeSeconds())
        return;

    UpdateExecutionStatus(BlackboardComp, ShouldAimDownSight(BlackboardComp) ? EExecutionStatus::ExecutionAllowed : EExecutionStatus::ExecutionDenied);
}

EBlackboardNotificationResult UFortAthenaAIBotEvaluator_AimDownSight::OnExecutionStatusChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID)
{
    auto AimingDigestedSkillSet = GetCacheAimingDigestedSkillSet();
    auto BotController = GetCachedBotController();
    auto World = AimingDigestedSkillSet && BotController ? BotController->GetWorld() : nullptr;

    if (!World)
        return EBlackboardNotificationResult::RemoveObserver;

    if (GetExecutionStatus(&BlackboardComp, GetOwnExecutionStatusKeyID()) == EExecutionStatus::ExecutionSuccess)
        GetState().NextEvaluationTime = World->GetTimeSeconds() + AimingDigestedSkillSet->GetRandomTargetingUpdateInterval();

    return EBlackboardNotificationResult::ContinueObserving;
}

bool UFortAthenaAIBotEvaluator_AimDownSight::ShouldAimDownSight(const UBlackboardComponent* BlackboardComp)
{
    auto BotController = GetCachedBotController();
    auto& State = GetState();

    if (!BotController->IsAggressive())
        return false;

    if (State.UrgentMovementKeyID != 0xFFFF && BlackboardComp->GetValue<UBlackboardKeyType_Bool>(State.UrgentMovementKeyID))
        return false;

    if (!AFortWeapon::IsRangedWeaponType(BotController->GetCurrentWeaponType()))
        return false;

    auto Pawn = BotController->GetPlayerBotPawn();
    auto Weapon = Pawn ? Pawn->GetCurrentWeapon() : nullptr;

    if (!Weapon || Weapon->GetRemainingAmmo() <= 0 || Weapon->GetMagazineAmmoCount() <= 0)
        return false;

    if (GetbSkipTargetChecks())
        return true;

    auto TargetActor = Cast<AActor>(BlackboardComp->GetValue<UBlackboardKeyType_Object>(State.TargetActorKeyID));
    auto TargetInfo = TargetActor ? BotController->GetTargetHandler().FindTargetInfo(TargetActor) : nullptr;

    if (!TargetInfo || TargetInfo->GetPerceptionState() != EPerceptionState::Threat_Seeing)
        return false;

    auto World = BotController->GetWorld();

    if (!World || TargetInfo->GetSightAlpha(World->GetTimeSeconds(), BotController->GetSightRates()) < 0.5f)
        return false;

    auto AimingDigestedSkillSet = GetCacheAimingDigestedSkillSet();
    const float Distance = BotController->EvaluateDistanceToTarget(TargetActor, nullptr, FVector(0.0f, 0.0f, 0.0f));

    if (Distance > AimingDigestedSkillSet->GetMaxAttackRange(Weapon))
        return false;

    return FMath::FRand() <= AimingDigestedSkillSet->GetTargetingActivationProbability(Weapon, Distance);
}

const FName& UFortAthenaAIBotEvaluator_AimDownSight::GetWeaponKeyName() const
{
    static auto WeaponKeyName = StaticClass()->FindPropertyByName(FName(TEXT("WeaponKeyName")));

    return *WeaponKeyName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaAIBotEvaluator_AimDownSight::GetThrowableAttacksName() const
{
    static auto ThrowableAttacksName = StaticClass()->FindPropertyByName(FName(TEXT("ThrowableAttacksName")));

    return *ThrowableAttacksName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaAIBotEvaluator_AimDownSight::GetTargetActorName() const
{
    static auto TargetActorName = StaticClass()->FindPropertyByName(FName(TEXT("TargetActorName")));

    return *TargetActorName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaAIBotEvaluator_AimDownSight::GetUrgentMovementName() const
{
    static auto UrgentMovementName = StaticClass()->FindPropertyByName(FName(TEXT("UrgentMovementName")));

    return *UrgentMovementName->ContainerPtrToValuePtr<FName>(this);
}

bool UFortAthenaAIBotEvaluator_AimDownSight::GetbSkipTargetChecks() const
{
    static auto bSkipTargetChecks = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bSkipTargetChecks")));

    return bSkipTargetChecks->GetPropertyValue_InContainer(this);
}

UFortAthenaAIBotAimingDigestedSkillSet*& UFortAthenaAIBotEvaluator_AimDownSight::GetCacheAimingDigestedSkillSet()
{
    static auto CacheAimingDigestedSkillSet = StaticClass()->FindPropertyByName(FName(TEXT("CacheAimingDigestedSkillSet")));

    return *CacheAimingDigestedSkillSet->ContainerPtrToValuePtr<UFortAthenaAIBotAimingDigestedSkillSet*>(this);
}

FFortAthenaAIBotEvaluator_AimDownSightState& UFortAthenaAIBotEvaluator_AimDownSight::GetState()
{
    return *(FFortAthenaAIBotEvaluator_AimDownSightState*)(&GetCacheAimingDigestedSkillSet() + 1);
}
