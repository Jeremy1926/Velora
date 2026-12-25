#pragma once

#include "UObject/Object.h"
#include "Containers/UnrealString.h"

class UFortGameFeaturePluginManager;
class IAbilitySystemInterface;
class UFortAbilitySet;

class UFortGlobals : public UObject
{
public:
    static UClass* StaticClass();

    static UFortGlobals* Get();

    static bool HasInitializePlayerGameplayAbilities();

    static void InitializePlayerGameplayAbilities(IAbilitySystemInterface* PlayerStateOrProxy, UFortAbilitySet* AbilitySet);

    FString* GetBRMapFullName();

    UFortGameFeaturePluginManager* GetGameFeaturePluginManager() const;
};
