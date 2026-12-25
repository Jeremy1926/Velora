#include "pch.h"
#include "Engine/EngineTypes.h"
#include "PhysicsEngine/BodyInstance.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"

const TWeakObjectPtr<UBodySetupCore>& FBodyInstanceCore::GetBodySetupCore() const
{
    static auto BodyInstanceCore = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/PhysicsCore.BodyInstanceCore"));
    static auto bSimulatePhysics = BodyInstanceCore ? BodyInstanceCore->FindPropertyByName(FName(TEXT("bSimulatePhysics"))) : nullptr;
    static auto BodySetup = bSimulatePhysics ? bSimulatePhysics->GetOffset_ForInternal() - (int32)sizeof(TWeakObjectPtr<UBodySetupCore>) : (int32)sizeof(void*);

    return *(const TWeakObjectPtr<UBodySetupCore>*)((const uint8*)this + BodySetup);
}

FHitResult::FHitResult()
{
    FMemory::Memzero(this, GetTypeSize());
    GetTime() = 1.f;
}

UScriptStruct* FHitResult::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.HitResult"));

    return Struct;
}

int32 FHitResult::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

float& FHitResult::GetTime()
{
    static auto Time = StaticStruct()->FindPropertyByName(FName(TEXT("Time")));

    return *Time->ContainerPtrToValuePtr<float>(this);
}

FVector FHitResult::GetLocation()
{
    static auto Location = StaticStruct()->FindPropertyByName(FName(TEXT("Location")));

    return Location->GetPropertyValue_InContainer<FVector>(this);
}

TWeakObjectPtr<AActor>& FHitResult::GetActor()
{
    static auto Actor = StaticStruct()->FindPropertyByName(FName(TEXT("Actor")));
    static auto HitObjectHandle = StaticStruct()->FindPropertyByName(FName(TEXT("HitObjectHandle")));

    return *(Actor ? Actor : HitObjectHandle)->ContainerPtrToValuePtr<TWeakObjectPtr<AActor>>(this);
}

const TWeakObjectPtr<UPrimitiveComponent>& FHitResult::GetComponent() const
{
    static auto Component = StaticStruct()->FindPropertyByName(FName(TEXT("Component")));

    return *Component->ContainerPtrToValuePtr<TWeakObjectPtr<UPrimitiveComponent>>(this);
}

uint8 FHitResult::GetElementIndex() const
{
    static auto ElementIndex = StaticStruct()->FindPropertyByName(FName(TEXT("ElementIndex")));

    return *ElementIndex->ContainerPtrToValuePtr<uint8>(this);
}

bool FHitResult::GetBlockingHit() const
{
    static auto bBlockingHit = (UBoolProperty*)StaticStruct()->FindPropertyByName(FName(TEXT("bBlockingHit")));

    return bBlockingHit->GetPropertyValue_InContainer(this);
}
