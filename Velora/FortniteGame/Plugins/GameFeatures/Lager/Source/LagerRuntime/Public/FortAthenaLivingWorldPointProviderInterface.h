#pragma once

#include "Containers/ArrayView.h"
#include "GameplayTagContainer.h"
#include "Math/Rotator.h"
#include "Math/Vector.h"
#include "UObject/WeakObjectPtr.h"

class AActor;
class UClass;
class UFortAthenaLivingWorldEventData;
class UScriptStruct;
struct FFortAthenaLivingWorldEvent;
struct FFortAthenaLivingWorldEventTagDensityCondition;

enum class EPointProviderEnableResult : uint8
{
    Enabled,
    Pending,
    Failed
};

struct FFortAthenaLivingWorldPointProviderFilterRules
{
    FFortAthenaLivingWorldPointProviderFilterRules(bool bOnlyInSafeZone, bool bCheckForActorDensity, int32 ExpectedSpawnCount);

    FFortAthenaLivingWorldPointProviderFilterRules(FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEventData* EventData, int32 ExpectedSpawnCount, float DensityComputationRange, float MaxActorDensity);

    static UScriptStruct* StaticStruct();

    static bool HasEventRules();

    static bool HasDensityRules();

    int32 GetExpectedSpawnCount() const;

    bool GetbOnlyInSafeZone() const;

    bool GetbCheckForActorDensity() const;

    void SetbCheckForActorDensity(bool bCheckForActorDensity);

private:
    struct FSafeZoneRules
    {
        bool bOnlyInSafeZone;
        bool bCheckForActorDensity;
    };

    struct FSpawnRules
    {
        int32 ExpectedSpawnCount;
        FSafeZoneRules SafeZoneRules;
    };

    struct FDensityRules
    {
        int32 ExpectedSpawnCount;
        float DensityCostOfEvent;
        float DensityComputationRange;
    };

    struct FPlayerDistanceRules
    {
        float MinDistanceToPlayer;
        float MaxDistanceToPlayer;
        bool bCanSpawnWithoutMatchingPlayerDistance;
        bool bOnlyInSafeZone;
        bool bOnlyInNextSafeZone;
        bool bOnlyInNextSafeZoneIfStormShrinking;
        bool bCheckForActorDensity;
    };

    struct FDensityFilterRules
    {
        FDensityRules DensityRules;
        FPlayerDistanceRules PlayerDistanceRules;
    };

    struct FEventFilterRules
    {
        TArrayView<FFortAthenaLivingWorldEventTagDensityCondition> TagDensityConditions;
        FDensityRules DensityRules;
        float MaxActorDensity;
        FPlayerDistanceRules PlayerDistanceRules;
    };

    struct FEventDataFilterRules
    {
        FWeakObjectPtr EventData;
        FEventFilterRules EventFilterRules;
    };

    static bool HasEventData();

    static bool HasExpectedSpawnCount();

    FSafeZoneRules& GetSafeZoneRules() const;

    FDensityRules& GetDensityRules() const;

    FPlayerDistanceRules& GetPlayerDistanceRules() const;

    FEventFilterRules& GetEventFilterRules() const;

    alignas(void*) uint8 Data[sizeof(FEventDataFilterRules)];
};

struct FFortAthenaLivingWorldPointProviderSpawnLimiter
{
    static UScriptStruct* StaticStruct();

    static FFortAthenaLivingWorldPointProviderSpawnLimiter* Get(const AActor* PointProvider);

    bool CanSpawn(int32 ExpectedSpawnCount);

    int32 CurrentNumberOfSpawn;
};

class IFortAthenaLivingWorldPointProviderInterface
{
public:
    static UClass* StaticClass();

    static bool HasActorDensityComputationRadius();

    static bool HasRequestEnablePointProvider();

    bool GetValidLocation(const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter, float ActorDensityComputationRadius, FVector& OutPosition, FRotator& OutRotation) const;

    void GetFiltersTags(FGameplayTagContainer& FilterTags) const;

    void OnSpawnedActor(AActor* SpawnedActor, const FVector& PositionFromProvider) const;

    void OnSpawnedActorFailed();

    void OnEventRequested();

    void EnablePointProvider();

    EPointProviderEnableResult RequestEnablePointProvider();

    void DisablePointProvider();

    bool IsEnabled(const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter) const;

    void RegisterToLivingWorldManager(AActor* PointProvider);
};
