#include "pch.h"
#include "ControllableRidableComponent.h"
#include "RiderComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UControllableRidableComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/RidingCodeRuntime.ControllableRidableComponent"));

    return Class;
}

URiderComponent* UControllableRidableComponent::GetPrimaryRider() const
{
    static auto ActiveRider = StaticClass()->FindPropertyByName(FName(TEXT("ActiveRider")));

    if (ActiveRider)
        return *ActiveRider->ContainerPtrToValuePtr<URiderComponent*>(this);

    static auto RiderSlots = StaticClass()->FindPropertyByName(FName(TEXT("RiderSlots")));
    static auto Array = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/RidingCodeRuntime.RiderSlotDataArray")))->FindPropertyByName(FName(TEXT("Array")));
    static auto Rider = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/RidingCodeRuntime.RiderSlotData")))->FindPropertyByName(FName(TEXT("Rider")));

    auto& Slots = *Array->ContainerPtrToValuePtr<TArray<uint8>>(RiderSlots->ContainerPtrToValuePtr<void>(this));

    return Slots.Num() > 0 ? *Rider->ContainerPtrToValuePtr<URiderComponent*>(Slots.GetData()) : nullptr;
}

void UControllableRidableComponent::ServerDoJumpExit_Implementation()
{
    DETOUR(UControllableRidableComponent, ServerDoJumpExit_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/RidingCodeRuntime.ControllableRidableComponent:ServerDoJumpExit"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/RidingCodeRuntime.Default__ControllableRidableComponent"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto Rider = GetPrimaryRider();
    auto Character = Cast<ACharacter>(GetOwner());
    auto CharacterMovement = Character ? Character->GetCharacterMovement() : nullptr;

    if (!Rider || !CharacterMovement || !CharacterMovement->IsFalling() || Rider->IsExitRidingFromInputPrevented())
        return;

    Rider->StopRidingActor(true, true, true);
}
