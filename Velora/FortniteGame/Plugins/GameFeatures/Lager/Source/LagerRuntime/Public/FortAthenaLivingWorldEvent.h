#pragma once

#include "Engine/DataTable.h"
#include "GameplayEffectTypes.h"
#include "GameplayTagContainer.h"
#include "UObject/SoftObjectPtr.h"

class UFortAthenaLivingWorldEventData;
enum class EAthenaGamePhaseStep : uint8;

struct FFortAthenaLivingWorldEventTagDensityCondition
{
    FGameplayTag Tag;
    float Distance;
    float MaxDensity;
};

struct FFortAthenaLivingWorldEventDespawnCondition
{
    static UScriptStruct* StaticStruct();

    bool GetbCanBeDespawned();

    float GetMinDistanceToPlayer();

    float GetTimeAsCandidateBeforeDespawn();

    EAthenaGamePhaseStep GetCanStartDespawningPhaseStep();

    int32* GetCanStartDespawningSafeZonePhase();

    bool GetbCanDespawnWhenInCombatWithPlayer();

    bool* GetbCanDespawnInTheStorm();
};

struct FFortAthenaLivingWorldDespawnCondition
{
    static UScriptStruct* StaticStruct();

    float GetTimeAsCandidateBeforeDespawn();

    float GetTimeAsCandidateBeforeDespawnDeviation();

    bool GetbUseCustomDeathTag();

    FGameplayTagContainer& GetDeathTagContainer();
};

struct FFortAthenaLivingWorldEvent : public FTableRowBase
{
    static UScriptStruct* StaticStruct();

    bool IsActive(const FGameplayTagContainer& PlaylistContextTags);

    int32 GetMaxSpawnedCount(int32 SafeZonePhase);

    TSoftObjectPtr<UFortAthenaLivingWorldEventData>& GetEventData();

    FScalableFloat& GetIsEnabled();

    TArray<float>& GetMaxCount();

    TArray<float>& GetMaxSpawnedCount();

    float& GetWeight();

    bool& GetbOnlyInSafeZone();

    EAthenaGamePhaseStep& GetActivationGamePhaseStep();

    int32& GetActivationSafeZoneIndex();

    float& GetActivationMinDelay();

    float& GetActivationMaxDelay();

    FGameplayTagContainer& GetRequirePlaylistTags();

    bool GetbCheckForActorDensity();

    bool GetbOnlyInNextSafeZone();

    bool GetbOnlyInNextSafeZoneIfStormShrinking();

    TArray<FFortAthenaLivingWorldEventTagDensityCondition>* GetTagDensityConditions();

    float GetMaxActorDensityOverride();

    float GetMinDistanceToPlayer();

    float GetMaxDistanceToPlayer();

    bool GetbCanSpawnWithoutMatchingPlayerDistance();

    FFortAthenaLivingWorldEventDespawnCondition* GetDespawnCondition();
};
