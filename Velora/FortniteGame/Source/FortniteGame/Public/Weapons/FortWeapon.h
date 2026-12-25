#pragma once

#include "GameFramework/Actor.h"
#include "Misc/Guid.h"
#include "UObject/WeakObjectPtr.h"
#include "GameplayAbilitySpec.h"

struct FFrame;
class UFortGameplayAbility;
class UFortItemDefinition;
class UFortWeaponItemDefinition;
class UFortWeaponModItemDefinition;
class UFortWorldItem;
struct FFortWeaponModSlot;
enum class EFortWeaponType : uint8;
enum class EFortWeaponReloadType : uint8;

enum class EFortWeaponRuntimeFireMode : uint8
{
    None,
    Single,
    Burst,
    Auto,
};

enum class EFortWeaponOverheatState : uint8
{
    None,
    Heating,
    Cooling,
    Overheated,
};

enum class EFortWeaponTriggerType : uint8
{
    OnPress,
    Automatic,
    OnRelease,
    OnPressAndRelease,
    Custom,
};

enum class EFortWeaponAbilityRemovalReason : uint8
{
    RemovedFromInventory,
    EndPlay,
    Unequipped,
};

enum class EFortWeaponAbilityRemovalPolicy : uint8
{
    GameDefault,
    Remove,
    Persist,
};

class AFortWeapon : public AActor
{
public:
    static UClass* StaticClass();

    static EFortWeaponType FindWeaponTypeForStats(const UFortItemDefinition* ItemDefinition);

    UFortWeaponItemDefinition* GetWeaponData() const;

    void PlayWeaponFireFX(bool bPersistentFire);

    bool CheckPendingDestroyedDueToDurability();

    bool TryReloadAmmo();

    bool TryReloadAmmoFromAbility();

    void execTryReloadAmmoFromAbility(FFrame& Stack, void* const Z_Param__Result);

    void ModAmmo(int32 AmountToUse);

    void OnUnEquip();

    void AttemptRemoveGrantedAbilities(EFortWeaponAbilityRemovalReason Reason);

    static TArray<FWeakObjectPtr>& GetPendingUnequipRemovals();

    static void FlushPendingUnequipRemovals();

    void RemoveGrantedAbilities();

    bool GetPendingDestroyDueToDurabilityOrStackCount() const;

    FGuid& GetItemEntryGuid();

    bool GetInitializedWeaponItem() const;

    void SetAmmoCount(int32 NewAmmoCount);

    void InitializeFromItem(UFortWorldItem* Item);

    UFortWorldItem* GetInventoryItem() const;

    const TArray<FFortWeaponModSlot>& GetWeaponModSlots() const;

    bool CanAddWeaponMod(const UFortWeaponModItemDefinition* WeaponMod) const;

    bool AddWeaponModSlot(const FFortWeaponModSlot& WeaponModSlot);

    bool RemoveWeaponModSlot(int32 SlotIndex);

    void UpdateCurrentWeaponModSlotsOnWorldItem();

    float& GetLastFireTimeVerified();

    UFortGameplayAbility* GetActiveAbility() const;

    FGameplayAbilitySpecHandle GetPrimaryAbilitySpecHandle() const;

    void ServerOnReload_Implementation(float ReloadTime, EFortWeaponReloadType ReloadType);

    void MulticastOnReload(float ReloadTime, EFortWeaponReloadType ReloadType);

    void MulticastOnReload_Implementation(float ReloadTime, EFortWeaponReloadType ReloadType);

    void ServerOnReloadCancelled_Implementation();

    void ClientOnReloadCancelled_Implementation();

    void ServerResetShotReport_Implementation();

    void ServerSetChargeState_Implementation(uint8 NewState);

    void StartCharge();

    void EndCharge();

    void SetChargeState(uint8 NewState);

    EFortWeaponTriggerType GetTriggerType() const;

    EFortWeaponTriggerType GetWeaponDataTriggerType() const;
};
