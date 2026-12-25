#pragma once

#include "Engine/DataAsset.h"
#include "UObject/AssetPtr.h"

class UAthenaPickaxeItemDefinition;

class UGameDataCosmetics : public UPrimaryDataAsset
{
public:
    static UGameDataCosmetics* Get();

    const TAssetPtr<UClass>& GetEmoteGameplayAbility() const;

    const TAssetPtr<UClass>* GetSprayGameplayAbility() const;

    static UAthenaPickaxeItemDefinition* GetFallbackPickaxe();
};
