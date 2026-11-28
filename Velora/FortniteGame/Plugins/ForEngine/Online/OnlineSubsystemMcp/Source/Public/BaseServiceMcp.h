#pragma once

#include "Containers/UnrealString.h"

class FUniqueNetId;

class FBaseServiceMcp
{
public:
    FString GetEOSAuth(const FUniqueNetId& UserId) const;
};
