#pragma once

#include "Weapons/FortWeapon.h"

struct FHitResult;

class AFortWeaponPickaxeAthena : public AFortWeapon
{
public:
    static UClass* StaticClass();

    void ServerOnPlayWeakpointHitFX_Implementation();

    void MulticastOnPlayWeakpointHitFX();

    void MulticastOnPlayWeakpointHitFX_Implementation();

    void ServerSetHitWeakSpot_Implementation(const FHitResult& HitResult);

    void MulticastSetHitWeakSpot(const FHitResult& HitResult);

    void MulticastSetHitWeakSpot_Implementation(const FHitResult& HitResult);
};
