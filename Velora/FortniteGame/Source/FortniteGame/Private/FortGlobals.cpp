#include "pch.h"
#include "FortGlobals.h"
#include "Engine/Engine.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortGlobals::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGlobals"));

    return Class;
}

UFortGlobals* UFortGlobals::Get()
{
    return Cast<UFortGlobals>(GEngine->GetGameSingleton());
}

bool UFortGlobals::HasInitializePlayerGameplayAbilities()
{
    static auto bHasInitializePlayerGameplayAbilities = Anchor::Exists()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Or()
        .String(TEXT("[%s]  - with invalid PlayerStateOrProxy!"))
        .Start()
        .Get();

    return bHasInitializePlayerGameplayAbilities;
}

void UFortGlobals::InitializePlayerGameplayAbilities(IAbilitySystemInterface* PlayerStateOrProxy, UFortAbilitySet* AbilitySet)
{
    static auto InitializePlayerGameplayAbilities = Anchor::Function<void (*)(IAbilitySystemInterface*, UFortAbilitySet*)>(TEXT("UFortGlobals::InitializePlayerGameplayAbilities"))
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Or()
        .String(TEXT("[%s]  - with invalid PlayerStateOrProxy!"))
        .Start()
        .Get();

    InitializePlayerGameplayAbilities(PlayerStateOrProxy, AbilitySet);
}

bool UFortGlobals::InstallVerseURIs(const TArray<FString>& VerseURIs, const TDelegate<void(const void*)>& OnComplete)
{
    static auto InstallVerseURIs = Anchor::Function<void (*)(const TArray<FString>&, TDelegate<void(const void*)>, int32)>(TEXT("UFortGlobals::InstallVerseURIs"))
        .Native(TEXT("/Script/FortniteGame.FortGlobals:K2_InstallVerseURIs"))
        .Find("mov r8d, 0xffffffff; call 0x*")
        .Call()
        .Optional()
        .Get();

    if (!InstallVerseURIs)
        return false;

    InstallVerseURIs(VerseURIs, OnComplete, -1);

    return true;
}

FString* UFortGlobals::GetBRMapFullName()
{
    static auto BRMapFullName = GetClass()->FindPropertyByName(FName(TEXT("BRMapFullName")));

    return BRMapFullName ? BRMapFullName->ContainerPtrToValuePtr<FString>(this) : nullptr;
}

UFortGameFeaturePluginManager* UFortGlobals::GetGameFeaturePluginManager() const
{
    static auto GameFeaturePluginManager = GetClass()->FindPropertyByName(FName(TEXT("GameFeaturePluginManager")));

    return GameFeaturePluginManager ? *GameFeaturePluginManager->ContainerPtrToValuePtr<UFortGameFeaturePluginManager*>(this) : nullptr;
}
