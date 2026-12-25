#include "pch.h"
#include "GameFramework/Pawn.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* APawn::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.Pawn"));

    return Class;
}

AController* APawn::GetController() const
{
    static auto Controller = GetClass()->FindPropertyByName(FName(TEXT("Controller")));

    return *Controller->ContainerPtrToValuePtr<AController*>(this);
}

APlayerState* APawn::GetPlayerState() const
{
    static auto PlayerState = GetClass()->FindPropertyByName(FName(TEXT("PlayerState")));

    return *PlayerState->ContainerPtrToValuePtr<APlayerState*>(this);
}

UActorComponent* APawn::GetMovementComponent() const
{
    static auto GetMovementComponent = Anchor::VirtualFunction<UActorComponent* (*)(const APawn*)>(TEXT("APawn::GetMovementComponent"))
        .Exec(TEXT("/Script/Engine.Pawn:GetMovementComponent"))
        .Find("call [rax+0x*]")
        .Get();

    return GetMovementComponent(this);
}

void APawn::AddMovementInput(const FVector& WorldDirection, float ScaleValue, bool bForce)
{
    static auto AddMovementInput = Anchor::VirtualFunction<void (*)(APawn*, const TGameValue<FVector>&, float, bool)>(TEXT("APawn::AddMovementInput"))
        .Exec(TEXT("/Script/Engine.Pawn:AddMovementInput"))
        .Find("setnz *")
        .Find("call [*+0x*]")
        .Get();

    AddMovementInput(this, WorldDirection, ScaleValue, bForce);
}
