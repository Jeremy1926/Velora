#include "pch.h"
#include "FortDagwoodVehicle.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/Vehicles/FortVehicleInterface.h"
#include "Pawns/FortPlayerPawn.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"
#include "Templates/Casts.h"
#include "TimerManager.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* AFortDagwoodVehicle::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/ValetRuntime.FortDagwoodVehicle"));

    return Class;
}

void AFortDagwoodVehicle::MakeInoperable()
{
    static auto bIsInoperable = StaticClass()->FindPropertyByName(FName(TEXT("bIsInoperable")));

    *bIsInoperable->ContainerPtrToValuePtr<bool>(this) = true;

    OnRep_IsInoperable();
    ForceNetUpdate();
}

void AFortDagwoodVehicle::MakeInoperable_Implementation()
{
    DETOUR(AFortDagwoodVehicle, MakeInoperable_Implementation, Anchor::Hook()
        .If(::Anchor::Exists().Exec(TEXT("/Script/ValetRuntime.FortDagwoodVehicleManager:OnVehicleSpawnsUpdated")).Find("cvttss2si *").Get())
        .Exec(TEXT("/Script/ValetRuntime.FortDagwoodVehicle:MakeInoperable"))
        .Find("jmp [rax+0x*]")
        .LogSlot(TEXT("IFortVehicleInterface::MakeInoperable"))
        .InInterfaceVTables(AFortDagwoodVehicle::StaticClass(), (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface")), "ret*"));

    static auto DefaultObject = StaticClass()->GetDefaultObject(false);
    static auto PointerOffset = (uint8*)DefaultObject->GetInterfaceAddress((UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"))) - (uint8*)DefaultObject;

    ((AFortDagwoodVehicle*)((uint8*)this - PointerOffset))->MakeInoperable();
}

bool AFortDagwoodVehicle::IsInoperable() const
{
    static auto bIsInoperable = StaticClass()->FindPropertyByName(FName(TEXT("bIsInoperable")));

    return *bIsInoperable->ContainerPtrToValuePtr<bool>(this);
}

void AFortDagwoodVehicle::AddSpawningFuel()
{
    static auto AddSpawningFuel = Anchor::Function<void (*)(AFortDagwoodVehicle*)>(TEXT("AFortDagwoodVehicle::AddSpawningFuel"))
        .Native(TEXT("/Script/ValetRuntime.FortDagwoodVehicleManager:OnVehicleSpawned"))
        .Is("push rbx; sub rsp, 0x20; mov rbx, rdx; test rdx, rdx; jz *; call 0x*; mov rcx, [rbx+0x10]; mov rdx, rax; call 0x*")
        .Find("test rbx, rbx; jz *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/ValetRuntime.FortDagwoodVehicleManager:OnVehicleSpawned"))
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .Exec(TEXT("/Script/ValetRuntime.FortDagwoodVehicleManager:OnVehicleSpawned"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("test al, al; jz *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/ValetRuntime.FortDagwoodVehicleManager:OnVehicleSpawned"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/ValetRuntime.FortDagwoodVehicleManager:OnVehicleSpawned"))
        .Find("mov rcx, rsi; add rsp, 0x20; pop rsi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/ValetRuntime.FortDagwoodVehicleManager:OnVehicleSpawned"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("cmp [*+*], *; jz 0x*")
        .Find("jz 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Get();

    AddSpawningFuel(this);
}

void AFortDagwoodVehicle::RepairAllDamageableParts(float NewHealth)
{
    DETOUR(AFortDagwoodVehicle, RepairAllDamageableParts, Anchor::Hook()
        .If(::Anchor::Exists()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
            .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
            .Find("call [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
            .Is("ret*")
            .Get() && !::Anchor::Exists()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
            .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
            .Find("call [rax+0x*]")
            .Entry(TEXT("/Script/ValetRuntime.Default__FortDagwoodVehicle"))
            .Find("pop r*; jmp 0x*")
            .Get())
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortDagwoodVehicle::RepairAllDamageableParts"))
        .InVTable(TEXT("/Script/ValetRuntime.Default__FortDagwoodVehicle")));

    Original(NewHealth);

    AFortAthenaVehicle::RepairAllDamageableParts(NewHealth);
}

void AFortDagwoodVehicle::OnRep_IsInoperable()
{
    static auto OnRep_IsInoperable = Anchor::Function<void (*)(AFortDagwoodVehicle*)>(TEXT("AFortDagwoodVehicle::OnRep_IsInoperable"))
        .Body(TEXT("/Script/ValetRuntime.FortDagwoodVehicle:OnRep_IsInoperable"))
        .Get();

    OnRep_IsInoperable(this);
}

void AFortDagwoodVehicle::ServerSelfDestructActivated_Implementation()
{
    DETOUR(AFortDagwoodVehicle, ServerSelfDestructActivated_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/ValetRuntime.FortDagwoodVehicle:ServerSelfDestructActivated"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/ValetRuntime.Default__FortDagwoodVehicle"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto FortVehicleInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"));
    static auto FortDagwoodVehicleConfigs = StaticClass()->FindPropertyByName(FName(TEXT("FortDagwoodVehicleConfigs")));

    if (!HasAuthority())
        return;

    auto CleanupTimerHandle = GetSelfDestructCleanupTimerHandle();

    CleanupTimerHandle[FTimerHandle::GetTypeSize() + 8] |= 1;

    auto DriverPawn = GetPawnAtSeat(0);

    if (!DriverPawn || !Cast<AFortPlayerControllerAthena>(DriverPawn->GetController()))
        return;

    SetExploded(true);
    SetExploded(true);

    ((IFortVehicleInterface*)GetInterfaceAddress(FortVehicleInterface))->EjectAllPlayers();

    const float CleanupDelay = *FortDagwoodVehicleConfigs->ContainerPtrToValuePtr<UObject*>(this) ? GetSelfDestructCleanupDelay() : 0.f;

    if (CleanupDelay <= 1.e-8f)
    {
        SelfDestructCleanup();
        return;
    }

    GetWorld()->GetTimerManager().SetTimer(*(FTimerHandle*)CleanupTimerHandle, this, &AFortDagwoodVehicle::SelfDestructCleanup, CleanupDelay);
}

void AFortDagwoodVehicle::SelfDestructCleanup()
{
    Destroy();
}

uint8* AFortDagwoodVehicle::GetSelfDestructCleanupTimerHandle()
{
    static auto MinimumTimeBetweenSelfDestructPromptChanges = StaticClass()->FindPropertyByName(FName(TEXT("MinimumTimeBetweenSelfDestructPromptChanges")));

    return MinimumTimeBetweenSelfDestructPromptChanges->ContainerPtrToValuePtr<uint8>(this) + 8 + FTimerHandle::GetTypeSize();
}
