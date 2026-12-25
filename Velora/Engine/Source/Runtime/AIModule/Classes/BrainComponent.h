#pragma once

#include "Components/ActorComponent.h"

class AAIController;
class UBlackboardComponent;

class UBrainComponent : public UActorComponent
{
public:
    static UClass* StaticClass();

    AAIController* GetAIOwner() const;

    UBlackboardComponent* GetBlackboardComponent() const;
};
