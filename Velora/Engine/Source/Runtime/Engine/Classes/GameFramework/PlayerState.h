#pragma once

#include "GameFramework/Info.h"
#include "GameFramework/OnlineReplStructs.h"

class APlayerState : public AInfo
{
public:
    const FUniqueNetIdRepl& GetUniqueId() const;

    bool IsABot() const;

    bool IsSpectator() const;
};
