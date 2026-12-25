#pragma once

#include "Athena/AI/FortAthenaAIBotEvaluator.h"
#include "BehaviorTree/BlackboardComponent.h"

class AFortPlayerPawn;
class UAbilitySystemComponent;
class UFortAthenaAIBotHealingDigestedSkillSet;
class UFortItem;
class UFortWorldItem;
struct FFrame;
struct FGameplayTagQuery;
struct FTimerHandle;

class UFortAthenaAIBotEvaluator_Heal : public UFortAthenaAIBotEvaluator
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    void OnDeinit(UBehaviorTreeComponent& OwnerComp);

    void Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp);

    void execHandlePlayerHealthOrShieldChanged(FFrame& Stack, void* const Z_Param__Result);

    void HandlePlayerHealthOrShieldChanged();

private:
    EBlackboardNotificationResult OnHealingObjectChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID);

    void OnInventoryChanged(const TArray<UFortItem*>& AddedItems, const TArray<UFortItem*>& RemovedItems, const TArray<UFortItem*>& ChangedItems);

    void RetryEvaluate(UBlackboardComponent* BlackboardComp);

    void CancelRetryEvaluate();

    void EvaluateHealing(UBlackboardComponent* BlackboardComp);

    UFortWorldItem* FindHealingItem(AFortPlayerPawn* BotPawn, UAbilitySystemComponent* AbilitySystemComponent, bool& bOutCanRetry);

    bool CanUseHealingItem(const UFortWorldItem* HealingItem, UAbilitySystemComponent* AbilitySystemComponent, bool& bOutCanRetry);

    void SetHealingObject(UBlackboardComponent* BlackboardComp, UObject* HealingObject);

    void InitKeyID(UBehaviorTreeComponent& OwnerComp, uint16& KeyID, const FName& KeyName, const UClass* KeyType);

    const FName& GetHealingObjectKeyName() const;

    uint16& GetHealingObjectKeyID();

    const FName& GetCanHealWhileMovingKeyName() const;

    uint16& GetCanHealWhileMovingKeyID();

    const FName& GetUnstuckExecutionStatusKeyName() const;

    uint16& GetUnstuckExecutionStatusKeyID();

    const FName& GetMovementItemExecutionStatusKeyName() const;

    uint16& GetMovementItemExecutionStatusKeyID();

    FDelegateHandle& GetInventoryChangedHandle();

    const FGameplayTagQuery& GetRequiredTagQuery() const;

    bool GetAllowEvaluationRetry() const;

    UFortAthenaAIBotHealingDigestedSkillSet*& GetHealingSkillSet();

    FTimerHandle& GetRetryTimerHandle();
};
