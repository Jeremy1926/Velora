#pragma once

#include "UObject/Object.h"

enum class EContextCredentials : int32
{
    Client,
    DedicatedServer,
    Cheater,
    Public,
};

class UMcpProfile : public UObject
{
};

class UMcpProfileGroup : public UObject
{
public:
    void SendRequestNow(const void* Request, EContextCredentials Context);
};
