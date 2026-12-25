#include "pch.h"
#include "FortControllerComponent_CraftingNetworkEvents.h"
#include "CraftingObjectComponent.h"
#include "FortGameStateComponent_Crafting.h"
#include "GameFramework/Actor.h"
#include "Player/FortPlayerController.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortControllerComponent_CraftingNetworkEvents::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents"));

    return Class;
}

void UFortControllerComponent_CraftingNetworkEvents::ServerStartCrafting_Implementation(AActor* CraftingObject, const FName& CraftingFormulaName, int32 NumberToCraft, FCraftingMultiKey Key, float OverriddenObjectStateLength)
{
    DETOUR(UFortControllerComponent_CraftingNetworkEvents, ServerStartCrafting_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerStartCrafting"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call [*+0x*]; mov r*, [rsp+0x*]; xor r*, rsp")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerStartCrafting"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerStartCrafting"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [r10+0x*]")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerStartCrafting"))
        .Has("call r10; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [r10+0x*]")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerStartCrafting"))
        .Has("bt rax, 0x8")
        .Find("setnz *; add r*, r*")
        .Find("call [r10+0x*]")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerStartCrafting"))
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerStartCrafting"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call [r10+0x*]; test al, al")
        .Find("call [r10+0x*]")
        .Optional()
        .InVTable(TEXT("/Script/CraftingRuntime.Default__FortControllerComponent_CraftingNetworkEvents")));

    auto PlayerController = Cast<AFortPlayerController>(GetOwner());
    auto CraftingObjectComponent = CraftingObject ? CraftingObject->FindComponentByClass<UCraftingObjectComponent>() : nullptr;

    if (!PlayerController || !PlayerController->HasAuthority() || !CraftingObjectComponent)
        return;

    if (auto GameStateComponent = UFortGameStateComponent_Crafting::Get(PlayerController))
        GameStateComponent->UpdateCraftingResultsList();

    static auto bMultiKey = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerStartCrafting")))->FindPropertyByName(FName(TEXT("Key"))) != nullptr;

    if (bMultiKey)
    {
        CraftingObjectComponent->StartCrafting(PlayerController, CraftingFormulaName, NumberToCraft, Key, OverriddenObjectStateLength);
        return;
    }

    CraftingObjectComponent->StartCrafting(PlayerController, CraftingFormulaName);
}

void UFortControllerComponent_CraftingNetworkEvents::ServerPickupItemAndStartCrafting_Implementation(AActor* CraftingObject, AFortPickup* Pickup, const FName& CraftingFormulaName, FCraftingMultiKey Key)
{
    DETOUR(UFortControllerComponent_CraftingNetworkEvents, ServerPickupItemAndStartCrafting_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerPickupItemAndStartCrafting"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call [*+0x*]; mov r*, [rsp+0x*]; xor r*, rsp")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerPickupItemAndStartCrafting"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerPickupItemAndStartCrafting"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [r10+0x*]")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerPickupItemAndStartCrafting"))
        .Has("call r10; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [r10+0x*]")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerPickupItemAndStartCrafting"))
        .Has("bt rax, 0x8")
        .Find("setnz *; add r*, r*")
        .Find("call [r10+0x*]")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerPickupItemAndStartCrafting"))
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerPickupItemAndStartCrafting"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call [r10+0x*]; test al, al")
        .Find("call [r10+0x*]")
        .Optional()
        .InVTable(TEXT("/Script/CraftingRuntime.Default__FortControllerComponent_CraftingNetworkEvents")));

    auto PlayerController = Cast<AFortPlayerController>(GetOwner());
    auto CraftingObjectComponent = CraftingObject ? CraftingObject->FindComponentByClass<UCraftingObjectComponent>() : nullptr;

    if (!PlayerController || !PlayerController->HasAuthority() || !CraftingObjectComponent || !Pickup)
        return;

    if (auto GameStateComponent = UFortGameStateComponent_Crafting::Get(PlayerController))
        GameStateComponent->UpdateCraftingResultsList();

    static auto bMultiKey = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerPickupItemAndStartCrafting")))->FindPropertyByName(FName(TEXT("Key"))) != nullptr;

    if (bMultiKey)
    {
        CraftingObjectComponent->PickupItemAndStartCrafting(PlayerController, Pickup, CraftingFormulaName, Key);
        return;
    }

    CraftingObjectComponent->PickupItemAndStartCrafting(PlayerController, Pickup, CraftingFormulaName);
}

void UFortControllerComponent_CraftingNetworkEvents::ServerCancelCrafting_Implementation(AActor* CraftingObject, FCraftingMultiKey Key)
{
    DETOUR(UFortControllerComponent_CraftingNetworkEvents, ServerCancelCrafting_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerCancelCrafting"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call [*+0x*]; mov r*, [rsp+0x*]; xor r*, rsp")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerCancelCrafting"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerCancelCrafting"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerCancelCrafting"))
        .Has("bt rax, 0x8")
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerCancelCrafting"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerCancelCrafting"))
        .Find("call [rax+0x*]", 2)
        .Optional()
        .InVTable(TEXT("/Script/CraftingRuntime.Default__FortControllerComponent_CraftingNetworkEvents")));

    auto PlayerController = Cast<AFortPlayerController>(GetOwner());
    auto CraftingObjectComponent = CraftingObject ? CraftingObject->FindComponentByClass<UCraftingObjectComponent>() : nullptr;

    if (!PlayerController || !PlayerController->HasAuthority() || !CraftingObjectComponent)
        return;

    static auto bMultiKey = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerCancelCrafting")))->FindPropertyByName(FName(TEXT("Key"))) != nullptr;

    if (bMultiKey)
    {
        CraftingObjectComponent->CancelCrafting(Key);
        return;
    }

    CraftingObjectComponent->CancelCrafting();
}

void UFortControllerComponent_CraftingNetworkEvents::ServerClaimCraftingResults_Implementation(AActor* CraftingObject, FCraftingMultiKey Key)
{
    DETOUR(UFortControllerComponent_CraftingNetworkEvents, ServerClaimCraftingResults_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerClaimCraftingResults"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call [*+0x*]; mov r*, [rsp+0x*]; xor r*, rsp")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerClaimCraftingResults"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerClaimCraftingResults"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerClaimCraftingResults"))
        .Has("bt rax, 0x8")
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerClaimCraftingResults"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerClaimCraftingResults"))
        .Find("call [rax+0x*]", 2)
        .Optional()
        .InVTable(TEXT("/Script/CraftingRuntime.Default__FortControllerComponent_CraftingNetworkEvents")));

    auto PlayerController = Cast<AFortPlayerController>(GetOwner());
    auto CraftingObjectComponent = CraftingObject ? CraftingObject->FindComponentByClass<UCraftingObjectComponent>() : nullptr;

    if (!PlayerController || !PlayerController->HasAuthority() || !CraftingObjectComponent)
        return;

    static auto bMultiKey = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerClaimCraftingResults")))->FindPropertyByName(FName(TEXT("Key"))) != nullptr;

    if (bMultiKey)
    {
        CraftingObjectComponent->ClaimCraftingResults(Key);
        return;
    }

    CraftingObjectComponent->ClaimCraftingResults();
}

void UFortControllerComponent_CraftingNetworkEvents::ServerEjectItems_Implementation(AActor* CraftingObject)
{
    DETOUR(UFortControllerComponent_CraftingNetworkEvents, ServerEjectItems_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerEjectItems"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call [*+0x*]; mov r*, [rsp+0x*]; xor r*, rsp")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerEjectItems"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerEjectItems"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerEjectItems"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerEjectItems"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/CraftingRuntime.FortControllerComponent_CraftingNetworkEvents:ServerEjectItems"))
        .Find("call [rax+0x*]", 2)
        .Optional()
        .InVTable(TEXT("/Script/CraftingRuntime.Default__FortControllerComponent_CraftingNetworkEvents")));

    auto PlayerController = Cast<AFortPlayerController>(GetOwner());
    auto CraftingObjectComponent = CraftingObject ? CraftingObject->FindComponentByClass<UCraftingObjectComponent>() : nullptr;

    if (PlayerController && PlayerController->HasAuthority() && CraftingObjectComponent)
        CraftingObjectComponent->EjectItems();
}
