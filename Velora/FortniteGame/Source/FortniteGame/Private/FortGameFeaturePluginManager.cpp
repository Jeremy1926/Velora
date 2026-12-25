#include "pch.h"
#include "FortGameFeaturePluginManager.h"
#include "FortGlobals.h"
#include "Scanner.h"

UFortGameFeaturePluginManager* UFortGameFeaturePluginManager::Get()
{
    auto Globals = UFortGlobals::Get();

    return Globals ? Globals->GetGameFeaturePluginManager() : nullptr;
}

bool UFortGameFeaturePluginManager::LoadDeferredBuiltInGameFeaturePlugins()
{
    static auto LoadDeferredBuiltInGameFeaturePlugins = Anchor::Function<void (*)(UFortGameFeaturePluginManager*)>(TEXT("UFortGameFeaturePluginManager::LoadDeferredBuiltInGameFeaturePlugins"))
        .Pattern("E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? 80 BE ? ? 00 00 00 0F 85 ? ? ? ? C6 86 ? ? 00 00 01 80 3D ? ? ? ? 04")
        .Start()
        .Optional()
        .Get();

    if (!LoadDeferredBuiltInGameFeaturePlugins)
        return true;

    static auto DeferredLoadState = (int32)Anchor::Offset(TEXT("UFortGameFeaturePluginManager::DeferredLoadState"))
        .At((const void*)LoadDeferredBuiltInGameFeaturePlugins)
        .Find("cmp byte ptr [r*+0x*], 0x0; jnz 0x*")
        .Disp();

    if (DeferredLoadState <= 0)
        return true;

    auto& State = *((uint8*)this + DeferredLoadState);

    if (State == 0)
    {
        LoadDeferredBuiltInGameFeaturePlugins(this);

        UE_LOG(LogVelora, Log, TEXT("Loading the deferred game feature plugins, state %d"), State);
    }

    return State != 1;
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
