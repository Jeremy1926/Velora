#pragma once

#include "Containers/Array.h"
#include "GameFramework/Actor.h"

class UObject;
struct FScreenSpaceHitLocation;

class AFortBroadcastRemoteClientInfo : public AActor
{
public:
    static UClass* StaticClass();

    void ServerSetPlayerInteracting_Implementation(bool bInteracting);

    void ServerSetPlayerEditTileData_Implementation(const TArray<int32>& EditTileData);

    void ServerSetPlayerBuildableClass_Implementation(UClass* const* BuildableClass);

    void ServerSetPlayerBuildingMaterial_Implementation(uint8 Material);

    void ServerSetPlayerBuildingRotation_Implementation(bool ClockwiseRotation);

    void ServerSetPlayerFullScreenMapActive_Implementation(bool bFullscreenMapActive);

    void ServerSetPlayerInventoryActive_Implementation(bool bInventoryActive);

    void ServerSetPlayerCanDBNORevive_Implementation(bool bCanDBNORevive);

    void ServerSetPlayerEventScore_Implementation(int32 EventScore);

    void ServerSetPlayerAugments_Implementation(const TArray<UObject*>& InAugments);

    void ClientRemotePlayerHitMarkers(const TArray<FScreenSpaceHitLocation>& ScreenSpaceHitLocations);

    void ServerSetPlayerHitMarkers_Implementation(const TArray<FScreenSpaceHitLocation>& ScreenSpaceHitLocations);
};
