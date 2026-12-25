#include "pch.h"
#include "Athena/AI/FortAthenaAIBotHealingDigestedSkillSet.h"
#include "Abilities/FortGameplayAbility.h"
#include "Items/FortItem.h"
#include "Items/FortWeaponItemDefinition.h"
#include "AbilitySystemComponent.h"
#include "GameplayAbilitySpec.h"
#include "GameplayTagContainer.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UScriptStruct* FFortBotDigestedHealingItems::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortBotDigestedHealingItems"));

    return Struct;
}

int32 FFortBotDigestedHealingItems::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

float FFortBotDigestedHealingItems::GetUseItemResourceThreshold() const
{
    static auto UseItemResourceThreshold = StaticStruct()->FindPropertyByName(FName(TEXT("UseItemResourceThreshold")));

    return *UseItemResourceThreshold->ContainerPtrToValuePtr<float>(this);
}

const FGameplayTagQuery& FFortBotDigestedHealingItems::GetItemTagQuery() const
{
    static auto ItemTagQuery = StaticStruct()->FindPropertyByName(FName(TEXT("ItemTagQuery")));

    return *ItemTagQuery->ContainerPtrToValuePtr<FGameplayTagQuery>(this);
}

UScriptStruct* FFortBotDigestedHealingItemsList::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortBotDigestedHealingItemsList"));

    return Struct;
}

const TRuntimeSizedArray<FFortBotDigestedHealingItems>& FFortBotDigestedHealingItemsList::GetHealthItems() const
{
    static auto HealthItems = StaticStruct()->FindPropertyByName(FName(TEXT("HealthItems")));

    return *HealthItems->ContainerPtrToValuePtr<TRuntimeSizedArray<FFortBotDigestedHealingItems>>(this);
}

const FGameplayTagQuery* FFortBotDigestedHealingItemsList::FindItemTagQuery(float Resource) const
{
    for (auto& HealthItem : GetHealthItems())
    {
        if (Resource < HealthItem.GetUseItemResourceThreshold())
            return &HealthItem.GetItemTagQuery();
    }

    return nullptr;
}

UScriptStruct* FFortBotDigestedHealingItemsSpec::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortBotDigestedHealingItemsSpec"));

    return Struct;
}

int32 FFortBotDigestedHealingItemsSpec::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

const FGameplayTagQuery& FFortBotDigestedHealingItemsSpec::GetTagQuery() const
{
    static auto TagQuery = StaticStruct()->FindPropertyByName(FName(TEXT("TagQuery")));

    return *TagQuery->ContainerPtrToValuePtr<FGameplayTagQuery>(this);
}

const FFortBotDigestedHealingItemsList& FFortBotDigestedHealingItemsSpec::GetHealthItemsList() const
{
    static auto HealthItemsList = StaticStruct()->FindPropertyByName(FName(TEXT("HealthItemsList")));

    return *HealthItemsList->ContainerPtrToValuePtr<FFortBotDigestedHealingItemsList>(this);
}

UClass* UFortAthenaAIBotHealingDigestedSkillSet::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotHealingDigestedSkillSet"));

    return Class;
}

UFortAthenaAIBotHealingDigestedSkillSet* UFortAthenaAIBotHealingDigestedSkillSet::Get(AFortAthenaAIBotController* BotController)
{
    static auto HealingSkillSetClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotHealingSkillSet"));

    return (UFortAthenaAIBotHealingDigestedSkillSet*)GetSkillSet(BotController, HealingSkillSetClass, StaticClass());
}

const FGameplayTagQuery* UFortAthenaAIBotHealingDigestedSkillSet::GetHealthItemTagQuery(float Health, const FGameplayTagContainer& OwnedTags) const
{
    static auto HealthItemsList = StaticClass()->FindPropertyByName(FName(TEXT("HealthItemsList")));
    static auto HealthItemsSpecializations = StaticClass()->FindPropertyByName(FName(TEXT("HealthItemsSpecializations")));

    return FindItemTagQuery(Health, OwnedTags, *HealthItemsList->ContainerPtrToValuePtr<FFortBotDigestedHealingItemsList>(this), *HealthItemsSpecializations->ContainerPtrToValuePtr<TRuntimeSizedArray<FFortBotDigestedHealingItemsSpec>>(this));
}

const FGameplayTagQuery* UFortAthenaAIBotHealingDigestedSkillSet::GetShieldItemTagQuery(float Shield, const FGameplayTagContainer& OwnedTags) const
{
    static auto ShieldItemsList = StaticClass()->FindPropertyByName(FName(TEXT("ShieldItemsList")));
    static auto ShieldItemsSpecializations = StaticClass()->FindPropertyByName(FName(TEXT("ShieldItemsSpecializations")));

    return FindItemTagQuery(Shield, OwnedTags, *ShieldItemsList->ContainerPtrToValuePtr<FFortBotDigestedHealingItemsList>(this), *ShieldItemsSpecializations->ContainerPtrToValuePtr<TRuntimeSizedArray<FFortBotDigestedHealingItemsSpec>>(this));
}

const FGameplayTagQuery* UFortAthenaAIBotHealingDigestedSkillSet::FindItemTagQuery(float Resource, const FGameplayTagContainer& OwnedTags, const FFortBotDigestedHealingItemsList& ItemsList, const TRuntimeSizedArray<FFortBotDigestedHealingItemsSpec>& Specializations)
{
    for (auto& Specialization : Specializations)
    {
        if (Specialization.GetTagQuery().Matches(OwnedTags))
            return Specialization.GetHealthItemsList().FindItemTagQuery(Resource);
    }

    return ItemsList.FindItemTagQuery(Resource);
}

bool UFortAthenaAIBotHealingDigestedSkillSet::IsMobileConsumable(const UFortItem* Item, UAbilitySystemComponent* AbilitySystemComponent) const
{
    auto& MobileConsumableTagQuery = GetMobileConsumableTagQuery();

    if (MobileConsumableTagQuery.IsEmpty())
        return false;

    auto WeaponDefinition = Cast<UFortWeaponItemDefinition>(Item->GetItemDefinitionBP());
    auto AbilityClass = WeaponDefinition ? WeaponDefinition->GetPrimaryFireAbility() : nullptr;

    if (!AbilityClass || !AbilityClass->IsChildOf(UFortGameplayAbility::StaticClass()))
        return false;

    auto AbilitySpec = AbilitySystemComponent->FindAbilitySpecFromClass(AbilityClass);
    auto Ability = AbilitySpec ? Cast<UFortGameplayAbility>(AbilitySpec->GetPrimaryInstance()) : nullptr;

    if (!Ability)
        Ability = (UFortGameplayAbility*)AbilityClass->GetDefaultObject(true);

    return Ability && MobileConsumableTagQuery.Matches(Ability->GetAssetTags());
}

const FGameplayTagQuery& UFortAthenaAIBotHealingDigestedSkillSet::GetMobileConsumableTagQuery() const
{
    static auto ShieldItemsSpecializations = StaticClass()->FindPropertyByName(FName(TEXT("ShieldItemsSpecializations")));

    return *(const FGameplayTagQuery*)((const uint8*)ShieldItemsSpecializations->ContainerPtrToValuePtr<void>(this) + ShieldItemsSpecializations->GetSize());
}
