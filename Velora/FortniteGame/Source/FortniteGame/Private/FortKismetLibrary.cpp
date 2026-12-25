#include "pch.h"
#include "FortKismetLibrary.h"
#include "FortGameModeZone.h"
#include "FortGlobals.h"
#include "GameDataBR.h"
#include "Building/BuildingItemCollectorActor.h"
#include "Building/BuildingItemWeaponUpgradeActor.h"
#include "Abilities/FortAbilitySet.h"
#include "Player/FortPlayerController.h"
#include "Items/FortInventory.h"
#include "Items/FortItemDefinition.h"
#include "Items/FortLootPackage.h"
#include "Items/FortLootTier.h"
#include "Items/FortPickup.h"
#include "Items/FortPickupAthena.h"
#include "Items/FortWeaponItemDefinition.h"
#include "Items/FortWorldItem.h"
#include "Items/FortWorldItemDefinition.h"
#include "Pawns/FortPlayerPawn.h"
#include "Athena/FortSafeZoneIndicatorFuture.h"
#include "GameplayEffectTypes.h"
#include "GameplayTagContainer.h"
#include "Containers/Map.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerState.h"
#include "Math/Rotator.h"
#include "Math/UnrealMathUtility.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/Stack.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

FFortAbilitySetHandle UFortKismetLibrary::EquipFortAbilitySet(TScriptInterface<IAbilitySystemInterface> AbilitySystemInterfaceActor, UFortAbilitySet* AbilitySet, UObject* OverrideSourceObject)
{
    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:EquipFortAbilitySet"))
        .Find("setnz *; *; add r*, r*")
        .Find("mov byte ptr [rsp+0x28], 0x1; mov [rsp+0x20], *; call 0x*; mov rdx, rax; lea rcx, [*]; call 0x*; lea rcx, [*]; call 0x*")
        .Get();

    if (bInlined)
    {
        static auto GrantToAbilitySystem = Anchor::Function<FFortAbilitySetHandle* (*)(UFortAbilitySet*, FFortAbilitySetHandle*, void*, UObject*, void*, bool)>(TEXT("UFortAbilitySet::GrantToAbilitySystem"))
            .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:EquipFortAbilitySet"))
            .Find("setnz *; *; add r*, r*")
            .Find("mov byte ptr [rsp+0x28], 0x1; mov [rsp+0x20], *; call 0x*; mov rdx, rax; lea rcx, [*]; call 0x*; lea rcx, [*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Get();

        FFortAbilitySetHandle Handle;

        if (AbilitySystemInterfaceActor.GetObject() && AbilitySystemInterfaceActor.GetInterface() && AbilitySet)
            GrantToAbilitySystem(AbilitySet, &Handle, AbilitySystemInterfaceActor.GetInterface(), OverrideSourceObject, nullptr, true);

        return Handle;
    }

    static auto EquipFortAbilitySet = Anchor::Function<FFortAbilitySetHandle* (*)(FFortAbilitySetHandle*, TScriptInterface<IAbilitySystemInterface>*, UFortAbilitySet*, UObject*)>(TEXT("UFortKismetLibrary::EquipFortAbilitySet"))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:EquipFortAbilitySet"))
        .Find("mov r8, [rsp+0x*]")
        .Call()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:EquipFortAbilitySet"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*; mov r9, *; lea rdx, [*]; mov r8, *; lea rcx, [*]; call 0x*")
        .Call(2)
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:EquipFortAbilitySet"))
        .Get();

    FFortAbilitySetHandle Handle;

    EquipFortAbilitySet(&Handle, &AbilitySystemInterfaceActor, AbilitySet, OverrideSourceObject);

    return Handle;
}

void UFortKismetLibrary::GiveItemToInventoryOwner(TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner, UFortWorldItemDefinition* ItemDefinition, int32 NumberToGive, bool bNotifyPlayer)
{
    DETOUR(UFortKismetLibrary, GiveItemToInventoryOwner, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:StartGhostMode"))
        .FindCall(Anchor::Address()
            .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
            .Get())
        .If([] { return !((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner")))->FindPropertyByName(FName(TEXT("ItemVariantGuid"))); })
        .Optional()
        .AtCall());

    if (auto PlayerController = Cast<AFortPlayerController>(InventoryOwner.GetObject()))
        K2_GiveItemToPlayer(PlayerController, ItemDefinition, NumberToGive);
}

void UFortKismetLibrary::GiveItemToInventoryOwnerWithVariant(TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner, UFortWorldItemDefinition* ItemDefinition, const FGuid& ItemVariantGuid, int32 NumberToGive, bool bNotifyPlayer)
{
    DETOUR(UFortKismetLibrary, GiveItemToInventoryOwnerWithVariant, Anchor::Hook()
        .If([] { return ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner")))->FindPropertyByName(FName(TEXT("ItemVariantGuid"))) != nullptr; })
        .If(!::Anchor::Exists()
            .Native(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:StartGhostMode"))
            .Find("call 0x*; mov [rsp+0x*], rax; lea rcx, [rsp+0x*]; or eax, 0xffffffff; mov [rsp+0x*], eax; mov byte ptr [rsp+0x*], 0x0; mov [rsp+0x*], eax; mov [rsp+0x28], eax; mov byte ptr [rsp+0x20], 0x1; call 0x*")
            .Get())
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:StartGhostMode"))
        .Find("mov byte ptr [rsp+0x20], 0x1; mov [rsp+0x*], r*; mov [rsp+0x*], r*; call 0x*")
        .Find("call 0x*")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:StartGhostMode"))
        .Find("mov [rsp+0x28], eax; mov byte ptr [rsp+0x20], 0x1; call 0x*")
        .Find("call 0x*")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:StartGhostMode"))
        .Find("lea r8, [rsp+0x*]; mov rdx, r*; mov r9d, 0x1; call 0x*")
        .Find("call 0x*")
        .Or()
        .If([] { return ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner")))->FindPropertyByName(FName(TEXT("ItemVariantGuid"))) != nullptr; })
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:StartGhostMode"))
        .FindCall(Anchor::Address()
            .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
            .Get())
        .Optional()
        .AtCall());

    GiveItemToInventoryOwner(InventoryOwner, ItemDefinition, 1, bNotifyPlayer);
}

void UFortKismetLibrary::execGiveItemToInventoryOwner(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execGiveItemToInventoryOwner, Anchor::Hook()
        .After(DETOUR_ORIGINAL(UFortKismetLibrary, GiveItemToInventoryOwner))
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("xor esi, esi")
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [rdi], rsi; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [r14], r15; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("xor r12d, r12d")
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [r15], r12; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("xor r14d, r14d")
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov rbx, [rsp+0x*]; mov [rsi], r14; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rcx, rbx; call 0x*; and qword ptr [*], 0x0; mov rbx, [rsp+0x*]; add rsp, 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("mov rax, [rbp+0x*]; mov rbx, [rsp+0x*]; and qword ptr [rax], 0x0; add rsp, 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rbx, [rsp+0x*]; mov [r13], rax; add rsp, *")
        .Call()
        .Has("call 0x*; mov rbx, [rsp+0x*]; mov rsi, [rsp+0x*]; xor eax, eax; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rbx, [rsp+0x*]; mov [r13], rax; add rsp, *")
        .Call()
        .Has("call 0x*; xor eax, eax; mov rbx, [rsp+0x*]; mov rsi, [rsp+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rcx, [rbp+0x*]; mov rbx, [rsp+0x*]; mov [rcx], rax")
        .Call()
        .Has("call 0x*; mov rbx, [rsp+0x*]; xor eax, eax; mov rsi, [rsp+0x*]; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rcx, [rbp+0x*]; mov rbx, [rsp+0x*]; mov [rcx], rax")
        .Call()
        .Has("call 0x*; lea r11, [rsp+0x*]; mov rbx, [r11+0x*]; xor eax, eax; mov rsi, [r11+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rcx, [rbp+0x*]; mov rbx, [rsp+0x*]; mov [rcx], rax")
        .Call()
        .Has("call 0x*; lea r11, [rsp+0x*]; xor eax, eax; mov rbx, [r11+0x*]; mov rsi, [r11+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rcx, [rbp+0x*]; mov rbx, [rsp+0x*]; mov [rcx], rax")
        .Call()
        .Has("call 0x*; xor eax, eax; lea r11, [rsp+0x*]; mov rbx, [r11+0x*]; mov rsi, [r11+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rbx, [rsp+0x*]; mov [r13], rax; add rsp, *")
        .Call()
        .Has("call 0x*; lea r11, [rsp+0x*]; mov rbx, [r11+0x*]; xor eax, eax; mov rsi, [r11+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rbx, [rsp+0x*]; mov [r12], rax; add rsp, *")
        .Call()
        .Has("jz 0x*; call 0x*; mov rbx, [rsp+0x*]; xor eax, eax; add rsp, 0x*; pop rbp; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("jz 0x*; call 0x*; and qword ptr [r13], 0x0; mov rbx, [rsp+0x*]; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Find("call 0x*; mov rbx, [rsp+0x*]; mov [r13], rax; add rsp, *")
        .Call()
        .Has("call r8; xor eax, eax; add rsp, 0x*; pop r15")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GetPickupTossFromContainerVerticalRangeDegrees")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner")));

    static auto Function = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GiveItemToInventoryOwner"));
    static auto bHasItemVariantGuid = Function->FindPropertyByName(FName(TEXT("ItemVariantGuid"))) != nullptr;
    static auto bHasItemLevel = Function->FindPropertyByName(FName(TEXT("ItemLevel"))) != nullptr;
    static auto bHasPickupInstigatorHandle = Function->FindPropertyByName(FName(TEXT("PickupInstigatorHandle"))) != nullptr;
    static auto bHasUseItemPickupAnalyticEvent = Function->FindPropertyByName(FName(TEXT("bUseItemPickupAnalyticEvent"))) != nullptr;
    static auto bHasWeaponAmmoOverride = Function->FindPropertyByName(FName(TEXT("WeaponAmmoOverride"))) != nullptr;

    TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner;
    UFortWorldItemDefinition* ItemDefinition = nullptr;
    FGuid ItemVariantGuid;
    int32 NumberToGive = 0;
    uint32 bNotifyPlayer = 0;
    int32 ItemLevel = 0;
    int32 PickupInstigatorHandle = 0;
    uint32 bUseItemPickupAnalyticEvent = 0;
    int32 WeaponAmmoOverride = 0;

    Stack.StepCompiledIn(&InventoryOwner);
    Stack.StepCompiledIn(&ItemDefinition);

    if (bHasItemVariantGuid)
        Stack.StepCompiledIn(&ItemVariantGuid);

    Stack.StepCompiledIn(&NumberToGive);
    Stack.StepCompiledIn(&bNotifyPlayer);

    if (bHasItemLevel)
        Stack.StepCompiledIn(&ItemLevel);

    if (bHasPickupInstigatorHandle)
        Stack.StepCompiledIn(&PickupInstigatorHandle);

    if (bHasUseItemPickupAnalyticEvent)
        Stack.StepCompiledIn(&bUseItemPickupAnalyticEvent);

    if (bHasWeaponAmmoOverride)
        Stack.StepCompiledIn(&WeaponAmmoOverride);

    Stack.Code += !!Stack.Code;

    GiveItemToInventoryOwner(InventoryOwner, ItemDefinition, NumberToGive, !!bNotifyPlayer);

    static auto ReturnValue = Function->FindPropertyByName(FName(TEXT("ReturnValue")));

    if (!ReturnValue)
        return;

    UFortWorldItem* GivenItem = nullptr;
    auto PlayerController = Cast<AFortPlayerController>(InventoryOwner.GetObject());
    auto WorldInventory = PlayerController ? PlayerController->GetWorldInventory() : nullptr;

    if (WorldInventory)
    {
        for (auto Item : WorldInventory->GetInventory().GetItemInstances())
        {
            if (Item && Item->GetItemEntry().GetItemDefinition() == ItemDefinition)
            {
                GivenItem = Item;
                break;
            }
        }
    }

    *(UFortWorldItem**)Z_Param__Result = GivenItem;
}

void UFortKismetLibrary::K2_GiveItemToPlayer(AFortPlayerController* PlayerController, UFortWorldItemDefinition* ItemDefinition, int32 NumberToGive)
{
    if (!PlayerController || !ItemDefinition)
        return;

    auto WorldInventory = PlayerController->GetWorldInventory();

    if (!WorldInventory)
        return;

    auto& Inventory = WorldInventory->GetInventory();
    auto Pawn = PlayerController->GetMyFortPawn();
    const int32 ItemLevel = ItemDefinition->GetMinLevel();
    const int32 MaxStackSize = ItemDefinition->GetMaxStackSize(Pawn ? Pawn->GetAbilitySystemComponent() : nullptr);

    for (auto& ItemEntry : Inventory.GetReplicatedEntries())
    {
        if (ItemEntry.GetItemDefinition() != ItemDefinition || ItemEntry.GetLevel() != ItemLevel)
            continue;

        const int32 NumberToStack = FMath::Min(NumberToGive, MaxStackSize - ItemEntry.GetCount());

        if (NumberToStack <= 0)
            continue;

        int32 NewItemCount = 0;

        ItemEntry.GetStateValue(EFortItemEntryState::NewItemCount, NewItemCount);
        ItemEntry.SetCount(ItemEntry.GetCount() + NumberToStack);
        ItemEntry.SetStateValue(EFortItemEntryState::NewItemCount, NewItemCount + NumberToStack);
        Inventory.MarkItemDirty(ItemEntry);

        NumberToGive -= NumberToStack;
    }

    WorldInventory->HandleInventoryLocalUpdate();

    if (NumberToGive <= 0)
        return;

    const int32 NumberToDrop = PlayerController->CanServerTryAddToQuickBar() ? 0 : FMath::Clamp(WorldInventory->GetOverflowFromAddingItem(FFortItemEntry(ItemDefinition, NumberToGive, ItemLevel)), 0, NumberToGive);

    NumberToGive -= NumberToDrop;

    while (NumberToGive > 0)
    {
        auto ItemEntry = new(Inventory.GetReplicatedEntries()) FFortItemEntry(ItemDefinition, MaxStackSize > 0 ? FMath::Min(NumberToGive, MaxStackSize) : NumberToGive, ItemLevel);
        const FGuid ItemGuid = ItemEntry->GetItemGuid();

        NumberToGive -= ItemEntry->GetCount();

        if (auto WeaponItemDefinition = Cast<UFortWeaponItemDefinition>(ItemDefinition))
        {
            if (auto WeaponStats = WeaponItemDefinition->GetWeaponStats<FFortBaseWeaponStats>())
                ItemEntry->SetLoadedAmmo(WeaponItemDefinition->GetBaseClipSizeWithMods(nullptr, ItemEntry, WeaponStats, ItemEntry->GetLevel()));
        }

        ItemEntry->GetParentInventory() = WorldInventory;
        ItemEntry->GetIsReplicatedCopy() = true;

        if (ItemEntry->GetParentInventory().IsValid())
            ItemEntry->GetParentInventory().Get()->SetItemRequiresUpdate(*ItemEntry);

        ItemEntry->GetIsDirty() = true;

        WorldInventory->HandleInventoryLocalUpdate();

        if (!PlayerController->CanServerTryAddToQuickBar())
            continue;

        for (auto Item : Inventory.GetItemInstances())
        {
            if (Item->GetItemGuid() == ItemGuid)
                PlayerController->TryAddToQuickBar(Item);
        }
    }

    if (NumberToDrop <= 0 || !Pawn)
        return;

    const FVector Location = Pawn->GetActorLocation();
    FFortItemEntry DropItemEntry(ItemDefinition, NumberToDrop, ItemLevel);

    DropItemEntry.GiveFullAmmo(PlayerController);

    if (auto Pickup = AFortPickup::CreateFromData(PlayerController->GetWorld(), DropItemEntry, Location, FRotator{ 0.0f, 0.0f, 0.0f }, nullptr, AFortPickupAthena::StaticClass()))
        Pickup->TossPickup(Location, Pawn, 0, true);
}

int32 UFortKismetLibrary::RemoveItemFromPlayer(AFortPlayerController* PlayerController, const FItemVariantHandle& ItemVariantHandle, int32 AmountToRemove, bool bForceRemoval)
{
    DETOUR(UFortKismetLibrary, RemoveItemFromPlayer, Anchor::Hook()
        .At(GetStrippedRemoveItemFromPlayer())
        .Optional()
        .AtCallsIn(Anchor::Address()
            .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:TrySmartConsumeResources"))
            .Get()), Anchor::Hook()
        .At(GetStrippedRemoveItemFromPlayer())
        .Optional()
        .AtCallsIn(Anchor::Address()
            .Native(TEXT("/Script/FortniteGame.BuildingGameplayActorCampFire:RemoveItemNative"))
            .Get()), Anchor::Hook()
        .At(GetStrippedRemoveItemFromPlayer())
        .Reference("call 0x*; test eax, eax; jnle 0x*")
        .Or()
        .At(GetStrippedRemoveItemFromPlayer())
        .Reference("call 0x*; mov ebx, eax; test eax, eax; jle 0x*")
        .Or()
        .At(GetStrippedRemoveItemFromPlayer())
        .Reference("call 0x*; test eax, eax; mov ebx, eax; jle 0x*")
        .Optional()
        .AtCall(), Anchor::Hook()
        .At(GetStrippedRemoveItemFromPlayer())
        .Optional()
        .AtCallsIn(Anchor::Address()
            .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:TrySmartConsumeResources"))
            .Get()), Anchor::Hook()
        .At(GetStrippedRemoveItemFromPlayer())
        .Optional()
        .AtCallsIn(Anchor::Address()
            .Exec(TEXT("/Script/FortniteGame.BuildingGameplayActorCampFire:RemoveItemNative"))
            .Get()));

    auto ItemDefinition = Cast<UFortWorldItemDefinition>(ItemVariantHandle.Item);

    if (!PlayerController || !ItemDefinition)
        return 0;

    return K2_RemoveItemFromPlayer(PlayerController, ItemDefinition, AmountToRemove, bForceRemoval);
}

const uint8* UFortKismetLibrary::GetStrippedRemoveItemFromPlayer()
{
    static auto RemoveItemFromPlayer = Anchor::Address()
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Has("cmp qword ptr [rdx], 0x0")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("call 0x*", 2)
        .Target()
        .Has("cmp qword ptr [rdx], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call 0x*; mov [r*], eax")
        .Target()
        .Has("cmp qword ptr [rdx], 0x0")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:StartGhostMode"))
        .Find("call 0x*; cmp byte ptr [0x*], 0x0; jz 0x*; mov rcx, *")
        .Target()
        .Has("cmp qword ptr [rdx], 0x0")
        .Get();

    static auto bStripped = Anchor::Exists()
        .At(RemoveItemFromPlayer)
        .Find("jmp [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), TEXT("/Script/FortniteGame.FortInventoryOwnerInterface"))
        .Is("xor eax, eax; ret*")
        .Or()
        .At(RemoveItemFromPlayer)
        .Find("jmp r10")
        .Last("mov r10, [rcx+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), TEXT("/Script/FortniteGame.FortInventoryOwnerInterface"))
        .Is("xor eax, eax; ret*")
        .Or()
        .At(RemoveItemFromPlayer)
        .Find("call r10")
        .Last("mov r10, [rcx+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), TEXT("/Script/FortniteGame.FortInventoryOwnerInterface"))
        .Is("xor eax, eax; ret*")
        .Get();

    return bStripped ? RemoveItemFromPlayer : nullptr;
}

int32 UFortKismetLibrary::K2_RemoveItemFromPlayer(AFortPlayerController* PlayerController, UFortWorldItemDefinition* ItemDefinition, int32 AmountToRemove, bool bForceRemoval)
{
    DETOUR(UFortKismetLibrary, K2_RemoveItemFromPlayer, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(UFortKismetLibrary, execK2_RemoveItemFromPlayer))
        .If(FColletorUnitInfo::StaticStruct())
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Is("test rcx, rcx")
        .Inline(), Anchor::Hook()
        .After(DETOUR_ORIGINAL(ABuildingItemWeaponUpgradeActor, GrantOutput))
        .If(!DETOUR_ORIGINAL(UFortKismetLibrary, execK2_RemoveItemFromPlayer))
        .If(ABuildingItemWeaponUpgradeActor::StaticClass())
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Is("test rcx, rcx")
        .Find("jnz 0x*")
        .Target()
        .Log(TEXT("UFortKismetLibrary::K2_RemoveItemFromPlayer"))
        .AtCallsIn(Anchor::Address()
            .String(TEXT("ABuildingItemWeaponUpgradeActor::ConsumeItems - The Player's current weapon is no longer in the inventory."))
            .Start()
            .Get()));

    auto WorldInventory = PlayerController ? PlayerController->GetWorldInventory() : nullptr;

    if (!WorldInventory || !ItemDefinition)
        return 0;

    auto& ReplicatedEntries = WorldInventory->GetInventory().GetReplicatedEntries();
    int32 AmountRemoved = 0;

    for (int32 Index = ReplicatedEntries.Num() - 1; Index >= 0 && (AmountToRemove < 0 || AmountRemoved < AmountToRemove); Index--)
    {
        if (ReplicatedEntries[Index].GetItemDefinition() != ItemDefinition)
            continue;

        const FGuid ItemGuid = ReplicatedEntries[Index].GetItemGuid();
        const int32 Count = AmountToRemove < 0 ? ReplicatedEntries[Index].GetCount() : FMath::Min(ReplicatedEntries[Index].GetCount(), AmountToRemove - AmountRemoved);

        if (PlayerController->RemoveInventoryItem(ItemGuid, Count, bForceRemoval))
            AmountRemoved += Count;
    }

    return AmountRemoved;
}

int32 UFortKismetLibrary::K2_RemoveItemFromPlayerByGuid(AFortPlayerController* PlayerController, const FGuid& ItemGuid, int32 AmountToRemove, bool bForceRemoval)
{
    DETOUR(UFortKismetLibrary, K2_RemoveItemFromPlayerByGuid, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(UFortKismetLibrary, execK2_RemoveItemFromPlayerByGuid))
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid")))
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid"))
        .Inline());

    auto WorldInventory = PlayerController && ItemGuid.IsValid() ? PlayerController->GetWorldInventory() : nullptr;

    if (!WorldInventory)
        return 0;

    for (auto& ItemEntry : WorldInventory->GetInventory().GetReplicatedEntries())
    {
        if (ItemEntry.GetItemGuid() != ItemGuid)
            continue;

        const int32 Count = AmountToRemove < 0 ? ItemEntry.GetCount() : FMath::Min(ItemEntry.GetCount(), AmountToRemove);

        return PlayerController->RemoveInventoryItem(ItemGuid, Count, bForceRemoval) ? Count : 0;
    }

    return 0;
}

int32 UFortKismetLibrary::K2_RemoveFortItemFromPlayer(AFortPlayerController* PlayerController, UFortItem* Item, int32 AmountToRemove, bool bForceRemoval)
{
    auto WorldInventory = PlayerController && Item ? PlayerController->GetWorldInventory() : nullptr;

    if (!WorldInventory)
        return 0;

    const FGuid ItemGuid = Item->GetItemGuid();

    for (auto& ItemEntry : WorldInventory->GetInventory().GetReplicatedEntries())
    {
        if (ItemEntry.GetItemGuid() != ItemGuid)
            continue;

        const int32 Count = AmountToRemove < 0 ? ItemEntry.GetCount() : FMath::Min(ItemEntry.GetCount(), AmountToRemove);

        return PlayerController->RemoveInventoryItem(ItemGuid, Count, bForceRemoval) ? Count : 0;
    }

    return 0;
}

void UFortKismetLibrary::execK2_RemoveFortItemFromPlayer(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execK2_RemoveFortItemFromPlayer, Anchor::Hook()
        .If(Anchor::Address().Native(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveFortItemFromPlayer")).Get() == Anchor::Address().Native(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer")).Get() || ::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveFortItemFromPlayer")).Find("setnz *; add [*+0x20], *; and dword ptr [*], 0x0").Or().Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveFortItemFromPlayer")).Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [*], *; add rsp, 0x*").Or().Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveFortItemFromPlayer")).Has("xor ebp, ebp").Find("setnz *; add r*, r*; mov [*+0x20], r*; mov [*], ebp; add rsp, 0x*").Or().Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveFortItemFromPlayer")).Find("call r10").Last("mov r10, [rcx+0x*]").Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), TEXT("/Script/FortniteGame.FortInventoryOwnerInterface")).Is("xor eax, eax; ret*").Get() || StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GetPickupTossFromContainerVerticalRangeDegrees")))
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveFortItemFromPlayer")));

    AController* PlayerController = nullptr;
    UFortItem* Item = nullptr;
    int32 AmountToRemove = 0;
    uint32 bForceRemoval = 0;

    Stack.StepCompiledIn(&PlayerController);
    Stack.StepCompiledIn(&Item);
    Stack.StepCompiledIn(&AmountToRemove);
    Stack.StepCompiledIn(&bForceRemoval);
    Stack.Code += !!Stack.Code;

    *(int32*)Z_Param__Result = K2_RemoveFortItemFromPlayer(Cast<AFortPlayerController>(PlayerController), Item, AmountToRemove, !!bForceRemoval);
}

AFortPlayerController* UFortKismetLibrary::GetFortPlayerControllerFromActor(AActor* Actor)
{
    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GetFortPlayerControllerFromActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("test *, *; jz 0x*; call 0x*; mov rcx, [*+0x10]; mov rdx, rax; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GetFortPlayerControllerFromActor"))
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov r*, [rsp+0x*]; test r*, r*; jnz 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GetFortPlayerControllerFromActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("test *, *; jz 0x*; mov rcx, *; call 0x*; test al, al; jz 0x*")
        .Get();

    if (bInlined)
    {
        if (!Actor)
            return nullptr;

        if (auto FortPC = Cast<AFortPlayerController>(Actor))
            return FortPC;

        if (auto Pawn = Cast<APawn>(Actor))
        {
            if (auto FortPC = Cast<AFortPlayerController>(Pawn->GetController()))
                return FortPC;
        }

        if (auto PlayerState = Cast<APlayerState>(Actor))
        {
            if (auto FortPC = Cast<AFortPlayerController>(PlayerState->GetOwner()))
                return FortPC;
        }

        return Cast<AFortPlayerController>(Actor->GetOwner());
    }

    static auto GetFortPlayerControllerFromActor = Anchor::Function<AFortPlayerController* (*)(AActor*)>(TEXT("UFortKismetLibrary::GetFortPlayerControllerFromActor"))
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:GetFortPlayerControllerFromActor"))
        .Get();

    return GetFortPlayerControllerFromActor(Actor);
}

EFortTeamAffiliation UFortKismetLibrary::GetTeamAffiliation(const AActor* ActorA, const AActor* ActorB)
{
    static auto GetTeamAffiliation = Anchor::Function<EFortTeamAffiliation* (*)(EFortTeamAffiliation*, const AActor*, const AActor*)>(TEXT("UFortKismetLibrary::GetTeamAffiliation"))
        .Pattern("48 89 5C 24 08 48 89 6C 24 18 48 89 74 24 20 57 41 56 41 57 48 83 EC 20 45 33 FF 48 8D 1D ? ? ? ? 44 38 3D ? ? ? ? 4D 8B F0 48 8B F2 48 8B F9 49 0F 45 DF")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:GetTeamAffiliation"))
        .Get();

    EFortTeamAffiliation Affiliation;

    return *GetTeamAffiliation(&Affiliation, ActorA, ActorB);
}

float UFortKismetLibrary::GetServerWorldTimeSeconds(const UObject* WorldContextObject)
{
    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GetServerWorldTimeSeconds"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]; test rax, rax; jnz 0x*")
        .Get();

    if (bInlined)
    {
        auto World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
        auto GameState = World ? World->GetGameState() : nullptr;

        return GameState ? GameState->GetServerWorldTimeSeconds() : 0.0f;
    }

    static auto GetServerWorldTimeSeconds = Anchor::Function<float (*)(const UObject*)>(TEXT("UFortKismetLibrary::GetServerWorldTimeSeconds"))
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:GetServerWorldTimeSeconds"))
        .Get();

    return GetServerWorldTimeSeconds(WorldContextObject);
}

void UFortKismetLibrary::BroadcastAbilityImpactAtLocation(UObject* WorldContextObject, USoundBase* InSound, UObject* Instigator, const FVector& Position, float Radius, FName Tag, const bool bSubtractLocalNoise)
{
    static auto BroadcastAbilityImpactAtLocation = Anchor::Function<void (*)(UObject*, USoundBase*, UObject*, const TGameValue<FVector>&, float, FName, bool)>(TEXT("UFortKismetLibrary::BroadcastAbilityImpactAtLocation"))
        .Pattern("48 89 5C 24 18 48 89 6C 24 20 56 41 54 41 57 48 83 EC 70 0F 29 74 24 60 49 8B E9 F3 0F 10 B4 24 B0 00 00 00 49 8B F0 0F 2F 35")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:BroadcastAbilityImpactAtLocation"))
        .Get();

    BroadcastAbilityImpactAtLocation(WorldContextObject, InSound, Instigator, Position, Radius, Tag, bSubtractLocalNoise);
}

void UFortKismetLibrary::BroadcastSoundAtLocation(UObject* WorldContextObject, USoundBase* InSound, const FVector& Location, float VolumeMultiplier, float PitchMultiplier)
{
    static auto BroadcastSoundAtLocation = Anchor::Function<void (*)(UObject*, USoundBase*, const TGameValue<FVector>&, float, float)>(TEXT("UFortKismetLibrary::BroadcastSoundAtLocation"))
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:BroadcastSoundAtLocation"))
        .Get();

    BroadcastSoundAtLocation(WorldContextObject, InSound, Location, VolumeMultiplier, PitchMultiplier);
}

bool UFortKismetLibrary::PickLootDrops(TArray<FFortItemEntry>* OutLootToDrop, FName TierGroupName, int32 WorldLevel, int32 ForcedLootTier)
{
    DETOUR(UFortKismetLibrary, PickLootDrops, Anchor::Hook(((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops")))->FindPropertyByName(FName(TEXT("WorldContextObject"))) ? (void*)+[](UObject* WorldContextObject, TArray<FFortItemEntry>* OutLootToDrop, FName TierGroupName, int32 WorldLevel, int32 ForcedLootTier)
        {
            return UFortKismetLibrary::PickLootDrops(OutLootToDrop, TierGroupName, WorldLevel, ForcedLootTier);
        } : (void*)&UFortKismetLibrary::PickLootDrops)
        .If(!DETOUR_ORIGINAL(UFortKismetLibrary, execPickLootDrops))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("call 0x*; lea rcx, [rsp+0x20]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("mov [*+0x20], *; call 0x*")
        .Find("call 0x*")
        .AtCall());

    FName LootTierKey(NAME_None);
    int32 LootTier = -1;

    if (!UFortLootTier::ChooseUnquotaedLootTierKey(LootTierKey, LootTier, TierGroupName, WorldLevel, FGameplayTagContainer(), ForcedLootTier))
        return false;

    return UFortLootPackage::PickLootDrops(*OutLootToDrop, WorldLevel, LootTierKey, FGameplayTagContainer(), false, false);
}

FActiveGameplayEffectHandle UFortKismetLibrary::ApplyGlobalEnvironmentGameplayEffectToActor(AActor* EffectTargetActor, TSubclassOf<UGameplayEffect> GameplayEffect, int32 GameplayEffectLevel, const FGameplayTagContainer& AdditionalContextTags)
{
    static auto ApplyGlobalEnvironmentGameplayEffectToActorByRef = Anchor::Optional<FActiveGameplayEffectHandle* (*)(FActiveGameplayEffectHandle*, AActor*, const TSubclassOf<UGameplayEffect>*, int32, const FGameplayTagContainer&)>(TEXT("UFortKismetLibrary::ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Pattern("83 09 FF 45 8B ? ? 8B ? 24 80 00 00 00 ? 8B ? C6 41 04 00")
        .Start()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("mov r9d, *; mov rdx, *; lea r8, [rsp+0x*]; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("lea r8, [rsp+0x*]; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("lea r8, [rsp+0x*]; mov rdx, *; mov r9d, *; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("mov r9d, *; mov rdx, *; lea r8, [rbp-0x*]; lea rcx, *; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("lea r8, [rsp+0x*]; mov [rsp+0x20], *; mov r9d, *; lea rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("lea r8, [rsp+0x*]; mov rdx, *; mov r9d, *; lea rcx, *; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("lea r8, [rbp-0x*]; *; *; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("mov r9d, *; mov rdx, *; lea rcx, *; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("lea r8, [rbp-0x*]; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("lea r8, [rsp+0x*]; mov rdx, *; mov r9d, *; mov [rsp+0x20], *; lea rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("mov rdx, *; mov [rsp+0x20], *; lea r8, [rsp+0x*]; mov r9d, *; lea rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("lea r8, [rsp+0x*]; mov [r8], *; mov rdx, *; mov [rsp+0x20], *; lea *, [rsp+0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("mov r9d, *; lea r8, [rsp+0x*]; lea rcx, *; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("lea r8, [rbp-0x*]; mov r9d, *; mov [rsp+0x20], *; lea rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    FActiveGameplayEffectHandle ActiveGameplayEffectHandle;

    if (ApplyGlobalEnvironmentGameplayEffectToActorByRef)
        return *ApplyGlobalEnvironmentGameplayEffectToActorByRef(&ActiveGameplayEffectHandle, EffectTargetActor, &GameplayEffect, GameplayEffectLevel, AdditionalContextTags);

    static auto ApplyGlobalEnvironmentGameplayEffectToActor = Anchor::Function<FActiveGameplayEffectHandle* (*)(FActiveGameplayEffectHandle*, AActor*, UClass*, int32, const FGameplayTagContainer&)>(TEXT("UFortKismetLibrary::ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("mov [rsp+0x20], rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("48 89 5C 24 10 48 89 6C 24 18 48 89 74 24 20 57 41 56 41 57 48 83 EC 30 83 09 FF 45 8B F9 48 8B 6C 24 70 49 8B D8 C6 41 04 00 48 8B F2 48 8B F9 48 85 D2 74 ? 48 8B CA E8")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:ApplyGlobalEnvironmentGameplayEffectToActor"))
        .Find("mov r8, [rsp+0x*]; mov rdx, [rsp+0x*]; mov [rsp+0x20], *; lea *, [rsp+0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    ApplyGlobalEnvironmentGameplayEffectToActor(&ActiveGameplayEffectHandle, EffectTargetActor, GameplayEffect, GameplayEffectLevel, AdditionalContextTags);

    return ActiveGameplayEffectHandle;
}

AFortPickup* UFortKismetLibrary::K2_SpawnPickupInWorld(UObject* WorldContextObject, UFortWorldItemDefinition* ItemDefinition, int32 NumberToSpawn, const TGameValue<FVector>& GamePosition, const TGameValue<FVector>& GameDirection, int32 OverrideMaxStackCount, bool bToss)
{
    DETOUR(UFortKismetLibrary, K2_SpawnPickupInWorld, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(UFortKismetLibrary, execK2_SpawnPickupInWorld))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("call 0x*; mov rbx, [rsp+*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("mov [*+0x20], *; movsd [*], xmm*; call 0x*")
        .Find("call 0x*")
        .AtCall(), Anchor::Hook()
        .String("Event.Athena.Crafting.CraftingCancelled")
        .Find("lea rcx, [0x*]")
        .Target()
        .Reference("mov r8d, [*]")
        .Start()
        .Find("mov r8b, 0x7")
        .Last("call 0x*")
        .Target()
        .Find("mov rdi, rdx; mov rsi, rcx; call 0x*")
        .Call()
        .Find("mov dword ptr [rsp+0x*], 0xffffffff; mov dword ptr [rsp+0x*], 0x0")
        .Find("call 0x*")
        .IsTarget("xor eax, eax; ret")
        .Optional()
        .AtCall(), Anchor::Hook()
        .String("Event.Athena.Crafting.CraftingCancelled")
        .Find("lea rcx, [0x*]")
        .Target()
        .Reference("mov r8d, [*]")
        .Start()
        .Find("mov r8b, 0x7")
        .Last("call 0x*")
        .Target()
        .Find("mov rdi, rdx; mov rsi, rcx; call 0x*")
        .Call(2)
        .Find("mov dword ptr [rsp+0x*], 0xffffffff; mov dword ptr [rsp+0x*], 0x0")
        .Find("call 0x*")
        .IsTarget("xor eax, eax; ret")
        .Optional()
        .AtCall());

    return K2_SpawnPickupInWorldWithClass(WorldContextObject, ItemDefinition, AFortPickupAthena::StaticClass(), NumberToSpawn, GamePosition, GameDirection, OverrideMaxStackCount, bToss);
}

AFortPickup* UFortKismetLibrary::K2_SpawnPickupInWorldWithClass(UObject* WorldContextObject, UFortWorldItemDefinition* ItemDefinition, TSubclassOf<AFortPickup> PickupClass, int32 NumberToSpawn, const TGameValue<FVector>& GamePosition, const TGameValue<FVector>& GameDirection, int32 OverrideMaxStackCount, bool bToss)
{
    DETOUR(UFortKismetLibrary, K2_SpawnPickupInWorldWithClass, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(UFortKismetLibrary, execK2_SpawnPickupInWorldWithClass))
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("mov [*+0x20], *; movsd [*], xmm*; call 0x*")
        .Find("call 0x*")
        .AtCall());

    static auto bHasToss = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld")))->FindPropertyByName(FName(TEXT("bToss"))) != nullptr;

    const FVector Position = GamePosition.Get();
    auto World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;

    if (!World || !ItemDefinition || NumberToSpawn <= 0)
        return nullptr;

    FFortItemEntry ItemEntry(ItemDefinition, NumberToSpawn, ItemDefinition->GetMinLevel());

    static auto WeaponMelee = (EFortItemType)StaticEnum<EFortItemType>()->GetValueByName(FName(TEXT("EFortItemType::WeaponMelee")));
    static auto WeaponRanged = (EFortItemType)StaticEnum<EFortItemType>()->GetValueByName(FName(TEXT("EFortItemType::WeaponRanged")));

    if (ItemDefinition->GetItemType() == WeaponMelee || ItemDefinition->GetItemType() == WeaponRanged)
    {
        ItemEntry.SetDurability(ItemDefinition->GetMaxDurability(ItemEntry.GetLevel()));
        ItemEntry.SetStateValue(EFortItemEntryState::DurabilityInitialized, 1);
    }

    if (auto WeaponItemDefinition = Cast<UFortWeaponItemDefinition>(ItemDefinition))
    {
        if (auto WeaponStats = WeaponItemDefinition->GetWeaponStats<FFortBaseWeaponStats>())
            ItemEntry.SetLoadedAmmo(WeaponItemDefinition->GetBaseClipSizeWithMods(nullptr, &ItemEntry, WeaponStats, ItemEntry.GetLevel()));
    }

    auto Pickup = AFortPickup::CreateFromData(World, ItemEntry, Position, FRotator{ 0.0f, 0.0f, 0.0f }, nullptr, PickupClass);

    if (Pickup && (bToss || !bHasToss))
        Pickup->TossPickup(Position, nullptr, OverrideMaxStackCount, true);

    return Pickup;
}

TArray<AFortPickup*> UFortKismetLibrary::K2_SpawnPickupInWorldWithLootTier(UObject* WorldContextObject, FName LootTierName, const TGameValue<FVector>& GamePosition, int32 OverrideMaxStackCount, bool bToss, EFortPickupSourceTypeFlag SourceType, EFortPickupSpawnSource Source)
{
    DETOUR(UFortKismetLibrary, K2_SpawnPickupInWorldWithLootTier, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .IsTarget("xor eax, eax; mov [rcx], rax; mov [rcx+0x8], rax; mov rax, rcx; ret")
        .Optional()
        .AtCall());

    const FVector Position = GamePosition.Get();
    TArray<AFortPickup*> Pickups;
    TArray<FFortItemEntry> LootToDrop;
    auto World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;

    if (!World || !PickLootDrops(&LootToDrop, LootTierName, -1, -1))
        return Pickups;

    for (auto& ItemEntry : LootToDrop)
    {
        if (!Cast<UFortWorldItemDefinition>(ItemEntry.GetItemDefinition()))
            continue;

        ItemEntry.GiveFullAmmo(WorldContextObject);

        auto Pickup = AFortPickup::CreateFromData(World, ItemEntry, Position, FRotator{ 0.0f, 0.0f, 0.0f }, nullptr, AFortPickupAthena::StaticClass(), nullptr, SourceType);

        if (!Pickup)
            continue;

        if (bToss)
            Pickup->TossPickup(Position, nullptr, OverrideMaxStackCount, true, true, SourceType, Source);

        Pickups.Add(Pickup);
    }

    return Pickups;
}

FSpawnItemVariantParams::FSpawnItemVariantParams()
{
    FMemory::Memzero(this, sizeof(FSpawnItemVariantParams));

    StaticStruct()->InitializeStruct(this);
}

FSpawnItemVariantParams::~FSpawnItemVariantParams()
{
    StaticStruct()->DestroyStruct(this);
}

UScriptStruct* FSpawnItemVariantParams::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.SpawnItemVariantParams"));

    return Struct;
}

UFortWorldItemDefinition* FSpawnItemVariantParams::GetWorldItemDefinition() const
{
    static auto WorldItemDefinition = StaticStruct()->FindPropertyByName(FName(TEXT("WorldItemDefinition")));

    return *WorldItemDefinition->ContainerPtrToValuePtr<UFortWorldItemDefinition*>(this);
}

int32 FSpawnItemVariantParams::GetNumberToSpawn() const
{
    static auto NumberToSpawn = StaticStruct()->FindPropertyByName(FName(TEXT("NumberToSpawn")));

    return *NumberToSpawn->ContainerPtrToValuePtr<int32>(this);
}

FVector FSpawnItemVariantParams::GetPosition() const
{
    static auto Position = StaticStruct()->FindPropertyByName(FName(TEXT("Position")));

    return Position->GetPropertyValue_InContainer<FVector>(this);
}

FVector FSpawnItemVariantParams::GetDirection() const
{
    static auto Direction = StaticStruct()->FindPropertyByName(FName(TEXT("Direction")));

    return Direction->GetPropertyValue_InContainer<FVector>(this);
}

int32 FSpawnItemVariantParams::GetOverrideMaxStackCount() const
{
    static auto OverrideMaxStackCount = StaticStruct()->FindPropertyByName(FName(TEXT("OverrideMaxStackCount")));

    return *OverrideMaxStackCount->ContainerPtrToValuePtr<int32>(this);
}

bool FSpawnItemVariantParams::GetToss() const
{
    static auto bToss = StaticStruct()->FindPropertyByName(FName(TEXT("bToss")));

    return *bToss->ContainerPtrToValuePtr<bool>(this);
}

bool FSpawnItemVariantParams::GetRandomRotation() const
{
    static auto bRandomRotation = StaticStruct()->FindPropertyByName(FName(TEXT("bRandomRotation")));

    return *bRandomRotation->ContainerPtrToValuePtr<bool>(this);
}

bool FSpawnItemVariantParams::GetBlockedFromAutoPickup() const
{
    static auto bBlockedFromAutoPickup = StaticStruct()->FindPropertyByName(FName(TEXT("bBlockedFromAutoPickup")));

    return *bBlockedFromAutoPickup->ContainerPtrToValuePtr<bool>(this);
}

int32 FSpawnItemVariantParams::GetPickupInstigatorHandle() const
{
    static auto PickupInstigatorHandle = StaticStruct()->FindPropertyByName(FName(TEXT("PickupInstigatorHandle")));

    return *PickupInstigatorHandle->ContainerPtrToValuePtr<int32>(this);
}

EFortPickupSourceTypeFlag FSpawnItemVariantParams::GetSourceType() const
{
    static auto SourceType = StaticStruct()->FindPropertyByName(FName(TEXT("SourceType")));

    return *SourceType->ContainerPtrToValuePtr<EFortPickupSourceTypeFlag>(this);
}

EFortPickupSpawnSource FSpawnItemVariantParams::GetSource() const
{
    static auto Source = StaticStruct()->FindPropertyByName(FName(TEXT("Source")));

    return *Source->ContainerPtrToValuePtr<EFortPickupSpawnSource>(this);
}

AFortPlayerController* FSpawnItemVariantParams::GetOptionalOwnerPC() const
{
    static auto OptionalOwnerPC = StaticStruct()->FindPropertyByName(FName(TEXT("OptionalOwnerPC")));

    return *OptionalOwnerPC->ContainerPtrToValuePtr<AFortPlayerController*>(this);
}

bool FSpawnItemVariantParams::GetPickupOnlyRelevantToOwner() const
{
    static auto bPickupOnlyRelevantToOwner = StaticStruct()->FindPropertyByName(FName(TEXT("bPickupOnlyRelevantToOwner")));

    return *bPickupOnlyRelevantToOwner->ContainerPtrToValuePtr<bool>(this);
}

AFortPickup* UFortKismetLibrary::SpawnItemVariantPickupInWorld(UObject* WorldContextObject, UFortWorldItemDefinition* WorldItemDefinition, int32 NumberToSpawn, const FVector& Position, const FVector& Direction, int32 OverrideMaxStackCount, bool bToss, bool bRandomRotation, bool bBlockedFromAutoPickup, int32 PickupInstigatorHandle, EFortPickupSourceTypeFlag SourceType, EFortPickupSpawnSource Source, AFortPlayerController* OptionalOwnerPC, bool bPickupOnlyRelevantToOwner)
{
    auto World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;

    if (!World || !WorldItemDefinition)
        return nullptr;

    FFortItemEntry ItemEntry(WorldItemDefinition, NumberToSpawn, 0);

    ItemEntry.GiveFullAmmo(WorldContextObject);

    auto Pickup = AFortPickup::CreateFromData(World, ItemEntry, Position, Direction.ToOrientationRotator(), OptionalOwnerPC, nullptr, nullptr, SourceType, bRandomRotation, bPickupOnlyRelevantToOwner, Source);

    if (Pickup)
        Pickup->TossPickup(Position, nullptr, OverrideMaxStackCount, bToss, false, SourceType, Source);

    return Pickup;
}

void UFortKismetLibrary::execSpawnItemVariantPickupInWorld(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execSpawnItemVariantPickupInWorld, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Find("movsd [*], xmm0; call 0x*")
        .Find("call 0x*")
        .IsTarget("xor eax, eax; ret")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Find("movsd [*], xmm0; call 0x*")
        .Find("call 0x*")
        .IsTarget("push rbx; sub rsp, 0x20; mov rcx, [rdx+0x18]; mov rbx, rdx; test rcx, rcx; jz 0x*; call 0x*; mov rcx, [rbx+0x8]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Has("jz 0x*; call 0x*; and qword ptr [*], 0x0; mov rcx, [rbp-0x*]; test rcx, rcx")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Has("jz 0x*; call 0x*; and qword ptr [*], 0x0; mov rcx, [rsp+0x*]; test rcx, rcx")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Has("jz 0x*; call 0x*; and qword ptr [*], 0x0; lea rcx, [rsp+0x*]; call 0x*; lea r11, [rsp+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Has("movups [rbp-0x18], xmm0; test rbx, rbx; jz 0x*; mov rdi, [0x*]; test rdi, rdi; jnz 0x*; mov rcx, rbx; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Has("movups [rbp-0x18], xmm0; movsd [rbp-0x8], xmm1; call 0x*; lea rcx, [rbp-0x*]; call 0x*; and qword ptr [*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Has("setnz *; add [*+0x20], *; call 0x*; lea rcx, [rax+0x8]; call 0x*; and qword ptr [*], 0x0; lea rcx, [rsp+0x*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Has("call 0x*; lea rcx, [rax+0x8]; call 0x*; and qword ptr [*], 0x0; lea rcx, [rsp+0x*]; call 0x*; lea r11, [rsp+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Has("xor ebp, ebp")
        .Find("setnz *; *; add r*, r*")
        .Find("lea rcx, [rsp+0x*]; mov [rsi], rbp; call 0x*; add rsp, 0x*; pop rsi; pop rbp; pop rbx; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Has("call 0x*; lea rcx, [rax+0x8]; call 0x*; lea rcx, [rsp+0x*]; and qword ptr [*], 0x0; call 0x*; lea r11, [rsp+0x*]")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GetPickupTossFromContainerVerticalRangeDegrees")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld")));

    static auto Params = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:SpawnItemVariantPickupInWorld")))->FindPropertyByName(FName(TEXT("Params")));

    UObject* WorldContextObject = nullptr;

    Stack.StepCompiledIn(&WorldContextObject);

    if (Params)
    {
        FSpawnItemVariantParams SpawnParams;

        Stack.StepCompiledIn(&SpawnParams);
        Stack.Code += !!Stack.Code;

        *(AFortPickup**)Z_Param__Result = SpawnItemVariantPickupInWorld(WorldContextObject, SpawnParams.GetWorldItemDefinition(), SpawnParams.GetNumberToSpawn(), SpawnParams.GetPosition(), SpawnParams.GetDirection(), SpawnParams.GetOverrideMaxStackCount(), SpawnParams.GetToss(), SpawnParams.GetRandomRotation(), SpawnParams.GetBlockedFromAutoPickup(), SpawnParams.GetPickupInstigatorHandle(), SpawnParams.GetSourceType(), SpawnParams.GetSource(), SpawnParams.GetOptionalOwnerPC(), SpawnParams.GetPickupOnlyRelevantToOwner());

        return;
    }

    UFortWorldItemDefinition* WorldItemDefinition = nullptr;
    int32 NumberToSpawn = 0;
    TGameValue<FVector> Position;
    TGameValue<FVector> Direction;
    int32 OverrideMaxStackCount = 0;
    uint32 bToss = 0;
    uint32 bRandomRotation = 0;
    uint32 bBlockedFromAutoPickup = 0;
    int32 PickupInstigatorHandle = 0;
    EFortPickupSourceTypeFlag SourceType = EFortPickupSourceTypeFlag::Other;
    EFortPickupSpawnSource Source = EFortPickupSpawnSource::Unset;
    AFortPlayerController* OptionalOwnerPC = nullptr;
    uint32 bPickupOnlyRelevantToOwner = 0;

    Stack.StepCompiledIn(&WorldItemDefinition);
    Stack.StepCompiledIn(&NumberToSpawn);
    Stack.StepCompiledIn(&Position);
    Stack.StepCompiledIn(&Direction);
    Stack.StepCompiledIn(&OverrideMaxStackCount);
    Stack.StepCompiledIn(&bToss);
    Stack.StepCompiledIn(&bRandomRotation);
    Stack.StepCompiledIn(&bBlockedFromAutoPickup);
    Stack.StepCompiledIn(&PickupInstigatorHandle);
    Stack.StepCompiledIn(&SourceType);
    Stack.StepCompiledIn(&Source);
    Stack.StepCompiledIn(&OptionalOwnerPC);
    Stack.StepCompiledIn(&bPickupOnlyRelevantToOwner);
    Stack.Code += !!Stack.Code;

    *(AFortPickup**)Z_Param__Result = SpawnItemVariantPickupInWorld(WorldContextObject, WorldItemDefinition, NumberToSpawn, Position.Get(), Direction.Get(), OverrideMaxStackCount, !!bToss, !!bRandomRotation, !!bBlockedFromAutoPickup, PickupInstigatorHandle, SourceType, Source, OptionalOwnerPC, !!bPickupOnlyRelevantToOwner);
}

void UFortKismetLibrary::CreateTossAmmoPickupForWeaponItemDefinitionAtLocation(UObject* WorldContextObject, const UFortWeaponItemDefinition* WeaponItemDefinition, const FGameplayTagContainer& SourceTags, const FVector& Location, const EFortPickupSourceTypeFlag SourceTypeFlag, const EFortPickupSpawnSource SpawnSource)
{
    static auto GenerateAmmoPickupForWeaponItemDefinitionToPosition = Anchor::Optional<AFortPickup* (*)(UObject*, UWorld*, const UFortWeaponItemDefinition*, const FGameplayTagContainer&, const TGameValue<FVector>&, EFortPickupSourceTypeFlag, EFortPickupSpawnSource)>(TEXT("UFortWeaponPickupSpawnAmmoData::GenerateAmmoPickupForWeaponItemDefinitionToPosition"))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CreateTossAmmoPickupForWeaponItemDefinitionAtLocation"))
        .Find("mov rdx, r15; mov [rsp+0x20], *; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CreateTossAmmoPickupForWeaponItemDefinitionAtLocation"))
        .Find("mov rdx, r*; mov [rsp+0x20], *; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CreateTossAmmoPickupForWeaponItemDefinitionAtLocation"))
        .Find("mov rdx, r*; mov rcx, r*; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CreateTossAmmoPickupForWeaponItemDefinitionAtLocation"))
        .Find("mov rdx, r*; mov [rsp+0x28], *; mov rcx, rax; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CreateTossAmmoPickupForWeaponItemDefinitionAtLocation"))
        .Find("mov rcx, rax; mov rdx, r*; mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CreateTossAmmoPickupForWeaponItemDefinitionAtLocation")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff").Get())
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CreateTossAmmoPickupForWeaponItemDefinitionAtLocation"))
        .Find("mov [rsp+0x30], *")
        .Find("call 0x*")
        .Target()
        .Get();

    if (GenerateAmmoPickupForWeaponItemDefinitionToPosition)
    {
        auto World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
        auto GameDataBR = World && WeaponItemDefinition ? UGameDataBR::Get() : nullptr;

        if (auto FortWeaponPickupSpawnAmmoData = GameDataBR ? GameDataBR->GetFortWeaponPickupSpawnAmmoData() : nullptr)
            GenerateAmmoPickupForWeaponItemDefinitionToPosition(FortWeaponPickupSpawnAmmoData, World, WeaponItemDefinition, SourceTags, Location, SourceTypeFlag, SpawnSource);

        return;
    }

    static auto CreateTossAmmoPickupForWeaponItemDefinitionAtLocation = Anchor::Function<void (*)(UObject*, const UFortWeaponItemDefinition*, const FGameplayTagContainer&, const TGameValue<FVector>&, EFortPickupSourceTypeFlag, EFortPickupSpawnSource)>(TEXT("UFortKismetLibrary::CreateTossAmmoPickupForWeaponItemDefinitionAtLocation"))
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:CreateTossAmmoPickupForWeaponItemDefinitionAtLocation"))
        .Get();

    CreateTossAmmoPickupForWeaponItemDefinitionAtLocation(WorldContextObject, WeaponItemDefinition, SourceTags, Location, SourceTypeFlag, SpawnSource);
}

bool UFortKismetLibrary::AreAthenaVehiclesEnabled()
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:AreAthenaVehiclesEnabled")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:AreAthenaVehiclesEnabled"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:AreAthenaVehiclesEnabled"))
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; call 0x*; cmp byte ptr [rax+0x*], 0x0; jz 0x*; call 0x*; cmp byte ptr [rax+0x*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:AreAthenaVehiclesEnabled"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *; call 0x*; cmp byte ptr [rax+0x*], *; jnz 0x*; call 0x*; mov al, [rax+0x*]")
        .Get();

    if (!bInlined)
    {
        static auto AreAthenaVehiclesEnabled = Anchor::Function<bool (*)()>(TEXT("UFortKismetLibrary::AreAthenaVehiclesEnabled"))
            .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:AreAthenaVehiclesEnabled"))
            .Get();

        return AreAthenaVehiclesEnabled();
    }

    auto Globals = UFortGlobals::Get();

    if (!Globals)
        return false;

    static auto bAthenaSimVehicles = (UBoolProperty*)Globals->GetClass()->FindPropertyByName(FName(TEXT("bAthenaSimVehicles")));
    static auto bAthenaUsesSimCollision = (UBoolProperty*)Globals->GetClass()->FindPropertyByName(FName(TEXT("bAthenaUsesSimCollision")));

    return bAthenaSimVehicles && bAthenaUsesSimCollision && bAthenaSimVehicles->GetPropertyValue_InContainer(Globals) && bAthenaUsesSimCollision->GetPropertyValue_InContainer(Globals);
}

bool UFortKismetLibrary::UpgradeAllWeaponsVerticalToRarity(AFortPlayerController* PlayerController, EFortRarity NewRarity)
{
    auto WorldInventory = PlayerController ? PlayerController->GetWorldInventory() : nullptr;

    if (!WorldInventory)
        return false;

    auto WeaponUpgradeActor = ABuildingItemWeaponUpgradeActor::StaticClass()->GetDefaultObject<ABuildingItemWeaponUpgradeActor>();
    TArray<TPair<UFortWeaponItemDefinition*, UFortWeaponItemDefinition*>> Upgrades;

    for (auto& ItemEntry : WorldInventory->GetInventory().GetReplicatedEntries())
    {
        auto WeaponDefinition = Cast<UFortWeaponItemDefinition>(ItemEntry.GetItemDefinition());
        auto UpgradedWeaponDefinition = WeaponDefinition;

        while (UpgradedWeaponDefinition)
        {
            auto ItemRow = WeaponUpgradeActor->GetItemRow(UpgradedWeaponDefinition, EFortWeaponUpgradeDirection::Vertical);
            auto NextWeaponDefinition = ItemRow ? ItemRow->GetUpgradedWeaponDef() : nullptr;

            if (!NextWeaponDefinition || NextWeaponDefinition->GetRarity() > NewRarity)
                break;

            UpgradedWeaponDefinition = NextWeaponDefinition;
        }

        if (UpgradedWeaponDefinition != WeaponDefinition)
            Upgrades.Add({ WeaponDefinition, UpgradedWeaponDefinition });
    }

    for (auto& Upgrade : Upgrades)
    {
        K2_RemoveItemFromPlayer(PlayerController, Upgrade.Key, 1, false);
        WeaponUpgradeActor->GrantOutput(PlayerController, Upgrade.Value);
    }

    return Upgrades.Num() > 0;
}

void UFortKismetLibrary::execUpgradeAllWeaponsVerticalToRarity(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execUpgradeAllWeaponsVerticalToRarity, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:UpgradeAllWeaponsVerticalToRarity"))
        .Is("xor al, al; ret")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortKismetLibrary:UpgradeAllWeaponsVerticalToRarity"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:UpgradeAllWeaponsVerticalToRarity")));

    static auto Function = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:UpgradeAllWeaponsVerticalToRarity"));
    static auto bHasThrottle = Function->FindPropertyByName(FName(TEXT("bThrottle"))) != nullptr;

    AFortPlayerController* PlayerController = nullptr;
    EFortRarity NewRarity = {};
    uint32 bThrottle = 0;

    Stack.StepCompiledIn(&PlayerController);
    Stack.StepCompiledIn(&NewRarity);

    if (bHasThrottle)
        Stack.StepCompiledIn(&bThrottle);

    Stack.Code += !!Stack.Code;

    *(bool*)Z_Param__Result = UpgradeAllWeaponsVerticalToRarity(PlayerController, NewRarity);
}

void UFortKismetLibrary::GetCalendarEventInformation(UObject* WorldContextObject, const FString& EventName, bool& bIsEventActive, FTimespan& TimeSinceBegin, FTimespan& TimeUntilEnd, float& TimespanRatio)
{
    static auto GetCalendarEventInformation = Anchor::Function<void (*)(UObject*, const FString&, bool&, FTimespan&, FTimespan&, float&)>(TEXT("UFortKismetLibrary::GetCalendarEventInformation"))
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:GetCalendarEventInformation"))
        .Get();

    GetCalendarEventInformation(WorldContextObject, EventName, bIsEventActive, TimeSinceBegin, TimeUntilEnd, TimespanRatio);
}

void UFortKismetLibrary::SetExtendedSafeZoneInfo(const AActor* ControllerOrPawn, bool bEnable)
{
    auto Pawn = Cast<AFortPawn>(ControllerOrPawn);

    if (auto PlayerController = Cast<AFortPlayerController>(Pawn ? (const AActor*)Pawn->GetController() : ControllerOrPawn))
        AFortSafeZoneIndicatorFuture::SetWhitelistedPlayer(PlayerController, bEnable);
}

void UFortKismetLibrary::execSetExtendedSafeZoneInfo(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execSetExtendedSafeZoneInfo, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:SetExtendedSafeZoneInfo"))
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortKismetLibrary:SetExtendedSafeZoneInfo"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:SetExtendedSafeZoneInfo")));

    AActor* ControllerOrPawn = nullptr;
    uint32 bEnable = 0;

    Stack.StepCompiledIn(&ControllerOrPawn);
    Stack.StepCompiledIn(&bEnable);
    Stack.Code += !!Stack.Code;

    SetExtendedSafeZoneInfo(ControllerOrPawn, !!bEnable);
}

AFortAIDirector* UFortKismetLibrary::GetAIDirector(const UObject* WorldContextObject)
{
    auto World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
    auto GameMode = World ? Cast<AFortGameModeZone>(World->GetAuthGameMode()) : nullptr;

    return GameMode ? GameMode->GetAIDirector() : nullptr;
}

void UFortKismetLibrary::execGetAIDirector(FFrame& Stack, void* const Z_Param__Result)
{
    UObject* WorldContextObject = nullptr;

    Stack.StepCompiledIn(&WorldContextObject);
    Stack.Code += !!Stack.Code;

    *(AFortAIDirector**)Z_Param__Result = GetAIDirector(WorldContextObject);
}

void UFortKismetLibrary::execK2_RemoveItemFromPlayer(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execK2_RemoveItemFromPlayer, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("setnz *; add [*+0x20], *; and dword ptr [*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("setnz *; add [*+0x20], *; cmp [rbp+0x*], rsi; jz *; call 0x*; mov rbx, [rsp+0x*]; mov [rdi], esi; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("setnz *; add [*+0x20], *; cmp [rbp+0x*], r15; jz *; call 0x*; mov rbx, [rsp+0x*]; mov [r14], r15d; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("setnz *; add [*+0x20], *; cmp qword ptr [rbp+0x*], 0x0; jz *; call 0x*; and dword ptr [rdi], 0x0; mov rbx, [rsp+0x*]; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("setnz *; add [*+0x20], *; cmp qword ptr [rbp+0x*], 0x0; jz *; call 0x*; and dword ptr [rsi], 0x0; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("xor r13d, r13d")
        .Find("setnz *; add [*+0x20], *; cmp [rbp+0x*], r13; jz *; call 0x*; mov rbx, [rsp+0x*]; mov [r12], r13d; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("xor ebp, ebp")
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; cmp [rsp+0x*], rbp; jz *; call 0x*; mov [rsi], ebp; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("setnz *; add [*+0x20], *; movdqa [rbp-0x*], xmm0; call 0x*; mov rdx, rax; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Is("push rbx; sub rsp, 0x20; cmp qword ptr [rdx], 0x0; mov rbx, rdx; jz 0x*; call 0x*; mov rdx, rax; mov rcx, rbx; call 0x*; xor eax, eax; add rsp, 0x20; pop rbx; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("setnz *; add [*+0x20], *; movdqa [rbp-0x*], xmm0; call 0x*; mov rdx, rax; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Is("sub rsp, 0x28; cmp qword ptr [rdx], 0x0; jz 0x*; call 0x*; xor eax, eax; add rsp, 0x28; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("setnz *; add [*+0x20], *; movdqa [rbp-0x*], xmm0; call 0x*; mov [*], eax")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Is("sub rsp, 0x28; mov rcx, [rdx]; test rcx, rcx; jz 0x*; call 0x*; xor eax, eax; add rsp, 0x28; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("call 0x*; mov [rsi], r14d; add rsp, 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("call [rax+0x*]; mov ebx, eax; movaps xmm6, [rsp+0x*]; mov [r12], ebx")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("call 0x*; mov rbx, [rsp+0x*]; movaps xmm6, [rsp+0x*]; mov [r*], eax")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Find("call 0x*; movaps xmm6, [rsp+0x*]; mov [r*], eax")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GetPickupTossFromContainerVerticalRangeDegrees")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer")));

    static auto bHasItemVariantGuid = ((UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer")))->FindPropertyByName(FName(TEXT("ItemVariantGuid"))) != nullptr;
    static auto bHasSkipVerbRemoval = ((UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayer")))->FindPropertyByName(FName(TEXT("bSkipVerbRemoval"))) != nullptr;

    AController* PlayerController = nullptr;
    UFortWorldItemDefinition* ItemDefinition = nullptr;
    FGuid ItemVariantGuid;
    int32 AmountToRemove = 0;
    uint32 bForceRemoval = 0;
    uint32 bSkipVerbRemoval = 0;

    Stack.StepCompiledIn(&PlayerController);
    Stack.StepCompiledIn(&ItemDefinition);

    if (bHasItemVariantGuid)
        Stack.StepCompiledIn(&ItemVariantGuid);

    Stack.StepCompiledIn(&AmountToRemove);
    Stack.StepCompiledIn(&bForceRemoval);

    if (bHasSkipVerbRemoval)
        Stack.StepCompiledIn(&bSkipVerbRemoval);

    Stack.Code += !!Stack.Code;

    *(int32*)Z_Param__Result = K2_RemoveItemFromPlayer(Cast<AFortPlayerController>(PlayerController), ItemDefinition, AmountToRemove, !!bForceRemoval);
}

void UFortKismetLibrary::execK2_RemoveItemFromPlayerByGuid(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execK2_RemoveItemFromPlayerByGuid, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid"))
        .Find("setnz *; add [*+0x20], *; and dword ptr [*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid"))
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [rsi], r14d; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid"))
        .Find("xor r12d, r12d")
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [r15], r12d; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid"))
        .Find("xor r13d, r13d")
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [r12], r13d; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid"))
        .Find("xor ebp, ebp")
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov [rsi], ebp; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid"))
        .Find("call [rax+0x*]; mov ebx, eax; movaps xmm6, [rsp+0x*]; mov [r15], ebx")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GetPickupTossFromContainerVerticalRangeDegrees")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_RemoveItemFromPlayerByGuid")));

    AController* PlayerController = nullptr;
    FGuid ItemGuid;
    int32 AmountToRemove = 0;
    uint32 bForceRemoval = 0;

    Stack.StepCompiledIn(&PlayerController);
    Stack.StepCompiledIn(&ItemGuid);
    Stack.StepCompiledIn(&AmountToRemove);
    Stack.StepCompiledIn(&bForceRemoval);
    Stack.Code += !!Stack.Code;

    *(int32*)Z_Param__Result = K2_RemoveItemFromPlayerByGuid(Cast<AFortPlayerController>(PlayerController), ItemGuid, AmountToRemove, !!bForceRemoval);
}

void UFortKismetLibrary::execPickLootDrops(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execPickLootDrops, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; mov byte ptr [*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; mov [rdi], sil; call 0x*; mov rbx, [rsp+0x*]; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; mov [r14], r15b; call 0x*; mov rbx, [rsp+0x*]; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; mov [rdi], sil; call 0x*; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; mov rbx, [rbp-0x*]; mov [rdi], sil; mov edi, [rbp-0x*]; test edi, edi")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("xor r14d, r14d")
        .Find("setnz *; add [*+0x20], *; mov [rsi], r14b; call 0x*; mov rbx, [rsp+0x*]; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; call 0x*; mov [rsp+0x28], rax; call 0x*; mov rcx, [rbp-0x*]; mov [r14], al")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; call 0x*; mov [rsp+0x28], rax; call 0x*; mov rcx, [rbp-0x*]; mov [rdi], al")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; call 0x*; mov [rsp+0x28], rax; call 0x*; mov rcx, [rbp-0x*]; mov [rsi], al")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; call 0x*; mov [rsp+0x28], rax; call 0x*; lea rcx, [rbp-0x*]; mov [r15], al")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add [*+0x20], *; call 0x*; mov [rsp+0x28], rax; call 0x*; lea rcx, [rbp-0x*]; mov [r14], al")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov edi, [rsp+0x*]; mov rbx, [rsp+0x*]; mov byte ptr [*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("add [*+0x20], *; call 0x*; mov [rsp+0x28], rax; call 0x*; mov rbx, [rbp-0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Find("add [*+0x20], *; call 0x*; mov [rsp+0x28], rax; call 0x*; lea rdi, [0x*]; mov rbx, [rbp-0x*]")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GetPickupTossFromContainerVerticalRangeDegrees")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops")));

    static auto WorldContextObjectParam = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops")))->FindPropertyByName(FName(TEXT("WorldContextObject")));
    static auto OptionalLootTagsParam = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:PickLootDrops")))->FindPropertyByName(FName(TEXT("OptionalLootTags")));

    UObject* WorldContextObject = nullptr;
    TArray<FFortItemEntry> LootToDropTemp;
    FName TierGroupName = NAME_None;
    int32 WorldLevel = 0;
    int32 ForcedLootTier = 0;
    FGameplayTagContainer OptionalLootTagsTemp;

    if (WorldContextObjectParam)
        Stack.StepCompiledIn(&WorldContextObject);

    auto& OutLootToDrop = Stack.StepCompiledInRef<TArray<FFortItemEntry>>(&LootToDropTemp);
    Stack.StepCompiledIn(&TierGroupName);
    Stack.StepCompiledIn(&WorldLevel);
    Stack.StepCompiledIn(&ForcedLootTier);

    if (OptionalLootTagsParam)
        Stack.StepCompiledInRef<FGameplayTagContainer>(&OptionalLootTagsTemp);

    Stack.Code += !!Stack.Code;

    *(bool*)Z_Param__Result = PickLootDrops(&OutLootToDrop, TierGroupName, WorldLevel, ForcedLootTier);
}

void UFortKismetLibrary::execK2_SpawnPickupInWorld(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execK2_SpawnPickupInWorld, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("xor esi, esi")
        .Find("setnz *; add [*+0x20], *; mov [*], rsi")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("xor esi, esi")
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [rdi], rsi; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [r14], r15; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("xor r13d, r13d")
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [r12], r13; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("xor r14d, r14d")
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov rbx, [rsp+0x*]; mov [rsi], r14; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("xor r15d, r15d")
        .Find("setnz *; lea rcx, [rbp*]; add [*+0x20], *; call 0x*; mov rbx, [rsp+0x*]; mov [r14], r15; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("xor r14d, r14d")
        .Find("setnz *; lea rcx, [rbp*]; add [*+0x20], *; call 0x*; mov rbx, [rsp+0x*]; mov [rsi], r14; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("xor esi, esi")
        .Find("setnz *; lea rcx, [rbp*]; add [*+0x20], *; call 0x*; mov rbx, [rsp+0x*]; mov [rdi], rsi; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("xor r14d, r14d")
        .Find("setnz *; add [*+0x20], *; mov [rsi], r14; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Find("xor r14d, r14d")
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [rsi], r14; add rsp, *")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GetPickupTossFromContainerVerticalRangeDegrees")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld")));

    static auto OptionalOwnerInstigatorParam = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorld")))->FindPropertyByName(FName(TEXT("OptionalOwnerInstigator")));

    UObject* WorldContextObject = nullptr;
    UFortWorldItemDefinition* ItemDefinition = nullptr;
    int32 NumberToSpawn = 0;
    TGameValue<FVector> Position;
    TGameValue<FVector> Direction;
    int32 OverrideMaxStackCount = 0;
    uint32 bToss = 0;
    uint32 bRandomRotation = 0;
    uint32 bBlockedFromAutoPickup = 0;
    int32 PickupInstigatorHandle = 0;
    EFortPickupSourceTypeFlag SourceType = EFortPickupSourceTypeFlag::Other;
    EFortPickupSpawnSource Source = EFortPickupSpawnSource::Unset;
    AFortPlayerController* OptionalOwnerPC = nullptr;
    uint32 bPickupOnlyRelevantToOwner = 0;
    AActor* OptionalOwnerInstigator = nullptr;

    Stack.StepCompiledIn(&WorldContextObject);
    Stack.StepCompiledIn(&ItemDefinition);
    Stack.StepCompiledIn(&NumberToSpawn);
    Stack.StepCompiledIn(&Position);
    Stack.StepCompiledIn(&Direction);
    Stack.StepCompiledIn(&OverrideMaxStackCount);
    Stack.StepCompiledIn(&bToss);
    Stack.StepCompiledIn(&bRandomRotation);
    Stack.StepCompiledIn(&bBlockedFromAutoPickup);
    Stack.StepCompiledIn(&PickupInstigatorHandle);
    Stack.StepCompiledIn(&SourceType);
    Stack.StepCompiledIn(&Source);
    Stack.StepCompiledIn(&OptionalOwnerPC);
    Stack.StepCompiledIn(&bPickupOnlyRelevantToOwner);

    if (OptionalOwnerInstigatorParam)
        Stack.StepCompiledIn(&OptionalOwnerInstigator);

    Stack.Code += !!Stack.Code;

    *(AFortPickup**)Z_Param__Result = SpawnItemVariantPickupInWorld(WorldContextObject, ItemDefinition, NumberToSpawn, Position.Get(), Direction.Get(), OverrideMaxStackCount, !!bToss, !!bRandomRotation, !!bBlockedFromAutoPickup, PickupInstigatorHandle, SourceType, Source, OptionalOwnerPC, !!bPickupOnlyRelevantToOwner);
}

void UFortKismetLibrary::execK2_SpawnPickupInWorldWithLootTier(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execK2_SpawnPickupInWorldWithLootTier, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier")))
        .StubExec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Has("add [*+0x20], rax; lea rax, [rbp-0x*]; cmp *, rax; jz 0x*; mov rcx, [*]; test rcx, rcx; jz 0x*; call 0x*; and qword ptr [*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("setnz *; add [*+0x20], *; lea rax, [rbp-0x*]; cmp rdi, rax; jz *; mov rcx, [rdi]; test rcx, rcx; jz *; call 0x*; mov [rdi], rsi; mov [rdi+0x8], rsi; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("setnz *; add [*+0x20], *; lea rax, [rbp-0x*]; cmp rdi, rax; jz *; mov rcx, [rdi]; test rcx, rcx; jz *; call 0x*; mov [rdi], rsi; mov [rdi+0x8], rsi; mov rbx, [rsp+0x*]; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("setnz *; mov [rbp-0x*], *; add [*+0x20], *; mov rcx, rdi; call 0x*; mov rcx, [rbp-0x*]; test rcx, rcx; jz 0x*; call 0x*; mov rbx, [rsp+0x*]; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("setnz *; mov [rbp-0x*], *; add [*+0x20], *; mov rcx, rdi; call 0x*; mov rbx, [rbp-0x*]; test rbx, rbx; jz 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("setnz *; add [*+0x20], *; lea rax, [rbp-0x*]; cmp r14, rax; jz *; mov rcx, [r14]; test rcx, rcx; jz *; call 0x*; mov [r14], r15; mov [r14+0x8], r15; mov rbx, [rsp+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("setnz *; mov [rbp-0x*], *; add [*+0x20], *; mov rcx, rdi; call 0x*; mov rdx, [rbp-0x*]; test rdx, rdx; jz 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("setnz *; add [*+0x20], *; call 0x*; mov rdx, rax; mov rcx, *; call 0x*; lea rcx, [rbp-0x*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("setnz *; mov [rbp-0x*], *; add [*+0x20], *; mov rcx, *; call 0x*; mov rcx, [rbp-0x*]; test rcx, rcx; jz 0x*; call 0x*; mov rbx, [rsp+0x*]; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("xor r13d, r13d")
        .Find("setnz *; mov [rbp-0x*], r13; add [*+0x20], *; mov rcx, r*; call 0x*; mov rbx, [rbp-0x*]; test rbx, rbx")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("xor r15d, r15d")
        .Find("setnz *; mov [rbp-0x*], r15; add [*+0x20], *; mov rcx, r*; call 0x*; mov rbx, [rbp-0x*]; test rbx, rbx")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("setnz *; mov [rbp-0x*], *; add [*+0x20], *; mov rcx, rdi; call 0x*; mov rcx, [rbp-0x*]; test rcx, rcx; jz 0x*; call 0x*; lea r11, [rsp+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Has("xor r14d, r14d")
        .Find("setnz *; add r*, r*; lea rax, [rbp+0x*]; mov [*+0x20], r*; cmp rsi, rax; jz 0x*; mov rbx, [rsi]; test rbx, rbx; jz 0x*")
        .Find("mov [rsi], r14; mov [rsi+0x8], r14; add rsp, 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Find("call 0x*; mov rsi, [rsp+0x*]; test rsi, rsi; jz 0x*; mov rcx, [0x*]; test rcx, rcx")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GetPickupTossFromContainerVerticalRangeDegrees")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier")));

    static auto Function = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithLootTier"));
    static auto OptionalASCInterfaceParam = Function->FindPropertyByName(FName(TEXT("OptionalASCInterface")));
    static auto bTossWithVelocityParam = Function->FindPropertyByName(FName(TEXT("bTossWithVelocity")));
    static auto TossVelocityParam = Function->FindPropertyByName(FName(TEXT("TossVelocity")));
    static auto LootWorldLevelParam = Function->FindPropertyByName(FName(TEXT("LootWorldLevel")));

    UObject* WorldContextObject = nullptr;
    FName LootTierName(NAME_None);
    TGameValue<FVector> Position;
    int32 OverrideMaxStackCount = 0;
    AActor* OptionalASCInterface = nullptr;
    uint32 bToss = 0;
    uint32 bTossWithVelocity = 0;
    TGameValue<FVector> TossVelocity;
    EFortPickupSourceTypeFlag SourceType = EFortPickupSourceTypeFlag::Other;
    EFortPickupSpawnSource Source = EFortPickupSpawnSource::Unset;
    int32 LootWorldLevel = 0;

    Stack.StepCompiledIn(&WorldContextObject);
    Stack.StepCompiledIn(&LootTierName);
    Stack.StepCompiledIn(&Position);
    Stack.StepCompiledIn(&OverrideMaxStackCount);

    if (OptionalASCInterfaceParam)
        Stack.StepCompiledIn(&OptionalASCInterface);

    Stack.StepCompiledIn(&bToss);

    if (bTossWithVelocityParam)
        Stack.StepCompiledIn(&bTossWithVelocity);

    if (TossVelocityParam)
        Stack.StepCompiledIn(&TossVelocity);

    Stack.StepCompiledIn(&SourceType);
    Stack.StepCompiledIn(&Source);

    if (LootWorldLevelParam)
        Stack.StepCompiledIn(&LootWorldLevel);

    Stack.Code += !!Stack.Code;

    *(TArray<AFortPickup*>*)Z_Param__Result = K2_SpawnPickupInWorldWithLootTier(WorldContextObject, LootTierName, Position, OverrideMaxStackCount, !!bToss, SourceType, Source);
}

void UFortKismetLibrary::execK2_SpawnPickupInWorldWithClass(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execK2_SpawnPickupInWorldWithClass, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("xor esi, esi")
        .Find("setnz *; add [*+0x20], *; mov [*], rsi")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("xor esi, esi")
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [rdi], rsi; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [r14], r15; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("xor r13d, r13d")
        .Find("setnz *; add [*+0x20], *; mov rbx, [rsp+0x*]; mov [r12], r13; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("xor r14d, r14d")
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov rbx, [rsp+0x*]; mov [rsi], r14; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("xor r15d, r15d")
        .Find("setnz *; mov [rbp*], rcx; add [*+0x20], *; cmp [0x*], r15b; jz 0x*; test rcx, rcx; jz 0x*; call 0x*; lea rdx, [rbp*]; lea rcx, [rbp*]; call 0x*; mov rbx, [rsp+0x*]; mov [r14], r15; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("xor r14d, r14d")
        .Find("setnz *; mov [rbp*], rcx; add [*+0x20], *; cmp [0x*], r14b; jz 0x*; test rcx, rcx; jz 0x*; call 0x*; lea rdx, [rbp*]; lea rcx, [rbp*]; call 0x*; mov rbx, [rsp+0x*]; mov [rsi], r14; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("xor esi, esi")
        .Find("setnz *; mov [rbp*], rcx; add [*+0x20], *; cmp [0x*], sil; jz 0x*; test rcx, rcx; jz 0x*; call 0x*; lea rdx, [rbp*]; lea rcx, [rbp*]; call 0x*; mov rbx, [rsp+0x*]; mov [rdi], rsi; add rsp, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Find("mov [rsi], r14; add rsp, 0x*")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:GetPickupTossFromContainerVerticalRangeDegrees")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass")));

    static auto OptionalOwnerInstigatorParam = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClass")))->FindPropertyByName(FName(TEXT("OptionalOwnerInstigator")));

    UObject* WorldContextObject = nullptr;
    UFortWorldItemDefinition* ItemDefinition = nullptr;
    TSubclassOf<AFortPickup> PickupClass;
    int32 NumberToSpawn = 0;
    TGameValue<FVector> Position;
    TGameValue<FVector> Direction;
    int32 OverrideMaxStackCount = 0;
    uint32 bToss = 0;
    uint32 bRandomRotation = 0;
    uint32 bBlockedFromAutoPickup = 0;
    int32 PickupInstigatorHandle = 0;
    EFortPickupSourceTypeFlag SourceType = EFortPickupSourceTypeFlag::Other;
    EFortPickupSpawnSource Source = EFortPickupSpawnSource::Unset;
    AFortPlayerController* OptionalOwnerPC = nullptr;
    uint32 bPickupOnlyRelevantToOwner = 0;
    AActor* OptionalOwnerInstigator = nullptr;

    Stack.StepCompiledIn(&WorldContextObject);
    Stack.StepCompiledIn(&ItemDefinition);
    Stack.StepCompiledIn(&PickupClass);
    Stack.StepCompiledIn(&NumberToSpawn);
    Stack.StepCompiledIn(&Position);
    Stack.StepCompiledIn(&Direction);
    Stack.StepCompiledIn(&OverrideMaxStackCount);
    Stack.StepCompiledIn(&bToss);
    Stack.StepCompiledIn(&bRandomRotation);
    Stack.StepCompiledIn(&bBlockedFromAutoPickup);
    Stack.StepCompiledIn(&PickupInstigatorHandle);
    Stack.StepCompiledIn(&SourceType);
    Stack.StepCompiledIn(&Source);
    Stack.StepCompiledIn(&OptionalOwnerPC);
    Stack.StepCompiledIn(&bPickupOnlyRelevantToOwner);

    if (OptionalOwnerInstigatorParam)
        Stack.StepCompiledIn(&OptionalOwnerInstigator);

    Stack.Code += !!Stack.Code;

    *(AFortPickup**)Z_Param__Result = K2_SpawnPickupInWorldWithClass(WorldContextObject, ItemDefinition, PickupClass, NumberToSpawn, Position, Direction, OverrideMaxStackCount, !!bToss);
}

void UFortKismetLibrary::execK2_SpawnPickupInWorldWithClassAndItemEntry(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortKismetLibrary, execK2_SpawnPickupInWorldWithClassAndItemEntry, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClassAndItemEntry")))
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClassAndItemEntry"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClassAndItemEntry")));

    static auto OptionalOwnerInstigatorParam = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:K2_SpawnPickupInWorldWithClassAndItemEntry")))->FindPropertyByName(FName(TEXT("OptionalOwnerInstigator")));

    alignas(16) uint8 ItemEntryTemp[0x400] = {};
    UObject* WorldContextObject = nullptr;
    TSubclassOf<AFortPickup> PickupClass;
    TGameValue<FVector> Position;
    TGameValue<FVector> Direction;
    int32 OverrideMaxStackCount = 0;
    uint32 bToss = 0;
    uint32 bRandomRotation = 0;
    uint32 bBlockedFromAutoPickup = 0;
    EFortPickupSourceTypeFlag SourceType = EFortPickupSourceTypeFlag::Other;
    EFortPickupSpawnSource Source = EFortPickupSpawnSource::Unset;
    AFortPlayerController* OptionalOwnerPC = nullptr;
    uint32 bPickupOnlyRelevantToOwner = 0;
    AActor* OptionalOwnerInstigator = nullptr;

    Stack.StepCompiledIn(&WorldContextObject);

    auto& ItemEntry = Stack.StepCompiledInRef<FFortItemEntry>(ItemEntryTemp);

    Stack.StepCompiledIn(&PickupClass);
    Stack.StepCompiledIn(&Position);
    Stack.StepCompiledIn(&Direction);
    Stack.StepCompiledIn(&OverrideMaxStackCount);
    Stack.StepCompiledIn(&bToss);
    Stack.StepCompiledIn(&bRandomRotation);
    Stack.StepCompiledIn(&bBlockedFromAutoPickup);
    Stack.StepCompiledIn(&SourceType);
    Stack.StepCompiledIn(&Source);
    Stack.StepCompiledIn(&OptionalOwnerPC);
    Stack.StepCompiledIn(&bPickupOnlyRelevantToOwner);

    if (OptionalOwnerInstigatorParam)
        Stack.StepCompiledIn(&OptionalOwnerInstigator);

    Stack.Code += !!Stack.Code;

    auto World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
    auto Pickup = World && Cast<UFortWorldItemDefinition>(ItemEntry.GetItemDefinition()) ? AFortPickup::CreateFromData(World, ItemEntry, Position.Get(), FRotator{ 0.0f, 0.0f, 0.0f }, OptionalOwnerPC, PickupClass ? (UClass*)PickupClass : AFortPickupAthena::StaticClass(), nullptr, SourceType) : nullptr;

    if (Pickup && bToss)
        Pickup->TossPickup(Position.Get(), nullptr, OverrideMaxStackCount, true, true, SourceType, Source);

    *(AFortPickup**)Z_Param__Result = Pickup;
}
