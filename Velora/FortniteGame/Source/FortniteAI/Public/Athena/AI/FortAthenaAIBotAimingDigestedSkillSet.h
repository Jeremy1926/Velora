#pragma once

#include "Athena/AI/FortAthenaAIBotDigestedSkillSet.h"

class UFortAthenaAIBotAimingDigestedSkillSet : public UFortAthenaAIBotDigestedSkillSet
{
public:
    static UClass* StaticClass();

    static UFortAthenaAIBotAimingDigestedSkillSet* Get(AFortAthenaAIBotController* BotController);

    const FDigestedWeaponAccuracy* GetWeaponAccuracy(const AFortWeapon* Weapon);

    float GetMaxAttackRange(const AFortWeapon* Weapon);

    float GetTargetingActivationProbability(const AFortWeapon* Weapon, float Distance);

    float GetRandomTargetingUpdateInterval() const;
};

class AFortWeapon;
class UScriptStruct;
struct FScalableFloat;

struct FDigestedWeaponAccuracy
{
    static UScriptStruct* StaticStruct();

    float GetMaxAttackRange() const;

    const FScalableFloat& GetTargetingActivationProbability() const;
};
