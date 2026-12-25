#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator_Heal.h"
#include "Abilities/FortAbilitySystemComponent.h"
#include "AI/FortAthenaAIBotController.h"
#include "Athena/AI/AthenaBotsUtils.h"
#include "Athena/AI/FortAthenaAIBotHealingDigestedSkillSet.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"
#include "Items/FortWeaponItemDefinition.h"
#include "Items/FortWorldItem.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Templates/Casts.h"
#include "TimerManager.h"
#include "UObject/Class.h"
#include "UObject/Stack.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaAIBotEvaluator_Heal::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_Heal"));

    return Class;
}

void UFortAthenaAIBotEvaluator_Heal::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_Heal, OnInit, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Heal"), -0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    UFortAthenaAIBotEvaluator::OnInit(OwnerComp);

    if (GetHealingObjectKeyID() == 0xFFFF)
    {
        InitKeyID(OwnerComp, GetHealingObjectKeyID(), GetHealingObjectKeyName(), UBlackboardKeyType_Object::StaticClass());

        if (auto BlackboardComp = OwnerComp.GetBlackboardComponent())
            BlackboardComp->RegisterObserver(GetHealingObjectKeyID(), this, FOnBlackboardChangeNotification::CreateUObject(this, &UFortAthenaAIBotEvaluator_Heal::OnHealingObjectChanged));
    }

    InitKeyID(OwnerComp, GetCanHealWhileMovingKeyID(), GetCanHealWhileMovingKeyName(), UBlackboardKeyType_Bool::StaticClass());
    InitKeyID(OwnerComp, GetUnstuckExecutionStatusKeyID(), GetUnstuckExecutionStatusKeyName(), UBlackboardKeyType_Enum::StaticClass());
    InitKeyID(OwnerComp, GetMovementItemExecutionStatusKeyID(), GetMovementItemExecutionStatusKeyName(), UBlackboardKeyType_Enum::StaticClass());

    auto BotController = GetCachedBotController();

    if (!BotController)
        return;

    GetHealingSkillSet() = UFortAthenaAIBotHealingDigestedSkillSet::Get(BotController);

    if (auto BotPawn = BotController->GetPlayerBotPawn())
    {
        FScriptDelegate Delegate;
        Delegate.BindUFunction(this, FName(TEXT("HandlePlayerHealthOrShieldChanged")));
        BotPawn->GetOnPawnHealthChanged().AddUnique(Delegate);
    }

    GetInventoryChangedHandle() = BotController->GetOnInventoryChanged().AddUObject(this, &UFortAthenaAIBotEvaluator_Heal::OnInventoryChanged);
}

void UFortAthenaAIBotEvaluator_Heal::OnDeinit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_Heal, OnDeinit, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Heal"), -0x8)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (auto BlackboardComp = OwnerComp.GetBlackboardComponent())
        BlackboardComp->UnregisterObserversFrom(this);

    if (auto BotController = GetCachedBotController())
    {
        if (auto BotPawn = BotController->GetPlayerBotPawn())
        {
            FScriptDelegate Delegate;
            Delegate.BindUFunction(this, FName(TEXT("HandlePlayerHealthOrShieldChanged")));
            BotPawn->GetOnPawnHealthChanged().Remove(Delegate);
        }

        if (GetInventoryChangedHandle().IsValid())
            BotController->GetOnInventoryChanged().RemoveAll(this);
    }

    GetInventoryChangedHandle().Reset();
}

void UFortAthenaAIBotEvaluator_Heal::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    DETOUR(UFortAthenaAIBotEvaluator_Heal, Evaluate, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Heal"), 0x0)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!BlackboardComp || (!(Reason & 2) && !((Reason & 1) && bOnSearchStart)))
        return;

    const auto ExecutionStatus = GetExecutionStatus(BlackboardComp, GetOwnExecutionStatusKeyID());

    if (GetExecutionStatus(BlackboardComp, GetUnstuckExecutionStatusKeyID()) >= EExecutionStatus::ExecutionPending)
    {
        if (ExecutionStatus >= EExecutionStatus::ExecutionPending)
            UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionError);

        return;
    }

    if (GetExecutionStatus(BlackboardComp, GetMovementItemExecutionStatusKeyID()) < EExecutionStatus::ExecutionPending && ExecutionStatus != EExecutionStatus::ExecutionPending)
        EvaluateHealing(BlackboardComp);
}

void UFortAthenaAIBotEvaluator_Heal::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_Heal, OnCeaseRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Heal"), 0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    CancelRetryEvaluate();
}

void UFortAthenaAIBotEvaluator_Heal::execHandlePlayerHealthOrShieldChanged(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortAthenaAIBotEvaluator_Heal, execHandlePlayerHealthOrShieldChanged, Anchor::Hook()
        .If(StaticClass())
        .Exec(TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_Heal:HandlePlayerHealthOrShieldChanged"))
        .Is("mov rax, [rdx+0x20]; cmp rax, 0x1; sbb rax, *; mov [rdx+0x20], rax; ret")
        .Optional()
        .InExec(TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_Heal:HandlePlayerHealthOrShieldChanged")));

    Stack.Code += !!Stack.Code;

    HandlePlayerHealthOrShieldChanged();
}

void UFortAthenaAIBotEvaluator_Heal::HandlePlayerHealthOrShieldChanged()
{
    auto BlackboardComp = GetBotBlackboardComponent();

    if (BlackboardComp && GetExecutionStatus(BlackboardComp, GetOwnExecutionStatusKeyID()) != EExecutionStatus::ExecutionPending)
        EvaluateHealing(BlackboardComp);
}

EBlackboardNotificationResult UFortAthenaAIBotEvaluator_Heal::OnHealingObjectChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID)
{
    if (auto BotBlackboardComp = GetBotBlackboardComponent())
        EvaluateHealing(BotBlackboardComp);

    return EBlackboardNotificationResult::ContinueObserving;
}

void UFortAthenaAIBotEvaluator_Heal::OnInventoryChanged(const TArray<UFortItem*>& AddedItems, const TArray<UFortItem*>& RemovedItems, const TArray<UFortItem*>& ChangedItems)
{
    auto BlackboardComp = GetBotBlackboardComponent();

    if (!BlackboardComp || (AddedItems.Num() == 0 && RemovedItems.Num() == 0))
        return;

    const auto ExecutionStatus = GetExecutionStatus(BlackboardComp, GetOwnExecutionStatusKeyID());

    if (ExecutionStatus == EExecutionStatus::ExecutionPending)
        return;

    if (AddedItems.Num() == 0)
    {
        auto HealingObject = ExecutionStatus == EExecutionStatus::ExecutionAllowed ? BlackboardComp->GetValue<UBlackboardKeyType_Object>(GetHealingObjectKeyID()) : nullptr;

        if (!HealingObject || !RemovedItems.Contains((UFortItem*)HealingObject))
            return;
    }

    EvaluateHealing(BlackboardComp);
}

void UFortAthenaAIBotEvaluator_Heal::RetryEvaluate(UBlackboardComponent* BlackboardComp)
{
    if (BlackboardComp)
        EvaluateHealing(BlackboardComp);
}

void UFortAthenaAIBotEvaluator_Heal::CancelRetryEvaluate()
{
    auto& RetryTimerHandle = GetRetryTimerHandle();

    if (!RetryTimerHandle.IsValid())
        return;

    auto BotController = GetCachedBotController();

    if (BotController && BotController->GetWorld())
        UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(BotController, RetryTimerHandle);

    RetryTimerHandle.Invalidate();
}

void UFortAthenaAIBotEvaluator_Heal::EvaluateHealing(UBlackboardComponent* BlackboardComp)
{
    static auto HealRetryTimer = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.AI.BT.Evaluator.Heal.HealRetryTimer"));

    CancelRetryEvaluate();

    auto BotController = GetCachedBotController();
    auto BotPawn = BotController ? BotController->GetPlayerBotPawn() : nullptr;
    auto AbilitySystemComponent = BotPawn ? BotPawn->GetAbilitySystemComponent() : nullptr;

    if (!AbilitySystemComponent || !GetHealingSkillSet())
    {
        UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionDenied);
        return;
    }

    bool bCanRetry = false;
    auto HealingItem = FindHealingItem(BotPawn, AbilitySystemComponent, bCanRetry);

    if (CanUseHealingItem(HealingItem, AbilitySystemComponent, bCanRetry))
    {
        SetHealingObject(BlackboardComp, HealingItem);
        BlackboardComp->SetValue<UBlackboardKeyType_Bool>(GetCanHealWhileMovingKeyID(), AbilitySystemComponent->IsA(UFortAbilitySystemComponent::StaticClass()) && GetHealingSkillSet()->IsMobileConsumable(HealingItem, AbilitySystemComponent));

        if (GetExecutionStatus(BlackboardComp, GetOwnExecutionStatusKeyID()) < EExecutionStatus::ExecutionPending)
            UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionAllowed);

        return;
    }

    SetHealingObject(BlackboardComp, nullptr);
    BlackboardComp->SetValue<UBlackboardKeyType_Bool>(GetCanHealWhileMovingKeyID(), false);
    UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionDenied);

    const float RetryTime = HealRetryTimer ? HealRetryTimer->GetFloat() : 2.0f;
    auto World = bCanRetry && RetryTime > 0.0f ? BotController->GetWorld() : nullptr;

    if (World)
        World->GetTimerManager().SetTimer(GetRetryTimerHandle(), FTimerDelegate::CreateUObject(this, &UFortAthenaAIBotEvaluator_Heal::RetryEvaluate, BlackboardComp), RetryTime, false);
}

UFortWorldItem* UFortAthenaAIBotEvaluator_Heal::FindHealingItem(AFortPlayerPawn* BotPawn, UAbilitySystemComponent* AbilitySystemComponent, bool& bOutCanRetry)
{
    static auto GameplayTagAssetInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayTags.GameplayTagAssetInterface"));
    static auto TimeFromStormToAllowHealing = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.AI.BT.Evaluator.Heal.TimeFromStormToAllowHealing"));
    static auto HealthThresholdToAllowHealingInStorm = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.AI.BT.Evaluator.Heal.HealthThresholdToAllowHealingInStorm"));

    if (BotPawn->IsDead())
        return nullptr;

    FGameplayTagContainer OwnedTags;
    ((IGameplayTagAssetInterface*)AbilitySystemComponent->GetInterfaceAddress(GameplayTagAssetInterface))->GetOwnedGameplayTags(OwnedTags);

    if (!GetRequiredTagQuery().IsEmpty() && !GetRequiredTagQuery().Matches(OwnedTags))
        return nullptr;

    auto BotController = GetCachedBotController();
    float TimeMargin = 0.0f;
    float TimeFromStorm = 0.0f;
    const bool bIsSafe = BotController->EstimateIfSafeToReachLocation(BotPawn->GetActorLocation(), TimeMargin, TimeFromStorm) && TimeFromStorm > (TimeFromStormToAllowHealing ? TimeFromStormToAllowHealing->GetFloat() : 3.0f);

    if (bIsSafe)
    {
        auto ShieldItemTagQuery = GetHealingSkillSet()->GetShieldItemTagQuery(BotPawn->GetShield(), OwnedTags);
        auto ShieldItem = ShieldItemTagQuery ? BotController->GetSlotItemByTagQuery(*ShieldItemTagQuery) : nullptr;

        if (ShieldItem)
            return ShieldItem;
    }
    else
    {
        bOutCanRetry = true;
    }

    const float Health = BotPawn->GetHealth();

    if (!bIsSafe && Health > (HealthThresholdToAllowHealingInStorm ? HealthThresholdToAllowHealingInStorm->GetFloat() : 40.0f))
    {
        bOutCanRetry = true;
        return nullptr;
    }

    auto HealthItemTagQuery = GetHealingSkillSet()->GetHealthItemTagQuery(Health, OwnedTags);

    return HealthItemTagQuery ? BotController->GetSlotItemByTagQuery(*HealthItemTagQuery) : nullptr;
}

bool UFortAthenaAIBotEvaluator_Heal::CanUseHealingItem(const UFortWorldItem* HealingItem, UAbilitySystemComponent* AbilitySystemComponent, bool& bOutCanRetry)
{
    auto WeaponDefinition = HealingItem ? Cast<UFortWeaponItemDefinition>(HealingItem->GetItemDefinitionBP()) : nullptr;

    if (!WeaponDefinition)
        return false;

    auto Weapon = GetCachedBotController()->GetOrCreateWeapon(WeaponDefinition, HealingItem->GetItemGuid(), HealingItem->GetTrackerGuid());

    if (AthenaBotsUtils::CanActivateItemAbility(HealingItem, Weapon, AbilitySystemComponent))
        return true;

    bOutCanRetry = GetAllowEvaluationRetry();

    return false;
}

void UFortAthenaAIBotEvaluator_Heal::SetHealingObject(UBlackboardComponent* BlackboardComp, UObject* HealingObject)
{
    const uint16 HealingObjectKeyID = GetHealingObjectKeyID();

    if (HealingObjectKeyID == 0xFFFF || BlackboardComp->GetValue<UBlackboardKeyType_Object>(HealingObjectKeyID) == HealingObject)
        return;

    BlackboardComp->UnregisterObserversFrom(this);
    BlackboardComp->SetValue<UBlackboardKeyType_Object>(HealingObjectKeyID, HealingObject);
    BlackboardComp->RegisterObserver(HealingObjectKeyID, this, FOnBlackboardChangeNotification::CreateUObject(this, &UFortAthenaAIBotEvaluator_Heal::OnHealingObjectChanged));
}

void UFortAthenaAIBotEvaluator_Heal::InitKeyID(UBehaviorTreeComponent& OwnerComp, uint16& KeyID, const FName& KeyName, const UClass* KeyType)
{
    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!BlackboardComp || KeyID != 0xFFFF)
        return;

    const uint16 FoundKeyID = BlackboardComp->GetKeyID(KeyName);

    if (FoundKeyID != 0xFFFF && BlackboardComp->GetKeyType(FoundKeyID) == KeyType)
        KeyID = FoundKeyID;
}

const FName& UFortAthenaAIBotEvaluator_Heal::GetHealingObjectKeyName() const
{
    static auto HealingObjectKeyName = StaticClass()->FindPropertyByName(FName(TEXT("HealingObjectKeyName")));

    return *HealingObjectKeyName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaAIBotEvaluator_Heal::GetHealingObjectKeyID()
{
    static auto HealingObjectKeyName = StaticClass()->FindPropertyByName(FName(TEXT("HealingObjectKeyName")));

    return *(uint16*)((uint8*)HealingObjectKeyName->ContainerPtrToValuePtr<void>(this) + HealingObjectKeyName->GetSize());
}

const FName& UFortAthenaAIBotEvaluator_Heal::GetCanHealWhileMovingKeyName() const
{
    static auto CanHealWhileMovingKeyName = StaticClass()->FindPropertyByName(FName(TEXT("CanHealWhileMovingKeyName")));

    return *CanHealWhileMovingKeyName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaAIBotEvaluator_Heal::GetCanHealWhileMovingKeyID()
{
    static auto CanHealWhileMovingKeyName = StaticClass()->FindPropertyByName(FName(TEXT("CanHealWhileMovingKeyName")));

    return *(uint16*)((uint8*)CanHealWhileMovingKeyName->ContainerPtrToValuePtr<void>(this) + CanHealWhileMovingKeyName->GetSize());
}

const FName& UFortAthenaAIBotEvaluator_Heal::GetUnstuckExecutionStatusKeyName() const
{
    static auto UnstuckExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("UnstuckExecutionStatusKeyName")));

    return *UnstuckExecutionStatusKeyName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaAIBotEvaluator_Heal::GetUnstuckExecutionStatusKeyID()
{
    static auto UnstuckExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("UnstuckExecutionStatusKeyName")));

    return *(uint16*)((uint8*)UnstuckExecutionStatusKeyName->ContainerPtrToValuePtr<void>(this) + UnstuckExecutionStatusKeyName->GetSize());
}

const FName& UFortAthenaAIBotEvaluator_Heal::GetMovementItemExecutionStatusKeyName() const
{
    static auto MovementItemExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("MovementItemExecutionStatusKeyName")));

    return *MovementItemExecutionStatusKeyName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaAIBotEvaluator_Heal::GetMovementItemExecutionStatusKeyID()
{
    static auto MovementItemExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("MovementItemExecutionStatusKeyName")));

    return *(uint16*)((uint8*)MovementItemExecutionStatusKeyName->ContainerPtrToValuePtr<void>(this) + MovementItemExecutionStatusKeyName->GetSize());
}

FDelegateHandle& UFortAthenaAIBotEvaluator_Heal::GetInventoryChangedHandle()
{
    static auto RequiredTagQuery = StaticClass()->FindPropertyByName(FName(TEXT("RequiredTagQuery")));

    return *(RequiredTagQuery->ContainerPtrToValuePtr<FDelegateHandle>(this) - 1);
}

const FGameplayTagQuery& UFortAthenaAIBotEvaluator_Heal::GetRequiredTagQuery() const
{
    static auto RequiredTagQuery = StaticClass()->FindPropertyByName(FName(TEXT("RequiredTagQuery")));

    return *RequiredTagQuery->ContainerPtrToValuePtr<FGameplayTagQuery>(this);
}

bool UFortAthenaAIBotEvaluator_Heal::GetAllowEvaluationRetry() const
{
    static auto bAllowEvaluationRetry = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bAllowEvaluationRetry")));

    return bAllowEvaluationRetry->GetPropertyValue_InContainer(this);
}

UFortAthenaAIBotHealingDigestedSkillSet*& UFortAthenaAIBotEvaluator_Heal::GetHealingSkillSet()
{
    static auto HealingSkillSet = StaticClass()->FindPropertyByName(FName(TEXT("HealingSkillSet")));

    return *HealingSkillSet->ContainerPtrToValuePtr<UFortAthenaAIBotHealingDigestedSkillSet*>(this);
}

FTimerHandle& UFortAthenaAIBotEvaluator_Heal::GetRetryTimerHandle()
{
    return *(FTimerHandle*)(&GetHealingSkillSet() + 1);
}
