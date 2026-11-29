#pragma once

#include "McpItemDefinitionBase.h"
#include "Internationalization/Text.h"
#include "Containers/UnrealString.h"
#include "Misc/Guid.h"
#include "UObject/Class.h"

class UAbilitySystemComponent;
struct FGameplayTagContainer;

struct FConstStructView
{
    const UScriptStruct* ScriptStruct;
    const uint8* StructMemory;
};

enum class EFortItemType : uint8
{
    WorldItem,
    Ammo,
    Badge,
    BackpackPickup,
    BuildingPiece,
    CharacterPart,
    Deco,
    EditTool,
    Ingredient,
    Food,
    Gadget,
    HomebaseGadget,
    HeroAbility,
    MissionItem,
    Trap,
    Weapon,
    WeaponMelee,
    WeaponRanged,
    WeaponHarvest,
    WorldResource,
    AccountItem,
    AccountResource,
    CollectedResource,
    Alteration,
    CardPack,
    CharacterCosmetic,
    Currency,
    Hero,
    Schematic,
    Worker,
    Token,
    DailyRewardScheduleToken,
    CodeToken,
    Buff,
    BuffCredit,
    Quest,
    Compendium,
    CompendiumBundle,
    GameplayModifier,
    Outpost,
    HomebaseNode,
    Defender,
    ConversionControl,
    DeployableBaseCloudSave,
    ConsumableAccountItem,
    Quota,
    Expedition,
    HomebaseBannerIcon,
    HomebaseBannerColor,
    AthenaGlider,
    AthenaPickaxe,
    AthenaHat,
    AthenaBackpack,
    AthenaCharacter,
    AthenaDance,
    AthenaConsumableEmote,
    AthenaLoadingScreen,
    AthenaBattleBus,
    AthenaVictoryPose,
    AthenaMedal,
    SpecialItem,
    Emote,
    Stack,
    CollectionBookPage,
    Profile,
    Max_None,
};

template<>
UEnum* StaticEnum<EFortItemType>();

enum class EFortRarity : uint8
{
    Handmade,
    Ordinary,
    Sturdy,
    Quality,
    Fine,
    Elegant,
    Masterwork,
    Epic,
    Badass,
    Legendary,
    NumRarityValues,
};

class UFortItemDefinition : public UMcpItemDefinitionBase
{
public:
    static UClass* StaticClass();

    const uint8* GetItemComponentData(const UScriptStruct* ScriptStruct) const;

    UFortItemDefinition* GetLinkedItemDefinition() const;

    int32 GetMinLevel() const;

    const FText& GetDisplayName() const;

    void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const;

    EFortItemType GetItemType() const;

    EFortRarity GetRarity() const;

    int32 ClampItemLevel(int32 ItemLevel) const;

    bool DoesAllowMultipleStacks() const;

    int32 GetMaxStackSize(const UAbilitySystemComponent* AbilitySystemComponent = nullptr) const;

    FString GetPersistentName() const;
};

struct FItemVariantHandle
{
    FItemVariantHandle(UFortItemDefinition* InItem, const FGuid& InItemVariantGuid)
        : Item(InItem)
        , ItemVariantGuid(InItemVariantGuid)
    {
    }

    UFortItemDefinition* Item;
    FGuid ItemVariantGuid;
};
