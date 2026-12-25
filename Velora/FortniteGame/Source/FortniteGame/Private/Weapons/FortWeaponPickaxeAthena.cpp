#include "pch.h"
#include "Weapons/FortWeaponPickaxeAthena.h"
#include "Engine/EngineTypes.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* AFortWeaponPickaxeAthena::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWeaponPickaxeAthena"));

    return Class;
}

void AFortWeaponPickaxeAthena::ServerOnPlayWeakpointHitFX_Implementation()
{
    DETOUR(AFortWeaponPickaxeAthena, ServerOnPlayWeakpointHitFX_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponPickaxeAthena:ServerOnPlayWeakpointHitFX"))
        .Find("jmp [*+0x*]")
        .LogSlot(TEXT("AFortWeaponPickaxeAthena::ServerOnPlayWeakpointHitFX_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponPickaxeAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    MulticastOnPlayWeakpointHitFX();
}

void AFortWeaponPickaxeAthena::MulticastOnPlayWeakpointHitFX()
{
    static auto MulticastOnPlayWeakpointHitFX = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWeaponPickaxeAthena:MulticastOnPlayWeakpointHitFX"));

    CallRemoteFunction(MulticastOnPlayWeakpointHitFX, nullptr, nullptr, nullptr);
    MulticastOnPlayWeakpointHitFX_Implementation();
}

void AFortWeaponPickaxeAthena::MulticastOnPlayWeakpointHitFX_Implementation()
{
    static auto MulticastOnPlayWeakpointHitFX_Implementation = Anchor::VirtualFunction<void (*)(AFortWeaponPickaxeAthena*)>(TEXT("AFortWeaponPickaxeAthena::MulticastOnPlayWeakpointHitFX_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortWeaponPickaxeAthena:MulticastOnPlayWeakpointHitFX"))
        .Find("jmp [*+0x*]")
        .Get();

    MulticastOnPlayWeakpointHitFX_Implementation(this);
}

void AFortWeaponPickaxeAthena::ServerSetHitWeakSpot_Implementation(const FHitResult& HitResult)
{
    DETOUR(AFortWeaponPickaxeAthena, ServerSetHitWeakSpot_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponPickaxeAthena:ServerSetHitWeakSpot"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortWeaponPickaxeAthena::ServerSetHitWeakSpot_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponPickaxeAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    MulticastSetHitWeakSpot(HitResult);
}

void AFortWeaponPickaxeAthena::MulticastSetHitWeakSpot(const FHitResult& HitResult)
{
    static auto MulticastSetHitWeakSpot = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWeaponPickaxeAthena:MulticastSetHitWeakSpot"));

    CallRemoteFunction(MulticastSetHitWeakSpot, (void*)&HitResult, nullptr, nullptr);
    MulticastSetHitWeakSpot_Implementation(HitResult);
}

void AFortWeaponPickaxeAthena::MulticastSetHitWeakSpot_Implementation(const FHitResult& HitResult)
{
    static auto MulticastSetHitWeakSpot_Implementation = Anchor::VirtualFunction<void (*)(AFortWeaponPickaxeAthena*, const FHitResult&)>(TEXT("AFortWeaponPickaxeAthena::MulticastSetHitWeakSpot_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortWeaponPickaxeAthena:MulticastSetHitWeakSpot"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .Get();

    MulticastSetHitWeakSpot_Implementation(this, HitResult);
}
