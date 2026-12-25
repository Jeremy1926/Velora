#pragma once

#include "UObject/Object.h"

class AActor;
struct FActorComponentTickFunction;

class UActorComponent : public UObject
{
public:
    static UClass* StaticClass();

    AActor* GetOwner() const;

    void RegisterComponent();

    void RegisterComponentTickFunctions(bool bRegister);

    void SetComponentTickEnabled(bool bEnabled);

    bool IsComponentTickEnabled() const;

    FActorComponentTickFunction& GetPrimaryComponentTick();
};
