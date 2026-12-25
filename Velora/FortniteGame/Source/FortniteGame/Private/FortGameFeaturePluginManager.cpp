#include "pch.h"
#include "FortGameFeaturePluginManager.h"
#include "FortGlobals.h"
#include "GameFeaturesSubsystem.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

static bool bBattleRoyaleInstalled = false;

UClass* UFortGameFeaturePluginManager::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGameFeaturePluginManager"));

    return Class;
}

UFortGameFeaturePluginManager* UFortGameFeaturePluginManager::Get()
{
    auto Globals = UFortGlobals::Get();

    if (auto GameFeaturePluginManager = Globals ? Globals->GetGameFeaturePluginManager() : nullptr)
        return GameFeaturePluginManager;

    auto GameFeaturesSubsystem = StaticClass() ? UGameFeaturesSubsystem::Get() : nullptr;

    return GameFeaturesSubsystem ? Cast<UFortGameFeaturePluginManager>(GameFeaturesSubsystem->GetGameSpecificPolicies()) : nullptr;
}

bool UFortGameFeaturePluginManager::IsLoadingBuiltInGameFeaturePlugins() const
{
    static auto NumBuiltInGameFeaturePluginLoads = Anchor::Offset(TEXT("UFortGameFeaturePluginManager::NumBuiltInGameFeaturePluginLoads"))
        .String(TEXT("LoadBuiltInGameFeaturePlugins"))
        .Start()
        .Find("inc dword ptr [rcx+0x*]")
        .Optional()
        .Get();

    return NumBuiltInGameFeaturePluginLoads > 0 && *(const int32*)((const uint8*)this + NumBuiltInGameFeaturePluginLoads) > 0;
}

void UFortGameFeaturePluginManager::OnBattleRoyaleInstalled(const void* Result)
{
    UE_LOG(LogVelora, Log, TEXT("Battle Royale game features installed"));

    bBattleRoyaleInstalled = true;
}

bool UFortGameFeaturePluginManager::InstallBattleRoyale()
{
    static auto InitialAllowedClientBuiltInGFPRoots = StaticClass()->FindPropertyByName(FName(TEXT("InitialAllowedClientBuiltInGFPRoots")));
    static bool bRequested = false;
    static bool bLoadStarted = false;

    if (!InitialAllowedClientBuiltInGFPRoots)
        return true;

    if (IsLoadingBuiltInGameFeaturePlugins())
        return false;

    if (!bRequested)
    {
        bRequested = true;

        TArray<FString> VerseURIs;
        VerseURIs.Add(FString(TEXT("/Fortnite.com/GameFeatures/BRRoot")));

        if (!UFortGlobals::InstallVerseURIs(VerseURIs, TDelegate<void(const void*)>::CreateStatic(&OnBattleRoyaleInstalled)))
            bBattleRoyaleInstalled = bLoadStarted = true;

        return bLoadStarted;
    }

    if (!bBattleRoyaleInstalled)
        return false;

    if (!bLoadStarted)
    {
        bLoadStarted = true;
        return false;
    }

    return true;
}

void UFortGameFeaturePluginManager::GetGameFeatureDataForActivePlugins(TArray<UFortGameFeatureData*>& OutGameFeatureDatas) const
{
    static auto GetGameFeatureDataForActivePlugins = Anchor::Function<void (*)(const UFortGameFeaturePluginManager*, TArray<UFortGameFeatureData*>&)>(TEXT("UFortGameFeaturePluginManager::GetGameFeatureDataForActivePlugins"))
        .String(TEXT(" - Adding preload object: '%s'"))
        .Start()
        .Find("call 0x*; mov rcx, rax; lea rdx, [*]; call 0x*; lea rdx, [*]; mov rcx, *; call 0x*")
        .Call(2)
        .Optional()
        .Get();

    if (GetGameFeatureDataForActivePlugins)
        GetGameFeatureDataForActivePlugins(this, OutGameFeatureDatas);
}
