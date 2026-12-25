#include "pch.h"
#include "Athena/AI/FortAthenaAIBotMovementDigestedSkillSet.h"
#include "Math/UnrealMathUtility.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UClass* UFortAthenaAIBotMovementDigestedSkillSet::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotMovementDigestedSkillSet"));

    return Class;
}

UFortAthenaAIBotMovementDigestedSkillSet* UFortAthenaAIBotMovementDigestedSkillSet::Get(AFortAthenaAIBotController* BotController)
{
    static auto MovementSkillSetClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotMovementSkillSet"));

    return (UFortAthenaAIBotMovementDigestedSkillSet*)GetSkillSet(BotController, MovementSkillSetClass, StaticClass());
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomJumpOffAngle() const
{
    static auto JumpOffMinAngle = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffMinAngle")));
    static auto JumpOffMaxAngle = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffMaxAngle")));

    return FMath::FRandRange(*JumpOffMinAngle->ContainerPtrToValuePtr<float>(this), *JumpOffMaxAngle->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomJumpOffTimeOffset() const
{
    static auto JumpOffTimeOffsetMin = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffTimeOffsetMin")));
    static auto JumpOffTimeOffsetMax = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffTimeOffsetMax")));

    return FMath::FRandRange(*JumpOffTimeOffsetMin->ContainerPtrToValuePtr<float>(this), *JumpOffTimeOffsetMax->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderNoiseDistance() const
{
    static auto GliderNoiseMinDistance = StaticClass()->FindPropertyByName(FName(TEXT("GliderNoiseMinDistance")));
    static auto GliderNoiseMaxDistance = StaticClass()->FindPropertyByName(FName(TEXT("GliderNoiseMaxDistance")));

    return FMath::FRandRange(*GliderNoiseMinDistance->ContainerPtrToValuePtr<float>(this), *GliderNoiseMaxDistance->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderNoiseDelay() const
{
    static auto GliderNoiseMinDelay = StaticClass()->FindPropertyByName(FName(TEXT("GliderNoiseMinDelay")));
    static auto GliderNoiseMaxDelay = StaticClass()->FindPropertyByName(FName(TEXT("GliderNoiseMaxDelay")));

    return FMath::FRandRange(*GliderNoiseMinDelay->ContainerPtrToValuePtr<float>(this), *GliderNoiseMaxDelay->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderNoiseDistanceTreshold() const
{
    static auto GliderNoiseDistanceTreshold = StaticClass()->FindPropertyByName(FName(TEXT("GliderNoiseDistanceTreshold")));

    return *GliderNoiseDistanceTreshold->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderStopRotationDistance() const
{
    static auto GliderStopRotationDistance = StaticClass()->FindPropertyByName(FName(TEXT("GliderStopRotationDistance")));

    return *GliderStopRotationDistance->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderLandingDistance() const
{
    static auto GliderLandingDistance = StaticClass()->FindPropertyByName(FName(TEXT("GliderLandingDistance")));

    return *GliderLandingDistance->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderRotationLerpDuration() const
{
    static auto GliderRotationLerpDuration = StaticClass()->FindPropertyByName(FName(TEXT("GliderRotationLerpDuration")));

    return *GliderRotationLerpDuration->ContainerPtrToValuePtr<float>(this);
}

bool UFortAthenaAIBotMovementDigestedSkillSet::GetGliderBehaviorEnableFlag() const
{
    static auto GliderBehaviorEnableFlag = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("GliderBehaviorEnableFlag")));

    return GliderBehaviorEnableFlag->GetPropertyValue_InContainer(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderBehaviorInterval() const
{
    static auto GliderBehaviorMinInterval = StaticClass()->FindPropertyByName(FName(TEXT("GliderBehaviorMinInterval")));
    static auto GliderBehaviorMaxInterval = StaticClass()->FindPropertyByName(FName(TEXT("GliderBehaviorMaxInterval")));

    return FMath::FRandRange(*GliderBehaviorMinInterval->ContainerPtrToValuePtr<float>(this), *GliderBehaviorMaxInterval->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderBehaviorRadius() const
{
    static auto GliderBehaviorMinRadius = StaticClass()->FindPropertyByName(FName(TEXT("GliderBehaviorMinRadius")));
    static auto GliderBehaviorMaxRadius = StaticClass()->FindPropertyByName(FName(TEXT("GliderBehaviorMaxRadius")));

    return FMath::FRandRange(*GliderBehaviorMinRadius->ContainerPtrToValuePtr<float>(this), *GliderBehaviorMaxRadius->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderBehaviorSurveyProbability() const
{
    static auto GliderBehaviorSurveyProbability = StaticClass()->FindPropertyByName(FName(TEXT("GliderBehaviorSurveyProbability")));

    return *GliderBehaviorSurveyProbability->ContainerPtrToValuePtr<float>(this);
}

bool UFortAthenaAIBotMovementDigestedSkillSet::GetGliderMovementTypeEnableFlag() const
{
    static auto GliderMovementTypeEnableFlag = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("GliderMovementTypeEnableFlag")));

    return GliderMovementTypeEnableFlag->GetPropertyValue_InContainer(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderLinearProbability() const
{
    static auto GliderLinearProbability = StaticClass()->FindPropertyByName(FName(TEXT("GliderLinearProbability")));

    return *GliderLinearProbability->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderSpiralRadius() const
{
    static auto GliderSpiralMinRadius = StaticClass()->FindPropertyByName(FName(TEXT("GliderSpiralMinRadius")));
    static auto GliderSpiralMaxRadius = StaticClass()->FindPropertyByName(FName(TEXT("GliderSpiralMaxRadius")));

    return FMath::FRandRange(*GliderSpiralMinRadius->ContainerPtrToValuePtr<float>(this), *GliderSpiralMaxRadius->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderSpiralAngle() const
{
    static auto GliderSpiralMinAngle = StaticClass()->FindPropertyByName(FName(TEXT("GliderSpiralMinAngle")));
    static auto GliderSpiralMaxAngle = StaticClass()->FindPropertyByName(FName(TEXT("GliderSpiralMaxAngle")));

    return FMath::FRandRange(*GliderSpiralMinAngle->ContainerPtrToValuePtr<float>(this), *GliderSpiralMaxAngle->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderSpiralInterval() const
{
    static auto GliderSpiralMinInterval = StaticClass()->FindPropertyByName(FName(TEXT("GliderSpiralMinInterval")));
    static auto GliderSpiralMaxInterval = StaticClass()->FindPropertyByName(FName(TEXT("GliderSpiralMaxInterval")));

    return FMath::FRandRange(*GliderSpiralMinInterval->ContainerPtrToValuePtr<float>(this), *GliderSpiralMaxInterval->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderSpiralProbability() const
{
    static auto GliderSpiralProbability = StaticClass()->FindPropertyByName(FName(TEXT("GliderSpiralProbability")));

    return *GliderSpiralProbability->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderSerpentineAngle() const
{
    static auto GliderSerpentineMinAngle = StaticClass()->FindPropertyByName(FName(TEXT("GliderSerpentineMinAngle")));
    static auto GliderSerpentineMaxAngle = StaticClass()->FindPropertyByName(FName(TEXT("GliderSerpentineMaxAngle")));

    return FMath::FRandRange(*GliderSerpentineMinAngle->ContainerPtrToValuePtr<float>(this), *GliderSerpentineMaxAngle->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderSerpentineRadius() const
{
    static auto GliderSerpentineMinRadius = StaticClass()->FindPropertyByName(FName(TEXT("GliderSerpentineMinRadius")));
    static auto GliderSerpentineMaxRadius = StaticClass()->FindPropertyByName(FName(TEXT("GliderSerpentineMaxRadius")));

    return FMath::FRandRange(*GliderSerpentineMinRadius->ContainerPtrToValuePtr<float>(this), *GliderSerpentineMaxRadius->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderSerpentineInterval() const
{
    static auto GliderSerpentineMinInterval = StaticClass()->FindPropertyByName(FName(TEXT("GliderSerpentineMinInterval")));
    static auto GliderSerpentineMaxInterval = StaticClass()->FindPropertyByName(FName(TEXT("GliderSerpentineMaxInterval")));

    return FMath::FRandRange(*GliderSerpentineMinInterval->ContainerPtrToValuePtr<float>(this), *GliderSerpentineMaxInterval->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderSerpentinePeriod() const
{
    static auto GliderSerpentineMinPeriod = StaticClass()->FindPropertyByName(FName(TEXT("GliderSerpentineMinPeriod")));
    static auto GliderSerpentineMaxPeriod = StaticClass()->FindPropertyByName(FName(TEXT("GliderSerpentineMaxPeriod")));

    return FMath::FRandRange(*GliderSerpentineMinPeriod->ContainerPtrToValuePtr<float>(this), *GliderSerpentineMaxPeriod->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderSerpentineProbability() const
{
    static auto GliderSerpentineProbability = StaticClass()->FindPropertyByName(FName(TEXT("GliderSerpentineProbability")));

    return *GliderSerpentineProbability->ContainerPtrToValuePtr<float>(this);
}

bool UFortAthenaAIBotMovementDigestedSkillSet::GetEnableGlideEvasiveManeuvers() const
{
    static auto bEnableGlideEvasiveManeuvers = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bEnableGlideEvasiveManeuvers")));

    return bEnableGlideEvasiveManeuvers->GetPropertyValue_InContainer(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderSwerveAlpha() const
{
    static auto GliderSwerveAlpha = StaticClass()->FindPropertyByName(FName(TEXT("GliderSwerveAlpha")));

    return *GliderSwerveAlpha->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderBackAndForthMinInterval() const
{
    static auto GliderBackAndForthMinInterval = StaticClass()->FindPropertyByName(FName(TEXT("GliderBackAndForthMinInterval")));

    return *GliderBackAndForthMinInterval->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderBackAndForthMaxInterval() const
{
    static auto GliderBackAndForthMaxInterval = StaticClass()->FindPropertyByName(FName(TEXT("GliderBackAndForthMaxInterval")));

    return *GliderBackAndForthMaxInterval->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderBackAndForthInterval() const
{
    return FMath::FRandRange(GetGliderBackAndForthMinInterval(), GetGliderBackAndForthMaxInterval());
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderBackAndForthMinPeriod() const
{
    static auto GliderBackAndForthMinPeriod = StaticClass()->FindPropertyByName(FName(TEXT("GliderBackAndForthMinPeriod")));

    return *GliderBackAndForthMinPeriod->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderBackAndForthMaxPeriod() const
{
    static auto GliderBackAndForthMaxPeriod = StaticClass()->FindPropertyByName(FName(TEXT("GliderBackAndForthMaxPeriod")));

    return *GliderBackAndForthMaxPeriod->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomGliderBackAndForthPeriod() const
{
    return FMath::FRandRange(GetGliderBackAndForthMinPeriod(), GetGliderBackAndForthMaxPeriod());
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderEvasionThreatOverlapRadiusSq() const
{
    static auto GliderEvasionThreatOverlapRadiusSq = StaticClass()->FindPropertyByName(FName(TEXT("GliderEvasionThreatOverlapRadiusSq")));

    return *GliderEvasionThreatOverlapRadiusSq->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderEvasionThreatMinDistanceSq() const
{
    static auto GliderEvasionThreatMinDistanceSq = StaticClass()->FindPropertyByName(FName(TEXT("GliderEvasionThreatMinDistanceSq")));

    return *GliderEvasionThreatMinDistanceSq->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderEvasionThreatMaxDistanceSq() const
{
    static auto GliderEvasionThreatMaxDistanceSq = StaticClass()->FindPropertyByName(FName(TEXT("GliderEvasionThreatMaxDistanceSq")));

    return *GliderEvasionThreatMaxDistanceSq->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetGliderEvasionAlignmentDotTolerance() const
{
    static auto GliderEvasionAlignmentDotTolerance = StaticClass()->FindPropertyByName(FName(TEXT("GliderEvasionAlignmentDotTolerance")));

    return *GliderEvasionAlignmentDotTolerance->ContainerPtrToValuePtr<float>(this);
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetSlidingAllowResumeFocusOnTargetTriggerChance() const
{
    static auto SlidingAllowResumeFocusOnTargetTriggerChance = StaticClass()->FindPropertyByName(FName(TEXT("SlidingAllowResumeFocusOnTargetTriggerChance")));

    return *SlidingAllowResumeFocusOnTargetTriggerChance->ContainerPtrToValuePtr<float>(this);
}
