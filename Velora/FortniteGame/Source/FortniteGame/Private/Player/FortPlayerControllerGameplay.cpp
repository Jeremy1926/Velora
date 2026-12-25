#include "pch.h"
#include "Player/FortPlayerControllerGameplay.h"
#include "FortKismetLibrary.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "Items/FortItemDefinition.h"
#include "Items/FortWorldItemDefinition.h"
#include "Misc/Guid.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UScriptStruct* FGhostModeRepData::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.GhostModeRepData"));

    return Struct;
}

bool FGhostModeRepData::GetInGhostMode() const
{
    static auto bInGhostMode = StaticStruct()->FindPropertyByName(FName(TEXT("bInGhostMode")));

    return *bInGhostMode->ContainerPtrToValuePtr<bool>(this);
}

UFortWorldItemDefinition* FGhostModeRepData::GetGhostModeItemDef() const
{
    static auto GhostModeItemDef = StaticStruct()->FindPropertyByName(FName(TEXT("GhostModeItemDef")));

    return *GhostModeItemDef->ContainerPtrToValuePtr<UFortWorldItemDefinition*>(this);
}

FGhostModeRepData& AFortPlayerControllerGameplay::GetGhostModeRepData()
{
    static auto GhostModeRepData = GetClass()->FindPropertyByName(FName(TEXT("GhostModeRepData")));

    return *GhostModeRepData->ContainerPtrToValuePtr<FGhostModeRepData>(this);
}

void AFortPlayerControllerGameplay::StartGhostMode(UFortWorldItemDefinition* ItemProvidingGhostMode)
{
    DETOUR(AFortPlayerControllerGameplay, StartGhostMode, Anchor::Hook()
        .If(DETOUR_ORIGINAL(UFortKismetLibrary, GiveItemToInventoryOwnerWithVariant) != nullptr || ::Anchor::Exists()
            .Native(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:StartGhostMode"))
            .Find("call 0x*; mov [rsp+0x*], rax; lea rcx, [rsp+0x*]; or eax, 0xffffffff; mov [rsp+0x*], eax; mov byte ptr [rsp+0x*], 0x0; mov [rsp+0x*], eax; mov [rsp+0x28], eax; mov byte ptr [rsp+0x20], 0x1; call 0x*")
            .Get())
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:StartGhostMode"))
        .Inline());

    auto PlayerPawn = Cast<AFortPlayerPawnAthena>(GetPawn());

    if (HasAuthority() && !GetGhostModeRepData().GetInGhostMode() && (!PlayerPawn || !PlayerPawn->GetIsDBNO()))
    {
        UFortKismetLibrary::RemoveItemFromPlayer(this, FItemVariantHandle(ItemProvidingGhostMode, FGuid()), -1, true);

        if (!DETOUR_ORIGINAL(UFortKismetLibrary, GiveItemToInventoryOwnerWithVariant))
            UFortKismetLibrary::K2_GiveItemToPlayer(this, ItemProvidingGhostMode, 1);
    }

    Original(ItemProvidingGhostMode);
}

void AFortPlayerControllerGameplay::EndGhostMode()
{
    DETOUR(AFortPlayerControllerGameplay, EndGhostMode, Anchor::Hook()
        .If(DETOUR_ORIGINAL(AFortPlayerControllerGameplay, StartGhostMode) != nullptr)
        .Body(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:EndGhostMode"))
        .Inline());

    if (HasAuthority() && GetGhostModeRepData().GetGhostModeItemDef())
        UFortKismetLibrary::RemoveItemFromPlayer(this, FItemVariantHandle(GetGhostModeRepData().GetGhostModeItemDef(), FGuid()), -1, true);

    Original();
}
