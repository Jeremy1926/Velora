#pragma once

#include "Athena/AI/FortAthenaAIBotDigestedSkillSet.h"
#include "Containers/Array.h"

class UAbilitySystemComponent;
class UFortItem;
class UScriptStruct;
struct FGameplayTagContainer;
struct FGameplayTagQuery;

struct FFortBotDigestedHealingItems
{
    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    float GetUseItemResourceThreshold() const;

    const FGameplayTagQuery& GetItemTagQuery() const;
};

struct FFortBotDigestedHealingItemsList
{
    static UScriptStruct* StaticStruct();

    const TRuntimeSizedArray<FFortBotDigestedHealingItems>& GetHealthItems() const;

    const FGameplayTagQuery* FindItemTagQuery(float Resource) const;
};

struct FFortBotDigestedHealingItemsSpec
{
    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    const FGameplayTagQuery& GetTagQuery() const;

    const FFortBotDigestedHealingItemsList& GetHealthItemsList() const;
};

class UFortAthenaAIBotHealingDigestedSkillSet : public UFortAthenaAIBotDigestedSkillSet
{
public:
    static UClass* StaticClass();

    static UFortAthenaAIBotHealingDigestedSkillSet* Get(AFortAthenaAIBotController* BotController);

    const FGameplayTagQuery* GetHealthItemTagQuery(float Health, const FGameplayTagContainer& OwnedTags) const;

    const FGameplayTagQuery* GetShieldItemTagQuery(float Shield, const FGameplayTagContainer& OwnedTags) const;

    bool IsMobileConsumable(const UFortItem* Item, UAbilitySystemComponent* AbilitySystemComponent) const;

private:
    static const FGameplayTagQuery* FindItemTagQuery(float Resource, const FGameplayTagContainer& OwnedTags, const FFortBotDigestedHealingItemsList& ItemsList, const TRuntimeSizedArray<FFortBotDigestedHealingItemsSpec>& Specializations);

    const FGameplayTagQuery& GetMobileConsumableTagQuery() const;
};
