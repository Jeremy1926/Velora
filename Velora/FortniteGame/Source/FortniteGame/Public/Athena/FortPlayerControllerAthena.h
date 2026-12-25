#pragma once

#include "Player/FortPlayerControllerPvP.h"
#include "UObject/PrimaryAssetId.h"

class AController;
class AFortBroadcastRemoteClientInfo;
class AFortPlayerState;
class UAthenaBackpackItemDefinition;
class UAthenaCharacterItemDefinition;
class UAthenaGliderItemDefinition;
class UAthenaMarkerComponent;
class UAthenaPickaxeItemDefinition;
class UAthenaSkyDiveContrailItemDefinition;
class UFortWorldItem;
class UFortWorldItemDefinition;
struct FGameplayTag;

struct FFortAthenaLoadout
{
    static UScriptStruct* StaticStruct();

    UAthenaCharacterItemDefinition*& GetCharacter();

    UAthenaGliderItemDefinition*& GetGlider();

    UAthenaSkyDiveContrailItemDefinition*& GetSkyDiveContrail();

    UAthenaBackpackItemDefinition*& GetBackpack();

    UAthenaPickaxeItemDefinition*& GetPickaxe();
};

struct FCosmeticLoadoutSlot
{
    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    FPrimaryAssetId GetPendingEquippedItemDefinitionId() const;
};

template<>
class TArray<FCosmeticLoadoutSlot, FDefaultAllocator> : public TRuntimeSizedArray<FCosmeticLoadoutSlot>
{
};

struct FCosmeticLoadout
{
    const TArray<FCosmeticLoadoutSlot>& GetSlots() const;
};

struct FCosmeticLoadoutChanges;

struct FCosmeticLoadoutActiveArchetype
{
    FCosmeticLoadoutActiveArchetype(const FCosmeticLoadoutActiveArchetype& Other);

    static int32 GetTypeSize();
};

template<>
class TArray<FCosmeticLoadoutActiveArchetype, FDefaultAllocator> : public TRuntimeSizedArray<FCosmeticLoadoutActiveArchetype>
{
};

struct FQuickBarEquippedItemGuids
{
    static UScriptStruct* StaticStruct();
};

class AFortPlayerControllerAthena : public AFortPlayerControllerPvP
{
public:
    typedef AFortPlayerControllerPvP Super;

    static UClass* StaticClass();

    void ServerUpdatePrimaryQuickBarSlots_Implementation(const FQuickBarEquippedItemGuids& SlotItemGuids);

    void ServerAttemptInventoryDropAndUpdatePrimaryQuickbarSlots_Implementation(FGuid ItemGuid, int32 Count, bool bTrash, const FQuickBarEquippedItemGuids& SlotItemGuids);

    void ServerRestartPlayer_Implementation();

    void ServerAttemptAircraftJump(const FRotator& ClientRotation);

    void OnPawnDied(AFortPlayerPawn* KilledPawn, float Damage, const FGameplayTagContainer& InTags, const FGameplayEffectContextHandle& EffectContext, AController* EventInstigator, AActor* DamageCauser, AController* DBNOFinisher);

    void FixupInvalidRespawnStats();

    bool GetMarkedAlive() const;

    void SetMatchPlacement(int32 Placement);

    FFortAthenaLoadout* GetCustomizationLoadout();

    UAthenaPickaxeItemDefinition* GetCustomizationPickaxe();

    void GivePickaxe();

    void RemoveReplacedPickaxe(UAthenaPickaxeItemDefinition* Pickaxe);

    void OnCosmeticLoadoutChanged(const FCosmeticLoadout& Loadout, const FCosmeticLoadoutChanges& Changes);

    void ServerSetMultiProductCosmeticLoadout_Implementation(const FCosmeticLoadout& Loadout, const TArray<FCosmeticLoadoutActiveArchetype>& Archetypes, uint32 ShuffleValue);

    void ClientEquipItem(const FGuid& ItemGuid, bool bForceExecution);

    void ClientReportPhaseFound(const FString& Phase);

    UAthenaMarkerComponent* GetMarkerComponent() const;

    uint8 GetSquadId() const;

    AFortPlayerState* GetSkydiveLeader() const;

    AFortBroadcastRemoteClientInfo* GetBroadcastRemoteClientInfo() const;

    void ServerThankBusDriver_Implementation();

    void ServerThankBusDriverCheck_Implementation();

    void RespawnPlayerAfterDeath(const FGameplayTag& RespawnReason, bool bEnterSkydiving, bool bPeformValidRespawnCheck);

    static bool ExternalShouldAlwaysDropItemOnDeathOrLogout(const UFortWorldItem* Item, bool bIgnoreItemMutators);

    static void ExternalShouldDropOrDestroyByItemType(AController* Controller, const UFortWorldItemDefinition* ItemDefinition, bool* bShouldDrop, bool* bShouldDestroy);

    void ServerUpdateLevelStreamingHandshakeData_Implementation(bool bClientLevelStreamingState);

    FSimpleMulticastDelegate& GetOnLevelStreamingCompleted();

    void ServerClientIsReadyToRespawn_Implementation();

    void ServerEnteredCameraMode_Implementation();

    void ServerEnteredCursorMode_Implementation();
};
