#include "pch.h"
#include "Athena/AI/FortAthenaAIBotAimingDigestedSkillSet.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "GameplayEffectTypes.h"
#include "Math/UnrealMathUtility.h"
#include "UObject/UnrealType.h"
#include "Scanner.h"

UClass* UFortAthenaAIBotAimingDigestedSkillSet::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotAimingDigestedSkillSet"));

    return Class;
}

UFortAthenaAIBotAimingDigestedSkillSet* UFortAthenaAIBotAimingDigestedSkillSet::Get(AFortAthenaAIBotController* BotController)
{
    static auto AimingSkillSetClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotAimingSkillSet"));

    return (UFortAthenaAIBotAimingDigestedSkillSet*)GetSkillSet(BotController, AimingSkillSetClass, StaticClass());
}

const FDigestedWeaponAccuracy* UFortAthenaAIBotAimingDigestedSkillSet::GetWeaponAccuracy(const AFortWeapon* Weapon)
{
    static auto GetWeaponAccuracy = Anchor::Function<const FDigestedWeaponAccuracy* (*)(UFortAthenaAIBotAimingDigestedSkillSet*, const AFortWeapon*)>(TEXT("UFortAthenaAIBotAimingDigestedSkillSet::GetWeaponAccuracy"))
        .String("UFortAthenaAIBotAimingDigestedSkillSet::GetWeaponAccuracy, couldn't find accuracy data for weapon (%ls), bot information: [%ls]")
        .Start()
        .Get();

    return GetWeaponAccuracy(this, Weapon);
}

float UFortAthenaAIBotAimingDigestedSkillSet::GetMaxAttackRange(const AFortWeapon* Weapon)
{
    auto WeaponAccuracy = GetWeaponAccuracy(Weapon);

    return WeaponAccuracy ? WeaponAccuracy->GetMaxAttackRange() : 4500.0f;
}

float UFortAthenaAIBotAimingDigestedSkillSet::GetTargetingActivationProbability(const AFortWeapon* Weapon, float Distance)
{
    auto WeaponAccuracy = GetWeaponAccuracy(Weapon);

    return WeaponAccuracy ? WeaponAccuracy->GetTargetingActivationProbability().GetValueAtLevel(Distance) : 0.5f;
}

float UFortAthenaAIBotAimingDigestedSkillSet::GetRandomTargetingUpdateInterval() const
{
    static auto TargetingUpdateInterval = StaticClass()->FindPropertyByName(FName(TEXT("TargetingUpdateInterval")));
    static auto TargetingUpdateIntervalMaxDeviation = StaticClass()->FindPropertyByName(FName(TEXT("TargetingUpdateIntervalMaxDeviation")));

    const float MaxDeviation = *TargetingUpdateIntervalMaxDeviation->ContainerPtrToValuePtr<float>(this);

    return *TargetingUpdateInterval->ContainerPtrToValuePtr<float>(this) + FMath::FRandRange(-MaxDeviation, MaxDeviation);
}

UScriptStruct* FDigestedWeaponAccuracy::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.DigestedWeaponAccuracy"));

    return Struct;
}

float FDigestedWeaponAccuracy::GetMaxAttackRange() const
{
    static auto MaxAttackRange = StaticStruct()->FindPropertyByName(FName(TEXT("MaxAttackRange")));

    return *MaxAttackRange->ContainerPtrToValuePtr<float>(this);
}

const FScalableFloat& FDigestedWeaponAccuracy::GetTargetingActivationProbability() const
{
    static auto TargetingActivationProbability = StaticStruct()->FindPropertyByName(FName(TEXT("TargetingActivationProbability")));

    return *TargetingActivationProbability->ContainerPtrToValuePtr<FScalableFloat>(this);
}
