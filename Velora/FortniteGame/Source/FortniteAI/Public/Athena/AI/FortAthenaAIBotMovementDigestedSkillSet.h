#pragma once

#include "Athena/AI/FortAthenaAIBotDigestedSkillSet.h"

class UFortAthenaAIBotMovementDigestedSkillSet : public UFortAthenaAIBotDigestedSkillSet
{
public:
    static UClass* StaticClass();

    static UFortAthenaAIBotMovementDigestedSkillSet* Get(AFortAthenaAIBotController* BotController);

    float GetRandomJumpOffAngle() const;

    float GetRandomJumpOffTimeOffset() const;

    float GetRandomGliderNoiseDistance() const;

    float GetRandomGliderNoiseDelay() const;

    float GetGliderNoiseDistanceTreshold() const;

    float GetGliderStopRotationDistance() const;

    float GetGliderLandingDistance() const;

    float GetGliderRotationLerpDuration() const;

    bool GetGliderBehaviorEnableFlag() const;

    float GetRandomGliderBehaviorInterval() const;

    float GetRandomGliderBehaviorRadius() const;

    float GetGliderBehaviorSurveyProbability() const;

    bool GetGliderMovementTypeEnableFlag() const;

    float GetGliderLinearProbability() const;

    float GetRandomGliderSpiralRadius() const;

    float GetRandomGliderSpiralAngle() const;

    float GetRandomGliderSpiralInterval() const;

    float GetGliderSpiralProbability() const;

    float GetRandomGliderSerpentineAngle() const;

    float GetRandomGliderSerpentineRadius() const;

    float GetRandomGliderSerpentineInterval() const;

    float GetRandomGliderSerpentinePeriod() const;

    float GetGliderSerpentineProbability() const;

    bool GetEnableGlideEvasiveManeuvers() const;

    float GetGliderSwerveAlpha() const;

    float GetGliderBackAndForthMinInterval() const;

    float GetGliderBackAndForthMaxInterval() const;

    float GetRandomGliderBackAndForthInterval() const;

    float GetGliderBackAndForthMinPeriod() const;

    float GetGliderBackAndForthMaxPeriod() const;

    float GetRandomGliderBackAndForthPeriod() const;

    float GetGliderEvasionThreatOverlapRadiusSq() const;

    float GetGliderEvasionThreatMinDistanceSq() const;

    float GetGliderEvasionThreatMaxDistanceSq() const;

    float GetGliderEvasionAlignmentDotTolerance() const;

    float GetSlidingAllowResumeFocusOnTargetTriggerChance() const;
};
