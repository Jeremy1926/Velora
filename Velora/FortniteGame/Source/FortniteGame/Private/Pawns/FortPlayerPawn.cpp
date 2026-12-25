#include "pch.h"
#include "Pawns/FortPlayerPawn.h"
#include "Athena/FortGameStateAthena.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "Athena/GameStateComponents/FortGameStateComponent_BattleRoyaleGamePhaseLogic.h"
#include "Athena/Vehicles/FortAthenaVehicle.h"
#include "Athena/Vehicles/FortVehicleInterface.h"
#include "Athena/Vehicles/FortVehicleSeatWeaponComponent.h"
#include "Items/FortMontageItemDefinitionBase.h"
#include "Items/FortPickup.h"
#include "Items/FortWeaponItemDefinition.h"
#include "Items/FortWorldItem.h"
#include "Movement/FortMovementComp_Character.h"
#include "Weapons/FortWeapon.h"
#include "Abilities/FortAbilitySystemComponent.h"
#include "Abilities/FortHealthSet.h"
#include "AI/FortAIPerceptionSystem.h"
#include "AI/FortAthenaAIBotController.h"
#include "Components/FortControllerComponent_Interaction.h"
#include "Player/FortPlayerController.h"
#include "Player/FortPlayerControllerZone.h"
#include "Player/StatManager.h"
#include "FortFeedbackManager.h"
#include "FortGameDeathPenalty.h"
#include "FortGameMode.h"
#include "FortGameState.h"
#include "GameplayEffect.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Controller.h"
#include "Engine/World.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/Stack.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"
#include "Detour.h"

UClass* AFortPlayerPawn::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn"));

    return Class;
}

TMulticastDelegate<void, AFortPlayerPawn*, AFortPlayerPetRepState*, AFortPlayerPetRepState*>* AFortPlayerPawn::GetNotifyPetStateChange()
{
    static auto NotifyPetStateChange = Anchor::Data<TMulticastDelegate<void, AFortPlayerPawn*, AFortPlayerPetRepState*, AFortPlayerPetRepState*>*>(TEXT("AFortPlayerPawn::NotifyPetStateChange"))
        .FieldPattern("4C 8B 89 %o 48 8B F2 48 8B F9 4D 85 C9 0F 85", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("jnz 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .FieldPattern("4C 8B 8B %o 48 8B F8 4D 85 C9 0F 85", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("jnz 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .FieldPattern("4C 8B 8B %o 48 8B F8 4D 85 C9 0F 85", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("jnz 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .FieldPattern("4C 8B 89 %o 48 8B FA 48 8B D9 4D 85 C9 0F 85", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("jnz 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .FieldPattern("48 8B B9 %o 48 8B F2 48 8B D9 48 85 FF 74", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .FieldPattern("48 8D B1 %o 4C 8B F2 48 8B 1E 48 8B F9 48 85 DB 0F 85", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("jnz 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .FieldPattern("48 8B 9F %o 48 8B F0 48 85 DB 0F 85", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("jnz 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .FieldPattern("4C 8B 8B %o 48 8B F8 4D 85 C9 74", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .FieldPattern("4C 8B 89 %o 48 8B EA 48 8B F1 4D 85 C9 74", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .FieldPattern("48 8B 99 %o 48 8B F2 48 8B F9 48 85 DB 0F 85", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("jnz 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .FieldPattern("4C 8D B7 %o 45 33 FF 49 8B 1E 48 8B F0 48 85 DB 0F 85", StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("PetState"))) : nullptr)
        .Find("jnz 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return NotifyPetStateChange;
}

TMulticastDelegate<void, AFortPlayerPawn*, ABuildingGameplayActor*, ABuildingGameplayActor*>* AFortPlayerPawn::GetNotifyBalloonStateChange()
{
    static auto NotifyBalloonStateChange = Anchor::Data<TMulticastDelegate<void, AFortPlayerPawn*, ABuildingGameplayActor*, ABuildingGameplayActor*>*>(TEXT("AFortPlayerPawn::NotifyBalloonStateChange"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetBalloonRope"))
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetBalloonRope"))
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:SetBalloonRope"))
        .Find("add [*+0x20], *")
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:SetBalloonRope"))
        .Find("cmp [*+0x20], *; lea rcx, [0x*]; mov rdx, rsi; setnz *; add [*+0x20], *")
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return NotifyBalloonStateChange;
}

TMulticastDelegate<void, AFortPlayerPawn*, AActor*, AActor*>* AFortPlayerPawn::GetNotifyPossessedPropStateChange()
{
    static auto NotifyPossessedPropStateChange = Anchor::Data<TMulticastDelegate<void, AFortPlayerPawn*, AActor*, AActor*>*>(TEXT("AFortPlayerPawn::NotifyPossessedPropStateChange"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetPossessedProp"))
        .Find("mov r9, [*+0x*]; lea rcx, [0x*]; mov rdx, *; mov r8, *; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetPossessedProp"))
        .Find("mov r9, [r??]")
        .Find("call 0x*")
        .Last("lea rcx, [0x*]")
        .Target()
        .Or()
        .If(!::Anchor::Exists().Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetPossessedProp")).Find("lea rcx, [0x*]").Is("lea rcx, [0x*]; call 0x*").Get())
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetPossessedProp"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetPossessedProp"))
        .Find("lea rcx, [0x*]; mov rdx, *; call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetPossessedProp"))
        .Find("lea rcx, [0x*]; mov r8, *; mov rdx, *; call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:SetPossessedProp"))
        .Find("lea rcx, [0x*]; mov r8, *; mov rdx, *; call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetPossessedProp"))
        .Find("mov r9, *; mov r8, *; mov rdx, *; call [rax+0x50]")
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return NotifyPossessedPropStateChange;
}

TMulticastDelegate<void, AFortPlayerPawn*, AActor*, AActor*>* AFortPlayerPawn::GetVehicleStateChange()
{
    static auto VehicleStateChange = Anchor::Data<TMulticastDelegate<void, AFortPlayerPawn*, AActor*, AActor*>*>(TEXT("AFortPlayerPawn::VehicleStateChange"))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("cmp eax, [rcx+0x*]; jnz 0x*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Pattern("48 89 5C 24 08 57 48 83 EC 40 48 8B CA 49 8B F8 48 8B DA E8 ? ? ? ? 48 85 C0 74 ? 48 8D 8A ? ? ? ? 4D 8B C8 E8 ? ? ? ? 48 8D 8B ? ? ? ? 48 89 5C 24 20 48 8D 54 24 20 48 89 7C 24 28 48 89 7C 24 30 E8 ? ? ? ? 4C 8B CF 48 8D 0D ? ? ? ? 4C 8B C7 48 8B D3 E8")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("lea rdx, [*]; mov rcx, *; call 0x*; mov r8, [*]; mov rdx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("lea rcx, [0x*]; mov r8, *; mov rdx, *; call 0x*")
        .Target()
        .Or()
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("mov r8, [*]; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("cmp [rsp+0x20], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("mov r8, [*]; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("mov r9, *; mov r8, *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]; mov r8, *; mov rdx, *; call 0x*")
        .Target()
        .Or()
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("cmp byte ptr [rsp+0x*], 0x0; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("mov r9, *; xor r8d, r8d; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]; mov r8, *; mov rdx, *; call 0x*")
        .Target()
        .Or()
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("cmp byte ptr [rsp+0x*], 0x0; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("mov r9, *; xor r8d, r8d; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jns 0x*", 2)
        .Target()
        .Find("mov rcx, [0x*]")
        .Target()
        .Or()
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("mov r9, *; xor r8d, r8d; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]; mov r8, *; mov rdx, *; call 0x*")
        .Target()
        .Get();

    return VehicleStateChange;
}

TMulticastDelegate<void, AFortPlayerPawn*, bool>* AFortPlayerPawn::GetNotifyPawnHighFrequencyUpdateChange()
{
    static auto NotifyPawnHighFrequencyUpdateChange = Anchor::Data<TMulticastDelegate<void, AFortPlayerPawn*, bool>*>(TEXT("AFortPlayerPawn::NotifyPawnHighFrequencyUpdateChange"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_NetMovementPrioritized"))
        .Find("shr al, 0x1; and al, 0x1; cmp *, *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_NetMovementPrioritized"))
        .Find("shr al, 0x1; and al, 0x1; cmp *, *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_NetMovementPrioritized"))
        .Find("shr al, 0x1; and al, 0x1; cmp *, *; jz 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return NotifyPawnHighFrequencyUpdateChange;
}

UScriptStruct* FVehiclePawnState::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.VehiclePawnState"));

    return Struct;
}

AActor* FVehiclePawnState::GetVehicle() const
{
    static auto Vehicle = StaticStruct()->FindPropertyByName(FName(TEXT("Vehicle")));

    return *Vehicle->ContainerPtrToValuePtr<AActor*>(this);
}

uint8 FVehiclePawnState::GetSeatIndex() const
{
    static auto SeatIndex = StaticStruct()->FindPropertyByName(FName(TEXT("SeatIndex")));

    return *SeatIndex->ContainerPtrToValuePtr<uint8>(this);
}

FMulticastScriptDelegate* AFortPlayerPawn::GetOnVehicleSpawnedEvent()
{
    static auto OnVehicleSpawnedEvent = Anchor::Data<FMulticastScriptDelegate*>(TEXT("AFortPlayerPawn::OnVehicleSpawnedEvent"))
        .String(TEXT("&UFortDagwoodVehicleManager::OnVehicleSpawned"))
        .Find("mov rdx, rdi; call 0x*")
        .Call()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("&UFortDagwoodVehicleManager::OnVehicleSpawned"))
        .Find("mov rdx, rbx; call 0x*")
        .Call()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("&UFortDagwoodVehicleManager::OnVehicleSpawned"))
        .Find("or al, cl; jnz 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Is("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("&UFortDagwoodVehicleManager::OnVehicleSpawned"))
        .Optional()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String("OnVehicleSpawned")
        .Optional()
        .Find("call 0x*", 2)
        .Target()
        .Find("lea r*, [0x*]; lea rdx, [*]; mov rcx, r*; mov r8b, 0x1; call 0x*")
        .Target()
        .Or()
        .String("OnVehicleSpawned")
        .Optional()
        .Start()
        .Caller()
        .Find("call 0x*", 3)
        .Target()
        .Find("lea r*, [0x*]; lea rdx, [*]; mov rcx, r*; mov r8b, 0x1; call 0x*")
        .Target()
        .Get();

    return OnVehicleSpawnedEvent;
}

FMulticastScriptDelegate& AFortPlayerPawn::GetOnEnteredAircraft()
{
    static auto OnEnteredAircraft = StaticClass()->FindPropertyByName(FName(TEXT("OnEnteredAircraft")));

    return *OnEnteredAircraft->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this);
}

AFortAthenaVehicle* AFortPlayerPawn::GetVehicle() const
{
    static auto VehicleStateLocal = StaticClass()->FindPropertyByName(FName(TEXT("VehicleStateLocal")));

    return Cast<AFortAthenaVehicle>(VehicleStateLocal ? GetVehicleStateLocal().GetVehicle() : GetCurrentVehicle());
}

AActor* AFortPlayerPawn::GetCurrentVehicle() const
{
    static auto CurrentVehicle = StaticClass()->FindPropertyByName(FName(TEXT("CurrentVehicle")));

    return *CurrentVehicle->ContainerPtrToValuePtr<AActor*>(this);
}

IFortVehicleInterface* AFortPlayerPawn::GetVehicleInterface() const
{
    static auto GetVehicleInterface = Anchor::VirtualFunction<IFortVehicleInterface* (*)(const AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::GetVehicleInterface"))
        .FieldVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; sub rsp, 0x20; mov rsi, [rcx+%x]; test rsi, rsi", StaticClass()->FindPropertyByName(FName(TEXT("CurrentVehicle"))))
        .Or()
        .FieldVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; mov [rsp+0x18], rdi; push r14; *; mov rsi, [rcx+%x]; test rsi, rsi", StaticClass()->FindPropertyByName(FName(TEXT("CurrentVehicle"))))
        .Or()
        .FieldVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "push rbx; *; mov rbx, [rcx+%x]; xor eax, eax; test rbx, rbx", StaticClass()->FindPropertyByName(FName(TEXT("CurrentVehicle"))))
        .Or()
        .FieldVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "push rbx; *; xor eax, eax; mov rbx, [rcx+%x]; test rbx, rbx", StaticClass()->FindPropertyByName(FName(TEXT("CurrentVehicle"))))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:GetVehicleOverrideExit"))
        .CallUntil("mov rax, [rcx]; call [rax+0x*]; *; *; *; *")
        .Find("mov rax, [rcx]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Optional()
        .Get();

    return GetVehicleInterface ? GetVehicleInterface(this) : nullptr;
}

AActor* AFortPlayerPawn::GetHeldObject() const
{
    static auto HeldObject = GetClass()->FindPropertyByName(FName(TEXT("HeldObject")));

    return HeldObject ? HeldObject->ContainerPtrToValuePtr<TWeakObjectPtr<AActor>>(this)->Get() : nullptr;
}

void AFortPlayerPawn::SetHeldObject(AActor* InHeldObject)
{
    static auto HeldObject = GetClass()->FindPropertyByName(FName(TEXT("HeldObject")));

    *HeldObject->ContainerPtrToValuePtr<TWeakObjectPtr<AActor>>(this) = InHeldObject;
}

AFortAthenaVehicle* AFortPlayerPawn::ServerOnExitVehicle(ETryExitVehicleBehavior ExitForceBehavior)
{
    static auto bExitForceBehavior = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:ServerOnExitVehicle")))->FindPropertyByName(FName(TEXT("ExitForceBehavior"))) != nullptr;
    static auto bVehicleExitData = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:ServerOnExitVehicle")))->FindPropertyByName(FName(TEXT("VehicleExitData"))) != nullptr;
    static auto ServerOnExitVehicle = Anchor::Function<const void*>(TEXT("AFortPlayerPawn::ServerOnExitVehicle"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerOnExitVehicle"))
        .Get();

    if (bExitForceBehavior)
        return ((AFortAthenaVehicle* (*)(AFortPlayerPawn*, ETryExitVehicleBehavior))ServerOnExitVehicle)(this, ExitForceBehavior);

    if (bVehicleExitData)
    {
        FVehicleExitData VehicleExitData;
        VehicleExitData.ExitForceBehavior = ExitForceBehavior;

        return ((AFortAthenaVehicle* (*)(AFortPlayerPawn*, const FVehicleExitData&))ServerOnExitVehicle)(this, VehicleExitData);
    }

    return ((AFortAthenaVehicle* (*)(AFortPlayerPawn*))ServerOnExitVehicle)(this);
}

void AFortPlayerPawn::OnRep_InVehicle()
{
    DETOUR(AFortPlayerPawn, OnRep_InVehicle, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle"))
        .Inline());

    static auto FortVehicleInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"));

    auto& VehicleStateLocal = GetVehicleStateLocal();
    auto& VehicleStateRep = GetVehicleStateRep();
    auto Vehicle = VehicleStateLocal.GetVehicle();
    auto VehicleInterface = Vehicle ? (IFortVehicleInterface*)Vehicle->GetInterfaceAddress(FortVehicleInterface) : nullptr;

    if (VehicleInterface && (VehicleStateRep.GetVehicle() != Vehicle || VehicleStateRep.GetSeatIndex() != VehicleStateLocal.GetSeatIndex()))
    {
        if (auto WeaponComponent = VehicleInterface->GetSeatWeaponComponent(VehicleStateLocal.GetSeatIndex()))
            WeaponComponent->OnPawnExitSeat(VehicleInterface, this, VehicleStateLocal.GetSeatIndex());
    }

    Original();
}

void AFortPlayerPawn::HandleInVehicleUpdate_ExitingVehicle(const FFortPlayerPawnVehicleChangeParams& VehicleChangeParams)
{
    DETOUR(AFortPlayerPawn, HandleInVehicleUpdate_ExitingVehicle, Anchor::Hook()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("call 0x*; mov* [r*+0x*], *; mov rax, [r*]; mov rcx, r*; mov rdx, r*; call [rax+0x*]; mov rcx, r*; mov rdx, r*; call 0x*")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("and qword ptr [*+0x*], 0x0; lea rdx, [*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("mov byte ptr [*+0x*], 0x1; call 0x*; lea rdx, [*]; mov [*+0x*], *; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("cmp [rsp+0x20], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("and qword ptr [*+0x*], 0x0; lea rdx, [*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("cmp byte ptr [rsp+0x*], 0x0; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("and qword ptr [*+0x*], 0x0; lea rdx, [*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("and qword ptr [*+0x*], 0x0; lea rdx, [*]; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("mov [rsi+0x*], r13; lea rdx, [rbp-0x*]; mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("mov byte ptr [*+0x*], 0x1; mov [*+0x*], *; call 0x*; lea rcx, [rbx+0x*]; xor edx, edx; call 0x*; lea rdx, [rsp+0x*]; mov rcx, rbx; call 0x*")
        .Find("call 0x*", 3)
        .Target()
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("mov byte ptr [*+0x*], 0x1; mov [*+0x*], *; call 0x*; lea rdx, [*]; mov [*+0x*], *; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("mov [rsi+0x*], r12; lea rdx, [rbp-0x*]; mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("mov rcx, *; and qword ptr [*+0x*], 0x0; lea rdx, [*]; mov rax, [*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("lea rdx, [*]; and qword ptr [*+0x*], 0x0; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("lea rdx, [*]; and qword ptr [*+0x*], 0x0; mov rcx, *; mov rax, [*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("xor edx, edx; call 0x*; *; *; *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("xor edx, edx; lea rcx, [*+0x*]; call 0x*; *; *; *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("xor r*, r*; mov [*+0x*], r*; lea rdx, [*]; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("xor edx, edx; mov rcx, *; call 0x*; *; *; *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Optional()
        .Inline());

    if (auto WeaponComponent = VehicleChangeParams.VehicleInterface ? VehicleChangeParams.VehicleInterface->GetSeatWeaponComponent(VehicleChangeParams.PrevSeatIndex) : nullptr)
        WeaponComponent->OnPawnExitSeat(VehicleChangeParams.VehicleInterface, this, VehicleChangeParams.PrevSeatIndex);

    Original(VehicleChangeParams);
}

void AFortPlayerPawn::HandleInVehicleUpdate_ChangingSeats(const FFortPlayerPawnVehicleChangeParams& VehicleChangeParams)
{
    DETOUR(AFortPlayerPawn, HandleInVehicleUpdate_ChangingSeats, Anchor::Hook()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("test byte ptr [*], 0x4; jz 0x*; lea rdx, [*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_InVehicle")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Body(TEXT("/Script/FortniteGame.FortVehicleSeatComponent:OnRep_PlayerSlots"))
        .Find("test byte ptr [*], 0x4; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("lea rdx, [*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Inline());

    if (auto WeaponComponent = VehicleChangeParams.VehicleInterface ? VehicleChangeParams.VehicleInterface->GetSeatWeaponComponent(VehicleChangeParams.PrevSeatIndex) : nullptr)
        WeaponComponent->OnPawnExitSeat(VehicleChangeParams.VehicleInterface, this, VehicleChangeParams.PrevSeatIndex);

    Original(VehicleChangeParams);
}

void AFortPlayerPawn::SetIsInsideSafeZone(bool bNewValue)
{
    DETOUR(AFortPlayerPawn, SetIsInsideSafeZone, Anchor::Hook()
        .Body(TEXT("/Script/FortniteGame.FortGameModeAthena:SafeZoneInsideChecks"))
        .Find("call 0x*; mov rax, [rdi]; mov dl, *; mov rcx, rdi; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; mov rcx, *; and al, 0x3; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rax, [*]; mov dl, *; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; mov rcx, *; and al, 0x3; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rcx, *; mov rax, [*]; mov dl, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "mov rcx, *; inc al; and al, 0x3; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rax, [*]; mov rcx, *; mov dl, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov rcx, *; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rax, [*]; mov dl, *; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; mov rcx, *; and al, 0x3; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rax, [*]; mov rcx, *; mov dl, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov rcx, *; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rax, [*]; mov rcx, *; mov dl, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov rcx, *; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rcx, *; mov rax, [*]; mov dl, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "mov rcx, *; mov rdx, rax; call 0x*; mov al, [0x*]; mov rcx, *; inc al; and al, 0x3; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov dl, *; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov rcx, *; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov dl, *; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rax, [r*]; mov rcx, r*; mov dl, 0x1; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov dl, 0x1; mov rax, [r*]; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rax, [r*]; mov dl, 0x1; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov [0x*], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; mov rcx, r*; mov rax, [r*]; mov dl, 0x1; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bIsInsideSafeZone = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsInsideSafeZone")));

    if (GetLocalRole() == ROLE_Authority && bIsInsideSafeZone->GetPropertyValue_InContainer(this) != bNewValue)
    {
        bIsInsideSafeZone->SetPropertyValue_InContainer(this, bNewValue);
        OnRep_IsInsideSafeZone();
    }
}

void AFortPlayerPawn::OnRep_IsInsideSafeZone()
{
    static auto OnRep_IsInsideSafeZone = Anchor::Function<void (*)(AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::OnRep_IsInsideSafeZone"))
        .Body(TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_IsInsideSafeZone"))
        .Get();

    OnRep_IsInsideSafeZone(this);
}

bool AFortPlayerPawn::GetIsInAnyStorm() const
{
    static auto bIsInAnyStorm = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsInAnyStorm")));

    return bIsInAnyStorm->GetPropertyValue_InContainer(this);
}

void AFortPlayerPawn::SetIsInAnyStorm(bool bNewValue)
{
    static auto bIsInAnyStorm = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsInAnyStorm")));

    if (GetLocalRole() == ROLE_Authority && bIsInAnyStorm->GetPropertyValue_InContainer(this) != bNewValue)
    {
        bIsInAnyStorm->SetPropertyValue_InContainer(this, bNewValue);
        OnRep_IsInAnyStorm();
    }
}

void AFortPlayerPawn::OnRep_IsInAnyStorm()
{
    static auto OnRep_IsInAnyStorm = Anchor::Function<void (*)(AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::OnRep_IsInAnyStorm"))
        .Body(TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_IsInAnyStorm"))
        .Get();

    OnRep_IsInAnyStorm(this);
}

bool AFortPlayerPawn::InPortaStorm() const
{
    static auto GameplayTagAssetInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayTags.GameplayTagAssetInterface"));
    static auto InDamageZoneTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Granted.Athena.Item.DogSweater.InDamageZone")));

    auto AbilitySystemComponent = GetAbilitySystemComponent();

    return AbilitySystemComponent && ((IGameplayTagAssetInterface*)AbilitySystemComponent->GetInterfaceAddress(GameplayTagAssetInterface))->HasMatchingGameplayTag(InDamageZoneTag);
}

FActiveGameplayEffectHandle& AFortPlayerPawn::GetStormEffectHandle()
{
    static auto bIsInsideSafeZone = StaticClass()->FindPropertyByName(FName(TEXT("bIsInsideSafeZone")));
    static auto SafeZoneAppliedGE = StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE")));
    static int64 StormEffectHandleOffset = -1;

    if (StormEffectHandleOffset < 0)
    {
        auto DefaultObject = (uint8*)StaticClass()->GetDefaultObject(false);
        auto StormEffectHandle = bIsInsideSafeZone->ContainerPtrToValuePtr<uint8>(DefaultObject) + sizeof(int32);

        if (SafeZoneAppliedGE)
        {
            auto End = SafeZoneAppliedGE->ContainerPtrToValuePtr<uint8>(DefaultObject);

            while (StormEffectHandle + FActiveGameplayEffectHandle::GetTypeSize() - FActiveGameplayEffectHandle::GetHandleOffset() < End && *(int32*)StormEffectHandle != INDEX_NONE)
                StormEffectHandle += sizeof(int32);
        }

        StormEffectHandleOffset = StormEffectHandle - DefaultObject - FActiveGameplayEffectHandle::GetHandleOffset();
    }

    return *(FActiveGameplayEffectHandle*)((uint8*)this + StormEffectHandleOffset);
}

bool AFortPlayerPawn::GetBeingRepossessed() const
{
    static auto bBeingRepossessed = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bBeingRepossessed")));

    return bBeingRepossessed->GetPropertyValue_InContainer(this);
}

FGuid* AFortPlayerPawn::GetLastEquippedWeaponOrGadgetGUID()
{
    static auto LastEquippedWeaponOrGadgetGUID = Anchor::Offset(TEXT("AFortPlayerPawn::LastEquippedWeaponOrGadgetGUID"))
        .If(::Anchor::Exists()
            .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
            .Start()
            .Find("mov rdx, [*+0x*]; test rdx, rdx; jz 0x*; mov rax, [*]; mov rcx, *; call [rax+0x*]")
            .Find("call [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
            .Is("push rbx; sub rsp, 0x20; mov rbx, rcx; test rdx, rdx; jz 0x*; mov rax, [rdx]; mov rcx, rdx; call [rax+0x*]; mov qword ptr [rbx+0x*], 0x0; add rsp, 0x20; pop rbx; ret")
            .Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerEquipLastWeaponOrGadget"))
        .Find("call [rax+*]", 2)
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Find("call 0x*")
        .Target()
        .Find("or eax, [*+0x*]; or eax, [*+0x*]; or eax, [*+0x*]; jz 0x*; movups xmm0, [*+0x*]")
        .Find("movups xmm0, [*+0x*]")
        .Or()
        .If(::Anchor::Exists()
            .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
            .Start()
            .Find("mov rdx, [*+0x*]; test rdx, rdx; jz 0x*; mov rax, [*]; mov rcx, *; call [rax+0x*]")
            .Find("call [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
            .Is("push rbx; sub rsp, 0x20; mov rbx, rcx; test rdx, rdx; jz 0x*; mov rax, [rdx]; mov rcx, rdx; call [rax+0x*]; mov qword ptr [rbx+0x*], 0x0; add rsp, 0x20; pop rbx; ret")
            .Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerEquipLastWeaponOrGadget"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Find("call 0x*")
        .Target()
        .Find("or eax, [*+0x*]; or eax, [*+0x*]; or eax, [*+0x*]; jz 0x*; movups xmm0, [*+0x*]")
        .Find("movups xmm0, [*+0x*]")
        .Or()
        .If(DETOUR_ORIGINAL(AFortPlayerPawn, SetLastEquippedWeaponOrGadget))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:GetLastWeaponEquippedOnServer"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Find("movdq* xmm0, [rcx+0x*]")
        .Or()
        .If(DETOUR_ORIGINAL(AFortPlayerPawn, SetLastEquippedWeaponOrGadget))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:GetLastWeaponEquippedOnServer"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Find("mov r8d, [rcx+0x*]; mov r9d, [rcx+0x*]; mov r10d, [rcx+0x*]; mov r11d, [rcx+0x*]")
        .Or()
        .If(DETOUR_ORIGINAL(AFortPlayerPawn, SetLastEquippedWeaponOrGadget))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:GetLastWeaponEquippedOnServer"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Find("movups xmm0, [rcx+0x*]")
        .Optional()
        .Disp();

    return LastEquippedWeaponOrGadgetGUID ? (FGuid*)((uint8*)this + LastEquippedWeaponOrGadgetGUID) : nullptr;
}

void AFortPlayerPawn::SetLastEquippedWeaponOrGadget(UFortWorldItem* Item, const UFortWorldItemDefinition* ItemDefinition)
{
    DETOUR(AFortPlayerPawn, SetLastEquippedWeaponOrGadget, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortPawn:EquipWeaponDefinition"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortWeaponItemDefinition"))
        .FieldFind("test *[*+%x], *; jz 0x*; test r*, r*; jz 0x*; mov *, *; mov *, *; mov *, *; mov *, *; call [rax+0x*]", UFortWeaponItemDefinition::StaticClass()->FindPropertyByName(FName(TEXT("bValidForLastEquipped"))))
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPawn:EquipWeaponDefinition"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortWeaponItemDefinition"))
        .FieldFind("cmp *[*+%x], *; jnl 0x*; test r*, r*; jz 0x*; mov *, *; mov *, *; mov *, *; mov *, *; call [rax+0x*]", UFortWeaponItemDefinition::StaticClass()->FindPropertyByName(FName(TEXT("bValidForLastEquipped"))))
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPawn:EquipWeaponDefinition"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortWeaponItemDefinition"))
        .FieldFind("test *[*+%x], *; jz 0x*; mov *, *; mov *, *; mov *, *; mov *, *; call [rax+0x*]", UFortWeaponItemDefinition::StaticClass()->FindPropertyByName(FName(TEXT("bValidForLastEquipped"))))
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPawn:EquipWeaponDefinition"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortWeaponItemDefinition"))
        .FieldFind("mov al, [*+%x]; and al, *; jz 0x*; mov *, *; mov *, *; mov *, *; mov *, *; call [rax+0x*]", UFortWeaponItemDefinition::StaticClass()->FindPropertyByName(FName(TEXT("bValidForLastEquipped"))))
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto FortGadgetItemDefinition = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGadgetItemDefinition"));

    auto LastEquippedWeaponOrGadgetGUID = GetLastEquippedWeaponOrGadgetGUID();

    if (LastEquippedWeaponOrGadgetGUID && Item && Item->GetItemGuid().IsValid() && ItemDefinition && (ItemDefinition->IsA(UFortWeaponItemDefinition::StaticClass()) || (FortGadgetItemDefinition && ItemDefinition->IsA(FortGadgetItemDefinition))))
        *LastEquippedWeaponOrGadgetGUID = Item->GetItemGuid();
}

TArray<UFortItemDefinition*>& AFortPlayerPawn::GetTempWeaponsStack()
{
    static auto TempWeaponsStack = GetClass()->FindPropertyByName(FName(TEXT("TempWeaponsStack")));

    return *TempWeaponsStack->ContainerPtrToValuePtr<TArray<UFortItemDefinition*>>(this);
}

bool AFortPlayerPawn::EquipLastWeaponOrGadget(bool bForce)
{
    static auto FortGadgetItemDefinition = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGadgetItemDefinition"));

    auto PlayerController = Cast<AFortPlayerController>(GetController());
    auto& TempWeaponsStack = GetTempWeaponsStack();

    for (int32 Index = TempWeaponsStack.Num() - 1; Index >= 0; Index--)
    {
        if (!TempWeaponsStack[Index] || (PlayerController && !PlayerController->K2_FindExistingItemForDefinition(TempWeaponsStack[Index], false)))
            TempWeaponsStack.RemoveAt(Index);
    }

    if (!PlayerController)
        return false;

    for (int32 Index = TempWeaponsStack.Num() - 1; Index >= 0; Index--)
    {
        auto Item = PlayerController->K2_FindExistingItemForDefinition(TempWeaponsStack[Index], false);

        if (!Item || !Item->GetItemGuid().IsValid())
            continue;

        auto ItemDefinition = Item->GetItemDefinitionBP();

        if (ItemDefinition && (ItemDefinition->IsA(UFortWeaponItemDefinition::StaticClass()) || ItemDefinition->IsA(FortGadgetItemDefinition)))
        {
            PlayerController->ExecuteInventoryItem(Item->GetItemGuid(), 0.f, bForce, true);

            return true;
        }
    }

    auto LastEquippedWeaponOrGadgetGUID = GetLastEquippedWeaponOrGadgetGUID();

    if (!LastEquippedWeaponOrGadgetGUID || !LastEquippedWeaponOrGadgetGUID->IsValid())
        return false;

    auto Item = PlayerController->BP_GetInventoryItemWithGuid(*LastEquippedWeaponOrGadgetGUID);
    auto ItemDefinition = Item ? Item->GetItemDefinitionBP() : nullptr;

    if (!ItemDefinition || (!ItemDefinition->IsA(UFortWeaponItemDefinition::StaticClass()) && !ItemDefinition->IsA(FortGadgetItemDefinition)))
        return false;

    PlayerController->ExecuteInventoryItem(*LastEquippedWeaponOrGadgetGUID, 0.f, bForce, true);

    return true;
}

void AFortPlayerPawn::ServerEquipLastWeaponOrGadget_Implementation(bool bForce)
{
    DETOUR(AFortPlayerPawn, ServerEquipLastWeaponOrGadget_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerEquipLastWeaponOrGadget"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (DETOUR_ORIGINAL(AFortPlayerPawn, ServerEquipLastWeaponOrGadget_Implementation))
    {
        if (!EquipLastWeaponOrGadget(bForce) && bForce)
            EquipBestWeapon();

        return;
    }

    static auto ServerEquipLastWeaponOrGadget = Anchor::VirtualFunction<void (*)(AFortPlayerPawn*, bool)>(TEXT("AFortPlayerPawn::ServerEquipLastWeaponOrGadget_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerEquipLastWeaponOrGadget"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerEquipLastWeaponOrGadget"))
        .Has("call [rax+*]; test al, al")
        .Find("call [rax+*]", 2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerEquipLastWeaponOrGadget"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerEquipLastWeaponOrGadget"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+*]")
        .Get();

    ServerEquipLastWeaponOrGadget(this, bForce);
}

void AFortPlayerPawn::AddIgnoredActor(AActor* InActorToIgnore, const float InIgnoreDuration)
{
    static auto IgnoredActors = Anchor::Offset(TEXT("AFortPlayerPawn::IgnoredActors"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:AddIgnoredActor"))
        .Find("setnz *; add r*, r*")
        .Find("call 0x*; mov r*, rax; test rax, rax; jz 0x*; lea r*, [r*+0x*]")
        .Find("lea r*, [r*+0x*]")
        .Optional()
        .Disp();

    if (IgnoredActors)
    {
        struct FIgnoredActorInfo
        {
            AActor* Actor;
            float TimeAdded;
            float Duration;
        };

        static auto RemoveExpiredIgnoredActorsAndCheckForNextTimer = Anchor::Function<void (*)(AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::RemoveExpiredIgnoredActorsAndCheckForNextTimer"))
            .Body(TEXT("/Script/FortniteGame.FortPlayerPawn:RemoveExpiredIgnoredActorsAndCheckForNextTimer"))
            .Get();

        auto World = GetWorld();

        if (!World)
            return;

        auto& IgnoredActorInfos = *(TArray<FIgnoredActorInfo>*)((uint8*)this + IgnoredActors);
        const float TimeSeconds = World->GetTimeSeconds();

        for (auto& IgnoredActorInfo : IgnoredActorInfos)
        {
            if (IgnoredActorInfo.Actor != InActorToIgnore)
                continue;

            if (InIgnoreDuration >= IgnoredActorInfo.Duration - (TimeSeconds - IgnoredActorInfo.TimeAdded))
                return;

            IgnoredActorInfo.Duration = InIgnoreDuration;
            IgnoredActorInfo.TimeAdded = TimeSeconds;
            RemoveExpiredIgnoredActorsAndCheckForNextTimer(this);

            return;
        }

        if (auto CapsuleComponent = GetCapsuleComponent())
            CapsuleComponent->IgnoreActorWhenMoving(InActorToIgnore, true);

        IgnoredActorInfos.Add({ InActorToIgnore, TimeSeconds, InIgnoreDuration });
        RemoveExpiredIgnoredActorsAndCheckForNextTimer(this);

        return;
    }

    static auto AddIgnoredActor =Anchor::Function<void (*)(AFortPlayerPawn*, AActor*, float)>(TEXT("AFortPlayerPawn::AddIgnoredActor"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:AddIgnoredActor"))
        .Get();

    AddIgnoredActor(this, InActorToIgnore, InIgnoreDuration);
}

const FVehiclePawnState& AFortPlayerPawn::GetVehicleStateRep() const
{
    static auto VehicleStateRep = GetClass()->FindPropertyByName(FName(TEXT("VehicleStateRep")));

    return *VehicleStateRep->ContainerPtrToValuePtr<FVehiclePawnState>(this);
}

const FVehiclePawnState& AFortPlayerPawn::GetVehicleStateLocal() const
{
    static auto VehicleStateLocal = GetClass()->FindPropertyByName(FName(TEXT("VehicleStateLocal")));

    return *VehicleStateLocal->ContainerPtrToValuePtr<FVehiclePawnState>(this);
}

void AFortPlayerPawn::BeginSkydiving(bool bFromBus)
{
    static auto BeginSkydiving = Anchor::Function<void (*)(AFortPlayerPawn*, bool)>(TEXT("AFortPlayerPawn::BeginSkydiving"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:BeginSkydiving"))
        .Get();

    BeginSkydiving(this, bFromBus);
}

void AFortPlayerPawn::OnBlueprintPlace()
{
    static auto OnBlueprintPlace = Anchor::Function<void (*)(AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::OnBlueprintPlace"))
        .FieldPattern("48 8B 91 %o 48 85 D2 74", StaticClass()->FindPropertyByName(FName(TEXT("BluePrintPlaceAnimation"))))
        .Start()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; mov [rsp+0x20], al; lea rdx, [rsp+0x*]; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [*+0x*]; test rcx, rcx; jz *; call 0x*")
        .Call()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .TryCall("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call [rax+0x*]; mov rcx, [*+0x*]; test rcx, rcx; jz *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .TryCall("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("mov rcx, [*+0x*]; test rcx, rcx; jz *; call 0x*")
        .Call()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rbp-0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [*+0x*]; test rcx, rcx; jz *; call 0x*")
        .Call()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [*+0x*]; test rcx, rcx; jz *; call 0x*")
        .Call()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Find("lea r9, [rbp+0x*]; mov rcx, *; lea r8, [rsp+0x*]; lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [*+0x*]; test rcx, rcx; jz *; call 0x*")
        .Call()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea r9, [*]; mov [rsp+0x20], al; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [*+0x*]; test rcx, rcx; jz *; call 0x*")
        .Call()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; mov [rsp+0x20], al; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [*+0x*]; test rcx, rcx; jz *; call 0x*")
        .Call()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov [rsp+0x20], al; lea r8, [rsp+0x*]; lea rdx, [rsp+0x*]; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [*+0x*]; test rcx, rcx; jz *; call 0x*")
        .Call()
        .Get();

    OnBlueprintPlace(this);
}

void AFortPlayerPawn::ServerHandlePickup_Implementation(AFortPickup* Pickup, float InFlyTime, const FVector& InStartDirection, bool bPlayPickupSound)
{
    if (Pickup && !Pickup->IsPendingKill())
        Pickup->SetPickupTarget(this, InFlyTime, InStartDirection, bPlayPickupSound);
}

void AFortPlayerPawn::execOnCapsuleBeginOverlap(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerPawn, execOnCapsuleBeginOverlap, Anchor::Hook()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerPawn:OnCapsuleBeginOverlap")));

    static auto OtherActor = Stack.Node->FindPropertyByName(FName(TEXT("OtherActor")));

    auto Actor = *OtherActor->ContainerPtrToValuePtr<AActor*>(Stack.Locals);

    Original(Stack, Z_Param__Result);

    if (auto PlayerPawnAthena = Cast<AFortPlayerPawnAthena>(this))
        PlayerPawnAthena->OnCapsuleBeginOverlap(Actor);
}

void AFortPlayerPawn::ServerReviveFromDBNO_Implementation(AController* EventInstigator)
{
    if (CanReviveFromDBNO(EventInstigator))
        ForceReviveFromDBNO(EventInstigator);
}

void AFortPlayerPawn::ForceReviveFromDBNO(AController* EventInstigator)
{
    auto FortAbilitySystemComponent = Cast<UFortAbilitySystemComponent>(GetAbilitySystemComponent());

    if (FortAbilitySystemComponent)
    {
        const bool bSelfRevive = EventInstigator == GetController();
        auto ReviveGameplayEffect = bSelfRevive ? GetSelfReviveGameplayEffect() : GetTeammateReviveGameplayEffect();
        auto SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(ReviveGameplayEffect, 0.f, FortAbilitySystemComponent->MakeEffectContext());

        if (SpecHandle.IsValid())
        {
            SetIsDBNO(false);
            SetPlayedDying(false);

            const float ReviveHealth = GetSetByCallerReviveHealth().GetValueAtLevel(0.f);

            if (ReviveHealth > 0.f)
            {
                float CurrentHealth = 0.f;

                if (auto HealthSet = GetHealthSet())
                    CurrentHealth = HealthSet->GetHealth().GetCurrentValue();

                SpecHandle.Data->SetSetByCallerMagnitude(FName(TEXT("ReviveHeal")), ReviveHealth - CurrentHealth);
            }

            UpdateDBNOInteractCollision();

            GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());

            static auto DBNOTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.DBNO")));
            static auto DBNOAthenaTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.DBNOAthena")));

            StopPerformingNativeAction(DBNOTag);
            StopPerformingNativeAction(DBNOAthenaTag);
            UFortAIPerceptionSystem::ForceForgetEnemy(this);

            FGameplayTagContainer AbilityTagsToCancel;
            AbilityTagsToCancel.AddTag(DBNOTag);
            AbilityTagsToCancel.AddTag(DBNOAthenaTag);
            FortAbilitySystemComponent->CancelAbilities(&AbilityTagsToCancel);

            FGameplayEventData Payload;
            Payload.Instigator = EventInstigator;
            Payload.Target = this;
            FortAbilitySystemComponent->HandleGameplayEvent(GetEventReviveTag(), &Payload);

            if (auto FeedbackManager = AFortFeedbackManager::GetFeedbackManager(this))
            {
                FFortFeedbackHandle Handle{ nullptr, FName(TEXT("Resurrected")), false, false, EFortFeedbackBroadcastFilter::FFBF_None_Max };

                FeedbackManager->TriggerEvent(Handle, EventInstigator ? Cast<AFortPawn>(EventInstigator->GetPawn()) : nullptr, this, -1.f, false, true);
            }

            auto World = GetWorld();
            auto PlayerController = Cast<AFortPlayerControllerZone>(GetController());

            if (World && PlayerController)
            {
                PlayerController->OnPawnRevived(EventInstigator);
                PlayerController->ResetQuickBarToPrimary();

                auto GameState = Cast<AFortGameState>(World->GetGameState());

                if (GameState && GameState->GetGameplayState() != EFortGameplayState::EndOfZone)
                {
                    if (auto GameMode = Cast<AFortGameMode>(World->GetAuthGameMode()))
                    {
                        if (auto DeathPenalty = GameMode->GetDeathPenaltyData().LoadSynchronous())
                            PlayerController->ApplyDeathDurabilityPenalty(bSelfRevive ? DeathPenalty->GetSelfResurrectDurabilityPenalty() : DeathPenalty->GetTeammateResurrectDurabilityPenalty());
                    }
                }
            }

            if (!bSelfRevive && EventInstigator)
            {
                auto InstigatorController = Cast<AFortPlayerControllerZone>(EventInstigator);

                if (InstigatorController && InstigatorController->GetStatManager())
                {
                    if (auto Stat = InstigatorController->GetStatManager()->AddOrGetStat(FName(TEXT("TeammateRevives")), EStatRecordingPeriod::Campaign))
                        Stat->ModifyStat(1, EStatMod::Delta);
                }
            }
        }
    }
}

UScriptStruct* FFortDBNOCarryHoisterData::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortDBNOCarryHoisterData"));

    return Struct;
}

AFortPlayerPawn*& FFortDBNOCarryHoisterData::GetDBNOHoister()
{
    static auto DBNOHoister = StaticStruct()->FindPropertyByName(FName(TEXT("DBNOHoister")));

    return *DBNOHoister->ContainerPtrToValuePtr<AFortPlayerPawn*>(this);
}

EFortDBNOCarryEvent& FFortDBNOCarryHoisterData::GetDBNOCarryEvent()
{
    static auto DBNOCarryEvent = StaticStruct()->FindPropertyByName(FName(TEXT("DBNOCarryEvent")));

    return *DBNOCarryEvent->ContainerPtrToValuePtr<EFortDBNOCarryEvent>(this);
}

void AFortPlayerPawn::ServerHoistDBNOPlayer_Implementation(AFortPlayerPawn* InDBNOHoistee)
{
    DETOUR(AFortPlayerPawn, ServerHoistDBNOPlayer_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHoistDBNOPlayer"))
        .Optional()
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortPlayerPawn::ServerHoistDBNOPlayer_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHoistDBNOPlayer"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortPlayerPawn::ServerHoistDBNOPlayer_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!InDBNOHoistee)
        return;

    auto PlayerController = Cast<AFortPlayerController>(GetController());
    auto InteractionComponent = PlayerController ? PlayerController->GetInteractionComponent() : nullptr;

    if (!InteractionComponent)
        return;

    const float InteractDistance = InteractionComponent->GetInteractDistance() * 1.5f;

    if ((InDBNOHoistee->GetActorLocation() - GetActorLocation()).SizeSquared() > InteractDistance * InteractDistance)
        return;

    InDBNOHoistee->HoistDBNOPlayer(this, EFortDBNOCarryEvent::PickedUp);
}

void AFortPlayerPawn::ServerInterrogateDBNOPlayer_Implementation(AFortPlayerPawn* InDBNOHoistee)
{
    DETOUR(AFortPlayerPawn, ServerInterrogateDBNOPlayer_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerInterrogateDBNOPlayer"))
        .Optional()
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortPlayerPawn::ServerInterrogateDBNOPlayer_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerInterrogateDBNOPlayer"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortPlayerPawn::ServerInterrogateDBNOPlayer_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!InDBNOHoistee)
        return;

    InDBNOHoistee->HoistDBNOPlayer(this, EFortDBNOCarryEvent::Interrogating);
}

void AFortPlayerPawn::HoistDBNOPlayer(AFortPlayerPawn* InDBNOHoister, EFortDBNOCarryEvent InDBNOCarryEvent)
{
    if (!InDBNOHoister)
        return;

    auto HoisterController = Cast<AFortPlayerController>(InDBNOHoister->GetController());

    if (!HoisterController || !CanBeHoistedFromDBNO(HoisterController))
        return;

    GetDBNOHoisterData().GetDBNOHoister() = InDBNOHoister;
    GetDBNOHoisterData().GetDBNOCarryEvent() = InDBNOCarryEvent;
    InDBNOHoister->GetDBNOHoistee() = this;

    OnDBNOHoisterChanged(nullptr, InDBNOCarryEvent);
    ForceNetUpdate();
}

bool AFortPlayerPawn::CanBeHoistedFromDBNO(AFortPlayerController* HoisterController)
{
    static auto CanBeHoistedFromDBNO = Anchor::VirtualFunction<bool (*)(AFortPlayerPawn*, AFortPlayerController*)>(TEXT("AFortPlayerPawn::CanBeHoistedFromDBNO"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:DBNOTryStartCarry"))
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [rdi]; mov rcx, rdi; mov rdx, rbx; call [rax+0x*]; test al, al; jz 0x*; mov rax, [rdi]; mov rdx, rbx; mov rcx, rdi; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:DBNOTryStartCarry"))
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rbx; mov rcx, rdi; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:DBNOTryStartCarry"))
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test al, al; jz 0x*; *; *; *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:DBNOTryStartCarry"))
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rbx; mov rax, [rdi]; mov rcx, rdi; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:DBNOTryStartCarry"))
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, rdi; mov rax, [rdi]; mov rdx, rbx; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:DBNOTryStartCarry"))
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [r*]; mov rdx, r*; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:DBNOTryStartCarry"))
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [r*]; mov rcx, r*; mov rdx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    return CanBeHoistedFromDBNO(this, HoisterController);
}

void AFortPlayerPawn::OnDBNOHoisterChanged(AFortPlayerPawn* PreviousDBNOHoister, EFortDBNOCarryEvent DBNOCarryEvent)
{
    static auto OnDBNOHoisterChanged = Anchor::Function<void (*)(AFortPlayerPawn*, AFortPlayerPawn*, EFortDBNOCarryEvent)>(TEXT("AFortPlayerPawn::OnDBNOHoisterChanged"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_DBNOHoisterData"))
        .Find("mov rdx, [rdx]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:OnRep_DBNOHoisterData"))
        .Find("mov rdx, [r*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    OnDBNOHoisterChanged(this, PreviousDBNOHoister, DBNOCarryEvent);
}

FFortDBNOCarryHoisterData& AFortPlayerPawn::GetDBNOHoisterData()
{
    static auto DBNOHoisterData = StaticClass()->FindPropertyByName(FName(TEXT("DBNOHoisterData")));

    return *DBNOHoisterData->ContainerPtrToValuePtr<FFortDBNOCarryHoisterData>(this);
}

AFortPlayerPawn*& AFortPlayerPawn::GetDBNOHoistee()
{
    static auto DBNOHoistee = StaticClass()->FindPropertyByName(FName(TEXT("DBNOHoistee")));

    return *DBNOHoistee->ContainerPtrToValuePtr<AFortPlayerPawn*>(this);
}

UScriptStruct* FZiplinePawnState::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.ZiplinePawnState"));

    return Struct;
}

UObject* FZiplinePawnState::GetZipline()
{
    static auto Zipline = StaticStruct()->FindPropertyByName(FName(TEXT("Zipline")));
    static auto bWeakZipline = Zipline->IsWeakObjectProperty();

    if (bWeakZipline)
        return Zipline->ContainerPtrToValuePtr<FWeakObjectPtr>(this)->Get();

    return *Zipline->ContainerPtrToValuePtr<UObject*>(this);
}

UObject* FZiplinePawnState::GetPreviousZipline()
{
    static auto PreviousZipline = StaticStruct()->FindPropertyByName(FName(TEXT("PreviousZipline")));
    static auto bWeakPreviousZipline = PreviousZipline && PreviousZipline->IsWeakObjectProperty();

    if (bWeakPreviousZipline)
        return PreviousZipline->ContainerPtrToValuePtr<FWeakObjectPtr>(this)->Get();

    return PreviousZipline ? *PreviousZipline->ContainerPtrToValuePtr<UObject*>(this) : nullptr;
}

void FZiplinePawnState::SetPreviousZipline(UObject* InPreviousZipline)
{
    static auto PreviousZipline = StaticStruct()->FindPropertyByName(FName(TEXT("PreviousZipline")));
    static auto bWeakPreviousZipline = PreviousZipline && PreviousZipline->IsWeakObjectProperty();

    if (bWeakPreviousZipline)
        *PreviousZipline->ContainerPtrToValuePtr<FWeakObjectPtr>(this) = InPreviousZipline;
    else if (PreviousZipline)
        *PreviousZipline->ContainerPtrToValuePtr<UObject*>(this) = InPreviousZipline;
}

bool FZiplinePawnState::IsZiplining() const
{
    static auto bIsZiplining = (UBoolProperty*)StaticStruct()->FindPropertyByName(FName(TEXT("bIsZiplining")));

    return bIsZiplining && bIsZiplining->GetPropertyValue_InContainer(this);
}

int32 FZiplinePawnState::GetAuthoritativeValue() const
{
    static auto AuthoritativeValue = StaticStruct()->FindPropertyByName(FName(TEXT("AuthoritativeValue")));

    return *AuthoritativeValue->ContainerPtrToValuePtr<int32>(this);
}

FZiplineVehicleState& FZiplinePawnState::GetVehicleState()
{
    static auto RemoveZiplineFromIgnoreWhenMovingTimerHandle = StaticStruct()->FindPropertyByName(FName(TEXT("RemoveZiplineFromIgnoreWhenMovingTimerHandle")));

    return *(FZiplineVehicleState*)(RemoveZiplineFromIgnoreWhenMovingTimerHandle->ContainerPtrToValuePtr<uint8>(this) + RemoveZiplineFromIgnoreWhenMovingTimerHandle->GetSize());
}

UScriptStruct* FFortClientObservedStatArray::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortClientObservedStatArray"));

    return Struct;
}

void FFortClientObservedStatArray::SetStatManager(UStatManager* InStatManager, AFortPlayerPawn* OwnerPawn)
{
    static auto SetStatManagerWithOwner = Anchor::Optional<void (*)(FFortClientObservedStatArray*, UStatManager*, AFortPlayerPawn*)>(TEXT("FFortClientObservedStatArray::SetStatManager with owner"))
        .FieldPattern("48 8D ? %o 45 33 C0 33 D2 E8", AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("ClientObservedStats"))))
        .Find("call 0x*")
        .Target()
        .Or()
        .FieldPattern("? 8D ? %o ? 33 C0 33 D2 E8", AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("ClientObservedStats"))))
        .Find("call 0x*")
        .Target()
        .Or()
        .FieldPattern("? 33 C0 ? 8D ? %o 33 D2 E8", AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("ClientObservedStats"))))
        .Find("call 0x*")
        .Target()
        .Or()
        .FieldPattern("48 8D 8E %o 31 FF 31 D2 45 31 C0 E8", AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("ClientObservedStats"))))
        .Find("call 0x*")
        .Target()
        .Get();

    if (SetStatManagerWithOwner)
    {
        SetStatManagerWithOwner(this, InStatManager, OwnerPawn);
        return;
    }

    static auto SetStatManager = Anchor::Function<void (*)(FFortClientObservedStatArray*, UStatManager*, AFortPlayerPawn*)>(TEXT("FFortClientObservedStatArray::SetStatManager"))
        .FieldPattern("48 8D ? %o 33 D2 E8", AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("ClientObservedStats"))))
        .Find("call 0x*")
        .Target()
        .Or()
        .FieldPattern("48 8D ? %o 45 33 C0 33 D2 E8", AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("ClientObservedStats"))))
        .Find("call 0x*")
        .Target()
        .Or()
        .FieldPattern("? 8D ? %o ? 33 C0 33 D2 E8", AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("ClientObservedStats"))))
        .Find("call 0x*")
        .Target()
        .Or()
        .FieldPattern("? 33 C0 ? 8D ? %o 33 D2 E8", AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("ClientObservedStats"))))
        .Find("call 0x*")
        .Target()
        .Get();

    SetStatManager(this, InStatManager, OwnerPawn);
}

UStatManager* FFortClientObservedStatArray::GetMyStatManager() const
{
    static auto MyStatManager = StaticStruct()->FindPropertyByName(FName(TEXT("MyStatManager")));

    return *MyStatManager->ContainerPtrToValuePtr<UStatManager*>(this);
}

void AFortPlayerPawn::ServerSendZiplineState_Implementation(const FZiplinePawnState& InZiplineState)
{
    static auto ZiplinePostBegin = StaticClass()->FindPropertyByName(FName(TEXT("ZiplinePostBegin")));

    auto& ZiplineState = GetZiplineState();
    auto bWasZiplining = ZiplineState.IsZiplining();
    auto PreviousZipline = ZiplineState.GetZipline();

    if (InZiplineState.GetAuthoritativeValue() > ZiplineState.GetAuthoritativeValue())
    {
        auto OldZipline = ZiplineState.GetZipline();
        auto OldPreviousZipline = ZiplineState.GetPreviousZipline();

        memcpy(&ZiplineState, &InZiplineState, FZiplinePawnState::StaticStruct()->GetPropertiesSize());

        ZiplineState.SetPreviousZipline(ZiplineState.GetZipline() == OldZipline ? OldPreviousZipline : OldZipline);
    }

    HandleZiplineStateChanged();

    if (ZiplinePostBegin && ZiplineState.IsZiplining() && (!bWasZiplining || ZiplineState.GetZipline() != PreviousZipline))
        ZiplinePostBegin->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this)->ProcessMulticastDelegate<UObject>(nullptr);
}

void AFortPlayerPawn::HandleZiplineStateChanged()
{
    static auto HandleZiplineStateChanged = Anchor::Function<void (*)(AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::HandleZiplineStateChanged"))
        .String(TEXT("[%s] LocalRole[%s] ZiplineState.bIsZiplining[%d]"))
        .Start()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ClientForceZiplineState"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"))
        .Find("test al, al; jz 0x*; mov ecx, 0x*; *; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Event(TEXT("ServerSendZiplineState"))
        .CallSite()
        .Last("call 0x*")
        .Target()
        .Get();

    HandleZiplineStateChanged(this);
}

FZiplinePawnState& AFortPlayerPawn::GetZiplineState()
{
    static auto ZiplineState = GetClass()->FindPropertyByName(FName(TEXT("ZiplineState")));

    return *ZiplineState->ContainerPtrToValuePtr<FZiplinePawnState>(this);
}

IFortMovement_ExternalZiplineProvider* AFortPlayerPawn::GetExternalZiplineProvider() const
{
    static auto GetExternalZiplineProvider = Anchor::Function<IFortMovement_ExternalZiplineProvider* (*)(const AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::GetExternalZiplineProvider"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:WantsToGoFromVehicleToZipline"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetExternalZiplineProvider(this);
}

void AFortPlayerPawn::ServerVehicleEjectForZiplining_Implementation()
{
    DETOUR(AFortPlayerPawn, ServerVehicleEjectForZiplining_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerVehicleEjectForZiplining"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto Vehicle = GetVehicleInterface();

    if (!Vehicle)
        return;

    auto ZiplineProvider = GetExternalZiplineProvider();

    if (!ZiplineProvider || ZiplineProvider->ShouldUsePawnZiplineState())
    {
        auto& VehicleState = GetZiplineState().GetVehicleState();

        VehicleState.bWantsToGoFromVehicleToZipline = true;
        VehicleState.Vehicle = const_cast<AActor*>(Vehicle->GetVehicleActorPtrConst());
        VehicleState.VehicleInterface = Vehicle;
    }
    else
    {
        ZiplineProvider->SetVehicleBeforeZipline(Vehicle);
        ZiplineProvider->SetWantsToGoFromVehicleToZipline(true);
    }

    Vehicle->EjectPlayerPawn(this);
}

void AFortPlayerPawn::ServerCancelZipliningAfterVehicleEjection_Implementation()
{
    DETOUR(AFortPlayerPawn, ServerCancelZipliningAfterVehicleEjection_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerCancelZipliningAfterVehicleEjection"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!HasAuthority())
        return;

    auto& VehicleState = GetZiplineState().GetVehicleState();

    VehicleState.bWantsToGoFromVehicleToZipline = false;
    VehicleState.Vehicle = nullptr;
    VehicleState.VehicleInterface = nullptr;
}

void AFortPlayerPawn::PlayGroupEmote(const UFortMontageItemDefinitionBase* EmoteAsset)
{
    UE_LOG(LogVelora, Log, TEXT("PlayGroupEmote %s emote %s controller %s"), *GetName(), EmoteAsset ? *EmoteAsset->GetName() : TEXT("None"), GetController() ? *GetController()->GetName() : TEXT("None"));

    if (auto PlayerController = Cast<AFortPlayerController>(GetController()))
        PlayerController->ServerPlayEmoteItem_Implementation(const_cast<UFortMontageItemDefinitionBase*>(EmoteAsset));
    else if (auto BotController = Cast<AFortAthenaAIBotController>(GetController()))
        BotController->PlayEmote(EmoteAsset);
}

void AFortPlayerPawn::execPlayGroupEmote(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerPawn, execPlayGroupEmote, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:PlayGroupEmote"))
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortPlayerPawn:PlayGroupEmote"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerPawn:PlayGroupEmote")));

    UFortMontageItemDefinitionBase* EmoteAsset = nullptr;

    Stack.StepCompiledIn(&EmoteAsset);
    Stack.Code += !!Stack.Code;

    PlayGroupEmote(EmoteAsset);
}

void AFortPlayerPawn::UpdateGameStateModifiedGravity(float GravityMultiplier)
{
    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());
    float NewGravityVal = 1.f;
    float NewVehicleGravityVal = 1.f;
    float NewJumpZ = 1.f;
    float NewJumpHorizontalAcceleration = 1.f;
    float NewJumpHorizontalVelocity = 1.f;

    if (GameState && GameState->AdjustedGravityMultiplier(this, NewGravityVal, NewVehicleGravityVal, NewJumpZ, NewJumpHorizontalAcceleration, NewJumpHorizontalVelocity))
        GravityMultiplier *= NewGravityVal;

    SetGravityMultiplier(GravityMultiplier);
}

void AFortPlayerPawn::execUpdateGameStateModifiedGravity(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerPawn, execUpdateGameStateModifiedGravity, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:UpdateGameStateModifiedGravity"))
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortPlayerPawn:UpdateGameStateModifiedGravity"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerPawn:UpdateGameStateModifiedGravity")));

    float GravityMultiplier = 0.f;

    Stack.StepCompiledIn(&GravityMultiplier);
    Stack.Code += !!Stack.Code;

    UpdateGameStateModifiedGravity(GravityMultiplier);
}

void AFortPlayerPawn::SetClientObservedStatsFromAnotherPawn(AFortPlayerPawn* OtherPawn)
{
    GetClientObservedStats().SetStatManager(OtherPawn ? OtherPawn->GetClientObservedStats().GetMyStatManager() : nullptr, this);
}

void AFortPlayerPawn::execSetClientObservedStatsFromAnotherPawn(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerPawn, execSetClientObservedStatsFromAnotherPawn, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SetClientObservedStatsFromAnotherPawn"))
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortPlayerPawn:SetClientObservedStatsFromAnotherPawn"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerPawn:SetClientObservedStatsFromAnotherPawn")));

    AFortPlayerPawn* OtherPawn = nullptr;

    Stack.StepCompiledIn(&OtherPawn);
    Stack.Code += !!Stack.Code;

    SetClientObservedStatsFromAnotherPawn(OtherPawn);
}

TArray<const UAthenaGliderItemDefinition*>& AFortPlayerPawn::GetGliderOverrideStack()
{
    static auto GliderOverrideStack = StaticClass()->FindPropertyByName(FName(TEXT("GliderOverrideStack")));

    return *GliderOverrideStack->ContainerPtrToValuePtr<TArray<const UAthenaGliderItemDefinition*>>(this);
}

void AFortPlayerPawn::PushGliderOverride(const UAthenaGliderItemDefinition* InGliderOverride)
{
    if (InGliderOverride)
        GetGliderOverrideStack().Add(InGliderOverride);
}

void AFortPlayerPawn::execPushGliderOverride(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerPawn, execPushGliderOverride, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:PushGliderOverride")))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:PushGliderOverride"))
        .Is("ret*")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:PushGliderOverride")))
        .StubExec(TEXT("/Script/FortniteGame.FortPlayerPawn:PushGliderOverride"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerPawn:PushGliderOverride")));

    static auto bHasPopOverrideOnLand = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:PushGliderOverride")))->FindPropertyByName(FName(TEXT("bPopOverrideOnLand"))) != nullptr;

    UAthenaGliderItemDefinition* InGliderOverride = nullptr;
    uint32 bPopOverrideOnLand = 0;

    Stack.StepCompiledIn(&InGliderOverride);

    if (bHasPopOverrideOnLand)
        Stack.StepCompiledIn(&bPopOverrideOnLand);

    Stack.Code += !!Stack.Code;

    PushGliderOverride(InGliderOverride);
}

void AFortPlayerPawn::PopGliderOverride(const UAthenaGliderItemDefinition* InGliderToRemove)
{
    auto& GliderOverrideStack = GetGliderOverrideStack();

    for (int32 Index = GliderOverrideStack.Num() - 1; Index >= 0; Index--)
    {
        if (GliderOverrideStack[Index] != InGliderToRemove)
            continue;

        GliderOverrideStack.RemoveAt(Index);
        return;
    }
}

void AFortPlayerPawn::execPopGliderOverride(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerPawn, execPopGliderOverride, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:PopGliderOverride")))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:PopGliderOverride"))
        .Is("ret*")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:PopGliderOverride")))
        .StubExec(TEXT("/Script/FortniteGame.FortPlayerPawn:PopGliderOverride"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerPawn:PopGliderOverride")));

    UAthenaGliderItemDefinition* InGliderToRemove = nullptr;

    Stack.StepCompiledIn(&InGliderToRemove);
    Stack.Code += !!Stack.Code;

    PopGliderOverride(InGliderToRemove);
}

void AFortPlayerPawn::ForceOpenParachuteAndOverrideGlider(const UAthenaGliderItemDefinition* InGliderOverride, bool bInResetGliderOverrideOnLanding, bool bForceIntoGliderRedeploy)
{
    static auto ForceOpenParachuteAndOverrideGlider = Anchor::Optional<void (*)(AFortPlayerPawn*, const UAthenaGliderItemDefinition*, bool, bool)>(TEXT("AFortPlayerPawn::ForceOpenParachuteAndOverrideGlider"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("setnz r9b; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();
    static auto ForceOpenParachute = Anchor::Optional<void (*)(AFortPlayerPawn*, bool)>(TEXT("AFortPlayerPawn::ForceOpenParachute"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("setnz dl; cmp [*+0x20], *; setnz *; add [*+0x20], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();
    static auto BP_ForceOpenParachute = Anchor::Optional<void (*)(AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::BP_ForceOpenParachute"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("call 0x*; test bl, bl; jz 0x*")
        .Target()
        .Get();
    static auto SetInGliderRedeploy = Anchor::Optional<void (*)(AFortPlayerPawn*, bool)>(TEXT("AFortPlayerPawn::SetInGliderRedeploy"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("call 0x*; test bl, bl; jz 0x*")
        .Find("mov dl, 0x1")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("call [rax+0x*]; test ebx, ebx; jz 0x*; mov rcx, r*; mov dl, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("call [rax+0x*]; test ebx, ebx; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, r*; mov dl, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();
    static auto OpenParachute = Anchor::VirtualFunction<void (*)(AFortPlayerPawn*, bool)>(TEXT("AFortPlayerPawn::OpenParachute"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("call [rax+0x*]; test ebx, ebx; jz 0x*; mov rcx, r*; mov dl, 0x1; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("call [rax+0x*]; test ebx, ebx; jnz 0x*")
        .Optional()
        .Get();
    static auto bResetGliderOverrideOnLanding = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bResetGliderOverrideOnLanding")));

    if (InGliderOverride)
    {
        PushGliderOverride(InGliderOverride);
        bResetGliderOverrideOnLanding->SetPropertyValue_InContainer(this, bInResetGliderOverrideOnLanding);
    }

    if (ForceOpenParachuteAndOverrideGlider)
    {
        ForceOpenParachuteAndOverrideGlider(this, InGliderOverride, bInResetGliderOverrideOnLanding, bForceIntoGliderRedeploy);
        return;
    }

    if (ForceOpenParachute)
    {
        ForceOpenParachute(this, bForceIntoGliderRedeploy);
        return;
    }

    if (!BP_ForceOpenParachute && OpenParachute)
    {
        BeginSkydiving(false);
        OpenParachute(this, false);
    }
    else
    {
        BP_ForceOpenParachute(this);
    }

    if (bForceIntoGliderRedeploy)
        SetInGliderRedeploy(this, true);
}

void AFortPlayerPawn::execForceOpenParachuteAndOverrideGlider(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerPawn, execForceOpenParachuteAndOverrideGlider, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("setnz r9b; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("call 0x*; test bl, bl; jz 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("setnz dl; cmp [*+0x20], *; setnz *; add [*+0x20], *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("call [rax+0x*]; test ebx, ebx; jz 0x*; mov rcx, r*; mov dl, 0x1; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider"))
        .Find("call [rax+0x*]; test ebx, ebx; jnz 0x*")
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerPawn:ForceOpenParachuteAndOverrideGlider")));

    UAthenaGliderItemDefinition* InGliderOverride = nullptr;
    uint32 bInResetGliderOverrideOnLanding = 0;
    uint32 bForceIntoGliderRedeploy = 0;

    Stack.StepCompiledIn(&InGliderOverride);
    Stack.StepCompiledIn(&bInResetGliderOverrideOnLanding);
    Stack.StepCompiledIn(&bForceIntoGliderRedeploy);
    Stack.Code += !!Stack.Code;

    ForceOpenParachuteAndOverrideGlider(InGliderOverride, !!bInResetGliderOverrideOnLanding, !!bForceIntoGliderRedeploy);
}

bool AFortPlayerPawn::CanReviveFromDBNO(AController* EventInstigator)
{
    static auto CanReviveFromDBNO = Anchor::VirtualFunction<bool (*)(AFortPlayerPawn*, AController*)>(TEXT("AFortPlayerPawn::CanReviveFromDBNO"))
        .String("ResurrectHere")
        .Last("lea rax, [0x*]")
        .Target()
        .IsCode()
        .Log(TEXT("AFortPlayerControllerZone::ResurrectHere"))
        .Find("mov rcx, [rax]; mov rdx, r*; mov r8, [rcx+0x*]; mov rcx, rax; call r8")
        .Find("mov r8, [rcx+0x*]")
        .Or()
        .String("ResurrectHere")
        .Last("lea rax, [0x*]")
        .Target()
        .IsCode()
        .Log(TEXT("AFortPlayerControllerZone::ResurrectHere"))
        .Find("call [*+0x*]; test al, al")
        .Or()
        .BoolTestIn(this, (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsDBNO"))), "; mov r*, rdx; mov r*, rcx")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:DBNOTryStartCarry"))
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rbx; mov rax, [rdi]; mov rcx, rdi; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortPlayerPawn::CanBeHoistedFromDBNO"))
        .SlotShift(this, 3 * sizeof(void*))
        .Has("jnz 0x*; test byte ptr [rcx+0x*], 0x*; jz 0x*; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:DBNOTryStartCarry"))
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test al, al; jz 0x*; *; *; *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortPlayerPawn::CanBeHoistedFromDBNO"))
        .SlotShift(this, 3 * sizeof(void*))
        .Has("jnz 0x*; test byte ptr [rcx+0x*], 0x*; jz 0x*; call 0x*")
        .Or()
        .String("ResurrectHere")
        .Find("lea rax, [0x*]")
        .Target()
        .IsCode()
        .Log(TEXT("AFortPlayerControllerZone::ResurrectHere"))
        .Find("call [*+0x*]; test al, al")
        .Get();

    return CanReviveFromDBNO(this, EventInstigator);
}

void AFortPlayerPawn::UpdateDBNOInteractCollision()
{
    static auto UpdateDBNOInteractCollision = Anchor::Function<void (*)(AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::UpdateDBNOInteractCollision"))
        .String(TEXT("DBNOInteractCollision"))
        .Start()
        .Get();

    UpdateDBNOInteractCollision(this);
}

void AFortPlayerPawn::UpdateMovementStyle()
{
    static auto UpdateMovementStyle = Anchor::Function<void (*)(AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::UpdateMovementStyle"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:OnRep_MovingEmote"))
        .FindEither("jmp [r*+0x*]", "call [r*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"))
        .Find("call 0x*")
        .Target()
        .Get();

    UpdateMovementStyle(this);
}

TSubclassOf<UGameplayEffect>& AFortPlayerPawn::GetSelfReviveGameplayEffect()
{
    static auto SelfReviveGameplayEffect = GetClass()->FindPropertyByName(FName(TEXT("SelfReviveGameplayEffect")));

    return *SelfReviveGameplayEffect->ContainerPtrToValuePtr<TSubclassOf<UGameplayEffect>>(this);
}

TSubclassOf<UGameplayEffect>& AFortPlayerPawn::GetTeammateReviveGameplayEffect()
{
    static auto TeammateReviveGameplayEffect = GetClass()->FindPropertyByName(FName(TEXT("TeammateReviveGameplayEffect")));

    return *TeammateReviveGameplayEffect->ContainerPtrToValuePtr<TSubclassOf<UGameplayEffect>>(this);
}

FScalableFloat& AFortPlayerPawn::GetSetByCallerReviveHealth()
{
    static auto SetByCallerReviveHealth = GetClass()->FindPropertyByName(FName(TEXT("SetByCallerReviveHealth")));

    return *SetByCallerReviveHealth->ContainerPtrToValuePtr<FScalableFloat>(this);
}

FGameplayTag AFortPlayerPawn::GetEventReviveTag()
{
    static auto EventReviveTag = GetClass()->FindPropertyByName(FName(TEXT("EventReviveTag")));

    return EventReviveTag->GetPropertyValue_InContainer<FGameplayTag>(this);
}

FFortClientObservedStatArray& AFortPlayerPawn::GetClientObservedStats()
{
    static auto ClientObservedStats = GetClass()->FindPropertyByName(FName(TEXT("ClientObservedStats")));

    return *ClientObservedStats->ContainerPtrToValuePtr<FFortClientObservedStatArray>(this);
}

APawn* AFortPlayerPawn::GetTetherPawn() const
{
    static auto TetherComponentProperty = GetClass()->FindPropertyByName(FName(TEXT("TetherComponent")));

    auto TetherComponent = *TetherComponentProperty->ContainerPtrToValuePtr<UObject*>(this);

    if (!TetherComponent)
        return nullptr;

    static auto TetherPawn = TetherComponent->GetClass()->FindPropertyByName(FName(TEXT("TetherPawn")));
    static auto bWeakTetherPawn = TetherPawn->IsWeakObjectProperty();

    if (bWeakTetherPawn)
        return (APawn*)TetherPawn->ContainerPtrToValuePtr<FWeakObjectPtr>(TetherComponent)->Get();

    return *TetherPawn->ContainerPtrToValuePtr<APawn*>(TetherComponent);
}

void AFortPlayerPawn::ServerUnmarkRespawned_Implementation()
{
    DETOUR(AFortPlayerPawn, ServerUnmarkRespawned_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerUnmarkRespawned"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bIsRespawning = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsRespawning")));
    static auto bIsRespawningInAir = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsRespawningInAir")));

    bIsRespawning->SetPropertyValue_InContainer(this, false);
    bIsRespawningInAir->SetPropertyValue_InContainer(this, false);
}

void AFortPlayerPawn::ServerSetOwnerInFirstPersonCameraMode_Implementation(bool bInFirstPersonCameraMode)
{
    DETOUR(AFortPlayerPawn, ServerSetOwnerInFirstPersonCameraMode_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerSetOwnerInFirstPersonCameraMode"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bOwnerInFirstPersonCameraMode = GetClass()->FindPropertyByName(FName(TEXT("bOwnerInFirstPersonCameraMode")));

    *bOwnerInFirstPersonCameraMode->ContainerPtrToValuePtr<bool>(this) = bInFirstPersonCameraMode;
}

void AFortPlayerPawn::ServerSetADSCameraHeldThroughWeaponSwap_Implementation(bool bHeld)
{
    DETOUR(AFortPlayerPawn, ServerSetADSCameraHeldThroughWeaponSwap_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerSetADSCameraHeldThroughWeaponSwap"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bADSCameraHeldThroughWeaponSwap = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bADSCameraHeldThroughWeaponSwap")));

    bADSCameraHeldThroughWeaponSwap->SetPropertyValue_InContainer(this, bHeld);
}

void AFortPlayerPawn::ServerDropCarriedPlayer_Implementation()
{
    DETOUR(AFortPlayerPawn, ServerDropCarriedPlayer_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerDropCarriedPlayer"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (auto MyAbilitySystemComponent = GetAbilitySystemComponent())
    {
        FGameplayTagContainer AbilityTags;
        AbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.DroppingPlayer"))));
        MyAbilitySystemComponent->TryActivateAbilitiesByTag(AbilityTags, true);
    }
}

void AFortPlayerPawn::ServerThrowCarriedPlayer_Implementation()
{
    DETOUR(AFortPlayerPawn, ServerThrowCarriedPlayer_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerThrowCarriedPlayer"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (auto MyAbilitySystemComponent = GetAbilitySystemComponent())
    {
        FGameplayTagContainer AbilityTags;
        AbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.ThrowingPlayer"))));
        MyAbilitySystemComponent->TryActivateAbilitiesByTag(AbilityTags, true);
    }
}

void AFortPlayerPawn::ServerEmoteSecondaryFirePressed_Implementation()
{
    DETOUR(AFortPlayerPawn, ServerEmoteSecondaryFirePressed_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerEmoteSecondaryFirePressed"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto OnGroupEmoteSecondaryFirePressed = GetClass()->FindPropertyByName(FName(TEXT("OnGroupEmoteSecondaryFirePressed")));

    OnGroupEmoteSecondaryFirePressed->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this)->ProcessMulticastDelegate<UObject>(nullptr);
}

void AFortPlayerPawn::RootMotionInterruptNotifyStopMontage(UAnimMontage* MontageToStop)
{
    static auto RootMotionInterruptNotifyStopMontage = Anchor::Function<void (*)(AFortPlayerPawn*, UAnimMontage*)>(TEXT("AFortPlayerPawn::RootMotionInterruptNotifyStopMontage"))
        .FieldPattern("48 8B 86 %o 48 8B 8E ? ? ? ? 4E 8B 3C F0 4A 8B 1C F1", StaticClass()->FindPropertyByName(FName(TEXT("RootMotionInterruptNotifyStack"))))
        .Find("mov rcx, rsi; mov rdx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    RootMotionInterruptNotifyStopMontage(this, MontageToStop);
}

void AFortPlayerPawn::ServerRootMotionInterruptNotifyStopMontage_Implementation(UAnimMontage* MontageToStop)
{
    DETOUR(AFortPlayerPawn, ServerRootMotionInterruptNotifyStopMontage_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerRootMotionInterruptNotifyStopMontage"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (MontageToStop)
        RootMotionInterruptNotifyStopMontage(MontageToStop);
}

void AFortPlayerPawn::MulticastSetWeaponOverrideAnimSet(UFortWeaponAnimSet* WeaponOverrideAnimSet)
{
    static auto MulticastSetWeaponOverrideAnimSet = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:MulticastSetWeaponOverrideAnimSet"));
    static auto MulticastSetWeaponOverrideAnimSet_Implementation = Anchor::VirtualFunction<void (*)(AFortPlayerPawn*, UFortWeaponAnimSet*)>(TEXT("AFortPlayerPawn::MulticastSetWeaponOverrideAnimSet_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:MulticastSetWeaponOverrideAnimSet"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Get();

    struct
    {
        UFortWeaponAnimSet* WeaponOverrideAnimSet;
    } Parms{ WeaponOverrideAnimSet };

    CallRemoteFunction(MulticastSetWeaponOverrideAnimSet, &Parms, nullptr, nullptr);
    MulticastSetWeaponOverrideAnimSet_Implementation(this, WeaponOverrideAnimSet);
}

void AFortPlayerPawn::BroadcastSetWeaponOverrideAnimSet_Implementation(UFortWeaponAnimSet* WeaponOverrideAnimSet)
{
    DETOUR(AFortPlayerPawn, BroadcastSetWeaponOverrideAnimSet_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:BroadcastSetWeaponOverrideAnimSet"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    MulticastSetWeaponOverrideAnimSet(WeaponOverrideAnimSet);
}

void AFortPlayerPawn::MulticastClearWeaponOverrideAnimSet()
{
    static auto MulticastClearWeaponOverrideAnimSet = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:MulticastClearWeaponOverrideAnimSet"));
    static auto MulticastClearWeaponOverrideAnimSet_Implementation = Anchor::VirtualFunction<void (*)(AFortPlayerPawn*)>(TEXT("AFortPlayerPawn::MulticastClearWeaponOverrideAnimSet_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:MulticastClearWeaponOverrideAnimSet"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .Get();

    CallRemoteFunction(MulticastClearWeaponOverrideAnimSet, nullptr, nullptr, nullptr);
    MulticastClearWeaponOverrideAnimSet_Implementation(this);
}

void AFortPlayerPawn::BroadcastClearWeaponOverrideAnimSet_Implementation()
{
    DETOUR(AFortPlayerPawn, BroadcastClearWeaponOverrideAnimSet_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:BroadcastClearWeaponOverrideAnimSet"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    MulticastClearWeaponOverrideAnimSet();
}

void AFortPlayerPawn::MulticastUpdateVehicleInputStateReliable(FFortAthenaVehicleInputStateReliable ReliableInput)
{
    static auto MulticastUpdateVehicleInputStateReliable = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:MulticastUpdateVehicleInputStateReliable"));
    static auto MulticastUpdateVehicleInputStateReliable_Implementation = Anchor::VirtualFunction<void (*)(AFortPlayerPawn*, FFortAthenaVehicleInputStateReliable)>(TEXT("AFortPlayerPawn::MulticastUpdateVehicleInputStateReliable_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:MulticastUpdateVehicleInputStateReliable"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Get();

    CallRemoteFunction(MulticastUpdateVehicleInputStateReliable, &ReliableInput, nullptr, nullptr);
    MulticastUpdateVehicleInputStateReliable_Implementation(this, ReliableInput);
}

void AFortPlayerPawn::ServerUpdateVehicleInputStateReliable_Implementation(FFortAthenaVehicleInputStateReliable ReliableInput)
{
    DETOUR(AFortPlayerPawn, ServerUpdateVehicleInputStateReliable_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerUpdateVehicleInputStateReliable"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    MulticastUpdateVehicleInputStateReliable(ReliableInput);
}

void AFortPlayerPawn::ClientAcknowledgeVehicleInputState(float Timestamp)
{
    static auto ClientAcknowledgeVehicleInputState = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:ClientAcknowledgeVehicleInputState"));

    CallRemoteFunction(ClientAcknowledgeVehicleInputState, &Timestamp, nullptr, nullptr);
}

void AFortPlayerPawn::ServerUpdateVehicleInputStateUnreliable_Implementation(const FFortAthenaVehicleInputStateUnreliable& ReliableInput, float Timestamp)
{
    DETOUR(AFortPlayerPawn, ServerUpdateVehicleInputStateUnreliable_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerUpdateVehicleInputStateUnreliable"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (auto Vehicle = Cast<AFortAthenaVehicle>(GetCurrentVehicle()))
    {
        Vehicle->MulticastVehicleInputStateUnreliable(ReliableInput, this);
        ClientAcknowledgeVehicleInputState(Timestamp);
    }
}

void AFortPlayerPawn::ServerPlayUnableToPerformActionMontage_Implementation()
{
    DETOUR(AFortPlayerPawn, ServerPlayUnableToPerformActionMontage_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerPlayUnableToPerformActionMontage"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto UnableToPerformActionMontage = StaticClass()->FindPropertyByName(FName(TEXT("UnableToPerformActionMontage")));
    static auto UnableToPerformActionMontageOverride = AFortWeapon::StaticClass()->FindPropertyByName(FName(TEXT("UnableToPerformActionMontageOverride")));

    auto Montage = *UnableToPerformActionMontage->ContainerPtrToValuePtr<UAnimMontage*>(this);
    auto MyCurrentWeapon = GetCurrentWeapon();
    auto MontageOverride = MyCurrentWeapon ? *UnableToPerformActionMontageOverride->ContainerPtrToValuePtr<UAnimMontage*>(MyCurrentWeapon) : nullptr;
    auto MyAbilitySystemComponent = GetAbilitySystemComponent();

    if (MontageOverride)
        Montage = MontageOverride;

    if (Montage && (!MyAbilitySystemComponent || !MyAbilitySystemComponent->GetCurrentMontage()))
        PlayAnimMontage(Montage, 1.f, FName(NAME_None));
}

UScriptStruct* FFortCosmeticDependentSwapData::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortCosmeticDependentSwapData"));

    return Struct;
}

int32 FFortCosmeticDependentSwapData::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

bool FFortCosmeticDependentSwapData::AreSwapRequirementsMet(const FFortAthenaLoadout& Loadout) const
{
    static auto SwapRequirements = StaticStruct()->FindPropertyByName(FName(TEXT("SwapRequirements")));
    static auto AreSwapRequirementsMet = Anchor::Function<bool (*)(const FFortAthenaLoadout&, const void*)>(TEXT("FFortCosmeticDependentSwapData::AreSwapRequirementsMet"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortAnimNotify_ConditionalSwapEquippedCosmetic"), [](const Anchor::FCode& Entry) { return Entry.Has("lea rdx, [r*-0x*]; mov rcx, r*; call 0x*; test al, al"); })
        .Find("lea rdx, [r*-0x*]; mov rcx, r*; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Has("mov r8b, 0x1")
        .Get();

    return AreSwapRequirementsMet(Loadout, SwapRequirements->ContainerPtrToValuePtr<void>(this));
}

const TArray<FFortSwapItemAndVariantData>& FFortCosmeticDependentSwapData::GetSwapData() const
{
    static auto SwapData = StaticStruct()->FindPropertyByName(FName(TEXT("SwapData")));

    return *SwapData->ContainerPtrToValuePtr<TArray<FFortSwapItemAndVariantData>>(this);
}

const FGuid& FFortCosmeticDependentSwapData::GetSwapId() const
{
    static auto SwapId = StaticStruct()->FindPropertyByName(FName(TEXT("SwapId")));

    return *SwapId->ContainerPtrToValuePtr<FGuid>(this);
}

void AFortPlayerPawn::ServerStartGliderSwap_Implementation()
{
    DETOUR(AFortPlayerPawn, ServerStartGliderSwap_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerStartGliderSwap"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto World = GetWorld();
    auto GlidingSwaps = World && World->InternalGetNetMode() == NM_DedicatedServer ? GetGlidingSwaps() : nullptr;

    if (!GlidingSwaps)
        return;

    for (auto& GlidingSwap : *GlidingSwaps)
    {
        if (GlidingSwap.AreSwapRequirementsMet(GetAthenaLoadout()))
            SwapPawnCosmeticItemAndVariant(GlidingSwap.GetSwapId(), GlidingSwap.GetSwapData(), true, EFortAppliedSwapItemAndVariantState::Active, false);
    }
}

void AFortPlayerPawn::ServerStopGliderSwap_Implementation()
{
    DETOUR(AFortPlayerPawn, ServerStopGliderSwap_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerStopGliderSwap"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto World = GetWorld();
    auto GlidingSwaps = World && World->InternalGetNetMode() == NM_DedicatedServer ? GetGlidingSwaps() : nullptr;

    if (!GlidingSwaps)
        return;

    for (auto& GlidingSwap : *GlidingSwaps)
        DisableCosmeticSwap(GlidingSwap.GetSwapId());
}

void AFortPlayerPawn::SwapPawnCosmeticItemAndVariant(const FGuid& SwapId, const TArray<FFortSwapItemAndVariantData>& SwapData, bool bAllowActiveHotswap, EFortAppliedSwapItemAndVariantState ForcedSwapState, bool bRefreshSwapIdDataPriority)
{
    static auto SwapPawnCosmeticItemAndVariant = Anchor::Function<void (*)(AFortPlayerPawn*, const FGuid&, const TArray<FFortSwapItemAndVariantData>&, bool, EFortAppliedSwapItemAndVariantState, bool)>(TEXT("AFortPlayerPawn::SwapPawnCosmeticItemAndVariant"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:SwapPawnCosmeticItemAndVariant"))
        .Get();

    SwapPawnCosmeticItemAndVariant(this, SwapId, SwapData, bAllowActiveHotswap, ForcedSwapState, bRefreshSwapIdDataPriority);
}

void AFortPlayerPawn::DisableCosmeticSwap(const FGuid& SwapId)
{
    static auto DisableCosmeticSwap = Anchor::Function<void (*)(AFortPlayerPawn*, const FGuid&)>(TEXT("AFortPlayerPawn::DisableCosmeticSwap"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerPawn:DisableCosmeticSwap"))
        .Get();

    DisableCosmeticSwap(this, SwapId);
}

FFortAthenaLoadout& AFortPlayerPawn::GetAthenaLoadout()
{
    static auto AthenaLoadout = StaticClass()->FindPropertyByName(FName(TEXT("AthenaLoadout")));
    static auto CosmeticLoadout = StaticClass()->FindPropertyByName(FName(TEXT("CosmeticLoadout")));

    return *(AthenaLoadout ? AthenaLoadout : CosmeticLoadout)->ContainerPtrToValuePtr<FFortAthenaLoadout>(this);
}

TRuntimeSizedArray<FFortCosmeticDependentSwapData>* AFortPlayerPawn::GetGlidingSwaps()
{
    static auto GlidingSwaps = ((UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaGliderItemDefinition")))->FindPropertyByName(FName(TEXT("GlidingSwaps")));

    auto Glider = GetAthenaLoadout().GetGlider();

    return Glider ? GlidingSwaps->ContainerPtrToValuePtr<TRuntimeSizedArray<FFortCosmeticDependentSwapData>>(Glider) : nullptr;
}
