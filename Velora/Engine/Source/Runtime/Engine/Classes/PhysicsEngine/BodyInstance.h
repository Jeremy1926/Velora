#pragma once

#include "UObject/WeakObjectPtr.h"

class UBodySetup;
class UBodySetupCore;

struct FBodyInstanceCore
{
    const TWeakObjectPtr<UBodySetupCore>& GetBodySetupCore() const;
};

struct FBodyInstance : public FBodyInstanceCore
{
    UBodySetup* GetBodySetup() const
    {
        return (UBodySetup*)GetBodySetupCore().Get();
    }
};
