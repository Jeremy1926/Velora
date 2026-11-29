#pragma once

#include "Containers/UnrealString.h"
#include "GameFramework/OnlineReplStructs.h"

class FUniqueNetId;

class FBaseServiceMcp
{
public:
    FString GetEOSAuth(const FUniqueNetId& UserId) const;

    static FUniqueNetIdRepl& GetHostUniqueId();
};
