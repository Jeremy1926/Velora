#pragma once

#include "GameFramework/GameSession.h"

class UObject;
struct FUniqueNetIdRepl;

class AFortGameSession : public AGameSession
{
public:
    static void OpenMatchLevel(const UObject* WorldContextObject);

    void Restart();

    bool ValidateAuth(const FUniqueNetIdRepl& UniqueId, uint8 AuthType);
};
