#pragma once

#include "Components/ActorComponent.h"
#include "FortInteractInterface.h"
#include "UObject/ScriptInterface.h"

class AFortPlayerController;

class ISpawnMachineInterface
{
public:
    static UClass* StaticClass();

    void BeginResurrectionInteraction(AFortPlayerController* PlayerController, EInteractionBeingAttempted InteractionBeingAttempted);

    void InterruptResurrectionInteraction(AFortPlayerController* PlayerController, bool bForceInterrupt);
};

class UAthenaResurrectionComponent : public UActorComponent
{
public:
    static UClass* StaticClass();

    bool& GetEnhancedResurrectionRequest();

    bool DoesPlayerHaveEnoughResourceForEnhancedResurrection(int32& OutEnhancedResurrectionResourceCost, int32& OutPlayerResourceAmount) const;

    void ServerOnBeginResurrectionInteraction_Implementation(TScriptInterface<ISpawnMachineInterface> SpawnMachine, EInteractionBeingAttempted InteractionBeingAttempted);

    void ServerOnInterruptResurrectionInteraction_Implementation(TScriptInterface<ISpawnMachineInterface> SpawnMachine);

    void ServerOnSetEnhancedResurrectionRequest_Implementation(bool bRequestValue);
};
