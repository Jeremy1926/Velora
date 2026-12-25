#pragma once

#include "Weapons/FortWeapon.h"
#include "Math/Vector.h"

struct FHitResult;

class AFortWeaponRanged : public AFortWeapon
{
public:
    static UClass* StaticClass();

    void ServerNotifyPawnHit_Implementation(const FHitResult& Hit);

    bool HasLightweightProjectile() const;

    void ServerLWProjectile_EndActiveAbility_Implementation(float FiringTimestamp);

    void MulticastLWProjectile_EndActiveAbility(float FiringTimestamp);

    void MulticastLWProjectile_EndActiveAbility_Implementation(float FiringTimestamp);

    void ServerLWProjectile_SetDamageStartAndDirection_Implementation(const TGameValue<FVector>& InDamageStart, const TGameValue<FVector>& InDamageDirection);

    void ServerStopProjectileRequest_Implementation();

    void MulticastStopProjectileRequestUnreliable();

    void MulticastStopProjectileRequestUnreliable_Implementation();

    void ServerSetMuzzleTraceNearWall_Implementation(bool bIsNearWall);

    void ServerNotifySDPHit_Implementation(const FHitResult& Hit, int32 PropId);

    void ServerTriggerManualVenting_Implementation();

    void SetIsManuallyVenting(bool bManuallyVenting);

    void ClientFixOverheatState_Implementation(EFortWeaponOverheatState NewOverheatState);
};
