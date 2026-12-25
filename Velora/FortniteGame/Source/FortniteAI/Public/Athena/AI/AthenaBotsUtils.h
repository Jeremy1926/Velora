#pragma once

#include "HAL/Platform.h"

class AFortWeapon;
class UAbilitySystemComponent;
class UFortItem;
class UGameplayAbility;
struct FGameplayTagContainer;

namespace AthenaBotsUtils
{
    bool CanActivateItemAbility(const UFortItem* Item, AFortWeapon* Weapon, UAbilitySystemComponent* AbilitySystemComponent, UGameplayAbility** OutAbility = nullptr, FGameplayTagContainer* OutFailureTags = nullptr, bool bSecondaryFire = false);
}
