#pragma once

#include "Math/Vector.h"

class UClass;
class UObject;
struct FNavAgentProperties;

class INavAgentInterface
{
public:
    static UClass* StaticClass();

    static INavAgentInterface* Get(UObject* Agent);

    const FNavAgentProperties& GetNavAgentPropertiesRef() const;

    FVector GetNavAgentLocation() const;
};
