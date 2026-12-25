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

void AFortOctopusVehicle::ServerSetTowhookAttachState_Implementation(const FNetTowhookAttachState& InTowhookAttachState)
{
    DETOUR(AFortOctopusVehicle, ServerSetTowhookAttachState_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortOctopusVehicle:ServerSetTowhookAttachState"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortOctopusVehicle"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortOctopusVehicle")));

    static auto MakeTowhookAttachState = Anchor::Function<void* (*)(void*, const FNetTowhookAttachState*)>(TEXT("AFortOctopusVehicle::MakeTowhookAttachState"))
        .Exec(TEXT("/Script/FortniteGame.FortOctopusVehicle:OnRep_ReplicatedAttachState"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto NetTowhookAttachState = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.NetTowhookAttachState"));
    static auto ReplicatedAttachState = GetClass()->FindPropertyByName(FName(TEXT("ReplicatedAttachState")));

    auto ReplicatedState = ReplicatedAttachState->ContainerPtrToValuePtr<uint8>(this);

    MakeTowhookAttachState(ReplicatedState + NetTowhookAttachState->GetPropertiesSize(), &InTowhookAttachState);
    NetTowhookAttachState->CopyScriptStruct(ReplicatedState, &InTowhookAttachState);
}
