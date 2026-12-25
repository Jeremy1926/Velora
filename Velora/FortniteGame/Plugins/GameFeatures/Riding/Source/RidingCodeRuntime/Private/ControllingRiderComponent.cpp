#include "pch.h"
#include "ControllingRiderComponent.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UControllingRiderComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/RidingCodeRuntime.ControllingRiderComponent"));

    return Class;
}

void UControllingRiderComponent::CancelSprint()
{
    static auto CancelSprint = Anchor::Function<void (*)(UControllingRiderComponent*)>(TEXT("UControllingRiderComponent::CancelSprint"))
        .Exec(TEXT("/Script/RidingCodeRuntime.ControllingRiderComponent:CancelSprint"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp 0x*")
        .Target()
        .Get();

    CancelSprint(this);
}

void UControllingRiderComponent::OnSprintCanceled_Implementation()
{
    DETOUR(UControllingRiderComponent, OnSprintCanceled_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/RidingCodeRuntime.ControllingRiderComponent:OnSprintCanceled"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/RidingCodeRuntime.Default__ControllingRiderComponent"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    CancelSprint();
}

void UControllingRiderComponent::ServerUpdateControlInputStateReliable_Implementation(FRidingControlInputStateReliable InputState)
{
    DETOUR(UControllingRiderComponent, ServerUpdateControlInputStateReliable_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/RidingCodeRuntime.ControllingRiderComponent:ServerUpdateControlInputStateReliable"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/RidingCodeRuntime.Default__ControllingRiderComponent"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto SetReliableState = Anchor::Function<bool (*)(void*, const FRidingControlInputStateReliable&)>(TEXT("FRidingControlInputState::SetReliableState"))
        .Exec(TEXT("/Script/RidingCodeRuntime.ControllingRiderComponent:OnRep_ControlInputReliable"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    static auto ReplicatedControlInputState = StaticClass()->FindPropertyByName(FName(TEXT("ReplicatedControlInputState")));
    static auto ReplicatedControlInputStateReliable = StaticClass()->FindPropertyByName(FName(TEXT("ReplicatedControlInputStateReliable")));

    if (SetReliableState(ReplicatedControlInputState->ContainerPtrToValuePtr<void>(this), InputState))
        *ReplicatedControlInputStateReliable->ContainerPtrToValuePtr<FRidingControlInputStateReliable>(this) = InputState;
}

void UControllingRiderComponent::ServerUpdateControlInputStateUnreliable_Implementation(FRidingControlInputStateUnreliable InputState)
{
    DETOUR(UControllingRiderComponent, ServerUpdateControlInputStateUnreliable_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/RidingCodeRuntime.ControllingRiderComponent:ServerUpdateControlInputStateUnreliable"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/RidingCodeRuntime.Default__ControllingRiderComponent"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto SetUnreliableState = Anchor::Function<void (*)(void*, const FRidingControlInputStateUnreliable&)>(TEXT("FRidingControlInputState::SetUnreliableState"))
        .Exec(TEXT("/Script/RidingCodeRuntime.ControllingRiderComponent:OnRep_ControlInputUnreliable"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    static auto ReplicatedControlInputState = StaticClass()->FindPropertyByName(FName(TEXT("ReplicatedControlInputState")));
    static auto ReplicatedControlInputStateUnreliable = StaticClass()->FindPropertyByName(FName(TEXT("ReplicatedControlInputStateUnreliable")));

    SetUnreliableState(ReplicatedControlInputState->ContainerPtrToValuePtr<void>(this), InputState);

    *ReplicatedControlInputStateUnreliable->ContainerPtrToValuePtr<FRidingControlInputStateUnreliable>(this) = InputState;
}
