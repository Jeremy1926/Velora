#pragma once

#include "Components/ActorComponent.h"

class AFortWeapon;
class UFortWorldItem;

class UFortOffhandComponent : public UActorComponent
{
public:
    static UClass* StaticClass();

    void EquipOffhandWeapon(UFortWorldItem* Item);

    AFortWeapon* GetCurrentEquippedOffhandWeapon() const;
};
