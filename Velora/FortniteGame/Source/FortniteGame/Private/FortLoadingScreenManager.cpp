#include "pch.h"
#include "FortLoadingScreenManager.h"
#include "Scanner.h"
#include "Detour.h"

void FFortLoadingScreenManager::HideLoadingScreen()
{
    static auto HideLoadingScreen = Anchor::Function<void (*)(FFortLoadingScreenManager*)>(TEXT("FFortLoadingScreenManager::HideLoadingScreen"))
        .String(TEXT("Hiding loading screen when 'IsShowingInitialLoadingScreen()' is true."))
        .Start()
        .Get();

    HideLoadingScreen(this);
}

bool FFortLoadingScreenManager::ShouldShowLoadingScreen(FString& OutDebugReason)
{
    DETOUR(FFortLoadingScreenManager, ShouldShowLoadingScreen, Anchor::Hook()
        .If(::Anchor::String(TEXT("Hiding loading screen when 'IsShowingInitialLoadingScreen()' is true.")).Start().Get() == ::Anchor::String(TEXT("Showing loading screen when 'IsShowingInitialLoadingScreen()' is true.")).Start().Get())
        .String(TEXT("We don't have an owning game instance"))
        .Start()
        .Optional()
        .Inline());

    return false;
}
