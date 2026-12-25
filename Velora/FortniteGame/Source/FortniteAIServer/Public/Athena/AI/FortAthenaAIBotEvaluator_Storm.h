#pragma once

#include "Athena/AI/FortAthenaAIBotEvaluator_Movement.h"
#include "Math/Vector.h"
#include "UObject/ObjectKey.h"

class AFortGameModeAthena;
enum class EFortSafeZoneState : uint8;

struct FFortAthenaAIBotEvaluator_StormState
{
    FObjectKey PhaseListenerEventType;
    FObjectKey PhaseListenerContext;
    int32 PhaseListenerID;
    FWeakObjectPtr PhaseListenerRouter;
    int32 SafeZonePhase;
    TGameValue<FVector> StormDestination;
};

class UFortAthenaAIBotEvaluator_Storm : public UFortAthenaAIBotEvaluator_Movement
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    void OnDeinit(UBehaviorTreeComponent& OwnerComp);

    void Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart);

    void OnPathNotFound();

    void OnFalling();

    void OnOffPath();

    void OnMovementSuccess();

    void OnGoalOffNavMesh();

    void OnAgentOffNavMesh();

    void OnAgentBlocked();

    void OnIsolatedIsland();

    void OnSafezoneStateChanged(EFortSafeZoneState NewState);

    void EvaluateEscapeStorm(bool bForceEvaluation);

    bool ShouldEscapeStorm();

    int32 GetSafeZonePhaseIndex() const;

    const FName& GetStormDestinationName() const;

    uint16& GetStormDestinationKeyID();

    FDelegateHandle& GetSafezoneStateChangedHandle();

    AFortGameModeAthena*& GetCacheAthenaGameMode();

    UBehaviorTreeComponent*& GetCachedBTComp();

    FFortAthenaAIBotEvaluator_StormState& GetState();
};
