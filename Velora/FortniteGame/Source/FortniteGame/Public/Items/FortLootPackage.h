#pragma once

#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "Containers/Array.h"
#include "Containers/UnrealString.h"
#include "UObject/AssetPtr.h"
#include "GameplayTagContainer.h"

class UFortItemDefinition;
struct FFortItemEntry;
struct FScalableFloat;

struct FFortLootPackageData : public FTableRowBase
{
    static UScriptStruct* StaticStruct();

    FName GetLootPackageID() const;

    float GetWeight() const;

    int32 GetCount() const;

    int32 GetLootPackageCategory() const;

    FName GetRequiredTag() const;

    FGameplayTag GetRequiredLootGroupTag() const;

    const FString& GetLootPackageCall() const;

    const TAssetPtr<UFortItemDefinition>& GetItemDefinition() const;

    int32 GetMinWorldLevel() const;

    int32 GetMaxWorldLevel() const;
};

struct FFortLootGroupWeightData
{
    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    float GetWeight() const;

    FGameplayTag GetLootRowRequiredTag() const;
};

class UFortLootGroupWeightedRollingData : public UDataAsset
{
public:
    static UClass* StaticClass();

    const FScalableFloat& GetMinGroupsToPick() const;

    const FScalableFloat& GetMaxGroupsToPick() const;

    const TRuntimeSizedArray<FFortLootGroupWeightData>& GetLootGroupWeightData() const;

    void RollLootGroups(FGameplayTagContainer& OutLootGroupTags) const;
};

class UFortLootPackage
{
public:
    static bool PickLootDrops(TArray<FFortItemEntry>& OutLootToDrop, int32 WorldLevel, FName LootTierKey, const FGameplayTagContainer& GameplayTags, bool bAllowBonusLootDrops, bool bUseLootPreviewPackage);

    static void PickLootDropsFromLootPackage(TArray<FFortItemEntry>& OutLootToDrop, FName LootPackageName, int32 WorldLevel, int32 LootPackageCategory, const FGameplayTagContainer& GameplayTags, bool bAllowBonusDrops);
};
