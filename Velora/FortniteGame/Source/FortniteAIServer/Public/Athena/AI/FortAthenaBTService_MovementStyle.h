#pragma once

#include "BehaviorTree/BTService.h"
#include "Delegates/IDelegateInstance.h"
#include "Misc/Optional.h"
#include "Pawns/FortPawn.h"
#include "UObject/WeakObjectPtr.h"

class UAbilitySystemComponent;
class UBlackboardComponent;
struct FBlackboardKeySelector;
struct FGameplayTag;
struct FGameplayTagContainer;
struct FGameplayTagQuery;
struct FValueOrBBKey_Bool;
struct FValueOrBBKey_Enum;
enum class EBlackboardNotificationResult : uint8;

struct FFortAthenaBTService_MovementStyleMemory
{
    TOptional<EFortMovementStyle::Type> PreviousMovementStyle;
    TWeakObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
    FDelegateHandle GameplayTagEventHandle;
};

class UFortAthenaBTService_MovementStyle : public UBTService
{
public:
    static UClass* StaticClass();

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    EBlackboardNotificationResult OnBlackboardConditionChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID, FFortAthenaBTService_MovementStyleMemory* Memory);

    void OnGameplayTagChanged(FGameplayTag Tag, int32 NewCount, UBehaviorTreeComponent* OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory);

    void UpdateMovementStyle(UBehaviorTreeComponent& OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory);

    bool AreConditionsMet(UBehaviorTreeComponent& OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory) const;

    void ApplyMovementStyle(UBehaviorTreeComponent& OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory);

    static void RestoreMovementStyle(UBehaviorTreeComponent& OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory);

    const FValueOrBBKey_Enum& GetNewMovementStyle() const;

    const FGameplayTagQuery& GetTagCondition() const;

    const FBlackboardKeySelector& GetBlackboardCondition() const;

    const FValueOrBBKey_Bool& GetInvertBlackboardCondition() const;

    const FGameplayTagContainer& GetTagConditionTags() const;
};
