#pragma once

#include "UObject/Object.h"
#include "Containers/Array.h"

class UFortGameFeatureData;

class UFortGameFeaturePluginManager : public UObject
{
public:
    static UClass* StaticClass();

    static UFortGameFeaturePluginManager* Get();

    bool LoadDeferredBuiltInGameFeaturePlugins();

    void GetGameFeatureDataForActivePlugins(TArray<UFortGameFeatureData*>& OutGameFeatureDatas) const;
};
