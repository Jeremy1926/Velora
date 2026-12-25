#pragma once

#include "Containers/Array.h"
#include "Engine/DataAsset.h"
#include "GameplayEffectTypes.h"
#include "UObject/Object.h"
#include "UObject/ScriptDelegates.h"
#include "UObject/ScriptInterface.h"
#include "UObject/SoftObjectPtr.h"

class AActor;
class UDataTable;
struct FFrame;
struct FFortAthenaLivingWorldCategory;
struct FFortAthenaLivingWorldEvent;

struct FFortAthenaLivingWorldEncounterStage
{
    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    TSoftObjectPtr<UDataTable>& GetEventTable();

    bool GetbUseDataRegistry();

    static void (*GetForEachRegistryEvent())(void*, const FString&, void*);

    static void AddRegistryEvent(TArray<FFortAthenaLivingWorldEvent*>* Events, const FName* EventName, FFortAthenaLivingWorldEvent* Event);

    void GetRegistryEvents(TArray<FFortAthenaLivingWorldEvent*>& OutEvents);

    FScalableFloat& GetMaximumConcurrentNumberOfAI();
};

class UFortAthenaLivingWorldEncounter : public UDataAsset
{
public:
    static UClass* StaticClass();

    FScalableFloat& GetIntervalBetweenEventGeneration();

    TRuntimeSizedArray<FFortAthenaLivingWorldEncounterStage>& GetStages();
};

class UFortAthenaLivingWorldEncounterInstance : public UObject
{
public:
    static UClass* StaticClass();

    static bool HasEventRuntimeAnchors();

    int32 GetTotalActorCount();

    void execGetTotalActorCount(FFrame& Stack, void* const Z_Param__Result);

    void TryAddActivePointProvider(const FScriptInterface& PointProvider);

    void RemoveActivePointProvider(const FScriptInterface& PointProvider);

    TSoftObjectPtr<UFortAthenaLivingWorldEncounter>& GetEncounterDefinition();

    FScalableFloat* GetIntervalBetweenEventGeneration();

    TRuntimeSizedArray<FFortAthenaLivingWorldEncounterStage>* GetStages();

    TArray<FScriptInterface>& GetOriginalPointProviders();

    TArray<FScriptInterface>& GetRegisteredPointProviders();

    AActor* GetActorDensityReservoir();

    static int32 GetCategoryOffset();

    FFortAthenaLivingWorldCategory*& GetCategory();

    int32& GetCurrentStageIndex();

    static int32 GetLastGenerationTimeOffset();

    float& GetLastGenerationTime();

    bool GetbIsPaused();

    FMulticastScriptDelegate& GetOnActorSpawned();

    void* GetEventRuntimeDataMap();
};
