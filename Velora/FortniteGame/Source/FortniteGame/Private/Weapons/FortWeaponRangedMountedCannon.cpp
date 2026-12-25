#include "pch.h"
#include "Weapons/FortWeaponRangedMountedCannon.h"
#include "Weapons/FortMountedWeaponInterface.h"
#include "Athena/Vehicles/FortAthenaSKPushCannon.h"
#include "Pawns/FortPlayerPawn.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

void AFortWeaponRangedMountedCannon::ServerFireActorInCannon_Implementation(const TGameValue<FVector>& GameLaunchDir)
{
    DETOUR(AFortWeaponRangedMountedCannon, ServerFireActorInCannon_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedMountedCannon:ServerFireActorInCannon"))
        .Optional()
        .FindEither("call [rax+0x*]; mov rcx, [rsp+0x*]; xor rcx, rsp", "call [rax+0x*]; mov rax, [rsp+0x*]; xor rax, rsp")
        .LogSlot(TEXT("AFortWeaponRangedMountedCannon::ServerFireActorInCannon_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRangedMountedCannon"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedMountedCannon:ServerFireActorInCannon"))
        .Optional()
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("AFortWeaponRangedMountedCannon::ServerFireActorInCannon_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRangedMountedCannon"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedMountedCannon:ServerFireActorInCannon"))
        .Optional()
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("AFortWeaponRangedMountedCannon::ServerFireActorInCannon_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRangedMountedCannon"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedMountedCannon:ServerFireActorInCannon"))
        .Optional()
        .Find("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("AFortWeaponRangedMountedCannon::ServerFireActorInCannon_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRangedMountedCannon"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedMountedCannon:ServerFireActorInCannon"))
        .Optional()
        .Find("setnz *; *; add r*, r*")
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("AFortWeaponRangedMountedCannon::ServerFireActorInCannon_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRangedMountedCannon"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedMountedCannon:ServerFireActorInCannon"))
        .Optional()
        .Find("call r8; test al, al")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortWeaponRangedMountedCannon::ServerFireActorInCannon_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRangedMountedCannon"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortWeaponRangedMountedCannon")));

    ShouldFireRiderInCannon(GameLaunchDir.Get(), true);
}

bool AFortWeaponRangedMountedCannon::ShouldFireRiderInCannon(const FVector& LaunchDir, bool bFireRider)
{
    static auto FortMountedWeaponInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortMountedWeaponInterface"));

    auto MountedWeaponInterface = (IFortMountedWeaponInterface*)GetInterfaceAddress(FortMountedWeaponInterface);

    if (!MountedWeaponInterface || !MountedWeaponInterface->GetHostVehicleCached())
        return false;

    auto PlayerPawn = Cast<AFortPlayerPawn>(GetInstigator());

    if (!PlayerPawn)
        return false;

    if (auto PushCannon = Cast<AFortAthenaSKPushCannon>(PlayerPawn->GetVehicle()))
    {
        if (!PushCannon->GetPawnAtSeat(1))
            return false;

        if (bFireRider && HasAuthority())
            PushCannon->ServerLaunchActorInBarrel(LaunchDir);

        return true;
    }

    return false;
}
