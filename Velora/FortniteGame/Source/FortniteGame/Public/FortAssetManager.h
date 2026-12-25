#pragma once

#include "Engine/AssetManager.h"
#include "Containers/UnrealString.h"

class UFortGameData;
class UGameDataBR;
class UGameDataCosmetics;
class UProperty;

class UFortAssetManager : public UAssetManager
{
public:
    static UFortAssetManager& Get();

    UFortGameData* GetGameData();

    UGameDataBR* GetGameDataBR();

    UGameDataCosmetics* GetGameDataCosmetics();

    UObject* GetAssetForPersistentName(const FString& PersistentName);

private:
    static bool HasInlinedGameDataGetters();

    UObject* LoadGameData(const UProperty* Handle);
};
