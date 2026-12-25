#pragma once

#include "BehaviorTree/BTTaskNode.h"
#include "Math/Vector.h"
#include "UObject/NameTypes.h"
#include "UObject/WeakObjectPtr.h"

class AFortAthenaAIBotController;
class AFortPlayerPawn;
class UFortAthenaAIBotMovementDigestedSkillSet;

enum class EGlideBehavior : uint8
{
    GlideFocusOnDestination,
    GlideSurveyArea,
};

enum class EGlideMovementType : uint8
{
    GlideMovementLinear,
    GlideMovementSpiral,
    GlideMovementSerpentine,
    GlideAroundThreat,
    GlideBackAndForth,
};

struct FFortAthenaBTTask_GlideMemory
{
    bool bIsInVortex;
    bool bIsBehaviorEnabled;
    bool bIsMovementTypeEnabled;
    bool bEnableEvasiveManeuvers;
    float NoiseElapsedTime;
    float NoiseDelay;
    float BehaviorElapsedTime;
    float BehaviorInterval;
    float SpiralElapsedTime;
    float SpiralInterval;
    float SerpentineElapsedTime;
    float SerpentineInterval;
    float RotationLerpDuration;
    float BehaviorRadiusSquared;
    float SpiralRadiusSquared;
    float SpiralAngle;
    float SpiralDirection;
    float SerpentineAngle;
    float SerpentineRadiusSquared;
    float SerpentinePeriod;
    float SwerveAlpha;
    float BackAndForthElapsedTime;
    float BackAndForthInterval;
    float BackAndForthPeriod;
    float BackAndForthMinInterval;
    float BackAndForthMaxInterval;
    float BackAndForthMinPeriod;
    float BackAndForthMaxPeriod;
    float ThreatOverlapRadiusSquared;
    float ThreatMinDistanceSquared;
    float ThreatMaxDistanceSquared;
    float AlignmentDotTolerance;
    float StopRotationDistanceSquared;
    TGameValue<FVector> GlideDestinationNoise;
    TGameValue<FVector> VortexDirection;
    TGameValue<FVector> SurveyDirection;
    EGlideBehavior Behavior;
    EGlideMovementType MovementType;
    TWeakObjectPtr<UFortAthenaAIBotMovementDigestedSkillSet> MovementDigestedSkillSet;
};

class UFortAthenaBTTask_Glide : public UBTTaskNode
{
public:
    static UClass* StaticClass();

    EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds);

    static bool UpdateGlideDestinationNoise(FFortAthenaBTTask_GlideMemory& MyMemory, AFortPlayerPawn* Pawn, float DeltaSeconds, float DistanceSquared);

    static void UpdateGlideBehavior(FFortAthenaBTTask_GlideMemory& MyMemory, float DeltaSeconds, float DistanceSquared);

    static void UpdateGlideMovementType(FFortAthenaBTTask_GlideMemory& MyMemory, AFortAthenaAIBotController* BotController, AFortPlayerPawn* Pawn, const FVector& Destination, float DeltaSeconds, float DistanceSquared);

    static void SelectRandomMovementType(FFortAthenaBTTask_GlideMemory& MyMemory);

    const FName& GetExecutionStatusKeyName() const;

    const FName& GetGlideDestinationKeyName() const;

    uint16& GetExecutionStatusKeyID();

    uint16& GetGlideDestinationKeyID();
};
