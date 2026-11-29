#pragma once

#include "Engine/Engine.h"

class UGameInstance;
class ULocalPlayer;

class UGameEngine : public UEngine
{
public:
    UGameInstance* GetGameInstance() const;

    void Tick(float DeltaSeconds, bool bIdleMode);

    static inline ULocalPlayer* FrontendPlayer = nullptr;
};
