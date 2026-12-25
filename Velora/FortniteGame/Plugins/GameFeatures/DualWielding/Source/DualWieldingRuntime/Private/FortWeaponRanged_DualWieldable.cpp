#include "pch.h"
#include "FortWeaponRanged_DualWieldable.h"
#include "Components/FortOffhandComponent.h"
#include "Items/FortInventory.h"
#include "Items/FortInventoryOwnerInterface.h"
#include "Items/FortWeaponItemDefinition.h"
#include "Items/FortWorldItem.h"
#include "Items/InventoryManagementLibrary.h"
#include "Pawns/FortPawn.h"
#include "Player/FortPlayerController.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Pawn.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/ScriptInterface.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"
#include "Detour.h"

UClass* AFortWeaponRanged_DualWieldable::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/DualWieldingRuntime.FortWeaponRanged_DualWieldable"));

    return Class;
}

void AFortWeaponRanged_DualWieldable::OnEquip(AFortWeapon* OldWeapon)
{
    DETOUR(AFortWeaponRanged_DualWieldable, OnEquip, Anchor::Hook()
        .VirtualMatch(TEXT("/Script/CherrySmokeDualRevolversGameplayRuntime.Default__FortWeaponCherrySmokeDualRevolvers"), "push r*; sub rsp, 0x20; mov r*, rcx; call 0x*; xorps xmm1, xmm1; mov rcx, r*; add rsp, 0x20; pop r*; jmp 0x*")
        .Find("call 0x*")
        .Optional()
        .AtCall(), Anchor::Hook()
        .If(StaticClass() != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*; mov r*, [rsp+0x*]; xor r*, rsp")
        .Target()
        .Find("mov r8, [*]; mov rcx, *; mov rdx, rax; call [r8+0x*]")
        .Find("call [r8+0x*]")
        .Or()
        .If(StaticClass() != nullptr)
        .Native(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("call [rax+0x*]")
        .Or()
        .If(StaticClass() != nullptr)
        .Native(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("mov r*, [rdx+0x*]; call 0x*; mov rcx, r*; mov rdx, rax; call r*")
        .Or()
        .If(StaticClass() != nullptr)
        .Native(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("mov r*, [rdx+0x*]; call 0x*; mov rdx, rax; mov rcx, r*; call r*")
        .Or()
        .If(StaticClass() != nullptr)
        .Native(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("mov rdx, rax; call [r*+0x*]")
        .Find("call [r*+0x*]")
        .InVTable(TEXT("/Script/DualWieldingRuntime.Default__FortWeaponRanged_DualWieldable")));

    Original(OldWeapon);

    if (!HasAuthority() || !IsPrimaryWeapon() || GetPairedWeapon().IsValid())
        return;

    auto Pawn = Cast<AFortPawn>(GetInstigator());
    auto PlayerController = Pawn ? Cast<AFortPlayerController>(Pawn->GetController()) : nullptr;
    auto Item = PlayerController ? GetInventoryItem() : nullptr;
    auto LinkedItemDefinition = Item && GetWeaponData() ? GetWeaponData()->GetLinkedItemDefinition() : nullptr;

    if (!LinkedItemDefinition)
        return;

    auto OffhandComponent = Pawn->FindComponentByClass<UFortOffhandComponent>();

    if (!OffhandComponent)
    {
        OffhandComponent = NewObject<UFortOffhandComponent>(Pawn, UFortOffhandComponent::StaticClass(), FName(TEXT("OffhandComponent")));

        if (OffhandComponent)
            OffhandComponent->RegisterComponent();
    }

    if (!OffhandComponent)
        return;

    static auto AmmoOverrideTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Item.State.LinkedItem.AmmoOverride")), false);

    FFortItemEntry LinkedItemEntry(LinkedItemDefinition, 1, Item->GetItemEntry().GetLevel());
    bool bHasAmmoOverride = false;
    const float AmmoOverride = Item->GetCustomItemDataValue(AmmoOverrideTag, bHasAmmoOverride);

    LinkedItemEntry.GiveFullAmmo(PlayerController);

    if (bHasAmmoOverride)
        LinkedItemEntry.SetLoadedAmmo((int32)AmmoOverride);

    const FGuid LinkedItemGuid = LinkedItemEntry.GetItemGuid();
    TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner;

    InventoryOwner.SetObject(PlayerController);
    InventoryOwner.SetInterface(PlayerController->GetInterfaceAddress(IFortInventoryOwnerInterface::StaticClass()));

    if (!UInventoryManagementLibrary::GiveItemEntryToInventoryOwner(InventoryOwner, LinkedItemEntry))
        return;

    Item->GetItemEntry().SetLinkedItemGuid(LinkedItemGuid);

    UFortWorldItem* LinkedItem = nullptr;

    for (auto WorldItem : PlayerController->GetWorldInventory()->GetInventory().GetItemInstances())
    {
        if (WorldItem && WorldItem->GetItemGuid() == LinkedItemGuid)
            LinkedItem = WorldItem;
    }

    if (!LinkedItem)
        return;

    OffhandComponent->EquipOffhandWeapon(LinkedItem);

    auto OffhandWeapon = Cast<AFortWeaponRanged_DualWieldable>(OffhandComponent->GetCurrentEquippedOffhandWeapon());

    if (!OffhandWeapon || OffhandWeapon->GetItemEntryGuid() != LinkedItemGuid)
        return;

    GetPairedWeapon() = OffhandWeapon;
    OffhandWeapon->GetPairedWeapon() = this;
}

void AFortWeaponRanged_DualWieldable::OnUnEquip()
{
    DETOUR(AFortWeaponRanged_DualWieldable, OnUnEquip, Anchor::Hook()
        .VirtualMatch(TEXT("/Script/CherrySmokeDualRevolversGameplayRuntime.Default__FortWeaponCherrySmokeDualRevolvers"), "push r*; sub rsp, 0x20; mov r*, rcx; call 0x*; xorps xmm1, xmm1; mov rcx, r*; add rsp, 0x20; pop r*; jmp 0x*")
        .SlotShift(TEXT("/Script/CherrySmokeDualRevolversGameplayRuntime.Default__FortWeaponCherrySmokeDualRevolvers"), -0x10)
        .Find("xorps xmm1, xmm1; mov rcx, r*; call 0x*; mov rcx, r*")
        .Find("jmp 0x*")
        .Optional()
        .AtCall(), Anchor::Hook()
        .If(StaticClass() != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*; mov r*, [rsp+0x*]; xor r*, rsp")
        .Target()
        .Find("mov r8, [*]; mov rcx, *; mov rdx, rax; call [r8+0x*]")
        .Find("call [r8+0x*]")
        .Find("call [rdx+0x*]")
        .Or()
        .If(StaticClass() != nullptr)
        .Native(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("call [rax+0x*]", 2)
        .Or()
        .If(StaticClass() != nullptr)
        .Native(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("call 0x*; test al, al; jz 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("call [rdx+0x*]")
        .Or()
        .If(StaticClass() != nullptr)
        .Native(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("call r*; *; call 0x*")
        .Find("call [rdx+0x*]")
        .Or()
        .If(StaticClass() != nullptr)
        .Native(TEXT("/Script/FortniteGame.FortOffhandComponent:OnRep_CurrentEquippedOffhandWeapon"))
        .Find("mov rdx, [rax]; mov rcx, rax; call [rdx+0x*]")
        .Find("call [rdx+0x*]")
        .InVTable(TEXT("/Script/DualWieldingRuntime.Default__FortWeaponRanged_DualWieldable")));

    auto Pawn = Cast<AFortPawn>(GetInstigator());
    auto PlayerController = Pawn ? Cast<AFortPlayerController>(Pawn->GetController()) : nullptr;
    auto PairedWeapon = HasAuthority() && IsPrimaryWeapon() ? GetPairedWeapon().Get() : nullptr;
    const FGuid LinkedItemGuid = PairedWeapon ? PairedWeapon->GetItemEntryGuid() : FGuid();

    Original();

    if (PlayerController && LinkedItemGuid.IsValid())
        PlayerController->RemoveInventoryItem(LinkedItemGuid, 1, true);
}

bool AFortWeaponRanged_DualWieldable::IsPrimaryWeapon() const
{
    static auto DualWieldRole = StaticClass()->FindPropertyByName(FName(TEXT("DualWieldRole")));

    return *DualWieldRole->ContainerPtrToValuePtr<EFortWeaponDualWieldRole>(this) == EFortWeaponDualWieldRole::Primary;
}

TWeakObjectPtr<AFortWeaponRanged_DualWieldable>& AFortWeaponRanged_DualWieldable::GetPairedWeapon()
{
    static auto PairedWeapon = StaticClass()->FindPropertyByName(FName(TEXT("PairedWeapon")));

    return *PairedWeapon->ContainerPtrToValuePtr<TWeakObjectPtr<AFortWeaponRanged_DualWieldable>>(this);
}

void AFortWeaponRanged_DualWieldable::ServerSetIsTryingDualReload_Implementation(bool bNewIsTryingDualReload)
{
    DETOUR(AFortWeaponRanged_DualWieldable, ServerSetIsTryingDualReload_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/DualWieldingRuntime.FortWeaponRanged_DualWieldable:ServerSetIsTryingDualReload"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortWeaponRanged_DualWieldable::ServerSetIsTryingDualReload_Implementation"))
        .IsVirtual(TEXT("/Script/DualWieldingRuntime.Default__FortWeaponRanged_DualWieldable"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (GetIsTryingDualReload() == bNewIsTryingDualReload)
        return;

    SetIsTryingDualReload(bNewIsTryingDualReload);

    if (!bNewIsTryingDualReload)
        MulticastClearIsTryingDualReload();
}

void AFortWeaponRanged_DualWieldable::MulticastClearIsTryingDualReload()
{
    static auto MulticastClearIsTryingDualReload = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/DualWieldingRuntime.FortWeaponRanged_DualWieldable:MulticastClearIsTryingDualReload"));

    CallRemoteFunction(MulticastClearIsTryingDualReload, nullptr, nullptr, nullptr);
    MulticastClearIsTryingDualReload_Implementation();
}

void AFortWeaponRanged_DualWieldable::MulticastClearIsTryingDualReload_Implementation()
{
    static auto MulticastClearIsTryingDualReload_Implementation = Anchor::VirtualFunction<void (*)(AFortWeaponRanged_DualWieldable*)>(TEXT("AFortWeaponRanged_DualWieldable::MulticastClearIsTryingDualReload_Implementation"))
        .Exec(TEXT("/Script/DualWieldingRuntime.FortWeaponRanged_DualWieldable:MulticastClearIsTryingDualReload"))
        .Find("jmp [*+0x*]")
        .Get();

    MulticastClearIsTryingDualReload_Implementation(this);
}

bool AFortWeaponRanged_DualWieldable::GetIsTryingDualReload() const
{
    return (*((const uint8*)this + GetIsTryingDualReloadOffset()) & 0x2) != 0;
}

void AFortWeaponRanged_DualWieldable::SetIsTryingDualReload(bool bNewIsTryingDualReload)
{
    auto& Flags = *((uint8*)this + GetIsTryingDualReloadOffset());

    Flags = (Flags & ~0x2) | (bNewIsTryingDualReload ? 0x2 : 0x0);
}

int32 AFortWeaponRanged_DualWieldable::GetIsTryingDualReloadOffset()
{
    static auto bIsTryingDualReload = Anchor::Offset(TEXT("AFortWeaponRanged_DualWieldable::bIsTryingDualReload"))
        .Exec(TEXT("/Script/DualWieldingRuntime.FortWeaponRanged_DualWieldable:MulticastClearIsTryingDualReload"))
        .Find("jmp [*+0x*]")
        .Entry(TEXT("/Script/DualWieldingRuntime.Default__FortWeaponRanged_DualWieldable"))
        .Is("and byte ptr [rcx+0x*], 0xfd; ret*")
        .Disp();

    return bIsTryingDualReload;
}
