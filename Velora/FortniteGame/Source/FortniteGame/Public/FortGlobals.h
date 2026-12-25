#pragma once

#include "UObject/Object.h"
#include "Containers/Array.h"
#include "Containers/UnrealString.h"
#include "Delegates/Delegate.h"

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

    static bool InstallVerseURIs(const TArray<FString>& VerseURIs, const TDelegate<void(const void*)>& OnComplete);

    FString* GetBRMapFullName();

    UFortGameFeaturePluginManager* GetGameFeaturePluginManager() const;
};
