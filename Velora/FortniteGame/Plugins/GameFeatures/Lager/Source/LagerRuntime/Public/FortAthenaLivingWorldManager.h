#pragma once

#include "Components/ActorComponent.h"
#include "Containers/Queue.h"
#include "Engine/EngineBaseTypes.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "GameplayEffectTypes.h"
#include "GameplayTagContainer.h"
#include "Math/Rotator.h"
#include "Math/Vector.h"
#include "Misc/CoreMiscDefines.h"
#include "UObject/ScriptInterface.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/WeakObjectPtr.h"

class AActor;
class AFortGameStateAthena;
class UAthenaAISpawner;
class UDataTable;
class UFortAthenaLivingWorldConfigData;
class UFortAthenaLivingWorldEncounterInstance;
class UFortAthenaLivingWorldEventData;
class UWorld;
struct FFortAthenaLivingWorldCategory;
struct FFortAthenaLivingWorldDensityGrid;
struct FFortAthenaLivingWorldDespawnCondition;
struct FFortAthenaLivingWorldEvent;
struct FFortAthenaLivingWorldEventDespawnCondition;
struct FFortAthenaLivingWorldEventDataActorSpawnDescription;
struct FFortAthenaLivingWorldPlayerTracker;
struct FFortAthenaLivingWorldPointProviderFilterRules;
enum class EPointProviderEnableResult : uint8;

class UFortAthenaLivingWorldManager : public UActorComponent
{
public:
    struct FLivingWorldPendingSpawnRequest
    {
        int32 RequestID = INDEX_NONE;
        TWeakObjectPtr<AActor> PointProvider;
        FVector Location = FVector(ForceInit);
        float DensityValue = 0.0f;
        float DensityRange = -1.0f;
    };

    struct FLivingWorldEventInstance
    {
        static int32 GetTypeSize();

        static int32 GetRespawnTimeOffset();

        static int32 GetSpawnedActorsOffset();

        static int32 GetSpawnedActorPointProvidersOffset();

        static int32 GetPendingSpawnRequestsOffset();

        static int32 GetEncounterInstanceOffset();

        ~FLivingWorldEventInstance();

        TArray<TWeakObjectPtr<AActor>>& GetSpawnedActors();

        TArray<FScriptInterface>* GetSpawnedActorPointProviders();

        TArray<FLivingWorldPendingSpawnRequest>& GetPendingSpawnRequests();

        UFortAthenaLivingWorldEncounterInstance*& GetEncounterInstance();

        float& GetRespawnTime();

        int32& GetActorCount();

        FFortAthenaLivingWorldCategory* Category;
        FFortAthenaLivingWorldEvent* Event;
        TWeakObjectPtr<UFortAthenaLivingWorldEventData> EventData;
    };

    struct FLivingWorldEventRequestData
    {
        FFortAthenaLivingWorldCategory* Category;
        FFortAthenaLivingWorldEvent* Event;
        TWeakObjectPtr<UFortAthenaLivingWorldEventData> EventData;
        UFortAthenaLivingWorldEncounterInstance* EncounterInstance;
        int32 ActorCountToSpawn;
    };

    struct FLivingWorldPendingActorSpawnEventRequest
    {
        struct FRequestInfo
        {
            FRequestInfo();

            void SetLocation(const FVector& InLocation);

            FScriptInterface& GetPointProvider();

            int32& GetRequestID();

            int32& GetPreRegistrationHandle();

        private:
            template<typename LocationType>
            struct TLayout
            {
                LocationType Location;
                TWeakObjectPtr<AActor> Actor;
                FScriptInterface PointProvider;
                int32 RequestID;
                int32 PreRegistrationHandle;
            };

            alignas(void*) uint8 Data[0x50];
        };

        FLivingWorldEventRequestData RequestData;
        TArray<FRequestInfo> RequestInfos;
        TDelegate<void(const TArray<AActor*>&, bool)> OnSpawned;
    };

    struct FLivingWorldEventRequest
    {
        TWeakObjectPtr<UFortAthenaLivingWorldManager> LivingWorldManager;
        FFortAthenaLivingWorldCategory* Category = nullptr;
        FFortAthenaLivingWorldEvent* Event = nullptr;
        TWeakObjectPtr<UFortAthenaLivingWorldEventData> EventData;
        TWeakObjectPtr<AActor> PointProvider;
        TWeakObjectPtr<UFortAthenaLivingWorldEncounterInstance> EncounterInstance;
        int32 ActorCountToSpawn = 0;
    };

    struct FLivingWorldPendingEQSSpawn
    {
        TWeakObjectPtr<UFortAthenaLivingWorldManager> LivingWorldManager;
        TWeakObjectPtr<AActor> PointProvider;
        TWeakObjectPtr<UClass> SpawnerDataClass;
        TWeakObjectPtr<UClass> ActorClass;
        TWeakObjectPtr<UObject> SpawnAroundEnvironmentQuery;
        FVector DefaultPosition = FVector(ForceInit);
        FRotator DefaultRotation{ 0.0f, 0.0f, 0.0f };
        int32 RequestID = INDEX_NONE;
        int32 QueryID = INDEX_NONE;
        float QueryStartTime = 0.0f;
    };

    struct FLivingWorldEventRuntimeData
    {
        FLivingWorldEventRuntimeData();

        static int32 GetSpawnedCountOffset();

        static int32 GetTotalPointProviderWeightOffset();

        static int32 GetDensityComputationRangeOffset();

        float& GetActivationTime();

        int32& GetSpawnedCount();

        float& GetTotalPointProviderWeight();

        float& GetDensityComputationRange();

    private:
        alignas(float) uint8 Data[0x14];
    };

    struct FLivingWorldActorUpdateInfo
    {
        TWeakObjectPtr<AActor> Actor;
        FFortAthenaLivingWorldEvent* Event = nullptr;
        float IsDespawnCandidateSinceTimestamp = -1.0f;
        TArray<FGameplayTag, TInlineAllocator<1>> TagDensityToUpdate;
    };

    struct FLivingWorldCategoryRuntimeData
    {
        UDataTable* CurrentEventTable = nullptr;
        int32 GameSpawnedCount = 0;
    };

    struct FLivingWorldEventRuntimeDataEntry
    {
        TWeakObjectPtr<UFortAthenaLivingWorldManager> LivingWorldManager;
        const FFortAthenaLivingWorldEvent* Event = nullptr;
        FLivingWorldEventRuntimeData RuntimeData;
    };

    struct FEventRuntimeSpawnData
    {
        struct FActorDescription
        {
            struct FSpawnSettings
            {
                uint8 SpawnAroundEnvironmentQueryRunMode;
                void* SpawnAroundNavigationSourceOverride;
                TArray<uint8> Pad10;
                float DensityValue;
                float DensityRangeOverride;
                bool bSpawnAroundDefaultPoint;
                bool bUpdateDefaultPosition;
                bool bSharePreviousActorEQSResult;
            };

            static int32 GetTypeSize();

            static int32 GetDensityValueOffset();

            static bool HasSpawnSettings();

            FSpawnSettings& GetSpawnSettings();

            uint8 GetSpawnAroundEnvironmentQueryRunMode();

            float GetDensityValue();

            float GetDensityRangeOverride();

            bool GetbSpawnAroundDefaultPoint();

            bool GetbUpdateDefaultPosition();

            bool GetbSharePreviousActorEQSResult();

            TArray<UClass*, TInlineAllocator<1>> SpawnerDataClasses;
            TArray<uint8> TagDensityRegistrations;
            uint8 Pad28[0x10];
            int32 PrefabGuid[4];
            UClass* ActorClass;
            FWeakObjectPtr SpawnAroundEnvironmentQuery;
        };

        FActorDescription& GetActorDescription(int32 Index);

        TArray<FActorDescription> ActorDescriptions;
        uint8 Pad10[0x10];
        FString Name;
        float DensityRange;
        int32 MinActorCount;
        int32 MaxActorCount;
        float Weight;
        int32 EventDataRuntimeIndex;
        int32 ConditionHandle;
    };

    struct FEventDataRuntime
    {
        static int32 GetTypeSize();

        static int32 GetbRequirePointProvidersOffset();

        float GetTotalFilterWeight();

        UObject* GetEventData();

        bool RequiresPointProviders();

        void* GetSpawnerDataFilter();

        TArray<uint8> FilterEntries;
        TArray<FScriptInterface> PointProviders;
        FGameplayTagQuery ProviderFilters;
        FWeakObjectPtr EventData;
        FScriptInterface PointProviderSelector;
        UObject* SpawnerDataFilterClass;
        void* SpawnerDataFilter;
        float TotalFilterWeight;
    };

    struct FEventRuntime
    {
        FEventDataRuntime& GetEventDataRuntime(int32 Index);

        TArray<FEventDataRuntime> EventDataRuntimes;
        TArray<FEventRuntimeSpawnData> SpawnDatas;
        int32 Pad20;
        float ActivationTime;
        float DeactivationTime;
        int32 GameSpawnedActorCount;
        int32 CurrentSpawnedActorCount;
        int32 GameEventInstanceCount;
        int32 CurrentEventInstanceCount;
        int32 ConditionHandle;
        int32 DeactivationReason;
    };

    struct FActorUpdateHandler
    {
        struct FDespawnState
        {
            FFortAthenaLivingWorldDespawnCondition* Condition;
            uint8 QueryState[0x30];
            float CandidateTimestamp;
        };

        struct FConditionContextData
        {
            struct FDataView
            {
                UStruct* Struct;
                void* Object;
                uint8 Type;
            };

            UObject* Schema;
            TArray<FDataView> Views;
        };

        struct FActorInfo
        {
            TArray<int32, TInlineAllocator<2>> DensityTags;
            TArray<FDespawnState> DespawnStates;
            FWeakObjectPtr Actor;
            FFortAthenaLivingWorldEvent* Event;
            float DespawnCandidateTimestamp;
            bool bIsPawn;
        };

        struct FUpdateState
        {
            TArray<int32> DespawnCandidates;
            int32 LastUpdateIndex;
            int32 MaxUpdateCount;
            int32 MaxDespawnCount;
        };

        FUpdateState& GetUpdateState()
        {
            return *(FUpdateState*)((uint8*)&ActorInfoIndices + TGameLayout<TMap<FWeakObjectPtr, int32>>::Size());
        }

        static void BuildWorldConditionContextData(FConditionContextData& OutContextData, AActor* Actor);

        static bool IsDespawnStateTrue(FDespawnState& DespawnState, FConditionContextData& ContextData);

        bool ConfirmDespawnStatus(FActorInfo& ActorInfo, AActor* Actor, float Now, FFortAthenaLivingWorldDespawnCondition*& OutDespawnCondition);

        UFortAthenaLivingWorldManager* LivingWorldManager;
        TSparseArray<FActorInfo> ActorInfos;
        TMap<FWeakObjectPtr, int32> ActorInfoIndices;
    };

    struct FCategoryRuntime
    {
        static int32 GetTypeSize();

        int32& GetGameSpawnedActorCount();

        int32& GetCurrentSpawnedActorCount();

        int32& GetGameEventInstanceCount();

        int32& GetCurrentEventInstanceCount();

        int32& GetConditionHandle();

        TArray<FFortAthenaLivingWorldEvent*> Events;
        uint8 Data[0x28];
    };

    struct FEventRequest
    {
        static int32 GetTypeSize();

        FFortAthenaLivingWorldCategory* Category;
        FFortAthenaLivingWorldEvent* Event;
        FEventRuntimeSpawnData* SpawnData;
        UFortAthenaLivingWorldEncounterInstance* EncounterInstance;
        FScriptInterface PointProvider;
        int32 ActorCount;
        int32 RequestID;
        bool bPad38;
        uint8 Pad39[0x7];
        bool bHasPointProvider;
    };

    struct FEventRuntimeEQSSpawn
    {
        TWeakObjectPtr<UFortAthenaLivingWorldManager> LivingWorldManager;
        TWeakObjectPtr<UClass> SpawnerDataClass;
        TWeakObjectPtr<UClass> ActorClass;
        TWeakObjectPtr<UObject> EnvironmentQuery;
        TWeakObjectPtr<UObject> EventData;
        FVector DefaultPosition = FVector(ForceInit);
        FRotator DefaultRotation{ 0.0f, 0.0f, 0.0f };
        int32 EventRequestID = INDEX_NONE;
        int32 RequestID = INDEX_NONE;
        int32 QueryID = INDEX_NONE;
        float QueryStartTime = 0.0f;
        uint8 RunMode = 0;
        bool bUpdateDefaultPosition = false;
        bool bSharePreviousActorEQSResult = false;
    };

    struct FPendingActorSpawnEventRequest
    {
        struct FActorInfo
        {
            double Location[3];
            int32 PrefabGuid[4];
            FWeakObjectPtr Actor;
            FWeakObjectPtr Spawner;
            UClass* SpawnerDataClass;
            UClass* ActorClass;
            int32 RequestID;
            int32 PreRegistrationHandle;
            TArray<uint64, TInlineAllocator<1>> TagPreRegistrationHandles;
            int32 Index;
        };

        FFortAthenaLivingWorldCategory* Category;
        FFortAthenaLivingWorldEvent* Event;
        FEventRuntimeSpawnData* SpawnData;
        UFortAthenaLivingWorldEncounterInstance* EncounterInstance;
        FScriptInterface PointProvider;
        int32 ActorCount;
        int32 RequestID;
        bool bPad38;
        double Location[3];
        double Rotation[3];
        TArray<FActorInfo> ActorInfos;
        uint8 OnRequestFinished[0x10];
    };

    static bool HasEventRuntimes();

    static bool HasEventRuntimeAnchors();

    static FFortAthenaLivingWorldDensityGrid* (*GetNativeGetTagDensityGrid())(UFortAthenaLivingWorldManager*, const TGameValue<FGameplayTag>*);

    static int32 (*GetNativeGetCategoryActorBudget())(UFortAthenaLivingWorldManager*, FFortAthenaLivingWorldCategory*, FCategoryRuntime*);

    static int32 (*GetNativeGetCategoryEventInstanceBudget())(FFortAthenaLivingWorldCategory*, FCategoryRuntime*);

    static int32 (*GetNativeGetEventActorBudget())(FFortAthenaLivingWorldEvent*, FEventRuntime*, int32);

    static int32 (*GetNativeGetEventInstanceBudget())(FFortAthenaLivingWorldEvent*, FEventRuntime*, int32);

    static FEventRuntime* (*GetNativeFindEventRuntime())(UFortAthenaLivingWorldManager*, const FFortAthenaLivingWorldEvent*, UFortAthenaLivingWorldEncounterInstance*);

    static FCategoryRuntime* (*GetNativeFindCategoryRuntime())(UFortAthenaLivingWorldManager*, const FFortAthenaLivingWorldCategory*);

    static void* (*GetConstructConditionContext())(void*, UObject*);

    static UObject* GetConditionSchema();

    static bool (*GetIsConditionTrue())(void*, int32, void*);

    static void (*GetDestroyActor())(UFortAthenaLivingWorldManager*, AActor*);

    static void (*GetOnSpawnedActorDestroy_Internal())(UFortAthenaLivingWorldManager*, AActor*, bool);

    static bool (*GetIsEventInstanceAllocated())(void*, int32);

    static void (*GetReleaseEventInstance())(UFortAthenaLivingWorldManager*, void*);

    static void (*GetRemoveEventInstance())(void*, int32);

    static bool (*GetShouldSkipPhaseValidation())(UFortAthenaLivingWorldManager*);

    static bool (*GetNativeIsEventActive())(FFortAthenaLivingWorldEvent*, UFortAthenaLivingWorldManager*, FGameplayTagContainer*);

    static void* (*GetConstructPointProviderFilterRules())(FFortAthenaLivingWorldPointProviderFilterRules*, UFortAthenaLivingWorldManager*, FFortAthenaLivingWorldEvent*, UObject*, int32, float, float);

    static void (*GetComputeEventRuntimeSpawnData())(UFortAthenaLivingWorldManager*, void*, FEventRuntime*, void*, int32, bool, void*, TArray<FEventRuntimeSpawnData*>*, TArray<int32>*, float*);

    static UObject* (*GetNativeGetSpawnAction())(UFortAthenaLivingWorldManager*, void*);

    static void (*GetRemovePreRegistrationFromDensityGridAndUpdateDensityReservoir())(UFortAthenaLivingWorldManager*, int32*, UFortAthenaLivingWorldEncounterInstance*, void*);

    static int32 GetNextEventGenerationTimeOffset();

    static int32 GetDestroyedActorTagDensitiesOffset();

    static int32 GetPendingReleasesOffset();

    static int32 GetEventInstanceContainerOffset();

    static int32 GetEventInstanceSize();

    static int32 GetbPendingReleaseOffset();

    static int32 GetEnablePointProviderSlot();

    static int32 GetOnEventFinishedSlot();

    static int32 GetFiltersTagsSlot();

    static int32 GetSpawnActionOnActorSpawnedSlot();

    static const uint8* GetQueryEventBudget();

    static const uint8* GetDestroyEncounterSpawnedActors();

    static const uint8* GetSharedQueryEventBudget();

    static bool HasPairLookups();

    static bool HasValueLookups();

    static const uint8* GetSharedOnActorSpawned();

    static const uint8* GetNotifyActorSpawned();

    static const uint8* GetSharedDestroyEncounterSpawnedActors();

    static const uint8* GetReleaseEncounterEventInstances();

    static const uint8* GetFindPendingRequest();

    static int32 GetTagDensityGridsOffset();

    static uint8* (*GetFindTagDensityGrid())(void*, const TGameValue<FGameplayTag>*);

    static bool HasBudgetResults();

    static bool HasCategoryRuntimeBudgets();

    int32 GetCategoryActorBudget(FFortAthenaLivingWorldCategory* Category, FCategoryRuntime* CategoryRuntime);

    static int32 GetCategoryEventInstanceBudget(FFortAthenaLivingWorldCategory* Category, FCategoryRuntime* CategoryRuntime);

    static int32 GetEventActorBudget(FFortAthenaLivingWorldEvent* Event, FEventRuntime* EventRuntime, int32 SafeZonePhase);

    static int32 GetEventInstanceBudget(FFortAthenaLivingWorldEvent* Event, FEventRuntime* EventRuntime, int32 SafeZonePhase);

    static int32 GetEncounterEventRuntimesOffset();

    void TickEventRuntimes(float DeltaTime);

    void TickGridReadinessGate();

    void ReleasePendingEventInstances();

    void UpdateSpawnedActors();

    void TickDestroyedActorDensities();

    void ProcessEventRuntimeEQSSpawns();

    void OnEventRuntimeEQSFinished(TSharedPtr<FEnvQueryResult> Result);

    void FinishEventRuntimeEQSSpawn(const FEventRuntimeEQSSpawn& EQSSpawn, const FVector* Location);

    void UpdateEncounterInstancesFromRuntimes();

    void GenerateEventsFromRuntimes();

    void ProcessCategory(FFortAthenaLivingWorldCategory* Category, void* ConditionContext);

    void ComputeActiveEvents(const TArray<FFortAthenaLivingWorldEvent*>& Events, UFortAthenaLivingWorldEncounterInstance* EncounterInstance, void* ConditionContext, TArray<FFortAthenaLivingWorldEvent*>& OutActiveEvents, float& OutTotalWeight);

    void GenerateEventRequests(UFortAthenaLivingWorldEncounterInstance* EncounterInstance, FFortAthenaLivingWorldCategory* Category, const TArray<FFortAthenaLivingWorldEvent*>& Events, int32 ActorBudget, int32 EventInstanceBudget, void* ConditionContext);

    FScriptInterface GetRandomPointProviderFromEventDataRuntime(FEventDataRuntime* EventDataRuntime, const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter, int32 StartIndex);

    static FScriptInterface GetRandomPointProviderFromTagQuery(const TArray<FScriptInterface>& PointProviders, const FGameplayTagQuery& TagQuery, const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter, int32 StartIndex);

    static bool IsActivePointProvider(const FScriptInterface& PointProvider, const FGameplayTagQuery& TagQuery, const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter);

    void ProcessPendingEventRequests();

    void ProcessEventRequest(FEventRequest& EventRequest);

    static bool GetAISpawnerDataCullDistance(UClass* AISpawnerDataClass, float& OutCullDistance);

    int32 PreRegisterInDensityGrids(const FVector& Location, float DensityRange, float DensityValue, FEventRuntimeSpawnData::FActorDescription& ActorDescription, UFortAthenaLivingWorldEncounterInstance* EncounterInstance, TArray<uint64, TInlineAllocator<1>>& OutTagPreRegistrationHandles);

    void RemovePreRegistrationFromDensityGrids(FPendingActorSpawnEventRequest::FActorInfo& ActorInfo, UFortAthenaLivingWorldEncounterInstance* EncounterInstance);

    int32 RequestSpawnToAISpawnerSystem(UAthenaAISpawner* AISpawner, const FVector& Location, const FRotator& Rotation, UClass* SpawnerDataClass, UClass* ActorClass, UObject* EventData, AActor*& OutSpawnedActor, bool& bOutCompleted);

    bool SelectDataToSpawn(FEventRuntimeSpawnData::FActorDescription& ActorDescription, FEventDataRuntime* EventDataRuntime, UClass*& OutSpawnerDataClass, UClass*& OutActorClass);

    void CancelEventRequest(const FEventRequest& EventRequest);

    void ReturnSpawnedCountToRuntime(const FEventRequest& EventRequest);

    void RegisterStaticPointProviders();

    void RegisterStaticPointProvider(AActor* PointProvider);

    static void (*GetAddWorldPatrolPaths())(UFortAthenaLivingWorldManager*);

    int32 GetTotalActorCount();

    FEventRuntime* FindEventRuntime(const FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEncounterInstance* EncounterInstance);

    FCategoryRuntime* FindCategoryRuntime(const FFortAthenaLivingWorldCategory* Category);

    TMap<const FFortAthenaLivingWorldCategory*, FCategoryRuntime>& GetCategoryRuntimes();

    TMap<const FFortAthenaLivingWorldEvent*, FEventRuntime>& GetEventRuntimes();

    TArray<FEventRequest>& GetPendingEventRequests();

    FEventRequest GetPendingEventRequest(int32 Index);

    void AddPendingEventRequest(const FEventRequest& EventRequest);

    void RemovePendingEventRequests(int32 Index, int32 Count);

    TArray<FPendingActorSpawnEventRequest>& GetPendingActorSpawnRequests();

    static EPointProviderEnableResult (*GetNativeRequestEnablePointProvider())(UFortAthenaLivingWorldManager*, const FScriptInterface*);

    static void (*GetNativeDisablePointProvider())(UFortAthenaLivingWorldManager*, const FScriptInterface*);

    void EnablePointProvider(const FScriptInterface& PointProvider);

    void DisablePointProvider(const FScriptInterface& PointProvider);

    void AddPointProviderToEventRuntime(const FScriptInterface& PointProvider);

    void RemovePointProviderFromEventRuntime(const FScriptInterface& PointProvider);

    static UClass* StaticClass();

    static int32 GetEventInstancesOffset();

    static int32 GetPendingActorSpawnEventRequestsOffset();

    static int32 GetPendingEventRequestsOffset();

    static int32 GetOnSpawnedActorFailedSlot();

    static void LivingWorldManagerRegisterPointProvider(AActor* PointProvider);

    static void LivingWorldManagerUnregisterPointProvider(AActor* PointProvider);

    void AddRegisteredPointProvider();

    bool IsLivingWorldEnabled();

    void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction);

    void GenerateEvents();

    void GenerateEventRequests(UFortAthenaLivingWorldEncounterInstance* EncounterInstance, FFortAthenaLivingWorldCategory* Category, UDataTable* EventTable);

    void UpdateEncounterInstances();

    int32 ComputeCategoryRemainingBudget(FFortAthenaLivingWorldCategory* Category);

    void ProcessEventRequests();

    void UpdateActorsInfo();

    void DespawnActors();

    bool IsActorCandidateForDespawn(AActor* Actor, FFortAthenaLivingWorldEventDespawnCondition* DespawnCondition);

    void ProcessEQSRequests();

    void OnEQSRequestFinished(TSharedPtr<FEnvQueryResult> Result);

    void SpawnFromEQSRequest(const FLivingWorldPendingEQSSpawn& PendingEQSSpawn, const FVector* Location);

    void OnActorSpawned(AActor* SpawnedActor, int32 RequestID);

    void OnActorSpawned(FLivingWorldEventInstance& EventInstance, AActor* SpawnedActor, AActor* PointProvider, const FVector& PositionFromProvider, float DensityValue, float DensityRange);

    void ComputeActiveEvents(UDataTable* EventTable, TArray<FFortAthenaLivingWorldEvent*>& ActiveEvents, float& TotalWeight, UFortAthenaLivingWorldEncounterInstance* EncounterInstance);

    bool IsEventActive(FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEventData* EventData);

    int32 GetEventBudget(FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEncounterInstance* EncounterInstance);

    int32 GetActorCount(const FFortAthenaLivingWorldCategory* Category, const FFortAthenaLivingWorldEvent* Event);

    int32 GetTotalEncounterInstanceActorCount(UFortAthenaLivingWorldEncounterInstance* EncounterInstance);

    AActor* GetRandomPointProvider(const FGameplayTagQuery& ProviderFiltersTagQuery, const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter, UFortAthenaLivingWorldEncounterInstance* EncounterInstance, FLivingWorldEventRuntimeData& RuntimeData);

    bool RequestSpawnToAISpawnerSystem(const FLivingWorldEventRequest& EventRequest);

    UClass* GetSpawnerDataClass(FFortAthenaLivingWorldEventDataActorSpawnDescription& ActorDescription);

    FLivingWorldEventRuntimeData& FindOrCreateEventRuntimeData(const FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEncounterInstance* EncounterInstance);

    FLivingWorldCategoryRuntimeData* FindOrCreateCategoryRuntimeData(const FFortAthenaLivingWorldCategory* Category);

    UFortAthenaLivingWorldConfigData* GetConfig();

    void AddPointProvider(AActor* PointProvider);

    void RemovePointProvider(AActor* PointProvider);

    TSoftObjectPtr<UFortAthenaLivingWorldConfigData>& GetLagerConfig();

    FScalableFloat& GetLagerEnabled();

    bool HasPointProviderInterfaces();

    TArray<AActor*>& GetPointProviders();

    TArray<FScriptInterface>& GetPointProviderInterfaces();

    TArray<UClass*>& GetLoadedSpawnerDataClass();

    AFortGameStateAthena* GetCachedGameState();

    void SetCachedGameState(AFortGameStateAthena* GameState);

    FFortAthenaLivingWorldPlayerTracker* GetPlayerTracker();

    TArray<AActor*>& GetRuntimePointProviderList();

    TArray<UFortAthenaLivingWorldEncounterInstance*>& GetRunningEncounterInstances();

    TRuntimeSizedArray<FLivingWorldEventInstance>& GetEventInstances();

    TArray<FLivingWorldPendingActorSpawnEventRequest>& GetPendingActorSpawnEventRequests();

    TQueue<FLivingWorldActorUpdateInfo>* GetActorInfoUpdateQueue();

    float& GetNextEventGenerationTime();

    FGameplayTagContainer& GetPlaylistContextTags();

    UWorld** GetCachedWorld();

    AActor* GetEQSHelper();

    FFortAthenaLivingWorldDensityGrid* GetActorDensityGrid();

    FFortAthenaLivingWorldDensityGrid* GetTagDensityGrid(const FGameplayTag& Tag);

    TArray<AActor*>* GetSpawnedPawns();

    float GetActorDensity(const FVector& Location, float Radius);

    int32 GetActorDensityBudget(const FVector& Location, float Radius);

    float GetMaxActorDensity();

    void ClusterPoints(const TArray<FVector>& Points, TArray<FVector>& ClusteredPoints);

private:
    static TArray<FLivingWorldEventRuntimeDataEntry> EventRuntimeData;

    static TArray<FLivingWorldEventRequest> PendingEventRequests;

    static TArray<FLivingWorldPendingEQSSpawn> PendingEQSSpawns;

    static TArray<FEventRuntimeEQSSpawn> PendingEventRuntimeEQSSpawns;

    static TArray<FLivingWorldActorUpdateInfo> ActorToDespawnQueue;

    static int32 NextEQSSpawnRequestID;
};
