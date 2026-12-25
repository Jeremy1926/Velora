#include "pch.h"
#include "Items/FortItemEntryComponent.h"
#include "Items/FortInventory.h"
#include "Items/InventoryManagementLibrary.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortItemEntryComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortItemEntryComponent"));

    return Class;
}

bool UFortItemEntryComponent::AddItemToInventoryOwner(TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner, bool bUseItemPickupAnalyticEvent)
{
    DETOUR(UFortItemEntryComponent, AddItemToInventoryOwner, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("cmp qword ptr [rcx+0x*], 0x0")
        .Has("xor al, al; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("cmp qword ptr [rcx+0x*], 0x0")
        .Has("xor al, al; *; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("xor ebx, ebx; cmp [rcx+0x*], rbx")
        .Has("xor al, al; *; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("cmp qword ptr [rcx+0x*], 0x0")
        .Has("xor al, al; *; *; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("xor ebx, ebx; mov rsi, rdx; cmp [rcx+0x*], rbx")
        .Has("xor al, al; *; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("xor ebx, ebx; mov rsi, rdx; mov rbp, rcx; cmp [rcx+0x*], rbx")
        .Has("xor al, al; *; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("xor ebx, ebx; mov rsi, rdx; cmp [rcx+0x*], rbx")
        .Has("xor al, al; *; *; *; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("xor ebx, ebx; cmp [rcx+0x*], rbx; mov rsi, rdx; mov rbp, rcx")
        .Has("xor al, al; *; *; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("xor ebx, ebx; mov rsi, rdx; mov rbp, rcx; cmp [rcx+0x*], rbx")
        .Has("xor al, al; *; *; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("xor ebx, ebx; cmp [rcx+0x*], rbx; mov rbp, rcx")
        .Has("xor al, al; *; *; *; *; pop rdi; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("setnz r8b")
        .Find("call 0x*")
        .Target()
        .Has("mov rdx, r*; call 0x*; jmp 0x*; xor eax, eax")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("add [*+0x20], *")
        .Find("mov r8b, *")
        .Find("call 0x*")
        .Target()
        .Has("mov r14, rdx; mov rdi, rcx; cmp [rcx+0x*], r13")
        .Has("xor al, al; add rsp, 0x*; pop r14; pop r13; pop r12; pop rdi")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
        .Find("mov rdx, rsi; call 0x*; jmp 0x*; xor eax, eax")
        .Find("call 0x*")
        .IsTarget("xor eax, eax; ret*")
        .Start()
        .Optional()
        .AtCallsIn(Anchor::Address()
            .Exec(TEXT("/Script/FortniteGame.FortItemEntryComponent:AddItemToInventoryOwner"))
            .Get()));

    if (Original(InventoryOwner, bUseItemPickupAnalyticEvent))
        return true;

    if (!HasItem())
        return false;

    return UInventoryManagementLibrary::GiveItemEntryToInventoryOwner(InventoryOwner, GetOwnedItemEntry());
}

bool UFortItemEntryComponent::HasItem() const
{
    return const_cast<UFortItemEntryComponent*>(this)->GetOwnedItemEntry().GetItemDefinition() != nullptr;
}

FFortItemEntry& UFortItemEntryComponent::GetOwnedItemEntry()
{
    static auto OwnedItemEntry = StaticClass()->FindPropertyByName(FName(TEXT("OwnedItemEntry")));

    return *OwnedItemEntry->ContainerPtrToValuePtr<FFortItemEntry>(this);
}
