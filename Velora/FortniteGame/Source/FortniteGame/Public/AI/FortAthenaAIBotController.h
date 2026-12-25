#pragma once

#include "AIController.h"
#include "Containers/Array.h"
#include "Misc/Optional.h"
#include "Pawns/FortPawn.h"
#include "Delegates/Delegate.h"
#include "Math/Vector.h"
#include "Misc/Guid.h"

class AFortInventory;
class AFortPawn;
class AFortPlayerPawn;
class UAthenaPickaxeItemDefinition;
class UBehaviorTree;
class UFortAthenaAIBotInventoryItems;
class UFortAthenaAIRuntimeParameters_Inventory;
class UFortAthenaAIRuntimeParametersComponent;
class UFortBotNameSettings;
class UFortControllerComponent_AISprint;
class UFortHero;
class UFortItem;
class UFortItemDefinition;
class UFortMontageItemDefinitionBase;
class AFortWeapon;
class UFortWeaponItemDefinition;
class UFortWorldItem;
class UScriptStruct;
struct FFortAthenaLoadout;
struct FFortBotTargetHandler;
struct FGameplayTagQuery;
struct FItemAndCount;
struct FVector;
enum class EFortItemType : uint8;
enum class EFortWeaponType : uint8;

enum class EAlertLevel : uint8
{
    Unaware,
    Suspicious,
    LostTarget,
    Threatened,
    Count,
};

enum class EReachLocationValidationMode : uint8
{
    None,
    Storm,
    Leash,
    SoftLeash,
};

struct FFortBotInventoryInfo
{
    static UScriptStruct* StaticStruct();

    UFortItemDefinition*& GetItemDefinition();

    UFortWorldItem*& GetFortItem();

    EFortItemType* GetItemType();

    EFortWeaponType* GetWeaponType();

    bool IsUsable() const;
};

class AFortAthenaAIBotController : public AAIController
{
public:
    static UClass* StaticClass();

    bool CreateInventory();

    void GiveInventory(const TArray<FItemAndCount>& Items, bool bEquipBestWeapon);

    void InitializeInventory(UFortAthenaAIBotInventoryItems* InStartupInventory);

    void AddStartingItemsToInventory(bool bEquipBestWeapon = true);

    AFortWeapon* EquipBestWeaponAfterStartingItems(bool bUpdateBB);

    static bool HasRuntimeInventoryRestrictions();

    static bool EquipBestWeaponUpdatesBlackboard();

    static const TArray<FItemAndCount>* InitializingInventoryItems;

    AFortWeapon* EquipBestWeapon(bool bUpdateBB);

    void PlayEmote(const UFortMontageItemDefinitionBase* EmoteAsset);

    void InitializeSkills(const float* InSkill, const TArray<UClass*>* InSkillSets);

    void SetVehicleSkillSets(const TArray<UClass*>& InVehicleSkillSetClasses);

    void SetHaveInfiniteFuelOnVehicle(bool bInSetInfiniteFuel);

    bool WouldItemFitInBotInventory(UFortWorldItem* Item, int32& OutSlotIndex, bool& bOutIsItemSupported);

    void ApplyCharacterCustomization(const FFortAthenaLoadout* InCustomizationLoadout, const UFortBotNameSettings* InBotNameSettings, bool bRequiresUniqueNetId);

    UFortHero* GetOrInitializeHero();

    FFortBotInventoryInfo& GetSlotItems(int32 Index);

    bool GetbAllowUnsupportedItemsInDefaultInventory() const;

    bool IsAnAthenaGameParticipant() const;

    AFortInventory*& GetInventory();

    AFortPlayerPawn* GetPlayerBotPawn() const;

    EAlertLevel GetAlertLevel() const;

    AActor* GetCurrentTarget() const;

    UFortControllerComponent_AISprint* GetAISprintComponent() const;

    TOptional<EFortMovementStyle::Type>& GetMovementStyleOverride();

    void SetMovementStyleOverride(TOptional<EFortMovementStyle::Type> InMovementStyleOverride);

    EReachLocationValidationMode GetReachLocationValidationMode() const;

    UFortAthenaAIRuntimeParametersComponent* GetCachedAIRuntimeParametersComponent() const;

    UFortAthenaAIBotInventoryItems* GetStartupInventory() const;

    UBehaviorTree* GetBehaviorTree() const;

    UAthenaPickaxeItemDefinition* GetPickaxe();

    void* DropInventoryItems(void* OutPickupsOrFortPawn, void* FortPawnOrPickupPostSpawnDelegate);

    UFortAthenaAIRuntimeParameters_Inventory* GetCachedInventoryRuntimeParameters() const;

    UWorld* GetWorldOnLootDrop();

    void DropLootInfoOnDeath(AFortPawn* Pawn);

    bool IsAggressive() const;

    EFortWeaponType GetCurrentWeaponType();

    float EvaluateDistanceToTarget(const AActor* TargetActor, float* OutDistance2D, const FVector& TargetOffset);

    FFortBotTargetHandler& GetTargetHandler();

    const float* GetSightRates() const;

    UFortWorldItem* GetCurrentWeaponItem();

    UFortWorldItem* FindWeaponItemToReload();

    UFortWorldItem* GetSlotItemByTagQuery(const FGameplayTagQuery& TagQuery) const;

    AFortWeapon* GetOrCreateWeapon(const UFortWeaponItemDefinition* WeaponDefinition, const FGuid& ItemGuid, const FGuid& TrackerGuid);

    bool EstimateIfSafeToReachLocation(const FVector& Location, float& OutTimeMargin, float& OutTimeFromStorm);

    TMulticastDelegate<void, const TArray<UFortItem*>&, const TArray<UFortItem*>&, const TArray<UFortItem*>&>& GetOnInventoryChanged();
};
