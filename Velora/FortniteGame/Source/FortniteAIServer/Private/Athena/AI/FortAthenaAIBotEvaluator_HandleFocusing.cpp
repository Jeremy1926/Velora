#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator_HandleFocusing.h"
#include "AI/FortAthenaAIBotController.h"
#include "Athena/AI/FortAthenaAIBotAimingDigestedSkillSet.h"
#include "Athena/AI/FortAthenaAIBotAttackingDigestedSkillSet.h"
#include "Athena/AI/FortAthenaAIBotMovementDigestedSkillSet.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/ValueOrBBKey.h"
#include "Math/UnrealMathUtility.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"
#include <cfloat>

UClass* UFortAthenaAIBotEvaluator_HandleFocusing::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_HandleFocusing"));

    return Class;
}

void UFortAthenaAIBotEvaluator_HandleFocusing::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_HandleFocusing, OnInit, Anchor::Hook()
        .If(StaticClass() && GetNativeUpdateFocus())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_HandleFocusing"), -0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto CacheAttackingDigestedSkillSet = StaticClass()->FindPropertyByName(FName(TEXT("CacheAttackingDigestedSkillSet")));

    UFortAthenaAIBotEvaluator::OnInit(OwnerComp);

    auto& KeyIDs = GetKeyIDs();

    InitKeyID(OwnerComp, KeyIDs.TargetActorKeyID, TEXT("TargetActorName"), UBlackboardKeyType_Object::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.InteractActorKeyID, TEXT("InteractActorName"), UBlackboardKeyType_Object::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.InterlocutorKeyID, TEXT("InterlocutorName"), UBlackboardKeyType_Object::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.TargetLocationKeyID, TEXT("TargetLocationName"), UBlackboardKeyType_Vector::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.FocusActorKeyID, TEXT("FocusActorName"), UBlackboardKeyType_Object::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.FocalPointKeyID, TEXT("FocalPointName"), UBlackboardKeyType_Vector::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.WeaponFireKeyID, TEXT("WeaponFireName"), UBlackboardKeyType_Enum::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.RangeAttackIsReadyToFireKeyID, TEXT("RangeAttackIsReadyToFireName"), UBlackboardKeyType_Bool::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.WeaponTriggerMeleeKeyID, TEXT("WeaponTriggerMeleeName"), UBlackboardKeyType_Enum::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.LastKnownPositionKeyID, TEXT("LastKnownPositionName"), UBlackboardKeyType_Vector::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.TacticalSprintExecutionStatusKeyID, TEXT("TacticalSprintExecutionStatusName"), UBlackboardKeyType_Enum::StaticClass());
    InitKeyID(OwnerComp, KeyIDs.BlockStopFocusingWhenActorWithinDistKeyID, TEXT("BlockStopFocusingWhenActorWithinDistName"), UBlackboardKeyType_Object::StaticClass());

    GetCacheAimingDigestedSkillSet() = UFortAthenaAIBotAimingDigestedSkillSet::Get(GetCachedBotController());
    GetCacheMovementDigestedSkillSet() = UFortAthenaAIBotMovementDigestedSkillSet::Get(GetCachedBotController());

    if (CacheAttackingDigestedSkillSet)
        *CacheAttackingDigestedSkillSet->ContainerPtrToValuePtr<UFortAthenaAIBotAttackingDigestedSkillSet*>(this) = UFortAthenaAIBotAttackingDigestedSkillSet::Get(GetCachedBotController());
}

void UFortAthenaAIBotEvaluator_HandleFocusing::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_HandleFocusing, OnBecomeRelevant, Anchor::Hook()
        .If(StaticClass() && GetNativeUpdateFocus())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_HandleFocusing"), 0x8)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bResumeFocusWhileSliding = StaticClass()->FindPropertyByName(FName(TEXT("bResumeFocusWhileSliding")));

    auto& KeyIDs = GetKeyIDs();
    auto& Focus = GetFocus();
    auto& Moving = GetMoving();
    auto MovementDigestedSkillSet = GetCacheMovementDigestedSkillSet();

    if (auto BlackboardComp = OwnerComp.GetBlackboardComponent())
    {
        const auto OnKeyChanged = FOnBlackboardChangeNotification::CreateUObject(this, &UFortAthenaAIBotEvaluator_HandleFocusing::OnBlackboardKeyChanged);

        BlackboardComp->RegisterObserver(KeyIDs.TargetActorKeyID, this, OnKeyChanged);
        BlackboardComp->RegisterObserver(KeyIDs.InteractActorKeyID, this, OnKeyChanged);

        if (KeyIDs.InterlocutorKeyID != 0xFFFF)
            BlackboardComp->RegisterObserver(KeyIDs.InterlocutorKeyID, this, OnKeyChanged);

        BlackboardComp->RegisterObserver(KeyIDs.WeaponFireKeyID, this, OnKeyChanged);
        BlackboardComp->RegisterObserver(KeyIDs.WeaponTriggerMeleeKeyID, this, OnKeyChanged);
        BlackboardComp->RegisterObserver(KeyIDs.TacticalSprintExecutionStatusKeyID, this, FOnBlackboardChangeNotification::CreateUObject(this, &UFortAthenaAIBotEvaluator_HandleFocusing::OnTacticalSprintExecutionStatusChanged));

        Focus.bIsTacticalSprinting = (EExecutionStatus)BlackboardComp->GetValue<UBlackboardKeyType_Enum>(KeyIDs.TacticalSprintExecutionStatusKeyID) == EExecutionStatus::ExecutionPending;
    }

    Focus.LookAtEndTime = 0.0f;
    Focus.LookAtDelayEndTime = 0.0f;
    Moving.bIsFocusStopped = false;
    Moving.bCanResumeFocusWhileSliding = bResumeFocusWhileSliding->ContainerPtrToValuePtr<FValueOrBBKey_Bool>(this)->GetValue(OwnerComp) && MovementDigestedSkillSet && FMath::FRand() < MovementDigestedSkillSet->GetSlidingAllowResumeFocusOnTargetTriggerChance();

    UpdateFocus(OwnerComp);
}

void UFortAthenaAIBotEvaluator_HandleFocusing::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_HandleFocusing, OnCeaseRelevant, Anchor::Hook()
        .If(StaticClass() && GetNativeUpdateFocus())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_HandleFocusing"), 0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!BlackboardComp)
        return;

    BlackboardComp->UnregisterObserversFrom(this);
    SetFocus(BlackboardComp, nullptr, FVector(FLT_MAX, FLT_MAX, FLT_MAX));

    GetThreat().LastTargetedThreat = nullptr;
    GetThreat().IgnoreThreatStartTime = 0.0f;
}

void UFortAthenaAIBotEvaluator_HandleFocusing::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    DETOUR(UFortAthenaAIBotEvaluator_HandleFocusing, Evaluate, Anchor::Hook()
        .If(StaticClass() && GetNativeUpdateFocus())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_HandleFocusing"), 0x0)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (Reason & 2)
        UpdateFocus(OwnerComp);
}

EBlackboardNotificationResult UFortAthenaAIBotEvaluator_HandleFocusing::OnBlackboardKeyChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID)
{
    if (auto OwnerComp = GetCachedOwnerComp())
        UpdateFocus(*OwnerComp);

    return EBlackboardNotificationResult::ContinueObserving;
}

EBlackboardNotificationResult UFortAthenaAIBotEvaluator_HandleFocusing::OnTacticalSprintExecutionStatusChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID)
{
    static auto BehaviorTreeComponentClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BehaviorTreeComponent"));
    static auto BrainComponent = AAIController::StaticClass()->FindPropertyByName(FName(TEXT("BrainComponent")));

    auto BotController = GetCachedBotController();
    auto BrainComp = BotController ? *BrainComponent->ContainerPtrToValuePtr<UObject*>(BotController) : nullptr;

    if (!BrainComp || !BrainComp->IsA(BehaviorTreeComponentClass))
        return EBlackboardNotificationResult::ContinueObserving;

    auto& Focus = GetFocus();
    const bool bWasTacticalSprinting = Focus.bIsTacticalSprinting;
    auto OwnerComp = GetCachedOwnerComp();

    Focus.bIsTacticalSprinting = (EExecutionStatus)BlackboardComp.GetValue<UBlackboardKeyType_Enum>(ChangedKeyID) == EExecutionStatus::ExecutionPending;

    if (OwnerComp && bWasTacticalSprinting != Focus.bIsTacticalSprinting)
        UpdateFocus(*OwnerComp);

    return EBlackboardNotificationResult::ContinueObserving;
}

UFortAthenaAIBotEvaluator_HandleFocusing::FUpdateFocus UFortAthenaAIBotEvaluator_HandleFocusing::GetNativeUpdateFocus()
{
    static auto NativeUpdateFocus = Anchor::Function<FUpdateFocus>(TEXT("UFortAthenaAIBotEvaluator_HandleFocusing::UpdateFocus"))
        .Native(TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_HandleFocusing:OnDamageReceived"))
        .Find("pop *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Optional()
        .Get();

    return NativeUpdateFocus;
}

void UFortAthenaAIBotEvaluator_HandleFocusing::UpdateFocus(UBehaviorTreeComponent& OwnerComp)
{
    if (auto NativeUpdateFocus = GetNativeUpdateFocus())
        NativeUpdateFocus(this, OwnerComp);
}

void UFortAthenaAIBotEvaluator_HandleFocusing::SetFocus(UBlackboardComponent* BlackboardComp, AActor* FocusActor, const FVector& FocalPoint)
{
    auto& KeyIDs = GetKeyIDs();
    auto& Focus = GetFocus();

    Focus.FocusActor = FocusActor;
    Focus.FocalPoint = FocalPoint;

    if (KeyIDs.FocusActorKeyID != 0xFFFF)
        BlackboardComp->SetValue<UBlackboardKeyType_Object>(KeyIDs.FocusActorKeyID, FocusActor);

    if (KeyIDs.FocalPointKeyID != 0xFFFF)
        BlackboardComp->SetValue<UBlackboardKeyType_Vector>(KeyIDs.FocalPointKeyID, FocalPoint);
}

void UFortAthenaAIBotEvaluator_HandleFocusing::InitKeyID(UBehaviorTreeComponent& OwnerComp, uint16& KeyID, const TCHAR* KeyNamePropertyName, const UClass* KeyType)
{
    auto KeyName = StaticClass()->FindPropertyByName(FName(KeyNamePropertyName));
    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!KeyName || !BlackboardComp || KeyID != 0xFFFF)
        return;

    const uint16 FoundKeyID = BlackboardComp->GetKeyID(*KeyName->ContainerPtrToValuePtr<FName>(this));

    if (FoundKeyID != 0xFFFF && BlackboardComp->GetKeyType(FoundKeyID) == KeyType)
        KeyID = FoundKeyID;
}

UBehaviorTreeComponent* UFortAthenaAIBotEvaluator_HandleFocusing::GetCachedOwnerComp() const
{
    static auto CachedOwnerComp = UFortAthenaAIEvaluator::StaticClass()->FindPropertyByName(FName(TEXT("CachedOwnerComp")));

    return *CachedOwnerComp->ContainerPtrToValuePtr<UBehaviorTreeComponent*>(this);
}

FFortAthenaAIBotEvaluator_HandleFocusingKeyIDs& UFortAthenaAIBotEvaluator_HandleFocusing::GetKeyIDs()
{
    static auto TacticalSprintExecutionStatusName = StaticClass()->FindPropertyByName(FName(TEXT("TacticalSprintExecutionStatusName")));

    return *(FFortAthenaAIBotEvaluator_HandleFocusingKeyIDs*)((uint8*)TacticalSprintExecutionStatusName->ContainerPtrToValuePtr<void>(this) + TacticalSprintExecutionStatusName->GetSize());
}

FFortAthenaAIBotEvaluator_HandleFocusingThreat& UFortAthenaAIBotEvaluator_HandleFocusing::GetThreat()
{
    static auto LastTargetedThreat = StaticClass()->FindPropertyByName(FName(TEXT("LastTargetedThreat")));

    return *LastTargetedThreat->ContainerPtrToValuePtr<FFortAthenaAIBotEvaluator_HandleFocusingThreat>(this);
}

FFortAthenaAIBotEvaluator_HandleFocusingFocus& UFortAthenaAIBotEvaluator_HandleFocusing::GetFocus()
{
    static auto FocusActor = StaticClass()->FindPropertyByName(FName(TEXT("FocusActor")));

    return *FocusActor->ContainerPtrToValuePtr<FFortAthenaAIBotEvaluator_HandleFocusingFocus>(this);
}

FFortAthenaAIBotEvaluator_HandleFocusingMoving& UFortAthenaAIBotEvaluator_HandleFocusing::GetMoving()
{
    static auto bIsFocusStopped = Anchor::Offset(TEXT("UFortAthenaAIBotEvaluator_HandleFocusing::bIsFocusStopped"))
        .Native(TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_HandleFocusing:OnDamageReceived"))
        .Find("pop *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("cmp [r*+0x*], al")
        .Optional()
        .Disp();

    return *(FFortAthenaAIBotEvaluator_HandleFocusingMoving*)(bIsFocusStopped ? (uint8*)this + bIsFocusStopped : (uint8*)(&GetFocus().bIsTacticalSprinting + 1));
}

UFortAthenaAIBotAimingDigestedSkillSet*& UFortAthenaAIBotEvaluator_HandleFocusing::GetCacheAimingDigestedSkillSet()
{
    static auto CacheAimingDigestedSkillSet = StaticClass()->FindPropertyByName(FName(TEXT("CacheAimingDigestedSkillSet")));

    return *CacheAimingDigestedSkillSet->ContainerPtrToValuePtr<UFortAthenaAIBotAimingDigestedSkillSet*>(this);
}

UFortAthenaAIBotMovementDigestedSkillSet*& UFortAthenaAIBotEvaluator_HandleFocusing::GetCacheMovementDigestedSkillSet()
{
    static auto CacheMovementDigestedSkillSet = StaticClass()->FindPropertyByName(FName(TEXT("CacheMovementDigestedSkillSet")));

    return *CacheMovementDigestedSkillSet->ContainerPtrToValuePtr<UFortAthenaAIBotMovementDigestedSkillSet*>(this);
}
