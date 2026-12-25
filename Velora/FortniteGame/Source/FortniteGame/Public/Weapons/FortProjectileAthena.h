#pragma once

#include "GameFramework/Actor.h"

struct FHitResult;
class UPrimitiveComponent;

class AFortGameplayEffectDeliveryActor : public AActor
{
public:
    void DoExplosion();

    void DoExplosionAsync();
};

class AFortProjectileBase : public AFortGameplayEffectDeliveryActor
{
public:
    void InternalOnTouched(bool bOverlap, AActor* OtherActor, UPrimitiveComponent* OtherComp, const FHitResult& Hit);
};

class AFortProjectileAthena : public AFortProjectileBase
{
public:
    static UClass* StaticClass();

    void ServerNotifyPawnHit_Implementation(const FHitResult& Hit);
};
