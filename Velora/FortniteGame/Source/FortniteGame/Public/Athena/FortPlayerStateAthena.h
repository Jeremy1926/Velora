#pragma once

#include "Player/FortPlayerStatePvP.h"
#include "Delegates/Delegate.h"

class AActor;
class ABuildingContainer;
class ABuildingGameplayActorSpawnChip;
class AFortPlayerPawnAthena;
class UScriptStruct;
struct FGameplayTagContainer;
struct FVector;
enum class EDeathCause : uint8;

struct FFortRespawnData
{
    static UScriptStruct* StaticStruct();

    bool& GetClientIsReady();
};

struct FDeathInfo
{
    FDeathInfo();

    FDeathInfo(const FDeathInfo&) = delete;

    ~FDeathInfo();

    static UScriptStruct* StaticStruct();

    void SetFinisherOrDowner(AActor* InFinisherOrDowner);

    AActor** GetDowner();

    void SetDBNO(bool bInDBNO);

    EDeathCause& GetDeathCause();

    float* GetDistance();

    void SetDeathLocation(const FVector& InDeathLocation);

    void SetInitialized(bool bInInitialized);

    int32* GetDeathCircumstance();

    FGameplayTagContainer* GetDeathTags();

    FGameplayTagContainer* GetFinisherOrDownerTags();

    FGameplayTagContainer* GetVictimTags();

private:
    uint8 Data[0xC0];
};

class AFortPlayerStateAthena : public AFortPlayerStatePvP
{
public:
    static UClass* StaticClass();

    static EDeathCause ToDeathCause(const FGameplayTagContainer& InTags, bool bWasDBNO);

    static int32 ToDeathCircumstance(AFortPlayerPawnAthena* Pawn);

    static bool HasSquadSpecificContainers();

    static TMulticastDelegate<void, int32, ABuildingContainer*>& GetNotifySquadSpecificContainerSpawned();

    static TMulticastDelegate<void, int32, ABuildingContainer*>& GetNotifySquadSpecificContainerDestroyed();

    static TMulticastDelegate<void, AFortPlayerStateAthena*, ABuildingGameplayActorSpawnChip*>* GetNotifyRebootCardSpawned();

    static TMulticastDelegate<void, AFortPlayerStateAthena*, ABuildingGameplayActorSpawnChip*>* GetNotifyRebootCardDestroyed();

    static TMulticastDelegate<void, uint8, ABuildingGameplayActorSpawnChip*>* GetNotifySquadRebootCardSpawned();

    static TMulticastDelegate<void, uint8, ABuildingGameplayActorSpawnChip*>* GetNotifySquadRebootCardDestroyed();

    FDeathInfo& GetDeathInfo();

    void InitializeDeathInfo(const FDeathInfo& NewDeathInfo);

    void ClientReportKill(AFortPlayerStateAthena* Player);

    void ClientReportTeamKill(int32 TeamKills);

    int32& GetKillScore();

    int32& GetTeamKillScore();

    uint8 GetSquadId() const;

    uint8 GetTeamIndex() const;

    int32 GetPlace() const;

    void PlayerPawnRebooted();

    int32& GetRebootCounter();

    bool IsTeamOutOfGame() const;

    FFortRespawnData& GetRespawnData();

    void SetThankedBusDriver(bool bInThankedBusDriver);

    bool GetThankedBusDriver() const;

    void OnInteractionEventOccurred(const FGameplayTagContainer& InteractionTargetTags);
};
