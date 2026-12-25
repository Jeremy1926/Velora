#include "pch.h"
#include "Athena/Vehicles/FortVehicleAimingWeaponComp.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortVehicleAimingWeaponComp::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleAimingWeaponComp"));

    return Class;
}

void UFortVehicleAimingWeaponComp::ServerSetAnimatedMuzzleLocation_Implementation(const TGameValue<FVector>& NewValue)
{
    DETOUR(UFortVehicleAimingWeaponComp, ServerSetAnimatedMuzzleLocation_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortVehicleAimingWeaponComp:ServerSetAnimatedMuzzleLocation"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UFortVehicleAimingWeaponComp::ServerSetAnimatedMuzzleLocation_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto AnimatedMuzzleLocation = StaticClass()->FindPropertyByName(FName(TEXT("AnimatedMuzzleLocation")));

    AnimatedMuzzleLocation->SetPropertyValue_InContainer(this, NewValue.Get());
}
