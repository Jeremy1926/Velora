#pragma once

#include "Weapons/FortWeaponRanged.h"
#include "UObject/WeakObjectPtrTemplates.h"

enum class EFortWeaponDualWieldRole : uint8
{
    Primary,
    Secondary,
    EFortWeaponDualWieldRole_MAX
};

class AFortWeaponRanged_DualWieldable : public AFortWeaponRanged
{
public:
    static UClass* StaticClass();

    void OnEquip(AFortWeapon* OldWeapon);

    void OnUnEquip();

    bool IsPrimaryWeapon() const;

    TWeakObjectPtr<AFortWeaponRanged_DualWieldable>& GetPairedWeapon();

    void ServerSetIsTryingDualReload_Implementation(bool bNewIsTryingDualReload);

    void MulticastClearIsTryingDualReload();

    void MulticastClearIsTryingDualReload_Implementation();

    bool GetIsTryingDualReload() const;

    void SetIsTryingDualReload(bool bNewIsTryingDualReload);

private:
    static int32 GetIsTryingDualReloadOffset();
};
