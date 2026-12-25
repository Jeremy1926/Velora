#pragma once

#include "Components/ActorComponent.h"

class UBlackboardComponent;

class UBrainComponent : public UActorComponent
{
public:
    static UClass* StaticClass();

    UBlackboardComponent* GetBlackboardComponent() const;
};
