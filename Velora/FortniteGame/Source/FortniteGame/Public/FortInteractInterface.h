#pragma once

#include "HAL/Platform.h"
#include "UObject/Object.h"
#include "UObject/WeakObjectPtr.h"

class AActor;
class AController;
class AFortPlayerController;
class AFortPlayerPawn;
class UClass;
class UPrimitiveComponent;
class UScriptStruct;

enum class ETInteractionType : uint8
{
    IT_NoInteraction,
    IT_Simple,
    IT_LongPress,
    IT_BuildingEdit,
    IT_BuildingImprovement,
    IT_TrapPlacement,
    IT_MAX
};

enum class EInteractionBeingAttempted : uint8
{
    FirstInteraction,
    SecondInteraction,
    AllInteraction
};

struct alignas(8) FInteractionType
{
    FInteractionType(AFortPlayerPawn* InRequestingPawn, ETInteractionType InInteractionType);

    FInteractionType(AFortPlayerPawn* InRequestingPawn, AFortPlayerController* InRequestingPlayerController, ETInteractionType InInteractionType);

    static UScriptStruct* StaticStruct();

    AController* GetController() const;

    EInteractionBeingAttempted& GetInteractionBeingAttempted();

    TWeakObjectPtr<UPrimitiveComponent>& GetInteractComponent();

    TWeakObjectPtr<UObject>& GetOptionalObjectData();

    ETInteractionType InteractionType;

private:
    uint8 Data[0x7F];
};

class IFortInteractInterface
{
public:
    static UClass* StaticClass();

    static IFortInteractInterface* GetInteractInterface(AActor* Actor);

    bool CanInteract(const FInteractionType& InteractType) const;

    bool CanInteractWithBlockedNativeAction(const FInteractionType& InteractType) const;

    bool ServerOnAttemptInteract(const FInteractionType& InteractType);
};

class UInteractionTypeContext : public UObject
{
public:
    static UClass* StaticClass();

    void SetInteractionType(const FInteractionType& InInteractionType);
};
