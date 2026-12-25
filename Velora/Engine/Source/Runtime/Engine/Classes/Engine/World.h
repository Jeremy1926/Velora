#pragma once

#include "Delegates/Delegate.h"
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/EngineTypes.h"
#include "Engine/PendingNetGame.h"
#include "CollisionQueryParams.h"

class AActor;
class AGameModeBase;
class AGameNetworkManager;
class AGameStateBase;
class APawn;
class AWorldSettings;
class FTimerManager;
class UAISystemBase;
class UGameInstance;
class ULevel;
class ULevelStreaming;
class UNetDriver;
struct FCollisionShape;
struct FHitResult;
struct FQuat;
struct FRegisterComponentContext;
struct FRotator;
struct FTransform;
struct FURL;
struct FVector;

struct FActorSpawnParameters
{
    FActorSpawnParameters();

    FName Name;
    AActor* Template;
    AActor* Owner;
    APawn* Instigator;
    ULevel* OverrideLevel;
    ESpawnActorCollisionHandlingMethod SpawnCollisionHandlingOverride;

private:
    uint16 bRemoteOwned : 1;

public:
    uint16 bNoFail : 1;
    uint16 bDeferConstruction : 1;
    uint16 bAllowDuringConstructionScript : 1;
    EObjectFlags ObjectFlags;
};

struct FLevelCollection
{
public:
    ELevelCollectionType GetType() const
    {
        return CollectionType;
    }

    void SetNetDriver(UNetDriver* const InNetDriver)
    {
        NetDriver = InNetDriver;
    }

private:
    ELevelCollectionType CollectionType;
    AGameStateBase* GameState;
    UNetDriver* NetDriver;
};

class AServerStreamingLevelsVisibility
{
public:
    static AServerStreamingLevelsVisibility* SpawnServerActor(const UWorld* World);
};

class UWorld final : public UObject, public FNetworkNotify
{
public:
    static UClass* StaticClass();

    struct FActorsInitializedParams
    {
        UWorld* World;
        bool ResetTime;
    };

    DECLARE_MULTICAST_DELEGATE_OneParam(FOnActorsInitialized, const FActorsInitializedParams&);

    AActor* SpawnActor(UClass* InClass, FTransform const* UserTransformPtr, const FActorSpawnParameters& SpawnParameters = FActorSpawnParameters());

    AActor* SpawnActor(UClass* Class, FVector const* Location = nullptr, FRotator const* Rotation = nullptr, const FActorSpawnParameters& SpawnParameters = FActorSpawnParameters());

    bool SweepSingleByChannel(FHitResult& OutHit, const FVector& Start, const FVector& End, const FQuat& Rot, ECollisionChannel TraceChannel, const FCollisionShape& CollisionShape, const FCollisionQueryParams& Params = FCollisionQueryParams::DefaultQueryParam, const FCollisionResponseParams& ResponseParam = FCollisionResponseParams::DefaultResponseParam) const;

    AGameModeBase* GetAuthGameMode() const;

    AGameStateBase* GetGameState() const;

    UObject* GetSubsystemBase(UClass* SubsystemClass) const;

    UAISystemBase* GetAISystem() const;

    UGameInstance* GetGameInstance() const;

    FTimerManager& GetTimerManager() const;

    AGameNetworkManager* GetNetworkManager() const;

    ULevel* GetPersistentLevel() const;

    ULevel* GetCurrentLevelPendingVisibility() const;

    const TArray<ULevelStreaming*>& GetStreamingLevels() const;

    ULevel* GetCurrentLevelPendingInvisibility() const;

    bool IsMakingLevelVisible(const ULevel* Level) const;

    bool IsMakingLevelInvisible(const ULevel* Level) const;

    float GetTimeSeconds() const;

    AWorldSettings* GetWorldSettings(bool bCheckStreamingPesistent = false, bool bChecked = true) const;

    UNetDriver* GetNetDriver() const;

    UNetDriver* GetDemoNetDriver() const;

    AServerStreamingLevelsVisibility* GetServerStreamingLevelsVisibility() const;

    void SetServerStreamingLevelsVisibility(AServerStreamingLevelsVisibility* InServerStreamingLevelsVisibility);

    void SetNetDriver(UNetDriver* NewDriver);

    ENetMode InternalGetNetMode() const;

    ENetMode AttemptDeriveFromURL() const;

    static int32 PatchInlinedNetMode();

    void SetNextSwitchCountdown(float InNextSwitchCountdown);

    FLevelCollection* FindCollectionByType(const ELevelCollectionType InType);

    void InitializeActorsForPlay(const FURL& InURL, bool bResetTime, FRegisterComponentContext* Context);

    void UpdateWorldComponents(bool bRerunConstructionScripts, bool bCurrentLevelOnly, FRegisterComponentContext* Context);

    bool Listen(FURL& InURL);

    void BeginTearingDown();

    bool AreActorsInitialized() const;

    FOnActorsInitialized& GetOnActorsInitialized();
};
