#pragma once

#include "Athena/Vehicles/FortAthenaVehicle.h"

class AFortDagwoodVehicle : public AFortAthenaVehicle
{
public:
    static UClass* StaticClass();

    void MakeInoperable();

    void MakeInoperable_Implementation();

    bool IsInoperable() const;

    void AddSpawningFuel();

    void OnRep_IsInoperable();
};
