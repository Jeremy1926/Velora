#include "pch.h"
#include "Athena/AI/AthenaBotsUtils.h"
#include "Scanner.h"

bool AthenaBotsUtils::CanActivateItemAbility(const UFortItem* Item, AFortWeapon* Weapon, UAbilitySystemComponent* AbilitySystemComponent, UGameplayAbility** OutAbility, FGameplayTagContainer* OutFailureTags, bool bSecondaryFire)
{
    static auto CanActivateItemAbility = Anchor::Function<bool (*)(const UFortItem*, AFortWeapon*, UAbilitySystemComponent*, UGameplayAbility**, FGameplayTagContainer*, bool)>(TEXT("AthenaBotsUtils::CanActivateItemAbility"))
        .String("STAT_AthenaBotsUtils_CanActivateItemAbility")
        .Start()
        .Get();

    return CanActivateItemAbility(Item, Weapon, AbilitySystemComponent, OutAbility, OutFailureTags, bSecondaryFire);
}
