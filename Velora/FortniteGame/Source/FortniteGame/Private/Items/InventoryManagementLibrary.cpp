#include "pch.h"
#include "Items/InventoryManagementLibrary.h"
#include "Items/FortInventory.h"
#include "Items/FortWorldItem.h"
#include "Player/FortPlayerController.h"
#include "Misc/Guid.h"
#include "Templates/Casts.h"
#include "UObject/Stack.h"
#include "Scanner.h"
#include "Detour.h"

bool UInventoryManagementLibrary::GiveItemEntryToInventoryOwner(TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner, const FFortItemEntry& ItemInstance)
{
    DETOUR(UInventoryManagementLibrary, GiveItemEntryToInventoryOwner, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner"))
        .Is("xor al, al; ret")
        .AtCallsIn(Anchor::Address()
            .Exec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner"))
            .Get()), Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner"))
        .Is("xor al, al; ret")
        .AtCallsIn(Anchor::Address()
            .Native(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
            .Get()));

    auto PlayerController = Cast<AFortPlayerController>(InventoryOwner.GetObject());
    auto WorldInventory = PlayerController ? PlayerController->GetWorldInventory() : nullptr;
    FFortItemEntry ItemCopy(ItemInstance);

    if (!WorldInventory || !ItemCopy.GetItemDefinition())
        return false;

    auto& Inventory = WorldInventory->GetInventory();

    for (auto& Entry : Inventory.GetReplicatedEntries())
    {
        if (Entry.GetItemGuid() == ItemCopy.GetItemGuid())
            ItemCopy.GetItemGuid() = FGuid::NewGuid();
    }

    auto ItemEntry = new(Inventory.GetReplicatedEntries()) FFortItemEntry(ItemCopy);
    const FGuid ItemGuid = ItemEntry->GetItemGuid();

    ItemEntry->GetParentInventory() = WorldInventory;
    ItemEntry->GetIsReplicatedCopy() = true;

    if (ItemEntry->GetParentInventory().IsValid())
        ItemEntry->GetParentInventory().Get()->SetItemRequiresUpdate(*ItemEntry);

    ItemEntry->GetIsDirty() = true;

    WorldInventory->HandleInventoryLocalUpdate();

    if (!PlayerController->CanServerTryAddToQuickBar())
        return true;

    for (auto Item : Inventory.GetItemInstances())
    {
        if (Item->GetItemGuid() == ItemGuid)
            PlayerController->TryAddToQuickBar(Item);
    }

    return true;
}

void UInventoryManagementLibrary::execGiveItemEntryToInventoryOwner(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UInventoryManagementLibrary, execGiveItemEntryToInventoryOwner, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner"))
        .Find("setnz *; add [*+0x20], *; call 0x*; lea rcx, [rsp+0x*]; mov byte ptr [*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner"))
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov byte ptr [*], 0x0; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner"))
        .Find("setnz *; add [*+0x20], *; mov byte ptr [*], 0x0; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner"))
        .Find("mov byte ptr [*], 0x0; call 0x*; mov rcx, [rsp+0x*]; xor rcx, rsp")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner"))
        .Find("mov byte ptr [*], 0x0; lea rcx, [rsp+0x*]; call 0x*; mov rcx, [rsp+0x*]; xor rcx, rsp")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner"))
        .Find("mov byte ptr [*], 0x0; lea rcx, [rsp+0x*]; call 0x*; mov rax, [rsp+0x*]; xor rax, rsp")
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:GiveItemEntryToInventoryOwner")));

    alignas(16) uint8 ItemEntryTemp[0x400] = {};
    TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner;

    Stack.StepCompiledIn(&InventoryOwner);

    auto& ItemInstance = Stack.StepCompiledInRef<FFortItemEntry>(ItemEntryTemp);

    Stack.Code += !!Stack.Code;

    *(bool*)Z_Param__Result = GiveItemEntryToInventoryOwner(InventoryOwner, ItemInstance);
}

bool UInventoryManagementLibrary::RemoveItem(TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner, const FGuid& ItemGuid, int32 Count)
{
    DETOUR(UInventoryManagementLibrary, RemoveItem, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.InventoryManagementLibrary:RemoveItem"))
        .Is("sub rsp, 0x28; cmp qword ptr [rcx], 0x0; jnz 0x*; xor al, al; add rsp, 0x28; ret")
        .AtCallsIn(Anchor::Address()
            .Exec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:RemoveItem"))
            .Get()));

    if (!InventoryOwner.GetObject())
        return false;

    auto PlayerController = Cast<AFortPlayerController>(InventoryOwner.GetObject());
    auto WorldInventory = PlayerController && PlayerController->HasAuthority() ? PlayerController->GetWorldInventory() : nullptr;

    if (!WorldInventory)
        return true;

    for (auto& ItemEntry : WorldInventory->GetInventory().GetReplicatedEntries())
    {
        if (ItemEntry.GetItemGuid() == ItemGuid)
        {
            PlayerController->RemoveInventoryItem(ItemGuid, Count < 0 ? ItemEntry.GetCount() : Count, false);
            break;
        }
    }

    return true;
}

void UInventoryManagementLibrary::execRemoveItem(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UInventoryManagementLibrary, execRemoveItem, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.InventoryManagementLibrary:RemoveItem"))
        .Has("lea rdx, [rsp+0x*]; call [rax+0x*]; mov al, 0x1; jmp 0x*; xor eax, eax")
        .Or()
        .Native(TEXT("/Script/FortniteGame.InventoryManagementLibrary:RemoveItem"))
        .Has("lea rdx, [rsp+0x*]; call [rax+0x*]; mov sil, 0x1")
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.InventoryManagementLibrary:RemoveItem")));

    TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner;
    FGuid ItemGuid;
    int32 Count = 0;
    uint32 bForceRemoval = 0;
    uint32 bForcePersistWhenEmpty = 0;

    Stack.StepCompiledIn(&InventoryOwner);
    Stack.StepCompiledIn(&ItemGuid);
    Stack.StepCompiledIn(&Count);
    Stack.StepCompiledIn(&bForceRemoval);
    Stack.StepCompiledIn(&bForcePersistWhenEmpty);
    Stack.Code += !!Stack.Code;

    *(bool*)Z_Param__Result = RemoveItem(InventoryOwner, ItemGuid, Count);
}
