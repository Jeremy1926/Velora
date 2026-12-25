#pragma once

#include "Athena/AI/FortAthenaAIBotEvaluator.h"
#include "Math/Vector.h"

class AFortAthenaAircraft;
class UFortAthenaAIBotMovementDigestedSkillSet;
class UFortControllerComponent_Aircraft;

struct FFortAthenaAIBotEvaluator_JumpOffBusTiming
{
    float JumpOffAngleCosine;
    float JumpOffTimeOffset;
    float JumpOffTime;
};

class UFortAthenaAIBotEvaluator_JumpOffBus : public UFortAthenaAIBotEvaluator
{
public:
    static UClass* StaticClass();

    void OnInit(UBehaviorTreeComponent& OwnerComp);

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp);

    void Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart);

    bool CalculateJumpOffDestination();

    float CalculateJumpOffTime(AFortAthenaAircraft* Aircraft);

    bool IsFacingJumpOffDestination(AFortAthenaAircraft* Aircraft, const FVector& Direction);

    void JumpOffBus();

    static bool CanJumpFromAircraft(UFortControllerComponent_Aircraft* AircraftComponent);

    const FName& GetJumpOffBusDestinationName() const;

    uint16& GetJumpOffBusDestinationKeyID();

    TGameValue<FVector>& GetJumpOffBusDestination();

    UFortAthenaAIBotMovementDigestedSkillSet*& GetCacheMovementDigestedSkillSet();

    FFortAthenaAIBotEvaluator_JumpOffBusTiming& GetTiming();
};
