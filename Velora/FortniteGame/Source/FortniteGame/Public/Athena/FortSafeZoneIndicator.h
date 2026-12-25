#pragma once

#include "Delegates/Delegate.h"
#include "GameFramework/Actor.h"

class AFortSafeZoneIndicatorFuture;
class UScriptStruct;
enum class EFortSafeZoneState : uint8;

struct FFortSafeZonePhaseInfo
{
    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    int32 GetStormDamageLevel() const;

    void SetStormDamageLevel(int32 InStormDamageLevel);

    void SetDamageInfo(float InDamage, bool bInPercentageBasedDamage);

    int32& GetMegaStormGridCellThickness();

    FVector3d Center;
    float Radius;
    float WaitTime;
    float ShrinkTime;
};

template<>
class TArray<FFortSafeZonePhaseInfo, FDefaultAllocator> : public TRuntimeSizedArray<FFortSafeZonePhaseInfo>
{
};

class AFortSafeZoneIndicator : public AActor
{
public:
    static UClass* StaticClass();

    static TMulticastDelegate<void, EFortSafeZoneState>& GetOnSafeZoneStateChanged();

    void InitializeWithMapDefaultPhases();

    void StartPhase(int32 InPhaseIndex);

    bool ConstructMapDefaultPhase(int32 PhaseToConstruct, FFortSafeZonePhaseInfo& OutConstructedPhase) const;

    int32 GetPhaseDamageLevel() const;

    void SetSafeZoneRadiusAndCenter(float InRadius, const FVector& InLocation);

    void OffsetShrinkTimesFromServerTime(float Offset);

    void SetShrinkDuration(float ShrinkDuration);

    float GetShrinkDuration();

    void OnSafeZoneTimerPauseChanged(bool bIsPaused);

    float& GetSafeZoneStartShrinkTime();

    float& GetSafeZoneFinishShrinkTime();

    float& GetTimeRemainingWhenPhasePaused();

    float& GetNextNextRadius();

    FVector GetNextNextCenter();

    void SetNextNextCenter(const FVector& InNextNextCenter);

    void SetNextCenter(const FVector& InNextCenter);

    void SetRadius(float InRadius);

    float GetRadius();

    FVector GetNextCenter();

    int32 GetCurrentPhase() const;

    void SetCurrentPhase(int32 InCurrentPhase);

    void SetPhaseCount(int32 InPhaseCount);

    void SetCurrentDamageInfo(const FFortSafeZonePhaseInfo& InPhase);

    TArray<FFortSafeZonePhaseInfo>& GetSafeZonePhases() const;

    AFortSafeZoneIndicatorFuture* GetFutureReplicator() const;
};
