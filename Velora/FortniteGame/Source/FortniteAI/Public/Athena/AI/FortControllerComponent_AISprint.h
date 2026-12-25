#pragma once

#include "Components/ActorComponent.h"
#include "Containers/Array.h"
#include "UObject/WeakObjectPtr.h"

class UFortControllerComponent_AISprint : public UActorComponent
{
public:
    void AddSprintRequester(UObject* Requester);

    void RemoveSprintRequester(UObject* Requester);

    void UpdateSprint();

    TArray<TWeakObjectPtr<UObject>>& GetSprintRequesters();
};
