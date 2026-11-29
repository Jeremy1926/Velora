#include "pch.h"
#include "Items/FortLootTier.h"
#include "FortGameData.h"
#include "FortniteGame.h"
#include "Logging/LogMacros.h"
#include "Math/UnrealMathUtility.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UScriptStruct* FFortLootTierData::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortLootTierData"));

    return Struct;
}

FName FFortLootTierData::GetTierGroup() const
{
    static auto TierGroup = StaticStruct()->FindPropertyByName(FName(TEXT("TierGroup")));

    return TierGroup->GetPropertyValue_InContainer<FName>(this);
}

float FFortLootTierData::GetWeight() const
{
    static auto Weight = StaticStruct()->FindPropertyByName(FName(TEXT("Weight")));

    return *Weight->ContainerPtrToValuePtr<float>(this);
}

ELootQuotaLevel FFortLootTierData::GetQuotaLevel() const
{
    static auto QuotaLevel = StaticStruct()->FindPropertyByName(FName(TEXT("QuotaLevel")));

    return *QuotaLevel->ContainerPtrToValuePtr<ELootQuotaLevel>(this);
}

int32 FFortLootTierData::GetLootTier() const
{
    static auto LootTier = StaticStruct()->FindPropertyByName(FName(TEXT("LootTier")));

    return *LootTier->ContainerPtrToValuePtr<int32>(this);
}

int32 FFortLootTierData::GetMinWorldLevel() const
{
    static auto MinWorldLevel = StaticStruct()->FindPropertyByName(FName(TEXT("MinWorldLevel")));

    return *MinWorldLevel->ContainerPtrToValuePtr<int32>(this);
}

int32 FFortLootTierData::GetMaxWorldLevel() const
{
    static auto MaxWorldLevel = StaticStruct()->FindPropertyByName(FName(TEXT("MaxWorldLevel")));

    return *MaxWorldLevel->ContainerPtrToValuePtr<int32>(this);
}

FName FFortLootTierData::GetLootPackage() const
{
    static auto LootPackage = StaticStruct()->FindPropertyByName(FName(TEXT("LootPackage")));

    return LootPackage->GetPropertyValue_InContainer<FName>(this);
}

FName FFortLootTierData::GetLootPreviewPackage() const
{
    static auto LootPreviewPackage = StaticStruct()->FindPropertyByName(FName(TEXT("LootPreviewPackage")));

    return LootPreviewPackage->GetPropertyValue_InContainer<FName>(this);
}

float FFortLootTierData::GetNumLootPackageDrops() const
{
    static auto NumLootPackageDropsRange = StaticStruct()->FindPropertyByName(FName(TEXT("NumLootPackageDropsRange")));
    static auto NumLootPackageDrops = StaticStruct()->FindPropertyByName(FName(TEXT("NumLootPackageDrops")));

    if (!NumLootPackageDropsRange)
        return *NumLootPackageDrops->ContainerPtrToValuePtr<float>(this);

    auto Range = NumLootPackageDropsRange->ContainerPtrToValuePtr<double>(this);

    return FMath::FRandRange((float)Range[0], (float)Range[1]);
}

const TArray<int32>& FFortLootTierData::GetLootPackageCategoryWeightArray() const
{
    static auto LootPackageCategoryWeightArray = StaticStruct()->FindPropertyByName(FName(TEXT("LootPackageCategoryWeightArray")));

    return *LootPackageCategoryWeightArray->ContainerPtrToValuePtr<TArray<int32>>(this);
}

const TArray<int32>& FFortLootTierData::GetLootPackageCategoryMinArray() const
{
    static auto LootPackageCategoryMinArray = StaticStruct()->FindPropertyByName(FName(TEXT("LootPackageCategoryMinArray")));

    return *LootPackageCategoryMinArray->ContainerPtrToValuePtr<TArray<int32>>(this);
}

const TArray<int32>& FFortLootTierData::GetLootPackageCategoryMaxArray() const
{
    static auto LootPackageCategoryMaxArray = StaticStruct()->FindPropertyByName(FName(TEXT("LootPackageCategoryMaxArray")));

    return *LootPackageCategoryMaxArray->ContainerPtrToValuePtr<TArray<int32>>(this);
}

FGameplayTag FFortLootTierData::GetRequiredGameplayTag() const
{
    static auto RequiredGameplayTag = StaticStruct()->FindPropertyByName(FName(TEXT("RequiredGameplayTag")));

    return RequiredGameplayTag ? RequiredGameplayTag->GetPropertyValue_InContainer<FGameplayTag>(this) : FGameplayTag();
}

bool FFortLootTierData::GetAllowBonusLootDrops() const
{
    static auto bAllowBonusLootDrops = (UBoolProperty*)StaticStruct()->FindPropertyByName(FName(TEXT("bAllowBonusLootDrops")));

    return bAllowBonusLootDrops->GetPropertyValue_InContainer(this);
}

bool UFortLootTier::ChooseUnquotaedLootTierKey(FName& OutLootTierKey, int32& OutLootTier, const FName& TierGroupName, int32 WorldLevel, const FGameplayTagContainer& GameplayTags, int32 ForcedLootTier)
{
    TArray<TPair<FName, FFortLootTierData*>> ValidRows;
    float TotalWeight = 0.0f;

    UFortGameData::Get()->FindLootTierDataByPredicate(ValidRows, TotalWeight, [&](const FFortLootTierData& LootTierData)
    {
        if (TierGroupName != LootTierData.GetTierGroup())
            return false;

        if (LootTierData.GetQuotaLevel() != ELootQuotaLevel::Unlimited)
            return false;

        if (ForcedLootTier >= 0 && LootTierData.GetLootTier() != ForcedLootTier)
            return false;

        if (LootTierData.GetRequiredGameplayTag().IsValid() && !GameplayTags.HasTag(LootTierData.GetRequiredGameplayTag()))
            return false;

        if (WorldLevel >= 0)
        {
            if (LootTierData.GetMaxWorldLevel() >= 0 && WorldLevel > LootTierData.GetMaxWorldLevel())
                return false;

            if (LootTierData.GetMinWorldLevel() >= 0 && WorldLevel < LootTierData.GetMinWorldLevel())
                return false;
        }

        return true;
    });

    return PickLootTierKeyFromValidRows(OutLootTierKey, OutLootTier, TotalWeight, ValidRows);
}

bool UFortLootTier::PickLootTierKeyFromValidRows(FName& OutLootTierKey, int32& OutLootTier, float TotalWeight, const TArray<TPair<FName, FFortLootTierData*>>& ValidRows)
{
    if (FMath::Abs(TotalWeight) <= 1.e-8f)
        return false;

    float RandomWeight = FMath::FRand() * TotalWeight;

    for (auto& ValidRow : ValidRows)
    {
        if (RandomWeight <= ValidRow.Value->GetWeight())
        {
            OutLootTier = ValidRow.Value->GetLootTier();
            OutLootTierKey = ValidRow.Key;

            return true;
        }

        RandomWeight -= ValidRow.Value->GetWeight();
    }

    return false;
}

bool UFortLootTier::GetNumLootPackageDropsPerCategory(const FFortLootTierData* LootTierData, int32 NumLootPackageDrops, TMap<int32, int32>& OutNumLootPackageDropsPerCategory)
{
    OutNumLootPackageDropsPerCategory.Reset();

    if (!LootTierData || LootTierData->GetLootPackageCategoryMinArray().Num() != LootTierData->GetLootPackageCategoryWeightArray().Num() || LootTierData->GetLootPackageCategoryMinArray().Num() != LootTierData->GetLootPackageCategoryMaxArray().Num())
        return false;

    int32 NumDrops = 0;

    for (int32 Category = 0; Category < LootTierData->GetLootPackageCategoryMinArray().Num(); ++Category)
    {
        const int32 CategoryMin = LootTierData->GetLootPackageCategoryMinArray()[Category];

        if (CategoryMin > 0)
        {
            OutNumLootPackageDropsPerCategory.Add(Category, CategoryMin);
            NumDrops += CategoryMin;
        }
    }

    if (NumDrops > NumLootPackageDrops)
    {
        UE_LOG(LogFort, Warning, TEXT("Requested %i loot drops but minimum drops is %i for loot package %s"), NumLootPackageDrops, NumDrops, *LootTierData->GetLootPackage().ToString());
    }

    TMap<int32, int32> CategoryWeights;
    int32 TotalWeight = 0;

    for (int32 Category = 0; Category < LootTierData->GetLootPackageCategoryWeightArray().Num(); ++Category)
    {
        const int32 CategoryWeight = LootTierData->GetLootPackageCategoryWeightArray()[Category];

        if (CategoryWeight > 0)
        {
            const int32 CategoryMax = LootTierData->GetLootPackageCategoryMaxArray()[Category];
            const int32* CategoryNum = OutNumLootPackageDropsPerCategory.Find(Category);

            if (CategoryMax < 0 || (CategoryNum ? *CategoryNum : 0) < CategoryMax)
            {
                TotalWeight += CategoryWeight;
                CategoryWeights.Add(Category, CategoryWeight);
            }
        }
    }

    if (NumDrops < NumLootPackageDrops)
    {
        while (TotalWeight > 0)
        {
            int32 RandomWeight = FMath::FloorToInt(TotalWeight * FMath::FRand());

            auto It = CategoryWeights.begin();

            for (; RandomWeight > It->Value; ++It)
            {
                RandomWeight -= It->Value;
            }

            const int32 Category = It->Key;
            const int32 CategoryWeight = It->Value;
            const int32 CategoryMax = LootTierData->GetLootPackageCategoryMaxArray()[Category];

            int32& CategoryNum = OutNumLootPackageDropsPerCategory.FindOrAdd(Category);
            ++CategoryNum;
            ++NumDrops;

            if (CategoryMax >= 0)
            {
                if (CategoryNum > CategoryMax)
                {
                    UE_LOG(LogFort, Warning, TEXT("We have dropped %i items of category %i but the max is %i for tier group %s at tier %i."), CategoryNum, Category, CategoryMax, *LootTierData->GetTierGroup().ToString(), LootTierData->GetLootTier());
                }

                if (CategoryNum >= CategoryMax)
                {
                    TotalWeight -= CategoryWeight;
                    CategoryWeights.Remove(Category);
                }
            }

            if (NumDrops >= NumLootPackageDrops)
                break;
        }
    }

    return true;
}
