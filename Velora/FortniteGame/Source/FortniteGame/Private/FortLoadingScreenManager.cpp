#include "pch.h"
#include "FortLoadingScreenManager.h"
#include "Scanner.h"

void FFortLoadingScreenManager::HideLoadingScreen()
{
    static auto HideLoadingScreen = Anchor::Function<void (*)(FFortLoadingScreenManager*)>(TEXT("FFortLoadingScreenManager::HideLoadingScreen"))
        .String(TEXT("Hiding loading screen when 'IsShowingInitialLoadingScreen()' is true."))
        .Start()
        .Get();

    HideLoadingScreen(this);
}
