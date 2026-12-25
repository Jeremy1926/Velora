#include "pch.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

void UCharacterMovementComponent::SetMovementMode(EMovementMode NewMovementMode, uint8 NewCustomMode)
{
    static auto SetMovementMode = Anchor::VirtualFunction<void (*)(UCharacterMovementComponent*, EMovementMode, uint8)>(TEXT("UCharacterMovementComponent::SetMovementMode"))
        .Exec(TEXT("/Script/Engine.CharacterMovementComponent:SetMovementMode"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.CharacterMovementComponent:SetMovementMode"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.CharacterMovementComponent:SetMovementMode"))
        .Find("call [rax+0x*]")
        .Get();

    SetMovementMode(this, NewMovementMode, NewCustomMode);
}

bool UCharacterMovementComponent::GetCheatFlying() const
{
    static auto bCheatFlying = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bCheatFlying")));

    return bCheatFlying->GetPropertyValue_InContainer(this);
}

void UCharacterMovementComponent::SetCheatFlying(bool bInCheatFlying)
{
    static auto bCheatFlying = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bCheatFlying")));

    bCheatFlying->SetPropertyValue_InContainer(this, bInCheatFlying);
}

EMovementMode UCharacterMovementComponent::GetMovementMode() const
{
    static auto MovementMode = GetClass()->FindPropertyByName(FName(TEXT("MovementMode")));

    return (EMovementMode)*MovementMode->ContainerPtrToValuePtr<uint8>(this);
}

uint8 UCharacterMovementComponent::GetCustomMovementMode() const
{
    static auto CustomMovementMode = GetClass()->FindPropertyByName(FName(TEXT("CustomMovementMode")));

    return *CustomMovementMode->ContainerPtrToValuePtr<uint8>(this);
}

bool UCharacterMovementComponent::IsFalling() const
{
    static auto IsFalling = Anchor::VirtualFunction<bool (*)(void*)>(TEXT("INavMovementInterface::IsFalling"))
        .Exec(TEXT("/Script/Engine.NavMovementComponent:IsFalling"))
        .Find("add rcx, 0x*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    static auto NavMovementInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.NavMovementInterface"));

    return IsFalling(((UCharacterMovementComponent*)this)->GetInterfaceAddress(NavMovementInterface));
}

float UCharacterMovementComponent::GetMaxFlySpeed() const
{
    static auto MaxFlySpeed = GetClass()->FindPropertyByName(FName(TEXT("MaxFlySpeed")));

    return *MaxFlySpeed->ContainerPtrToValuePtr<float>(this);
}

void UCharacterMovementComponent::SetMaxFlySpeed(float InMaxFlySpeed)
{
    static auto MaxFlySpeed = GetClass()->FindPropertyByName(FName(TEXT("MaxFlySpeed")));

    *MaxFlySpeed->ContainerPtrToValuePtr<float>(this) = InMaxFlySpeed;
}

FVector UCharacterMovementComponent::GetVelocity() const
{
    static auto Velocity = GetClass()->FindPropertyByName(FName(TEXT("Velocity")));

    return Velocity->GetPropertyValue_InContainer<FVector>(this);
}
