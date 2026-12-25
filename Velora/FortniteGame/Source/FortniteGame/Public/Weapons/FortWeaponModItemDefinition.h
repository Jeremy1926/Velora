#pragma once

#include "Items/FortWorldItemDefinition.h"
#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "Containers/Array.h"
#include "Containers/UnrealString.h"
#include "GameplayTagContainer.h"

class AFortPickup;
class AFortPlayerStateAthena;
class AFortWeapon;
class UFortWeaponItemDefinition;
class UFortWeaponModItemDefinition;
struct FFortItemEntry;
struct FFrame;
enum class EFortRarity : uint8;

struct FFortWeaponModSlot
{
    UFortWeaponModItemDefinition* WeaponMod;
    bool bIsDynamic;
};

struct FFortSavedWeaponModSlot
{
    FFortSavedWeaponModSlot(const FFortWeaponModSlot& InSlot);

    FString WeaponModTemplateID;
    bool bIsDynamic;
};

struct FFortModSetModEntry
{
    UFortWeaponModItemDefinition* ModDefinition;
};

struct FFortWeaponModSetRow : public FTableRowBase
{
    static UScriptStruct* StaticStruct();

    FGameplayTag GetBucketTag() const;

    class UFortWeaponModSetData* GetSet() const;

    float GetRandomWeight() const;
};

struct FDataRegistryCacheGetResult
{
    uint8 ItemStatus;
    uint8 VersionSource;
    int32 CacheVersion;
};

struct FDataRegistryId
{
    static int32 GetTypeSize();
};

template<>
class TArray<FDataRegistryId, FDefaultAllocator> : public TRuntimeSizedArray<FDataRegistryId>
{
};

class UFortWeaponModItemDefinition : public UFortWorldItemDefinition
{
public:
    static UClass* StaticClass();

    FGameplayTag GetModSlot() const;

    bool CanBeUsedByWeaponDefinition(const UFortWeaponItemDefinition* WeaponDefinition) const;
};

class UFortWeaponModSetData : public UDataAsset
{
public:
    static UClass* StaticClass();

    const TArray<FFortModSetModEntry>* GetModsForRarity(EFortRarity Rarity) const;

    bool ApplyModSetToItemEntry(FFortItemEntry& ItemEntry) const;
};

class UFortWeaponPickupSpawnModData : public UDataAsset
{
public:
    static UClass* StaticClass();

    UDataTable* GetModSetDataTable() const;
};

class UFortWeaponModManager : public UObject
{
public:
    static UClass* StaticClass();

    static UFortWeaponModManager* Get(const UObject* WorldContextObject);

    UFortWeaponPickupSpawnModData* GetAutoApplyModDataAsset() const;

    TArray<const FFortWeaponModSetRow*> GetModSetRows() const;

    const UFortWeaponModSetData* TryGetRandomModSetForWeaponItemDefinition(const UFortWeaponItemDefinition* WeaponItemDefinition) const;

    bool TryApplyRandomModSetToItemEntry(FFortItemEntry& ItemEntry) const;
};

class UFortWeaponModFunctionLibrary : public UObject
{
public:
    static bool ApplyWeaponModToItemEntry(FFortItemEntry& ItemEntry, UFortWeaponModItemDefinition* WeaponMod);

    static bool ApplyModSetToItemEntry(const UFortWeaponModSetData* ModSet, FFortItemEntry& ItemEntry);

    static bool TryAddWeaponMod(UFortWeaponModItemDefinition* WeaponMod, AFortWeapon* Weapon);

    static bool TryRemoveWeaponMod(UFortWeaponModItemDefinition* WeaponMod, AFortWeapon* Weapon);

    static void AssignPlayerNameToItemEntry(AFortPlayerStateAthena* PlayerState, FFortItemEntry& ItemEntry);

    static void AssignPlayerNameToWeapon(AFortPlayerStateAthena* PlayerState, AFortWeapon* Weapon);

    static void RemoveModSetNameFromItemEntry(FFortItemEntry& ItemEntry);

    static void RemoveModSetNameFromWeapon(AFortWeapon* Weapon);

    static const UFortWeaponModSetData* GetRandomWeaponModSetData(const UObject* WorldContext, const UFortWeaponItemDefinition* WeaponItemDefinition);

    void execGetRandomWeaponModSetData(FFrame& Stack, void* const Z_Param__Result);

    static void ApplyModSetToPickup(const UFortWeaponModSetData* ModSet, AFortPickup* WeaponPickup);

    void execApplyModSetToPickup(FFrame& Stack, void* const Z_Param__Result);
};
