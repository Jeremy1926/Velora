#pragma once

#include "Containers/UnrealString.h"
#include "GameFramework/OnlineReplStructs.h"

class FUniqueNetId;

class FBaseServiceMcp
{
public:
    FString GetEOSAuth(const FUniqueNetId& UserId) const;

    static void CacheHostEOSAuth(const FUniqueNetIdRepl& HostUniqueId);

private:
    static FString& GetHostEOSAuth();

    static FString* (*GetClientAuthTokenDelegate())(const void*, FString*);
};
