#include "pch.h"
#include "Items/FortLootPackage.h"
#include "Items/FortLootTier.h"
#include "Items/FortLootLevel.h"
#include "Items/FortInventory.h"
#include "Items/FortItemDefinition.h"
#include "Items/FortWorldItemDefinition.h"
#include "Weapons/FortWeaponModItemDefinition.h"
#include "Athena/FortGameStateAthena.h"
#include "Engine/GameEngine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "FortGameData.h"
#include "FortniteGame.h"
#include "GameplayEffectTypes.h"
#include "Logging/LogMacros.h"
#include "Math/UnrealMathUtility.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UScriptStruct* FFortLootPackageData::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortLootPackageData"));

    return Struct;
}

FName FFortLootPackageData::GetLootPackageID() const
{
    static auto LootPackageID = StaticStruct()->FindPropertyByName(FName(TEXT("LootPackageID")));

    return LootPackageID->GetPropertyValue_InContainer<FName>(this);
}

float FFortLootPackageData::GetWeight() const
{
    static auto Weight = StaticStruct()->FindPropertyByName(FName(TEXT("Weight")));

    return *Weight->ContainerPtrToValuePtr<float>(this);
}

int32 FFortLootPackageData::GetCount() const
{
    static auto CountRange = StaticStruct()->FindPropertyByName(FName(TEXT("CountRange")));
    static auto Count = StaticStruct()->FindPropertyByName(FName(TEXT("Count")));

    if (!CountRange)
        return *Count->ContainerPtrToValuePtr<int32>(this);

    auto Range = CountRange->ContainerPtrToValuePtr<int32>(this);

    return FMath::RandRange(Range[0], Range[1]);
}

int32 FFortLootPackageData::GetLootPackageCategory() const
{
    static auto LootPackageCategory = StaticStruct()->FindPropertyByName(FName(TEXT("LootPackageCategory")));

    return *LootPackageCategory->ContainerPtrToValuePtr<int32>(this);
}

FName FFortLootPackageData::GetRequiredTag() const
{
    static auto RequiredLootGroupTag = StaticStruct()->FindPropertyByName(FName(TEXT("RequiredLootGroupTag")));
    static auto RequiredTag = StaticStruct()->FindPropertyByName(FName(TEXT("RequiredTag")));

    return (RequiredLootGroupTag ? RequiredLootGroupTag : RequiredTag)->GetPropertyValue_InContainer<FName>(this);
}

FGameplayTag FFortLootPackageData::GetRequiredLootGroupTag() const
{
    static auto RequiredLootGroupTag = StaticStruct()->FindPropertyByName(FName(TEXT("RequiredLootGroupTag")));

    return RequiredLootGroupTag ? RequiredLootGroupTag->GetPropertyValue_InContainer<FGameplayTag>(this) : FGameplayTag();
}

const FString& FFortLootPackageData::GetLootPackageCall() const
{
    static auto LootPackageCall = StaticStruct()->FindPropertyByName(FName(TEXT("LootPackageCall")));

    return *LootPackageCall->ContainerPtrToValuePtr<FString>(this);
}

const TAssetPtr<UFortItemDefinition>& FFortLootPackageData::GetItemDefinition() const
{
    static auto ItemDefinition = StaticStruct()->FindPropertyByName(FName(TEXT("ItemDefinition")));

    return *ItemDefinition->ContainerPtrToValuePtr<TAssetPtr<UFortItemDefinition>>(this);
}

int32 FFortLootPackageData::GetMinWorldLevel() const
{
    static auto MinWorldLevel = StaticStruct()->FindPropertyByName(FName(TEXT("MinWorldLevel")));

    return *MinWorldLevel->ContainerPtrToValuePtr<int32>(this);
}

int32 FFortLootPackageData::GetMaxWorldLevel() const
{
    static auto MaxWorldLevel = StaticStruct()->FindPropertyByName(FName(TEXT("MaxWorldLevel")));

    return *MaxWorldLevel->ContainerPtrToValuePtr<int32>(this);
}

UScriptStruct* FFortLootGroupWeightData::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortLootGroupWeightData"));

    return Struct;
}

int32 FFortLootGroupWeightData::GetTypeSize()
{
    return StaticStruct()->GetPropertiesSize();
}

float FFortLootGroupWeightData::GetWeight() const
{
    static auto Weight = StaticStruct()->FindPropertyByName(FName(TEXT("Weight")));

    return Weight->ContainerPtrToValuePtr<FScalableFloat>(this)->GetValueAtLevel(0.0f);
}

FGameplayTag FFortLootGroupWeightData::GetLootRowRequiredTag() const
{
    static auto LootRowRequiredTag = StaticStruct()->FindPropertyByName(FName(TEXT("LootRowRequiredTag")));

    return LootRowRequiredTag->GetPropertyValue_InContainer<FGameplayTag>(this);
}

UClass* UFortLootGroupWeightedRollingData::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortLootGroupWeightedRollingData"));

    return Class;
}

const FScalableFloat& UFortLootGroupWeightedRollingData::GetMinGroupsToPick() const
{
    static auto MinGroupsToPick = StaticClass()->FindPropertyByName(FName(TEXT("MinGroupsToPick")));

    return *MinGroupsToPick->ContainerPtrToValuePtr<FScalableFloat>(this);
}

const FScalableFloat& UFortLootGroupWeightedRollingData::GetMaxGroupsToPick() const
{
    static auto MaxGroupsToPick = StaticClass()->FindPropertyByName(FName(TEXT("MaxGroupsToPick")));

    return *MaxGroupsToPick->ContainerPtrToValuePtr<FScalableFloat>(this);
}

const TRuntimeSizedArray<FFortLootGroupWeightData>& UFortLootGroupWeightedRollingData::GetLootGroupWeightData() const
{
    static auto LootGroupWeightData = StaticClass()->FindPropertyByName(FName(TEXT("LootGroupWeightData")));

    return *LootGroupWeightData->ContainerPtrToValuePtr<TRuntimeSizedArray<FFortLootGroupWeightData>>(this);
}

void UFortLootGroupWeightedRollingData::RollLootGroups(FGameplayTagContainer& OutLootGroupTags) const
{
    TArray<TPair<FGameplayTag, float>> LootGroups;
    float TotalWeight = 0.0f;

    for (auto& LootGroup : GetLootGroupWeightData())
    {
        const float Weight = LootGroup.GetWeight();

        if (Weight <= 0.0f || !LootGroup.GetLootRowRequiredTag().IsValid())
            continue;

        LootGroups.Add({ LootGroup.GetLootRowRequiredTag(), Weight });
        TotalWeight += Weight;
    }

    const int32 NumGroupsToPick = FMath::RandRange((int32)GetMinGroupsToPick().GetValueAtLevel(0.0f), (int32)GetMaxGroupsToPick().GetValueAtLevel(0.0f));
    int32 NumGroupsPicked = 0;

    for (; NumGroupsPicked < NumGroupsToPick && LootGroups.Num() > 0; ++NumGroupsPicked)
    {
        float RandomWeight = FMath::FRand() * TotalWeight;
        int32 Index = 0;

        while (Index < LootGroups.Num() - 1 && RandomWeight > LootGroups[Index].Value)
            RandomWeight -= LootGroups[Index++].Value;

        UE_LOG(LogVelora, Log, TEXT("Loot group %s"), *LootGroups[Index].Key.ToString());

        OutLootGroupTags.AddTag(LootGroups[Index].Key);
        TotalWeight -= LootGroups[Index].Value;
        LootGroups.RemoveAt(Index);
    }

    UE_LOG(LogVelora, Log, TEXT("Rolled %d of %d loot groups from %s"), NumGroupsPicked, GetLootGroupWeightData().Num(), *GetName());
}

static bool PackageMeetsCriteria(const FFortLootPackageData& LootPackageData, FName LootPackageName, int32 LootPackageCategory, const FGameplayTagContainer& GameplayTags, const FGameplayTagContainer* RolledLootGroupTags, int32 WorldLevel)
{
    if (LootPackageName != LootPackageData.GetLootPackageID() || (LootPackageCategory != -1 && LootPackageData.GetLootPackageCategory() != LootPackageCategory))
        return false;

    if (RolledLootGroupTags)
    {
        const FGameplayTag RequiredLootGroupTag = LootPackageData.GetRequiredLootGroupTag();

        if (RequiredLootGroupTag.IsValid() && !RolledLootGroupTags->GetGameplayTagArray().Contains(RequiredLootGroupTag))
            return false;
    }
    else if (LootPackageData.GetRequiredTag() != NAME_None)
    {
        if (!GameplayTags.HasTag(FGameplayTag::RequestGameplayTag(LootPackageData.GetRequiredTag())))
            return false;
    }

    if (WorldLevel >= 0)
    {
        if (LootPackageData.GetMaxWorldLevel() >= 0 && WorldLevel > LootPackageData.GetMaxWorldLevel())
            return false;

        if (LootPackageData.GetMinWorldLevel() >= 0 && WorldLevel < LootPackageData.GetMinWorldLevel())
            return false;
    }

    return true;
}

bool UFortLootPackage::PickLootDrops(TArray<FFortItemEntry>& OutLootToDrop, int32 WorldLevel, FName LootTierKey, const FGameplayTagContainer& GameplayTags, bool bAllowBonusLootDrops, bool bUseLootPreviewPackage)
{
    if (LootTierKey == NAME_None)
        return false;

    auto GameData = UFortGameData::Get();
    auto LootTierData = GameData->FindLootTierDataRow(LootTierKey, TEXT("UFortLootPackage::PickLootDrops"));

    if (!LootTierData || !GameData->HasLootPackageData())
        return false;

    const int32 NumInitialLootToDrop = OutLootToDrop.Num();
    const FName LootPackage = bUseLootPreviewPackage ? LootTierData->GetLootPreviewPackage() : LootTierData->GetLootPackage();

    const float NumLootPackageDropsValue = LootTierData->GetNumLootPackageDrops();

    UE_LOG(LogFortLoot, Verbose, TEXT("Selecting %f drops from %s"), NumLootPackageDropsValue, *LootPackage.ToString());

    int32 NumLootPackageDrops = 1;

    if (LootPackage != NAME_None && NumLootPackageDropsValue > 0.0f)
    {
        if (!bUseLootPreviewPackage && NumLootPackageDropsValue >= 1.0f)
        {
            NumLootPackageDrops = FMath::FloorToInt(NumLootPackageDropsValue);

            const float Remainder = NumLootPackageDropsValue - NumLootPackageDrops;

            if (Remainder > 1.e-5f)
            {
                NumLootPackageDrops += (Remainder >= FMath::FRand()) ? 1 : 0;
            }
        }

        UE_LOG(LogFortLoot, Verbose, TEXT("Actual number of loot drops is: %i"), NumLootPackageDrops);

        TMap<int32, int32> NumLootPackageDropsPerCategory;

        if (bUseLootPreviewPackage)
        {
            NumLootPackageDropsPerCategory.Add(0, 1);
        }
        else
        {
            UFortLootTier::GetNumLootPackageDropsPerCategory(LootTierData, NumLootPackageDrops, NumLootPackageDropsPerCategory);
        }

        for (auto& CategoryDrops : NumLootPackageDropsPerCategory)
        {
            UE_LOG(LogFortLoot, Verbose, TEXT("Dropping %i loot packages from drop category %i"), CategoryDrops.Value, CategoryDrops.Key);

            for (int32 DropIndex = 0; DropIndex < CategoryDrops.Value; ++DropIndex)
            {
                PickLootDropsFromLootPackage(OutLootToDrop, LootPackage, WorldLevel, CategoryDrops.Key, GameplayTags, !bUseLootPreviewPackage && bAllowBonusLootDrops && LootTierData->GetAllowBonusLootDrops());
            }
        }
    }

    const bool bAddedLootToDrop = OutLootToDrop.Num() > NumInitialLootToDrop;

    for (int32 Index = 0; Index < OutLootToDrop.Num(); ++Index)
    {
        if (OutLootToDrop[Index].GetItemDefinition() && !OutLootToDrop[Index].GetItemDefinition()->DoesAllowMultipleStacks())
        {
            for (int32 OtherIndex = Index + 1; OtherIndex < OutLootToDrop.Num(); ++OtherIndex)
            {
                if (OutLootToDrop[Index].GetItemDefinition() == OutLootToDrop[OtherIndex].GetItemDefinition())
                {
                    OutLootToDrop[Index].SetCount(OutLootToDrop[Index].GetCount() + OutLootToDrop[OtherIndex].GetCount());
                    OutLootToDrop.RemoveAt(OtherIndex);
                    --OtherIndex;
                }
            }
        }
    }

    return bAddedLootToDrop;
}

void UFortLootPackage::PickLootDropsFromLootPackage(TArray<FFortItemEntry>& OutLootToDrop, FName LootPackageName, int32 WorldLevel, int32 LootPackageCategory, const FGameplayTagContainer& GameplayTags, bool bAllowBonusDrops)
{
    TArray<TPair<FName, FFortLootPackageData*>> LootPackages;
    float TotalWeight = 0.0f;
    auto GameState = Cast<AFortGameStateAthena>(static_cast<UGameEngine*>(GEngine)->GetGameInstance()->GetWorld()->GetGameState());
    auto RolledLootGroupTags = GameState ? GameState->GetRolledLootGroupTags() : nullptr;

    UFortGameData::Get()->FindLootPackageDataByPredicate(LootPackages, TotalWeight, [&](const FFortLootPackageData& LootPackageData)
    {
        return PackageMeetsCriteria(LootPackageData, LootPackageName, LootPackageCategory, GameplayTags, RolledLootGroupTags, WorldLevel);
    });

    if (TotalWeight == 0.0f)
    {
        FString Tags;

        for (auto& GameplayTag : GameplayTags.GetGameplayTagArray())
        {
            Tags += GameplayTag.ToString();
            Tags += TEXT(" ");
        }

        UE_LOG(LogFortLoot, Warning, TEXT("Loot Package %s has no valid weights with the following data:\nLootPackageCategory: %d\nWorldLevel: %d\nTags: %s"), *LootPackageName.ToString(), LootPackageCategory, WorldLevel, *Tags);
    }

    float RandomWeight = FMath::FRand() * TotalWeight;

    for (auto& LootPackage : LootPackages)
    {
        auto LootPackageData = LootPackage.Value;

        if (RandomWeight <= LootPackageData->GetWeight())
        {
            UE_LOG(LogFortLoot, Verbose, TEXT("PickLootDropsFromLootPackage selected package %s"), *LootPackageData->GetLootPackageID().ToString());

            if (LootPackageData->GetLootPackageCall().IsEmpty())
            {
                if (!LootPackageData->GetItemDefinition().IsNull())
                {
                    if (auto ItemDefinition = LootPackageData->GetItemDefinition().LoadSynchronous())
                    {
                        int32 ItemLevel = 0;

                        if (auto WorldItemDefinition = Cast<UFortWorldItemDefinition>(ItemDefinition))
                        {
                            ItemLevel = UFortLootLevel::GetItemLevel(WorldItemDefinition->GetLootLevelData(), WorldLevel);
                        }

                        for (int32 NumberToDrop = LootPackageData->GetCount(); NumberToDrop > 0;)
                        {
                            const int32 NumberToStack = FMath::Min(NumberToDrop, ItemDefinition->GetMaxStackSize());

                            auto ItemEntry = new(OutLootToDrop) FFortItemEntry(ItemDefinition, NumberToStack, FMath::Max(ItemLevel, 0));
                            ItemEntry->GetLevel() = ItemDefinition->ClampItemLevel(ItemEntry->GetLevel());

                            if (auto WeaponModManager = UFortWeaponModManager::Get(((UGameEngine*)GEngine)->GetGameInstance()))
                                WeaponModManager->TryApplyRandomModSetToItemEntry(*ItemEntry);

                            NumberToDrop -= NumberToStack;
                        }
                    }
                    else
                    {
                        UE_LOG(LogFortLoot, Warning, TEXT("Failed to load loot package %s."), *LootPackageData->GetLootPackageID().ToString());
                    }
                }
                else
                {
                    UE_LOG(LogFortLoot, Warning, TEXT("Loot Package %s does not contain a LootPackageCall or ItemDefinition."), *LootPackageData->GetLootPackageID().ToString());
                }
            }
            else
            {
                for (int32 Index = 0, Count = LootPackageData->GetCount(); Index < Count; ++Index)
                {
                    PickLootDropsFromLootPackage(OutLootToDrop, FName(*LootPackageData->GetLootPackageCall()), WorldLevel, -1, GameplayTags, false);
                }
            }

            break;
        }

        RandomWeight -= LootPackageData->GetWeight();
    }
}
