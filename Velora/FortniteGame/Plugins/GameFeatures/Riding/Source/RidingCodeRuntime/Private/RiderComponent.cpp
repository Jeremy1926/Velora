#include "pch.h"
#include "RiderComponent.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* URiderComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/RidingCodeRuntime.RiderComponent"));

    return Class;
}

bool URiderComponent::IsExitRidingFromInputPrevented() const
{
    static auto bPreventExitRidingFromInput = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bPreventExitRidingFromInput")));

    return bPreventExitRidingFromInput->GetPropertyValue_InContainer(this);
}

bool URiderComponent::StopRidingActor(bool bLaunchRider, bool bFindDismountLocation, bool bIsJumpExit, bool bIgnoreOutro)
{
    static auto StopRidingActor = Anchor::VirtualFunction<bool (*)(URiderComponent*, bool, bool, bool, bool)>(TEXT("URiderComponent::StopRidingActor"))
        .Exec(TEXT("/Script/RidingCodeRuntime.RiderComponent:StopRidingActor"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .Get();

    return StopRidingActor(this, bLaunchRider, bFindDismountLocation, bIsJumpExit, bIgnoreOutro);
}

void URiderComponent::ServerRidingExit_Implementation()
{
    DETOUR(URiderComponent, ServerRidingExit_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/RidingCodeRuntime.RiderComponent:ServerRidingExit"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/RidingCodeRuntime.Default__RiderComponent"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    StopRidingActor(true, true, false);
}

void URiderComponent::ServerRidingExitWithParams_Implementation(bool bLaunchRider, bool bFindDismountLocation, bool bInIsJumpExit, bool bIgnoreOutro)
{
    DETOUR(URiderComponent, ServerRidingExitWithParams_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/RidingCodeRuntime.RiderComponent:ServerRidingExitWithParams"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/RidingCodeRuntime.Default__RiderComponent"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    StopRidingActor(bLaunchRider, bFindDismountLocation, bInIsJumpExit, bIgnoreOutro);
}
