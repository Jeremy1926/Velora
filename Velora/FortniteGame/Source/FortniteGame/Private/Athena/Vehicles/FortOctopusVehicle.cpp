#include "pch.h"
#include "Athena/Vehicles/FortOctopusVehicle.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

void AFortOctopusVehicle::ServerUpdateTowhook_Implementation(const TGameValue<FVector>& GameNetTowhookAimDir)
{
    DETOUR(AFortOctopusVehicle, ServerUpdateTowhook_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortOctopusVehicle:ServerUpdateTowhook"))
        .Optional()
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortOctopusVehicle::ServerUpdateTowhook_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortOctopusVehicle"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortOctopusVehicle:ServerUpdateTowhook"))
        .Optional()
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("AFortOctopusVehicle::ServerUpdateTowhook_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortOctopusVehicle"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortOctopusVehicle:ServerUpdateTowhook"))
        .Optional()
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortOctopusVehicle::ServerUpdateTowhook_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortOctopusVehicle"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortOctopusVehicle")));

    static auto NetTowhookAimDir = GetClass()->FindPropertyByName(FName(TEXT("NetTowhookAimDir")));

    NetTowhookAimDir->SetPropertyValue_InContainer<FVector>(this, GameNetTowhookAimDir.Get());
}

void AFortOctopusVehicle::ServerBreakTowhook_Implementation()
{
    DETOUR(AFortOctopusVehicle, ServerBreakTowhook_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortOctopusVehicle:ServerBreakTowhook"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortOctopusVehicle"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortOctopusVehicle")));

    static auto BreakTowhook = Anchor::Function<void (*)(AFortOctopusVehicle*)>(TEXT("AFortOctopusVehicle::BreakTowhook"))
        .Body(TEXT("/Script/FortniteGame.FortOctopusVehicle:BreakTowhook"))
        .Get();

    BreakTowhook(this);
}
