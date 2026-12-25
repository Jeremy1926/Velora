#include "pch.h"
#include "Weapons/FortMountedWeaponInterface.h"
#include "Pawns/FortPlayerPawn.h"
#include "GameFramework/Actor.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UScriptStruct* FMountedWeaponInfoRepped::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.MountedWeaponInfoRepped"));

    return Struct;
}

AActor* FMountedWeaponInfoRepped::GetHostVehicleCached() const
{
    static auto HostVehicleCachedActor = StaticStruct()->FindPropertyByName(FName(TEXT("HostVehicleCachedActor")));
    static auto HostVehicleCached = StaticStruct()->FindPropertyByName(FName(TEXT("HostVehicleCached")));

    return HostVehicleCachedActor ? *HostVehicleCachedActor->ContainerPtrToValuePtr<AActor*>(this) : (AActor*)HostVehicleCached->ContainerPtrToValuePtr<TScriptInterface<IFortVehicleInterface>>(this)->GetObject();
}

void FMountedWeaponInfoRepped::SetHostVehicleCached(AActor* HostVehicle, void* VehicleInterface)
{
    static auto HostVehicleCachedActor = StaticStruct()->FindPropertyByName(FName(TEXT("HostVehicleCachedActor")));
    static auto HostVehicleCached = StaticStruct()->FindPropertyByName(FName(TEXT("HostVehicleCached")));

    if (HostVehicleCachedActor)
    {
        *HostVehicleCachedActor->ContainerPtrToValuePtr<AActor*>(this) = HostVehicle;
        return;
    }

    auto& VehicleCached = *HostVehicleCached->ContainerPtrToValuePtr<TScriptInterface<IFortVehicleInterface>>(this);

    VehicleCached.SetObject(HostVehicle);
    VehicleCached.SetInterface(VehicleInterface);
}

int32& FMountedWeaponInfoRepped::GetHostVehicleSeatIndexCached()
{
    static auto HostVehicleSeatIndexCached = StaticStruct()->FindPropertyByName(FName(TEXT("HostVehicleSeatIndexCached")));

    return *HostVehicleSeatIndexCached->ContainerPtrToValuePtr<int32>(this);
}

AActor* IFortMountedWeaponInterface::GetHostVehicleCached()
{
    static auto GetHostVehicleCached = Anchor::VirtualFunction<AActor* (*)(IFortMountedWeaponInterface*)>(TEXT("IFortMountedWeaponInterface::GetHostVehicleCached"))
        .Exec(TEXT("/Script/FortniteGame.FortMountedWeaponInterface:GetHostVehicleCached"))
        .Find("call [*+0x*]")
        .Get();

    if (!GetHostVehicleCached)
        return (AActor*)BP_GetHostVehicle().GetObject();

    return GetHostVehicleCached(this);
}

TScriptInterface<IFortVehicleInterface> IFortMountedWeaponInterface::BP_GetHostVehicle()
{
    static auto BP_GetHostVehicle = Anchor::VirtualFunction<TScriptInterface<IFortVehicleInterface>* (*)(IFortMountedWeaponInterface*, TScriptInterface<IFortVehicleInterface>*)>(TEXT("IFortMountedWeaponInterface::BP_GetHostVehicle"))
        .Exec(TEXT("/Script/FortniteGame.FortMountedWeaponInterface:BP_GetHostVehicle"))
        .Find("call [*+0x*]")
        .Get();

    TScriptInterface<IFortVehicleInterface> HostVehicle;

    if (BP_GetHostVehicle)
        HostVehicle = *BP_GetHostVehicle(this, &HostVehicle);

    return HostVehicle;
}

FMountedWeaponInfoRepped& IFortMountedWeaponInterface::GetMountedWeaponInfoRepped()
{
    static auto GetMountedWeaponInfoRepped = Anchor::VirtualFunction<FMountedWeaponInfoRepped* (*)(IFortMountedWeaponInterface*)>(TEXT("IFortMountedWeaponInterface::GetMountedWeaponInfoRepped"))
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .FieldFind("call [rax+0x*]; test rax, rax; jz 0x*; mov e*, [rax+%x]", FMountedWeaponInfoRepped::StaticStruct()->FindPropertyByName(FName(TEXT("HostVehicleSeatIndexCached"))))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .FieldFind("call [rax+0x*]; test rax, rax; jz 0x*; mov e*, [rax+%x]", FMountedWeaponInfoRepped::StaticStruct()->FindPropertyByName(FName(TEXT("HostVehicleSeatIndexCached"))))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .FieldFind("call [rax+0x*]; test rax, rax; jz 0x*; mov e*, [rax+%x]", FMountedWeaponInfoRepped::StaticStruct()->FindPropertyByName(FName(TEXT("HostVehicleSeatIndexCached"))))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .FieldFind("call [rax+0x*]; test rax, rax; jz 0x*; mov e*, [rax+%x]", FMountedWeaponInfoRepped::StaticStruct()->FindPropertyByName(FName(TEXT("HostVehicleSeatIndexCached"))))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .Call()
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Get();

    return *GetMountedWeaponInfoRepped(this);
}

AFortPlayerPawn* IFortMountedWeaponInterface::GetInstigatorPawn()
{
    static auto GetInstigatorPawn = Anchor::VirtualFunction<AFortPlayerPawn* (*)(IFortMountedWeaponInterface*)>(TEXT("IFortMountedWeaponInterface::GetInstigatorPawn"))
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov [rsp+0x20], *; call 0x*")
        .Call()
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("cmp qword ptr [rax+0x*], 0x0; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("mov [rsp+0x20], *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("cmp byte ptr [rax+0x*], 0x0; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("test rax, rax; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("mov [rsp+0x20], *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("cmp byte ptr [rax+0x*], 0x0; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("cmp qword ptr [*+0x*], 0x0; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("mov [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov [rsp+0x20], *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .Find("test al, al; jz 0x*")
        .Find("mov [rsp+0x20], r*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .FindEither("mov [rsp+0x20], e*", "mov [rsp+0x20], r*d")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Get();

    return GetInstigatorPawn(this);
}

void IFortMountedWeaponInterface::SetupCachedHostVehicleRepped(AFortWeaponRanged* Weapon)
{
    static auto FortVehicleInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"));
    static auto VehicleStateLocal = AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("VehicleStateLocal")));

    static auto FindSeatIndex = Anchor::VirtualFunction<int32 (*)(IFortVehicleInterface*, const AFortPlayerPawn*)>(TEXT("IFortVehicleInterface::FindSeatIndex"))
        .If(!VehicleStateLocal)
        .Exec(TEXT("/Script/FortniteGame.FortVehicleInterface:FindSeatIndex"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .Or()
        .If(!VehicleStateLocal)
        .Exec(TEXT("/Script/FortniteGame.FortVehicleInterface:FindSeatIndex"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .Optional()
        .Get();

    auto& MountedWeaponInfoRepped = GetMountedWeaponInfoRepped();

    if (MountedWeaponInfoRepped.GetHostVehicleCached())
        return;

    auto PlayerPawn = GetInstigatorPawn();

    if (!PlayerPawn)
        return;

    auto Vehicle = VehicleStateLocal ? PlayerPawn->GetVehicleStateLocal().GetVehicle() : PlayerPawn->GetCurrentVehicle();
    auto VehicleInterface = Vehicle ? (IFortVehicleInterface*)Vehicle->GetInterfaceAddress(FortVehicleInterface) : nullptr;

    if (!VehicleInterface || (!VehicleStateLocal && !FindSeatIndex))
        return;

    const int32 SeatIndex = VehicleStateLocal ? PlayerPawn->GetVehicleStateLocal().GetSeatIndex() : FindSeatIndex(VehicleInterface, PlayerPawn);

    if (SeatIndex < 0)
        return;

    MountedWeaponInfoRepped.SetHostVehicleCached(Vehicle, VehicleInterface);
    MountedWeaponInfoRepped.GetHostVehicleSeatIndexCached() = SeatIndex;

    FinishMountedWeaponInitialization(Weapon);
}

void IFortMountedWeaponInterface::FinishMountedWeaponInitialization(AFortWeaponRanged* Weapon)
{
    static auto FinishMountedWeaponInitialization = Anchor::Function<void (*)(IFortMountedWeaponInterface*, AFortWeaponRanged*)>(TEXT("IFortMountedWeaponInterface::FinishMountedWeaponInitialization"))
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .Call()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("setnz *; add r*, r*")
        .Find("call 0x*")
        .Target()
        .Get();

    FinishMountedWeaponInitialization(this, Weapon);
}
