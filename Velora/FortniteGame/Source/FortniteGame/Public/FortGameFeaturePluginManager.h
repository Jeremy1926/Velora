#pragma once

#include "UObject/Object.h"
#include "Containers/Array.h"

class UFortGameFeatureData;

class UFortGameFeaturePluginManager : public UObject
{
public:
    static UClass* StaticClass();

    static UFortGameFeaturePluginManager* Get();

    bool IsLoadingBuiltInGameFeaturePlugins() const;

    bool InstallBattleRoyale();

    void GetGameFeatureDataForActivePlugins(TArray<UFortGameFeatureData*>& OutGameFeatureDatas) const;

private:
    static void OnBattleRoyaleInstalled(const void* Result);
};
