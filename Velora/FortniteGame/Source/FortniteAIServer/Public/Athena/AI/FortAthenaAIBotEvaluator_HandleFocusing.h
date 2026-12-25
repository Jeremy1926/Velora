#pragma once

#include "Athena/AI/FortAthenaAIBotEvaluator.h"
#include "Math/Vector.h"

class AActor;
class UFortAthenaAIBotAimingDigestedSkillSet;
class UFortAthenaAIBotMovementDigestedSkillSet;
enum class EBlackboardNotificationResult : uint8;

struct FFortAthenaAIBotEvaluator_HandleFocusingKeyIDs
{
    uint16 TargetActorKeyID;
    uint16 InteractActorKeyID;
    uint16 InterlocutorKeyID;
    uint16 TargetLocationKeyID;
    uint16 FocusActorKeyID;
    uint16 FocalPointKeyID;
    uint16 WeaponFireKeyID;
    uint16 RangeAttackIsReadyToFireKeyID;
    uint16 WeaponTriggerMeleeKeyID;
    uint16 LastKnownPositionKeyID;
    uint16 TacticalSprintExecutionStatusKeyID;
    uint16 BlockStopFocusingWhenActorWithinDistKeyID;
};

struct FFortAthenaAIBotEvaluator_HandleFocusingThreat
{
    AActor* LastTargetedThreat;
    float IgnoreThreatStartTime;
    float IgnoreThreatDuration;
};

struct FFortAthenaAIBotEvaluator_HandleFocusingFocus
{
    AActor* FocusActor;
    TGameValue<FVector> FocalPoint;
    float LookAtEndTime;
    float LookAtDelayEndTime;
    bool bIsTacticalSprinting;
};

struct FFortAthenaAIBotEvaluator_HandleFocusingMoving
{
    bool bIsFocusStopped;
    bool bCanResumeFocusWhileSliding;
};

class UFortAthenaAIBotEvaluator_HandleFocusing : public UFortAthenaAIBotEvaluator
{
public:
    typedef void (*FUpdateFocus)(UFortAthenaAIBotEvaluator_HandleFocusing*, UBehaviorTreeComponent&);

    static UClass* StaticClass();

    static FUpdateFocus GetNativeUpdateFocus();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp);

    void Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart);

    EBlackboardNotificationResult OnBlackboardKeyChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID);

    EBlackboardNotificationResult OnTacticalSprintExecutionStatusChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID);

    void UpdateFocus(UBehaviorTreeComponent& OwnerComp);

    void SetFocus(UBlackboardComponent* BlackboardComp, AActor* FocusActor, const FVector& FocalPoint);

    void InitKeyID(UBehaviorTreeComponent& OwnerComp, uint16& KeyID, const TCHAR* KeyNamePropertyName, const UClass* KeyType);

    FFortAthenaAIBotEvaluator_HandleFocusingKeyIDs& GetKeyIDs();

    FFortAthenaAIBotEvaluator_HandleFocusingThreat& GetThreat();

    FFortAthenaAIBotEvaluator_HandleFocusingFocus& GetFocus();

    FFortAthenaAIBotEvaluator_HandleFocusingMoving& GetMoving();

    UBehaviorTreeComponent* GetCachedOwnerComp() const;

    UFortAthenaAIBotAimingDigestedSkillSet*& GetCacheAimingDigestedSkillSet();

    UFortAthenaAIBotMovementDigestedSkillSet*& GetCacheMovementDigestedSkillSet();
};
