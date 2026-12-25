#include "pch.h"
#include "Building/BuildingGameplayActorConsumable.h"
#include "Engine/EngineTypes.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

bool ABuildingGameplayActorConsumable::GetSpawnerCalculateRandomRotation() const
{
    static auto bSpawnerCalculateRandomRotation = (UBoolProperty*)((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingGameplayActorConsumable")))->FindPropertyByName(FName(TEXT("bSpawnerCalculateRandomRotation")));

    return bSpawnerCalculateRandomRotation && bSpawnerCalculateRandomRotation->GetPropertyValue_InContainer(this);
}

UClass* ABuildingGameplayActorLockOnConsumable::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingGameplayActorLockOnConsumable"));

    return Class;
}

void ABuildingGameplayActorLockOnConsumable::ClearInteractingPawn()
{
    GetInteractingPawn() = nullptr;
    FlushNetDormancy();
}

AFortPlayerPawn*& ABuildingGameplayActorLockOnConsumable::GetInteractingPawn()
{
    static auto InteractingPawn = StaticClass()->FindPropertyByName(FName(TEXT("InteractingPawn")));

    return *InteractingPawn->ContainerPtrToValuePtr<AFortPlayerPawn*>(this);
}

FTimerHandle& ABuildingGameplayActorLockOnConsumable::GetInteractingPawnTimerHandle()
{
    return *(FTimerHandle*)((uint8*)&GetInteractingPawn() - FTimerHandle::GetTypeSize());
}
