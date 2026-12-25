#pragma once

#include "GameFramework/CharacterMovementComponent.h"

class IFortVehicleInterface;

enum class EFortCustomMovement : uint8
{
    Default,
    Driving,
    Passenger,
    Parachuting,
    Skydiving,
};

struct FFortMovementMode_BaseExtRuntimeData
{
    void** VTable;
    int32 LogicID;
    uint8 RuntimeID;
    bool bForceManualActivation;
    bool bForceManualEnd;
};

class IFortMovement_ExternalZiplineProvider
{
public:
    bool ShouldUsePawnZiplineState() const;

    void SetWantsToGoFromVehicleToZipline(bool bInWantsToGoFromVehicleToZipline);

    void SetVehicleBeforeZipline(IFortVehicleInterface* InVehicle);
};

class UFortMovementComp_Character : public UCharacterMovementComponent
{
public:
    static UClass* StaticClass();

    float GetMaxSpeed() const;

    void MoveAutonomous(float ClientTimeStamp, float DeltaTime, uint8 CompressedFlags, const FVector& NewAccel);

    void ServerUpdateReceivedPackMovementModeExtension();
};
