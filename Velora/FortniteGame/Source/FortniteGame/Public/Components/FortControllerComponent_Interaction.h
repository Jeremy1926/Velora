#pragma once

#include "Components/ActorComponent.h"
#include "FortInteractInterface.h"

class APawn;

class UFortControllerComponent_Interaction : public UActorComponent
{
public:
    static UClass* StaticClass();

    float GetInteractDistance() const;

    AFortPlayerPawn* GetMyFortPawn() const;

    bool BP_ServerAttemptInteractInternal(APawn* InteractingPawn, float InInteractDistance, AActor* ReceivingActor, UPrimitiveComponent* InteractComponent, ETInteractionType InteractType, UObject* OptionalObjectData, EInteractionBeingAttempted InteractionBeingAttempted);

    void ServerAttemptInteract_Implementation(AActor* ReceivingActor, UPrimitiveComponent* InteractComponent, ETInteractionType InteractType, UObject* OptionalObjectData, EInteractionBeingAttempted InteractionBeingAttempted, int32 RequestId);

    void UpdateStartInteractTime();

    void ServerUpdateStartInteractTime_Implementation();

    void ResetStartInteractTime();

    void ServerResetStartInteractTime_Implementation();
};
