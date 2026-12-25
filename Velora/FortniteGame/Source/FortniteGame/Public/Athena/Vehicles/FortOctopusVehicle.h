#pragma once

#include "Athena/Vehicles/FortAthenaVehicle.h"
#include "Math/Vector.h"

struct FNetTowhookAttachState;

class AFortOctopusVehicle : public AFortAthenaVehicle
{
public:
    void ServerUpdateTowhook_Implementation(const TGameValue<FVector>& GameNetTowhookAimDir);

    void ServerBreakTowhook_Implementation();

    void ServerSetTowhookAttachState_Implementation(const FNetTowhookAttachState& InTowhookAttachState);
};
