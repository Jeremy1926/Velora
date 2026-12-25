#pragma once

#include "Components/ActorComponent.h"
#include "Math/Vector.h"

struct FHitResult;

class UFortWeaponComponent_Swinging : public UActorComponent
{
public:
    static UClass* StaticClass();

    void ServerSetTargetingResults_Implementation(const FHitResult& HitResult, bool bHitSomething);

    bool IsValidTargetPosition(const FVector& TargetPosition) const;
};
