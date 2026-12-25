#pragma once

class FString;

class FFortLoadingScreenManager
{
public:
    void HideLoadingScreen();

    bool ShouldShowLoadingScreen(FString& OutDebugReason);
};
