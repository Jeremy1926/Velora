#include "pch.h"
#include "Player/FortBroadcastRemoteClientInfo.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* AFortBroadcastRemoteClientInfo::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo"));

    return Class;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerInteracting_Implementation(bool bInteracting)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerInteracting_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerInteracting"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bRemoteIsInteracting = StaticClass()->FindPropertyByName(FName(TEXT("bRemoteIsInteracting")));

    *bRemoteIsInteracting->ContainerPtrToValuePtr<bool>(this) = bInteracting;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerEditTileData_Implementation(const TArray<int32>& EditTileData)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerEditTileData_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerEditTileData"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto RemoteEditTileData = StaticClass()->FindPropertyByName(FName(TEXT("RemoteEditTileData")));

    *RemoteEditTileData->ContainerPtrToValuePtr<TArray<int32>>(this) = EditTileData;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerBuildableClass_Implementation(UClass* const* BuildableClass)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerBuildableClass_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerBuildableClass"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerBuildableClass"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("lea rdx, [rsp+0x*]; mov [rdx], rax; mov rax, [*]")
        .Get();

    static auto RemoteBuildableClass = StaticClass()->FindPropertyByName(FName(TEXT("RemoteBuildableClass")));

    *RemoteBuildableClass->ContainerPtrToValuePtr<UClass*>(this) = bClassByAddress ? *BuildableClass : (UClass*)BuildableClass;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerBuildingMaterial_Implementation(uint8 Material)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerBuildingMaterial_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerBuildingMaterial"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto RemoteBuildingMaterial = StaticClass()->FindPropertyByName(FName(TEXT("RemoteBuildingMaterial")));

    *RemoteBuildingMaterial->ContainerPtrToValuePtr<uint8>(this) = Material;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerBuildingRotation_Implementation(bool ClockwiseRotation)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerBuildingRotation_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerBuildingRotation"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto RemoteBuildingClockwiseRotationCounter = StaticClass()->FindPropertyByName(FName(TEXT("RemoteBuildingClockwiseRotationCounter")));

    auto& RotationCounter = *RemoteBuildingClockwiseRotationCounter->ContainerPtrToValuePtr<int32>(this);

    if (ClockwiseRotation)
        RotationCounter = (RotationCounter > 0 ? RotationCounter : 0) + 1;
    else
        RotationCounter = (RotationCounter < 0 ? RotationCounter : 0) - 1;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerFullScreenMapActive_Implementation(bool bFullscreenMapActive)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerFullScreenMapActive_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerFullScreenMapActive"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bRemoteIsFullScreenMapActive = StaticClass()->FindPropertyByName(FName(TEXT("bRemoteIsFullScreenMapActive")));

    *bRemoteIsFullScreenMapActive->ContainerPtrToValuePtr<bool>(this) = bFullscreenMapActive;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerInventoryActive_Implementation(bool bInventoryActive)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerInventoryActive_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerInventoryActive"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bRemoteIsInventoryActive = StaticClass()->FindPropertyByName(FName(TEXT("bRemoteIsInventoryActive")));

    *bRemoteIsInventoryActive->ContainerPtrToValuePtr<bool>(this) = bInventoryActive;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerCanDBNORevive_Implementation(bool bCanDBNORevive)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerCanDBNORevive_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerCanDBNORevive"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bRemoteCanDBNORevive = StaticClass()->FindPropertyByName(FName(TEXT("bRemoteCanDBNORevive")));

    *bRemoteCanDBNORevive->ContainerPtrToValuePtr<bool>(this) = bCanDBNORevive;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerEventScore_Implementation(int32 EventScore)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerEventScore_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerEventScore"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto RemoteEventScore = StaticClass()->FindPropertyByName(FName(TEXT("RemoteEventScore")));

    *RemoteEventScore->ContainerPtrToValuePtr<int32>(this) = EventScore;
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerAugments_Implementation(const TArray<UObject*>& InAugments)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerAugments_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerAugments"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto RemoteAugments = StaticClass()->FindPropertyByName(FName(TEXT("RemoteAugments")));

    *RemoteAugments->ContainerPtrToValuePtr<TArray<UObject*>>(this) = InAugments;
}

void AFortBroadcastRemoteClientInfo::ClientRemotePlayerHitMarkers(const TArray<FScreenSpaceHitLocation>& ScreenSpaceHitLocations)
{
    static auto ClientRemotePlayerHitMarkers = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ClientRemotePlayerHitMarkers"));
    static auto ClientRemotePlayerHitMarkers_Implementation = Anchor::VirtualFunction<void (*)(AFortBroadcastRemoteClientInfo*, const TArray<FScreenSpaceHitLocation>&)>(TEXT("AFortBroadcastRemoteClientInfo::ClientRemotePlayerHitMarkers_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ClientRemotePlayerHitMarkers"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .Get();

    CallRemoteFunction(ClientRemotePlayerHitMarkers, (void*)&ScreenSpaceHitLocations, nullptr, nullptr);
    ClientRemotePlayerHitMarkers_Implementation(this, ScreenSpaceHitLocations);
}

void AFortBroadcastRemoteClientInfo::ServerSetPlayerHitMarkers_Implementation(const TArray<FScreenSpaceHitLocation>& ScreenSpaceHitLocations)
{
    DETOUR(AFortBroadcastRemoteClientInfo, ServerSetPlayerHitMarkers_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortBroadcastRemoteClientInfo:ServerSetPlayerHitMarkers"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortBroadcastRemoteClientInfo"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bActive = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bActive")));

    if (HasAuthority() && bActive->GetPropertyValue_InContainer(this))
        ClientRemotePlayerHitMarkers(ScreenSpaceHitLocations);
}
