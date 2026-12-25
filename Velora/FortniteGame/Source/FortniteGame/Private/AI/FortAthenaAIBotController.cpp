#include "pch.h"
#include "AI/FortAthenaAIBotController.h"
#include "AI/FortAIDirector.h"
#include "AI/FortAthenaAIRuntimeParameters_Inventory.h"
#include "Athena/AI/FortAthenaAIBotCustomizationData.h"
#include "Athena/AI/FortAthenaAIBotInventoryItems.h"
#include "Athena/AI/FortControllerComponent_AISprint.h"
#include "Athena/FortServerBotManagerAthena.h"
#include "Athena/FortGameStateAthena.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "Athena/FortPlayerStateAthena.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/Cosmetics/AthenaPickaxeItemDefinition.h"
#include "Items/FortInventory.h"
#include "Items/FortInventoryOwnerInterface.h"
#include "Items/FortItemDefinition.h"
#include "Items/FortPickup.h"
#include "Items/FortPickupAthena.h"
#include "Items/FortWorldItemDefinition.h"
#include "Items/FortWorldItem.h"
#include "Items/FortWeaponItemDefinition.h"
#include "Player/FortPlayerState.h"
#include "Weapons/FortWeapon.h"
#include "FortKismetLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "Math/Rotator.h"
#include "Templates/Casts.h"
#include "Engine/World.h"
#include "UObject/ScriptInterface.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"
#include "Athena/AI/FortBotTargetHandler.h"

const TArray<FItemAndCount>* AFortAthenaAIBotController::InitializingInventoryItems = nullptr;

UClass* AFortAthenaAIBotController::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaAIBotController"));

    return Class;
}

UScriptStruct* FFortBotInventoryInfo::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortBotInventoryInfo"));

    return Struct;
}

UFortItemDefinition*& FFortBotInventoryInfo::GetItemDefinition()
{
    static auto ItemDefinition = StaticStruct()->FindPropertyByName(FName(TEXT("ItemDefinition")));

    return *ItemDefinition->ContainerPtrToValuePtr<UFortItemDefinition*>(this);
}

UFortWorldItem*& FFortBotInventoryInfo::GetFortItem()
{
    static auto FortItem = StaticStruct()->FindPropertyByName(FName(TEXT("FortItem")));

    return *FortItem->ContainerPtrToValuePtr<UFortWorldItem*>(this);
}

EFortItemType* FFortBotInventoryInfo::GetItemType()
{
    static auto ItemType = Anchor::Offset(TEXT("FFortBotInventoryInfo::ItemType"))
        .FieldPattern("48 85 D2 74 ? 48 89 91 %o", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("StartupInventory"))) : nullptr)
        .Origin("mov [*-0x*], *; mov byte ptr [*], 0x*")
        .Find("mov byte ptr [*], 0x*")
        .Or()
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Origin("mov [*-0x*], *; mov byte ptr [*], 0x*")
        .Find("mov byte ptr [*], 0x*")
        .Or()
        .FieldPattern("48 89 91 %o EB", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("StartupInventory"))) : nullptr)
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaAIBotController"), TEXT("/Script/FortniteGame.FortInventoryOwnerInterface"))
        .Origin("mov [*-0x*], *; mov byte ptr [*], 0x*")
        .Find("mov byte ptr [*], 0x*")
        .Disp();

    return ItemType > 0 ? (EFortItemType*)((uint8*)this + ItemType) : nullptr;
}

EFortWeaponType* FFortBotInventoryInfo::GetWeaponType()
{
    static auto WeaponType = Anchor::Offset(TEXT("FFortBotInventoryInfo::WeaponType"))
        .FieldPattern("48 85 D2 74 ? 48 89 91 %o", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("StartupInventory"))) : nullptr)
        .Origin("mov [*-0x*], *; mov byte ptr [*], 0x*")
        .Find("mov byte ptr [*], 0x*; call 0x*; mov [*+0x*], al")
        .Find("mov [*+0x*], al")
        .Or()
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Origin("mov [*-0x*], *; mov byte ptr [*], 0x*")
        .Find("mov byte ptr [*], 0x*; call 0x*; mov [*+0x*], al")
        .Find("mov [*+0x*], al")
        .Or()
        .FieldPattern("48 89 91 %o EB", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("StartupInventory"))) : nullptr)
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaAIBotController"), TEXT("/Script/FortniteGame.FortInventoryOwnerInterface"))
        .Origin("mov [*-0x*], *; mov byte ptr [*], 0x*")
        .Find("mov byte ptr [*], 0x*; call 0x*; mov [*+0x*], al")
        .Find("mov [*+0x*], al")
        .Disp();

    return WeaponType > 0 ? (EFortWeaponType*)((uint8*)this + WeaponType) : nullptr;
}

bool FFortBotInventoryInfo::IsUsable() const
{
    static auto bIsUsable = Anchor::Offset(TEXT("FFortBotInventoryInfo::bIsUsable"))
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Find("mov rdx, [r*+r*]; mov rcx, [r*+0x*]; add rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov word ptr [r*+0x*], 0x1")
        .Disp();

    return *(const bool*)((const uint8*)this + bIsUsable);
}

bool AFortAthenaAIBotController::CreateInventory()
{
    if (GetInventory())
        return false;

    FActorSpawnParameters SpawnParameters;
    SpawnParameters.Owner = this;

    GetInventory() = (AFortInventory*)GetWorld()->SpawnActor(AFortInventory::StaticClass(), nullptr, nullptr, SpawnParameters);

    if (!GetInventory())
        return false;

    static auto Inventory = GetClass()->FindPropertyByName(FName(TEXT("Inventory")));
    static auto FortInventoryInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortInventoryInterface"));

    if (Inventory->GetSize() == sizeof(FScriptInterface))
        Inventory->ContainerPtrToValuePtr<FScriptInterface>(this)->SetInterface(GetInventory()->GetInterfaceAddress(FortInventoryInterface));

    GetInventory()->GetInventoryType() = EFortInventoryType::World;

    return true;
}

void AFortAthenaAIBotController::GiveInventory(const TArray<FItemAndCount>& Items, bool bEquipBestWeapon)
{
    auto Inventory = GetInventory();

    if (!Inventory)
        return;

    for (auto& ItemAndCount : Items)
    {
        if (!ItemAndCount.Item || ItemAndCount.Count <= 0)
            continue;

        auto ItemEntry = new(Inventory->GetInventory().GetReplicatedEntries()) FFortItemEntry(ItemAndCount.Item, ItemAndCount.Count, ItemAndCount.Item->GetMinLevel());

        if (auto WeaponItemDefinition = Cast<UFortWeaponItemDefinition>(ItemAndCount.Item))
        {
            if (auto WeaponStats = WeaponItemDefinition->GetWeaponStats<FFortBaseWeaponStats>())
                ItemEntry->SetLoadedAmmo(WeaponItemDefinition->GetBaseClipSizeWithMods(nullptr, ItemEntry, WeaponStats, ItemEntry->GetLevel()));
        }

        ItemEntry->GetParentInventory() = Inventory;
        ItemEntry->GetIsReplicatedCopy() = true;

        Inventory->SetItemRequiresUpdate(*ItemEntry);

        ItemEntry->GetIsDirty() = true;
    }

    Inventory->HandleInventoryLocalUpdate();

    static auto bFindWeaponTypeForStats = Anchor::Exists()
        .FieldPattern("41 C7 00 FF FF FF FF ? 8B ? 48 83 B9 %o 00", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("Inventory"))) : nullptr)
        .Find("cmp [*+0x*], *; jnz *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]; cmp al, 0x*; jnz *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .FieldPattern("41 C7 00 FF FF FF FF 48 8B 89 %o", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedBotManager"))) : nullptr)
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]; cmp al, 0x*; jnz *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto SetItem = Anchor::Optional<void (*)(FFortBotInventoryInfo*, UFortWorldItem*)>(TEXT("FFortBotInventoryInfo::SetItem"))
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Find("add rcx, 0x*; add rcx, rsi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Find("add rcx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Find("mov rdx, [r*+r*]; mov rcx, [r*+0x*]; add rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(EquipBestWeaponUpdatesBlackboard())
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Find("add rcx, [r*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (!bFindWeaponTypeForStats && !SetItem)
        return;

    for (auto& ItemAndCount : Items)
    {
        UFortWorldItem* WorldItem = nullptr;

        for (auto ItemInstance : Inventory->GetInventory().GetItemInstances())
        {
            if (ItemInstance && ItemInstance->GetItemEntry().GetItemDefinition() == ItemAndCount.Item)
            {
                WorldItem = ItemInstance;
                break;
            }
        }

        int32 SlotIndex = -1;
        bool bIsItemSupported = false;

        while (WorldItem && WouldItemFitInBotInventory(WorldItem, SlotIndex, bIsItemSupported) && SlotIndex >= 0)
        {
            auto& SlotItem = GetSlotItems(SlotIndex);

            if (SetItem)
            {
                auto PreviousItem = SlotItem.GetFortItem();

                SetItem(&SlotItem, WorldItem);

                WorldItem = PreviousItem != WorldItem ? PreviousItem : nullptr;

                continue;
            }

            auto ItemType = SlotItem.GetItemType();
            auto WeaponType = SlotItem.GetWeaponType();

            if (!ItemType || !WeaponType)
                return;

            auto ReplacedItem = SlotItem.GetFortItem();
            auto ItemDefinition = WorldItem->GetItemEntry().GetItemDefinition();

            SlotItem.GetItemDefinition() = ItemDefinition;
            SlotItem.GetFortItem() = WorldItem;
            *ItemType = ItemDefinition->GetItemType();
            *WeaponType = AFortWeapon::FindWeaponTypeForStats(ItemDefinition);

            WorldItem = ReplacedItem != WorldItem ? ReplacedItem : nullptr;
        }
    }

    if (SetItem && bEquipBestWeapon)
        EquipBestWeapon(true);
}

AFortWeapon* AFortAthenaAIBotController::EquipBestWeapon(bool bUpdateBB)
{
    static auto EquipBestWeapon = Anchor::Optional<AFortWeapon* (*)(AFortAthenaAIBotController*, bool)>(TEXT("AFortAthenaAIBotController::EquipBestWeapon"))
        .Pattern("40 53 48 83 EC 20 48 63 81 ? ? ? ? 48 8B D9 83 F8 FF 74 ? 85 C0 78 ? 3B 81 ? ? ? ? 7D ? 48 8D 14 80 48 C1 E2 06 48 03 91 ? ? ? ? EB ? 33 D2 45 33 C9 45 33 C0 E8 ? ? ? ? 48 8B D0 48 8B CB 48 83 C4 20 5B E9")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortAthenaAIBotController:EquipBestWeapon"))
        .Get();

    return EquipBestWeapon ? EquipBestWeapon(this, bUpdateBB) : nullptr;
}

void AFortAthenaAIBotController::PlayEmote(const UFortMontageItemDefinitionBase* EmoteAsset)
{
    static auto PlayEmote = Anchor::Function<void (*)(AFortAthenaAIBotController*, const UFortMontageItemDefinitionBase*)>(TEXT("AFortAthenaAIBotController::PlayEmote"))
        .Native(TEXT("/Script/FortniteGame.FortAthenaAIBotController:PlayEmote"))
        .Find("test al, al; jz *; mov r*, r*; mov r*, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortAthenaAIBotController:PlayEmote"))
        .Find("mov rcx, r*; mov rdx, r*; add rsp, 0x*")
        .Find("jmp 0x*")
        .Target()
        .Get();

    PlayEmote(this, EmoteAsset);
}

void AFortAthenaAIBotController::InitializeInventory(UFortAthenaAIBotInventoryItems* InStartupInventory)
{
    DETOUR(AFortAthenaAIBotController, InitializeInventory, Anchor::Hook()
        .FieldPattern("48 85 D2 74 ? 48 89 91 %o", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("StartupInventory"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("48 85 D2 74 ? 48 89 91 %o", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("StartupInventory"))) : nullptr)
        .Is("test rdx, rdx; jz *; mov [rcx+0x*], rdx; jmp *")
        .Optional()
        .Inline());

    CreateInventory();

    Original(InStartupInventory);

    if (!DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        AddStartingItemsToInventory();
}

void AFortAthenaAIBotController::AddStartingItemsToInventory(bool bEquipBestWeapon)
{
    TArray<FItemAndCount> Items;

    if (InitializingInventoryItems)
        Items = UFortAthenaAIBotInventoryItems::GetItems(*InitializingInventoryItems);
    else if (auto StartupInventory = GetStartupInventory())
        Items = StartupInventory->GetItems();

    if (auto Pickaxe = GetPickaxe())
        Items.Add({ 1, Pickaxe->GetWeaponDefinition() });

    static auto bAllowUnsupportedItems = HasRuntimeInventoryRestrictions() ? 0 : Anchor::Offset(TEXT("AFortAthenaAIBotController::InitializeInventory allow unsupported items"))
        .FieldPattern("48 85 D2 74 ? 48 89 91 %o", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("StartupInventory"))) : nullptr)
        .Find("mov [rcx+0x*], al")
        .Or()
        .FieldPattern("41 C7 00 FF FF FF FF 48 8B 89 %o", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedBotManager"))) : nullptr)
        .Find("cmp byte ptr [*+0x*], 0x0")
        .Or()
        .FieldPattern("48 83 BF %o 00 88 03", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedAIServicePlayerBots"))) : nullptr)
        .Find("cmp byte ptr [rdi+0x*], r15b")
        .Disp();

    if (bAllowUnsupportedItems)
        *((uint8*)this + bAllowUnsupportedItems) = GetbAllowUnsupportedItemsInDefaultInventory();

    GiveInventory(Items, bEquipBestWeapon);

    if (bAllowUnsupportedItems)
        *((uint8*)this + bAllowUnsupportedItems) = false;
}

AFortWeapon* AFortAthenaAIBotController::EquipBestWeaponAfterStartingItems(bool bUpdateBB)
{
    DETOUR(AFortAthenaAIBotController, EquipBestWeaponAfterStartingItems, Anchor::Hook(TEXT("AFortAthenaAIBotController::EquipBestWeapon"), &AFortAthenaAIBotController::EquipBestWeaponAfterStartingItems)
        .If(HasRuntimeInventoryRestrictions())
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Find("lea rcx, [r*-0x*]; mov dl, 0x1; call 0x*; mov *[r*+0x*], *")
        .Find("call 0x*")
        .Or()
        .If(HasRuntimeInventoryRestrictions())
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Find("lea rcx, [r*-0x*]; mov dl, 0x1; call 0x*; lea rax, [r*+0x*]; mov *[rax], *")
        .Find("call 0x*")
        .Or()
        .If(HasRuntimeInventoryRestrictions())
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .Find("mov dl, 0x1; lea rcx, [r*-0x*]; call 0x*; lea rax, [r*+0x*]; mov *[rax], *")
        .Find("call 0x*")
        .Or()
        .If(HasRuntimeInventoryRestrictions() && EquipBestWeaponUpdatesBlackboard())
        .At(DETOUR_ORIGINAL(IFortInventoryOwnerInterface, InitializeInventory))
        .FindCall(Anchor::Address()
            .Native(TEXT("/Script/FortniteGame.FortAthenaAIBotController:EquipBestWeapon"))
            .Get())
        .AtCall());

    AddStartingItemsToInventory(false);

    return Original(bUpdateBB);
}

bool AFortAthenaAIBotController::HasRuntimeInventoryRestrictions()
{
    static auto bHasRuntimeInventoryRestrictions = UFortAthenaAIRuntimeParameters_Inventory::StaticClass() && UFortAthenaAIRuntimeParameters_Inventory::StaticClass()->FindPropertyByName(FName(TEXT("bDefaultInventoryIgnoresRestrictions")));

    return bHasRuntimeInventoryRestrictions;
}

bool AFortAthenaAIBotController::EquipBestWeaponUpdatesBlackboard()
{
    static auto EquipBestWeapon = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaAIBotController:EquipBestWeapon"));
    static auto bUpdateBB = EquipBestWeapon ? EquipBestWeapon->FindPropertyByName(FName(TEXT("bUpdateBB"))) : nullptr;

    return bUpdateBB != nullptr;
}

void AFortAthenaAIBotController::InitializeSkills(const float* InSkill, const TArray<UClass*>* InSkillSets)
{
    static auto InitializeSkills = Anchor::Function<void (*)(AFortAthenaAIBotController*, const float*, const TArray<UClass*>*)>(TEXT("AFortAthenaAIBotController::InitializeSkills"))
        .FieldPattern("48 85 D2 74 ? 8B 02 89 81 %o", StaticClass()->FindPropertyByName(FName(TEXT("Skill"))))
        .Start()
        .Or()
        .FieldPattern("74 ? 8B 02 89 81 %o", StaticClass()->FindPropertyByName(FName(TEXT("Skill"))))
        .Start()
        .Or()
        .String(TEXT("STAT_AthenaBots_InitializeSkills"))
        .Start()
        .Get();

    InitializeSkills(this, InSkill, InSkillSets);
}

void AFortAthenaAIBotController::SetVehicleSkillSets(const TArray<UClass*>& InVehicleSkillSetClasses)
{
    static auto BotSkillSetClasses = GetClass()->FindPropertyByName(FName(TEXT("BotSkillSetClasses")));

    auto SkillSetClasses = BotSkillSetClasses->ContainerPtrToValuePtr<TArray<UClass*>>(this);

    SkillSetClasses[2] = InVehicleSkillSetClasses;
    SkillSetClasses[1] = SkillSetClasses[0];
}

void AFortAthenaAIBotController::SetHaveInfiniteFuelOnVehicle(bool bInSetInfiniteFuel)
{
    static auto bNeutralBecomeHostileOnBump = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bNeutralBecomeHostileOnBump")));
    static auto LastFlag = bNeutralBecomeHostileOnBump ? bNeutralBecomeHostileOnBump : (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsAnAthenaGameParticipant")));

    if (!LastFlag)
        return;

    auto Flags = LastFlag->ContainerPtrToValuePtr<uint8>(this) + LastFlag->GetByteOffset();
    const uint8 Mask = LastFlag->GetFieldMask() << 1;

    *Flags = (*Flags & ~Mask) | (bInSetInfiniteFuel ? Mask : 0);
}

bool AFortAthenaAIBotController::WouldItemFitInBotInventory(UFortWorldItem* Item, int32& OutSlotIndex, bool& bOutIsItemSupported)
{
    static auto WouldItemFitInBotInventory = Anchor::Optional<bool (*)(AFortAthenaAIBotController*, UFortWorldItem*, int32&, bool&, bool*)>(TEXT("AFortAthenaAIBotController::WouldItemFitInBotInventory"))
        .FieldPattern("41 C7 00 FF FF FF FF ? 8B ? 48 83 B9 %o 00", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("Inventory"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("41 C7 00 FF FF FF FF 48 8B 89 %o", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedBotManager"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("48 83 BF %o 00 88 03", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedAIServicePlayerBots"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("? 83 BF %o 00 88 03", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedAIServicePlayerBots"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("88 03 ? 39 AF %o 0F 84", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedAIServicePlayerBots"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("88 03 ? 39 AE %o 0F 84", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedAIServicePlayerBots"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("88 06 ? 83 BF %o 00 0F 84", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedAIServicePlayerBots"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("88 03 ? 39 A7 %o 0F 84", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("CachedAIServicePlayerBots"))) : nullptr)
        .Start()
        .Get();

    if (!WouldItemFitInBotInventory)
    {
        static auto IsItemSupported = Anchor::VirtualFunction<bool (*)(AFortAthenaAIBotController*, UFortItemDefinition*)>(TEXT("AFortAthenaAIBotController::IsItemSupported"))
            .FieldUser(TEXT("/Script/FortniteGame.Default__FortAthenaAIBotController"), "mov al, 0x1; cmp byte ptr [rcx+0x*], 0x0; jz 0x*; ret*; mov r8, [rcx+%x]", StaticClass()->FindPropertyByName(FName(TEXT("CachedInventoryRuntimeParameters"))))
            .Get();
        static auto SlotItems = GetClass()->FindPropertyByName(FName(TEXT("SlotItems")));

        OutSlotIndex = -1;
        bOutIsItemSupported = IsItemSupported(this, Item->GetItemEntry().GetItemDefinition());

        for (int32 Index = 0; bOutIsItemSupported && Index < SlotItems->ContainerPtrToValuePtr<TArray<uint8>>(this)->Num(); Index++)
        {
            if (GetSlotItems(Index).GetFortItem())
                continue;

            OutSlotIndex = Index;

            return true;
        }

        return false;
    }

    bool bOutSlotEvaluation = false;

    return WouldItemFitInBotInventory(this, Item, OutSlotIndex, bOutIsItemSupported, &bOutSlotEvaluation);
}

void AFortAthenaAIBotController::ApplyCharacterCustomization(const FFortAthenaLoadout* InCustomizationLoadout, const UFortBotNameSettings* InBotNameSettings, bool bRequiresUniqueNetId)
{
    DETOUR(AFortAthenaAIBotController, ApplyCharacterCustomization, Anchor::Hook()
        .FieldPattern("48 83 B9 %o 00 ? 0F B6 ?", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("PlayerBotPawn"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("48 83 B9 %o 00 48 8B D9 74 ? 48 85 D2", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("PlayerBotPawn"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("48 83 B9 %o 00 48 8B D9 74 ? ? 85 D2", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("PlayerBotPawn"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("? 8B D9 48 83 B9 %o 00 74 ? ? 85 D2", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("PlayerBotPawn"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("? 83 B9 %o 00 ? 8B D9 74 ? ? 85 D2", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("PlayerBotPawn"))) : nullptr)
        .Start()
        .Or()
        .FieldPattern("? 8B D9 ? 83 B9 %o 00 74 ? ? 85 D2", AFortAthenaAIBotController::StaticClass() ? AFortAthenaAIBotController::StaticClass()->FindPropertyByName(FName(TEXT("PlayerBotPawn"))) : nullptr)
        .Start()
        .Or()
        .String(TEXT("[%s] on %s... there is no Character in the cosmetic loadout! (Component: %s)"))
        .Last("mov rcx, r*; mov rdx, r*; xor r8d, r8d; xor r9d, r9d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Inline());

    auto BotData = UFortServerBotManagerAthena::SpawningBotData;
    auto RuntimeBotData = UFortServerBotManagerAthena::SpawningRuntimeBotData;
    auto BotPawn = Cast<AFortPlayerPawnAthena>(GetPawn());

    if (InCustomizationLoadout && BotData && RuntimeBotData && BotPawn && BotData->GetbOverrideCharacterCustomization())
        ((UFortAthenaAIBotCustomizationData*)BotData)->GetOverrideCosmeticLoadout(BotPawn, *(FFortAthenaLoadout*)InCustomizationLoadout, RuntimeBotData->GetPredefinedCosmeticSetTag());

    Original(InCustomizationLoadout, InBotNameSettings, bRequiresUniqueNetId);

    auto PlayerState = Cast<AFortPlayerState>(GetPlayerState());

    if (PlayerState && GetPawn())
        PlayerState->ApplyCharacterCustomization(GetPawn());
}

UFortHero* AFortAthenaAIBotController::GetOrInitializeHero()
{
    DETOUR(AFortAthenaAIBotController, GetOrInitializeHero, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(AFortAthenaAIBotController, ApplyCharacterCustomization))
        .String(TEXT("[%s] on %s... there is no Character in the cosmetic loadout! (Component: %s)"))
        .Last("call [rax+0x20]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Optional()
        .AtCall());

    auto Hero = Original();
    auto PlayerState = Cast<AFortPlayerState>(GetPlayerState());

    if (PlayerState && GetPawn())
        PlayerState->ApplyCharacterCustomization(GetPawn());

    return Hero;
}

FFortBotInventoryInfo& AFortAthenaAIBotController::GetSlotItems(int32 Index)
{
    static auto SlotItems = GetClass()->FindPropertyByName(FName(TEXT("SlotItems")));

    if (SlotItems->GetArrayDim() == 1)
    {
        static auto ElementSize = ((UArrayProperty*)SlotItems)->GetInner()->GetElementSize();

        return *(FFortBotInventoryInfo*)(SlotItems->ContainerPtrToValuePtr<TArray<uint8>>(this)->GetData() + Index * ElementSize);
    }

    return *SlotItems->ContainerPtrToValuePtr<FFortBotInventoryInfo>(this, Index);
}

bool AFortAthenaAIBotController::GetbAllowUnsupportedItemsInDefaultInventory() const
{
    static auto bAllowUnsupportedItemsInDefaultInventory = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bAllowUnsupportedItemsInDefaultInventory")));

    return bAllowUnsupportedItemsInDefaultInventory->GetPropertyValue_InContainer(this);
}

bool AFortAthenaAIBotController::IsAnAthenaGameParticipant() const
{
    static auto bIsAnAthenaGameParticipant = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsAnAthenaGameParticipant")));

    if (!bIsAnAthenaGameParticipant)
    {
        static auto bPlayerStateIsAnAthenaGameParticipant = (UBoolProperty*)AFortPlayerStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bIsAnAthenaGameParticipant")));

        auto PlayerState = Cast<AFortPlayerStateAthena>(GetPlayerState());

        return PlayerState && bPlayerStateIsAnAthenaGameParticipant->GetPropertyValue_InContainer(PlayerState);
    }

    return bIsAnAthenaGameParticipant->GetPropertyValue_InContainer(this);
}

UFortAthenaAIRuntimeParametersComponent* AFortAthenaAIBotController::GetCachedAIRuntimeParametersComponent() const
{
    static auto CachedAIRuntimeParametersComponent = GetClass()->FindPropertyByName(FName(TEXT("CachedAIRuntimeParametersComponent")));

    return CachedAIRuntimeParametersComponent ? *CachedAIRuntimeParametersComponent->ContainerPtrToValuePtr<UFortAthenaAIRuntimeParametersComponent*>(this) : nullptr;
}

AFortInventory*& AFortAthenaAIBotController::GetInventory()
{
    static auto Inventory = GetClass()->FindPropertyByName(FName(TEXT("Inventory")));

    return *Inventory->ContainerPtrToValuePtr<AFortInventory*>(this);
}

AFortPlayerPawn* AFortAthenaAIBotController::GetPlayerBotPawn() const
{
    static auto PlayerBotPawn = StaticClass()->FindPropertyByName(FName(TEXT("PlayerBotPawn")));

    return *PlayerBotPawn->ContainerPtrToValuePtr<AFortPlayerPawn*>(this);
}

EAlertLevel AFortAthenaAIBotController::GetAlertLevel() const
{
    static auto CurrentAlertLevel = StaticClass()->FindPropertyByName(FName(TEXT("CurrentAlertLevel")));

    return *CurrentAlertLevel->ContainerPtrToValuePtr<EAlertLevel>(this);
}

AActor* AFortAthenaAIBotController::GetCurrentTarget() const
{
    static auto TargetHandler = StaticClass()->FindPropertyByName(FName(TEXT("TargetHandler")));
    static auto TargetInfoStruct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortBotTargetInfo"));
    static auto SourceActor = TargetInfoStruct->FindPropertyByName(FName(TEXT("SourceActor")));
    static auto CurrentTargetIndex = Anchor::Offset(TEXT("FFortBotTargetHandler::CurrentTargetIndex"))
        .Exec(TEXT("/Script/FortniteGame.FortAthenaAIBotController:GetCurrentTarget"))
        .Find("mov e*, [rcx+0x*]")
        .Disp();

    auto& Targets = *TargetHandler->ContainerPtrToValuePtr<TArray<uint8>>(this);
    const int32 Index = *(const int32*)((const uint8*)this + CurrentTargetIndex);

    return Index >= 0 && Index < Targets.Num() ? *SourceActor->ContainerPtrToValuePtr<AActor*>(Targets.GetData() + Index * TargetInfoStruct->GetPropertiesSize()) : nullptr;
}

UFortControllerComponent_AISprint* AFortAthenaAIBotController::GetAISprintComponent() const
{
    static auto AISprintComponent = StaticClass()->FindPropertyByName(FName(TEXT("AISprintComponent")));

    return *AISprintComponent->ContainerPtrToValuePtr<UFortControllerComponent_AISprint*>(this);
}

TOptional<EFortMovementStyle::Type>& AFortAthenaAIBotController::GetMovementStyleOverride()
{
    static auto MovementStyleOverride = Anchor::Offset(TEXT("AFortAthenaAIBotController::MovementStyleOverride"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:OnRep_MovingEmote"))
        .FindEither("jmp [r*+0x*]", "call [r*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"))
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; xor edi, edi; cmp eax, 0x3")
        .Target()
        .Find("cmp byte ptr [r*+0x*], 0x1")
        .Find("mov eax, [r*+0x*]")
        .Disp();

    return *(TOptional<EFortMovementStyle::Type>*)((uint8*)this + MovementStyleOverride);
}

void AFortAthenaAIBotController::SetMovementStyleOverride(TOptional<EFortMovementStyle::Type> InMovementStyleOverride)
{
    auto& MovementStyleOverride = GetMovementStyleOverride();

    if (MovementStyleOverride.IsSet() == InMovementStyleOverride.IsSet() && (!InMovementStyleOverride.IsSet() || MovementStyleOverride.GetValue() == InMovementStyleOverride.GetValue()))
        return;

    auto SprintComponent = GetAISprintComponent();

    if (SprintComponent && MovementStyleOverride.IsSet() && MovementStyleOverride.GetValue() == EFortMovementStyle::Sprinting)
        SprintComponent->RemoveSprintRequester(this);

    MovementStyleOverride = InMovementStyleOverride;

    if (SprintComponent && MovementStyleOverride.IsSet() && MovementStyleOverride.GetValue() == EFortMovementStyle::Sprinting)
        SprintComponent->AddSprintRequester(this);

    if (auto Pawn = GetPlayerBotPawn())
        Pawn->UpdateMovementStyle();
}

EReachLocationValidationMode AFortAthenaAIBotController::GetReachLocationValidationMode() const
{
    static auto ReachLocationValidationMode = StaticClass()->FindPropertyByName(FName(TEXT("ReachLocationValidationMode")));

    return *ReachLocationValidationMode->ContainerPtrToValuePtr<EReachLocationValidationMode>(this);
}

UFortAthenaAIBotInventoryItems* AFortAthenaAIBotController::GetStartupInventory() const
{
    static auto StartupInventory = GetClass()->FindPropertyByName(FName(TEXT("StartupInventory")));

    return *StartupInventory->ContainerPtrToValuePtr<UFortAthenaAIBotInventoryItems*>(this);
}

UBehaviorTree* AFortAthenaAIBotController::GetBehaviorTree() const
{
    static auto BehaviorTree = GetClass()->FindPropertyByName(FName(TEXT("BehaviorTree")));

    return *BehaviorTree->ContainerPtrToValuePtr<UBehaviorTree*>(this);
}

UAthenaPickaxeItemDefinition* AFortAthenaAIBotController::GetPickaxe()
{
    static auto CosmeticLoadoutBC = GetClass()->FindPropertyByName(FName(TEXT("CosmeticLoadoutBC")));

    if (CosmeticLoadoutBC)
        return CosmeticLoadoutBC->ContainerPtrToValuePtr<FFortAthenaLoadout>(this)->GetPickaxe();

    static auto CosmeticLoadout = GetClass()->FindPropertyByName(FName(TEXT("CosmeticLoadout")));
    static auto GetItemDefinitionFromLoadout = Anchor::Function<UAthenaPickaxeItemDefinition* (*)(const void*, const FGameplayTag*)>(TEXT("UFortCosmeticLoadoutBlueprintLibrary::GetItemDefinitionFromLoadout"))
        .Native(TEXT("/Script/FortniteGame.FortCosmeticLoadoutBlueprintLibrary:GetItemDefinitionFromLoadout"))
        .Get();

    const FGameplayTag LoadoutSlot = FGameplayTag::RequestGameplayTag(FName(TEXT("LoadoutSlot.Pickaxe")), false);

    return CosmeticLoadout ? GetItemDefinitionFromLoadout(CosmeticLoadout->ContainerPtrToValuePtr<void>(this), &LoadoutSlot) : nullptr;
}

void* AFortAthenaAIBotController::DropInventoryItems(void* OutPickupsOrFortPawn, void* FortPawnOrPickupPostSpawnDelegate)
{
    DETOUR(AFortAthenaAIBotController, DropInventoryItems, Anchor::Hook()
        .FieldPattern("38 ? %o", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
        .Is("cmp [*+0x*], *; jz *; mov r*, *; mov r*, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .FieldPattern("80 ? %o 01", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
        .Find("lea r8, [rsp+0x*]; mov rcx, r*; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("AFortAthenaAIBotController::DropLootOnDeath"))
        .Optional()
        .FieldPattern("38 ? %o", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
        .Find("call 0x*")
        .Target()
        .AtCallsIn(Anchor::Address()
            .String(TEXT("AFortAthenaAIBotController::DropLootOnDeath"))
            .FieldPattern("38 ? %o", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
            .Start()
            .Or()
            .FieldPattern("38 ? %o", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
            .Is("cmp [*+0x*], *; jz *; mov r*, *; mov r*, *; call 0x*")
            .Start()
            .Or()
            .FieldPattern("80 ? %o 01", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
            .Start()
            .Get()));

    static auto bReturnsPickups = Anchor::Exists()
        .At(DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .Has("mov [*+0x10], rdx")
        .Get();

    static auto DropAsPickup = (EWorldItemDropBehavior)StaticEnum<EWorldItemDropBehavior>()->GetValueByName(FName(TEXT("EWorldItemDropBehavior::DropAsPickup")));
    static auto DropAsPickupDestroyOnEmpty = (EWorldItemDropBehavior)StaticEnum<EWorldItemDropBehavior>()->GetValueByName(FName(TEXT("EWorldItemDropBehavior::DropAsPickupDestroyOnEmpty")));
    static auto DropAsPickupEvenWhenEmpty = (EWorldItemDropBehavior)StaticEnum<EWorldItemDropBehavior>()->GetValueByName(FName(TEXT("EWorldItemDropBehavior::DropAsPickupEvenWhenEmpty")));

    auto FortPawn = (AFortPawn*)(bReturnsPickups ? FortPawnOrPickupPostSpawnDelegate : OutPickupsOrFortPawn);
    auto Inventory = GetInventory();

    if (Inventory && FortPawn)
    {
        TArray<UFortWorldItem*> ItemsToDropViaPickup;

        for (auto Item : Inventory->GetInventory().GetItemInstances())
        {
            auto ItemDefinition = Cast<UFortWorldItemDefinition>(Item->GetItemDefinitionBP());

            if (!ItemDefinition)
                continue;

            bool bShouldDrop = AFortPlayerControllerAthena::ExternalShouldAlwaysDropItemOnDeathOrLogout(Item, false);
            bool bShouldDestroy = false;

            AFortPlayerControllerAthena::ExternalShouldDropOrDestroyByItemType(this, ItemDefinition, &bShouldDrop, &bShouldDestroy);

            if (!bShouldDrop || bShouldDestroy)
                continue;

            const auto DropBehavior = ItemDefinition->GetDropBehavior();

            if (DropBehavior == DropAsPickup || DropBehavior == DropAsPickupEvenWhenEmpty || (DropBehavior == DropAsPickupDestroyOnEmpty && Item->GetNumInStack() > 0))
                ItemsToDropViaPickup.Add(Item);
        }

        AFortPlayerController::DropItemsAsPickups(ItemsToDropViaPickup, FortPawn, Inventory, nullptr);
    }

    return Original(OutPickupsOrFortPawn, FortPawnOrPickupPostSpawnDelegate);
}

UFortAthenaAIRuntimeParameters_Inventory* AFortAthenaAIBotController::GetCachedInventoryRuntimeParameters() const
{
    static auto CachedInventoryRuntimeParameters = GetClass()->FindPropertyByName(FName(TEXT("CachedInventoryRuntimeParameters")));

    return CachedInventoryRuntimeParameters ? *CachedInventoryRuntimeParameters->ContainerPtrToValuePtr<UFortAthenaAIRuntimeParameters_Inventory*>(this) : nullptr;
}

UWorld* AFortAthenaAIBotController::GetWorldOnLootDrop()
{
    DETOUR(AFortAthenaAIBotController, GetWorldOnLootDrop, Anchor::Hook()
        .FieldPattern("80 ? %o 01", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
        .Start()
        .Find("mov rcx, r*; call 0x*; mov rcx, rax; call 0x*; test rdi, rdi; jz 0x*")
        .Find("call 0x*")
        .Or()
        .If(FAILootInfoRowEntry::StaticStruct() && FAILootInfoRowEntry::StaticStruct()->FindPropertyByName(FName(TEXT("OptionalCondition"))))
        .FieldPattern("38 ? %o", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
        .Start()
        .Find("cmp [r*+0x10], *; jz 0x*; mov rcx, r*; call 0x*; test r*, r*; jz 0x*; call 0x*; jmp 0x*")
        .Find("call 0x*")
        .Optional()
        .AtCall());

    if (auto Pawn = GetPlayerBotPawn())
        DropLootInfoOnDeath(Pawn);

    return Original();
}

void AFortAthenaAIBotController::DropLootInfoOnDeath(AFortPawn* Pawn)
{
    auto InventoryParameters = GetCachedInventoryRuntimeParameters();
    auto LootInfo = InventoryParameters ? InventoryParameters->GetLootInfo().GetRow<FFortAthenaAILootInfoDataTableRow>(TEXT("AFortAthenaAIBotController::DropLootOnDeath")) : nullptr;
    auto World = GetWorld();
    auto GameState = World ? Cast<AFortGameStateAthena>(World->GetGameState()) : nullptr;

    if (!LootInfo || !GameState)
        return;

    static auto DeathTags = Anchor::Offset(TEXT("AFortPlayerPawn::DeathTags"))
        .FieldPattern("80 ? %o 01", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
        .Start()
        .Find("test byte ptr [r*+0x*], 0x1; jz 0x*; lea rdx, [r*+0x*]; mov rcx, r*; call 0x*")
        .Find("lea rdx, [r*+0x*]")
        .Disp();

    auto AIDirector = DeathTags > 0 && InventoryParameters->GetbDeathTagsCanBlockLootDrop() ? AFortAIDirector::GetCurrent(this) : nullptr;

    if (AIDirector && !AIDirector->GetLootDropDenialQuery().IsEmpty() && AIDirector->GetLootDropDenialQuery().Matches(*(FGameplayTagContainer*)((uint8*)Pawn + DeathTags)))
        return;

    static auto GameplayTagAssetInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayTags.GameplayTagAssetInterface"));

    FGameplayTagContainer PawnTags;

    if (auto AbilitySystemComponent = Pawn->GetAbilitySystemComponent())
        ((IGameplayTagAssetInterface*)AbilitySystemComponent->GetInterfaceAddress(GameplayTagAssetInterface))->GetOwnedGameplayTags(PawnTags);

    const FGameplayTagContainer PlaylistContextTags = GameState->GetAthenaPlaylistContextTags();
    const FVector LootSpawnLocation = Pawn->GetActorLocation();
    const bool bIsDBNO = Pawn->GetIsDBNO();

    for (int32 Index = 0; Index < LootInfo->GetNumLootDroppingBehaviors(); Index++)
    {
        auto& Behavior = LootInfo->GetLootDroppingBehavior(Index);

        if (!Behavior.GetOptionalTagQuery().IsEmpty() && !Behavior.GetOptionalTagQuery().Matches(PawnTags))
            continue;

        if (!Behavior.GetOptionalPlaylistTagQuery().IsEmpty() && !Behavior.GetOptionalPlaylistTagQuery().Matches(PlaylistContextTags))
            continue;

        if (bIsDBNO ? Behavior.GetbShouldDropInventoryOnDBNO() : Behavior.GetbShouldDropInventoryOnDeath())
            DropInventoryItems(Pawn, nullptr);

        if (!(bIsDBNO ? Behavior.GetbShouldDropLootOnDBNO() : Behavior.GetbShouldDropLootOnDeath()))
            continue;

        const auto LootTiers = Behavior.GetLootTiers();
        const int32 RandomLootTier = Behavior.GetbShouldBotPickRandomLootTier() && LootTiers.Num() > 0 ? FMath::RandHelper(LootTiers.Num()) : -1;

        for (int32 TierIndex = 0; TierIndex < LootTiers.Num(); TierIndex++)
        {
            TArray<FFortItemEntry> LootToDrop;

            if ((RandomLootTier >= 0 && TierIndex != RandomLootTier) || !UFortKismetLibrary::PickLootDrops(&LootToDrop, LootTiers[TierIndex], -1, -1))
                continue;

            for (auto& ItemEntry : LootToDrop)
            {
                ItemEntry.GiveFullAmmo(World);

                if (auto Pickup = AFortPickup::CreateFromData(World, ItemEntry, LootSpawnLocation, FRotator{ 0.0f, 0.0f, 0.0f }, nullptr, AFortPickupAthena::StaticClass(), nullptr, EFortPickupSourceTypeFlag::AI))
                    Pickup->TossPickup(LootSpawnLocation, nullptr, 0, true);
            }
        }
    }
}

bool AFortAthenaAIBotController::IsAggressive() const
{
    static auto IsAggressive = Anchor::VirtualFunction<bool (*)(const AFortAthenaAIBotController*)>(TEXT("AFortAthenaAIBotController::IsAggressive"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortAthenaAIBotController"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov dword ptr [r*+0x*], 0x0; lea r8, [r*+0x*]; mov rcx, r*; movaps xmm1, xmm*; call 0x*"); })
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortAthenaAIBotController"), -0x8)
        .Is("mov al, [rcx+0x*]; ret*")
        .Get();

    return IsAggressive(this);
}

EFortWeaponType AFortAthenaAIBotController::GetCurrentWeaponType()
{
    static auto GetCurrentWeaponType = Anchor::Function<EFortWeaponType (*)(AFortAthenaAIBotController*)>(TEXT("AFortAthenaAIBotController::GetCurrentWeaponType"))
        .FieldPattern("48 3B 86 %o 74", StaticClass()->FindPropertyByName(FName(TEXT("CacheWeaponUsedToCalculateType"))))
        .Start()
        .Get();

    return GetCurrentWeaponType(this);
}

float AFortAthenaAIBotController::EvaluateDistanceToTarget(const AActor* TargetActor, float* OutDistance2D, const FVector& TargetOffset)
{
    static auto EvaluateDistanceToTarget = Anchor::Function<float (*)(AFortAthenaAIBotController*, const AActor*, float*, const TGameValue<FVector>&)>(TEXT("AFortAthenaAIBotController::EvaluateDistanceToTarget"))
        .FieldPattern("48 85 D2 0F 84 ? ? ? ? 48 8B 81 %o 48 85 C0", StaticClass()->FindPropertyByName(FName(TEXT("CacheAimingDigestedSkillSet"))))
        .Start()
        .Get();

    return EvaluateDistanceToTarget(this, TargetActor, OutDistance2D, TGameValue<FVector>(TargetOffset));
}

FFortBotTargetHandler& AFortAthenaAIBotController::GetTargetHandler()
{
    static auto TargetHandler = StaticClass()->FindPropertyByName(FName(TEXT("TargetHandler")));

    return *TargetHandler->ContainerPtrToValuePtr<FFortBotTargetHandler>(this);
}

const float* AFortAthenaAIBotController::GetSightRates() const
{
    static auto SightRates = Anchor::Offset(TEXT("AFortAthenaAIBotController::SightRates"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortAthenaAIBotController"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov dword ptr [r*+0x*], 0x0; lea r8, [r*+0x*]; mov rcx, r*; movaps xmm1, xmm*; call 0x*"); })
        .Find("mov dword ptr [r*+0x*], 0x0; lea r8, [r*+0x*]; mov rcx, r*; movaps xmm1, xmm*; call 0x*")
        .Find("lea r8, [r*+0x*]")
        .Disp();

    return (const float*)((const uint8*)this + SightRates);
}

UFortWorldItem* AFortAthenaAIBotController::GetCurrentWeaponItem()
{
    auto Pawn = GetPlayerBotPawn();
    auto Weapon = Pawn ? Pawn->GetCurrentWeapon() : nullptr;
    auto Inventory = GetInventory();

    if (!Weapon || !Inventory || !Weapon->GetItemEntryGuid().IsValid())
        return nullptr;

    for (auto Item : Inventory->GetInventory().GetItemInstances())
    {
        if (Item && Item->GetItemGuid() == Weapon->GetItemEntryGuid())
            return Item;
    }

    return nullptr;
}

UFortWorldItem* AFortAthenaAIBotController::FindWeaponItemToReload()
{
    static auto SlotItems = StaticClass()->FindPropertyByName(FName(TEXT("SlotItems")));

    if (!GetInventory())
        return nullptr;

    for (int32 Index = 0; Index < SlotItems->ContainerPtrToValuePtr<TArray<uint8>>(this)->Num(); Index++)
    {
        auto& SlotItem = GetSlotItems(Index);
        auto Item = SlotItem.IsUsable() ? SlotItem.GetFortItem() : nullptr;
        auto WeaponDefinition = Item ? Cast<UFortWeaponItemDefinition>(SlotItem.GetItemDefinition()) : nullptr;

        if (!WeaponDefinition || !WeaponDefinition->UsesAmmo() || Item->GetRemainingAmmo() <= 0)
            continue;

        const int32 LoadedAmmo = Item->GetLoadedAmmo();

        if (LoadedAmmo <= 0)
            return Item;

        auto WeaponStats = WeaponDefinition->GetWeaponStats<FFortBaseWeaponStats>();

        if (!WeaponStats)
            continue;

        auto Pawn = GetPlayerBotPawn();
        auto AbilitySystemComponent = Pawn ? Pawn->GetAbilitySystemComponent() : nullptr;

        FGameplayTagContainer SourceTags;
        WeaponDefinition->GetOwnedGameplayTags(SourceTags);

        if (LoadedAmmo < AFortWeapon::GetBulletsPerClip(WeaponStats, AbilitySystemComponent, AFortWeapon::GetWeaponLevel(AbilitySystemComponent, Item->GetLevel(), SourceTags), SourceTags, nullptr))
            return Item;
    }

    return nullptr;
}

UFortWorldItem* AFortAthenaAIBotController::GetSlotItemByTagQuery(const FGameplayTagQuery& TagQuery) const
{
    static auto GetSlotItemByTagQuery = Anchor::Function<UFortWorldItem* (*)(const AFortAthenaAIBotController*, const FGameplayTagQuery&)>(TEXT("AFortAthenaAIBotController::GetSlotItemByTagQuery"))
        .Native(TEXT("/Script/FortniteGame.FortAthenaAIBotController:GetSlotItemByTagQuery"))
        .Get();

    return GetSlotItemByTagQuery(this, TagQuery);
}

AFortWeapon* AFortAthenaAIBotController::GetOrCreateWeapon(const UFortWeaponItemDefinition* WeaponDefinition, const FGuid& ItemGuid, const FGuid& TrackerGuid)
{
    static auto GetOrCreateWeapon = Anchor::Function<AFortWeapon* (*)(AFortAthenaAIBotController*, const UFortWeaponItemDefinition*, const FGuid&, const FGuid&)>(TEXT("AFortAthenaAIBotController::GetOrCreateWeapon"))
        .String("GetOrCreateWeapon - Couldn't spawn/find any weapon %ls for ItemGUID=%ls")
        .Start()
        .Get();

    return GetOrCreateWeapon(this, WeaponDefinition, ItemGuid, TrackerGuid);
}

bool AFortAthenaAIBotController::EstimateIfSafeToReachLocation(const FVector& Location, float& OutTimeMargin, float& OutTimeFromStorm)
{
    static auto EstimateIfSafeToReachLocation = Anchor::Function<bool (*)(AFortAthenaAIBotController*, const TGameValue<FVector>&, float*, const void*, float*, TGameValue<FVector>*, bool, bool, bool)>(TEXT("AFortAthenaAIBotController::EstimateIfSafeToReachLocation"))
        .String("Trying to evaluate if bot should escape storm, but BotController reach location validation mode is not set to storm! (Controller=%ls Pawn=%ls Bot Name=%ls)")
        .Start()
        .Find("mov byte ptr [rsp+0x40], 0x0; mov qword ptr [rsp+0x28], 0x0")
        .Find("call 0x*")
        .Target()
        .Get();

    return EstimateIfSafeToReachLocation(this, TGameValue<FVector>(Location), &OutTimeMargin, nullptr, &OutTimeFromStorm, nullptr, true, true, true);
}

TMulticastDelegate<void, const TArray<UFortItem*>&, const TArray<UFortItem*>&, const TArray<UFortItem*>&>& AFortAthenaAIBotController::GetOnInventoryChanged()
{
    static auto OnAgentRevived = StaticClass()->FindPropertyByName(FName(TEXT("OnAgentRevived")));

    return *(TMulticastDelegate<void, const TArray<UFortItem*>&, const TArray<UFortItem*>&, const TArray<UFortItem*>&>*)((uint8*)OnAgentRevived->ContainerPtrToValuePtr<void>(this) + OnAgentRevived->GetSize());
}
