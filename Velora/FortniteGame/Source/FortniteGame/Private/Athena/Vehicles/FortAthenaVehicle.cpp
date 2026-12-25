#include "pch.h"
#include "Athena/Vehicles/FortAthenaVehicle.h"
#include "Athena/Vehicles/FortVehicleConfigs.h"
#include "Athena/Vehicles/FortVehicleInterface.h"
#include "Pawns/FortPlayerPawn.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Controller.h"
#include "GameplayTagContainer.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/EngineTypes.h"
#include "GameplayEffectTypes.h"
#include "Math/UnrealMathUtility.h"
#include "PhysicsEngine/AggregateGeom.h"
#include "PhysicsEngine/BodyInstance.h"
#include "PhysicsEngine/BodySetup.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UObjectArray.h"
#include "UObject/Stack.h"
#include "Detour.h"
#include "Scanner.h"
#include "Config.h"

UClass* AFortAthenaVehicle::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle"));

    return Class;
}

TMulticastDelegate<void, AActor*>* AFortAthenaVehicle::GetNotifyNetCullDistanceChange()
{
    static auto NotifyNetCullDistanceChange = Anchor::Data<TMulticastDelegate<void, AActor*>*>(TEXT("AFortAthenaVehicle::NotifyNetCullDistanceChange"))
        .FieldPattern("F3 0F 59 C0 48 8D 0D ? ? ? ? 48 8B D3 F3 0F 11 83 %o", AActor::StaticClass() ? AActor::StaticClass()->FindPropertyByName(FName(TEXT("NetCullDistanceSquared"))) : nullptr)
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .FieldPattern("F3 0F 59 C0 40 32 ED F3 0F 11 86 %o", AActor::StaticClass() ? AActor::StaticClass()->FindPropertyByName(FName(TEXT("NetCullDistanceSquared"))) : nullptr)
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return NotifyNetCullDistanceChange;
}

void AFortAthenaVehicle::InitializeServerImplementations()
{
    static auto ServerUpdatePhysicsParams = (UFunction*)StaticFindObject(nullptr, nullptr, GetServerFunctionPath(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPhysicsPawn:ServerMove")) ? TEXT("ServerMove") : TEXT("ServerUpdatePhysicsParams")));

    if (!ServerUpdatePhysicsParams)
        return;

    static auto ServerUpdatePhysicsParams_Implementation = THook(TEXT("AFortAthenaVehicle::ServerUpdatePhysicsParams_Implementation"), &AFortAthenaVehicle::ServerUpdatePhysicsParams_Implementation)
        .Exec(ServerUpdatePhysicsParams)
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortAthenaVehicle::ServerUpdatePhysicsParams_Implementation"))
        .Or()
        .Exec(ServerUpdatePhysicsParams)
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortAthenaVehicle::ServerUpdatePhysicsParams_Implementation"))
        .Or()
        .Exec(ServerUpdatePhysicsParams)
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortAthenaVehicle::ServerUpdatePhysicsParams_Implementation"))
        .InChildVTables((UClass*)ServerUpdatePhysicsParams->GetOuter());

    static auto ServerUpdateInputParams_Implementation = THook(TEXT("AFortAthenaVehicle::ServerUpdateInputParams_Implementation"), &AFortAthenaVehicle::ServerUpdateInputParams_Implementation)
        .Exec(GetServerFunctionPath(TEXT("ServerUpdateInputParams")))
        .Optional()
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortAthenaVehicle::ServerUpdateInputParams_Implementation"))
        .InChildVTables((UClass*)ServerUpdatePhysicsParams->GetOuter());
}

const TCHAR* AFortAthenaVehicle::GetServerFunctionPath(const TCHAR* FunctionName)
{
    static auto Owner = StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPhysicsPawn:ServerUpdatePhysicsParams")) || StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPhysicsPawn:ServerMove")) ? TEXT("FortPhysicsPawn") : StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaSMVehicle:ServerUpdatePhysicsParams")) ? TEXT("FortAthenaSMVehicle") : TEXT("FortAthenaVehicle");
    static TCHAR Path[256];

    swprintf_s(Path, TEXT("/Script/FortniteGame.%s:%s"), Owner, FunctionName);

    return Path;
}

UScriptStruct* FReplicatedAthenaVehiclePhysicsState::StaticStruct()
{
    static auto Struct = []
    {
        auto PhysicsState = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.ReplicatedPhysicsPawnState"));

        if (!PhysicsState)
            PhysicsState = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.ReplicatedAthenaVehiclePhysicsState"));

        return PhysicsState ? PhysicsState : (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.ReplicatedAthenaSMVehiclePhysicsState"));
    }();

    return Struct;
}

FVector FReplicatedAthenaVehiclePhysicsState::GetTranslation() const
{
    static auto Translation = StaticStruct()->FindPropertyByName(FName(TEXT("Translation")));

    return Translation->GetPropertyValue_InContainer<FVector>(this);
}

FQuat FReplicatedAthenaVehiclePhysicsState::GetRotation() const
{
    static auto Rotation = StaticStruct()->FindPropertyByName(FName(TEXT("Rotation")));

    return Rotation->GetPropertyValue_InContainer<FQuat>(this);
}

FVector FReplicatedAthenaVehiclePhysicsState::GetLinearVelocity() const
{
    static auto LinearVelocity = StaticStruct()->FindPropertyByName(FName(TEXT("LinearVelocity")));

    return LinearVelocity->GetPropertyValue_InContainer<FVector>(this);
}

FVector FReplicatedAthenaVehiclePhysicsState::GetAngularVelocity() const
{
    static auto AngularVelocity = StaticStruct()->FindPropertyByName(FName(TEXT("AngularVelocity")));

    return AngularVelocity->GetPropertyValue_InContainer<FVector>(this);
}

UScriptStruct* FVehicleDamageablePart::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.VehicleDamageablePart"));

    return Struct;
}

int32 FVehicleDamageablePart::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

void FVehicleDamageablePart::SetbConsideredCriticalHit(bool bInConsideredCriticalHit)
{
    static auto bConsideredCriticalHit = StaticStruct()->FindPropertyByName(FName(TEXT("bConsideredCriticalHit")));

    if (bConsideredCriticalHit)
        *bConsideredCriticalHit->ContainerPtrToValuePtr<bool>(this) = bInConsideredCriticalHit;
}

void AFortAthenaVehicle::ServerUpdatePhysicsParams_Implementation(const FReplicatedAthenaVehiclePhysicsState& InState)
{
    static auto bEncodedContext = FReplicatedAthenaVehiclePhysicsState::StaticStruct()->FindPropertyByName(FName(TEXT("Context"))) != nullptr;
    static auto bEncodedRotation = bEncodedContext || FReplicatedAthenaVehiclePhysicsState::StaticStruct()->FindPropertyByName(FName(TEXT("SyncKey"))) != nullptr;

    static auto EncodedRotationX = Anchor::Address()
        .If(!UE::LWC::IsEnabled())
        .Pattern("F3 0F 58 2D ? ? ? ? F3 0F 58 0D")
        .Target()
        .Or()
        .If(!UE::LWC::IsEnabled())
        .Pattern("F3 0F 58 2D ? ? ? ? E9")
        .Target()
        .Or()
        .If(UE::LWC::IsEnabled())
        .Pattern("F2 0F 58 25 ? ? ? ? F2 0F 59 05")
        .Target()
        .Or()
        .If(UE::LWC::IsEnabled())
        .Pattern("F2 0F 59 05 ? ? ? ? 0F 54 CE F2 0F 58 25")
        .Find("addsd *, qword ptr [0x*]")
        .Target()
        .Or()
        .If(UE::LWC::IsEnabled())
        .Pattern("F2 0F 59 05 ? ? ? ? 0F 54 CE F2 0F 58 25")
        .Find("addsd *, [0x*]")
        .Target()
        .Get();

    static auto EncodedRotationXValue = !EncodedRotationX ? 0.0 : UE::LWC::IsEnabled() ? *(const double*)EncodedRotationX : (double)*(const float*)EncodedRotationX;

    auto PrimitiveComponent = Cast<UPrimitiveComponent>(GetRootComponent());

    if (!PrimitiveComponent)
        return;

    const auto StateRotation = InState.GetRotation();
    auto Rotation = !bEncodedRotation ? StateRotation : bEncodedContext || EncodedRotationXValue == (double)0.3f ? FQuat(StateRotation.X - 0.3f, StateRotation.Y / -0.75f, StateRotation.Z + 0.15f, StateRotation.W / 1.1f) : FQuat(StateRotation.X - 2.5f, StateRotation.Y / 0.3f, StateRotation.Z + 2.0f, StateRotation.W / -1.2f);

    PrimitiveComponent->K2_SetWorldLocationAndRotation(InState.GetTranslation(), Rotation.Rotator(), false, true);
    PrimitiveComponent->SetPhysicsLinearVelocity(InState.GetLinearVelocity(), false, NAME_None);
    PrimitiveComponent->SetPhysicsAngularVelocityInRadians(InState.GetAngularVelocity(), false, NAME_None);
}

void AFortAthenaVehicle::ServerUpdateInputParams_Implementation(const FReplicatedAthenaVehicleInputState& InState)
{
    static auto ReplicatedInputParams = GetClass()->FindPropertyByName(FName(TEXT("ReplicatedInputParams")));
    static auto LocalInputParams = GetClass()->FindPropertyByName(FName(TEXT("LocalInputParams")));

    memcpy(ReplicatedInputParams->ContainerPtrToValuePtr<void>(this), &InState, ReplicatedInputParams->GetSize());
    memcpy(LocalInputParams->ContainerPtrToValuePtr<void>(this), &InState, LocalInputParams->GetSize());

    WakeUp();
}

void AFortAthenaVehicle::WakeUp()
{
    static auto WakeUp = Anchor::VirtualFunction<void (*)(AFortAthenaVehicle*)>(TEXT("AFortAthenaVehicle::WakeUp"))
        .Exec(GetServerFunctionPath(TEXT("OnRep_InputParams")))
        .Find("jmp *")
        .Is("jmp [rax+*]")
        .Or()
        .Exec(GetServerFunctionPath(TEXT("OnRep_InputParams")))
        .Find("jmp *")
        .Target()
        .Find("jmp [rax+*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:WakeUp"))
        .Find("jmp [rax+0x*]")
        .Get();

    WakeUp(this);
}

AFortPlayerPawn* AFortAthenaVehicle::GetPawnAtSeat(int32 SeatIdx) const
{
    static auto VirtualGetPawnAtSeat = Anchor::VirtualFunction<AFortPlayerPawn* (*)(const IFortVehicleInterface*, int32)>(TEXT("AFortAthenaVehicle::GetPawnAtSeat"))
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:GetPawnAtSeat")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:GetPawnAtSeat"))
        .Find("setnz *")
        .Find("mov [*+0x20], *")
        .Find("call *")
        .Is("call [*]")
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:GetPawnAtSeat")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:GetPawnAtSeat"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call *")
        .Is("call [*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:GetPawnAtSeat"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call *")
        .Is("call [*]")
        .Optional()
        .Get();

    static auto FortVehicleInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"));

    if (VirtualGetPawnAtSeat)
        return VirtualGetPawnAtSeat((const IFortVehicleInterface*)const_cast<AFortAthenaVehicle*>(this)->GetInterfaceAddress(FortVehicleInterface), SeatIdx);

    static auto GetPawnAtSeat = Anchor::Function<AFortPlayerPawn* (*)(const AFortAthenaVehicle*, int32)>(TEXT("AFortAthenaVehicle::GetPawnAtSeat"))
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:GetPawnAtSeat"))
        .Find("setnz *")
        .Find("mov [*+0x20], *")
        .Find("call *")
        .Is("call 0x*")
        .Target()
        .Get();

    return GetPawnAtSeat(this, SeatIdx);
}

bool AFortAthenaVehicle::ForceEnterSeat(AFortPlayerPawn* Pawn, EVehicleSeats Seat, bool bIgnoreDBNOCheck)
{
    static auto ForceEnterSeatBody = Anchor::Address()
        .Pattern("48 89 5C 24 10 48 89 74 24 18 48 89 7C 24 20 41 56 48 83 EC 40 48 8B 01 48 8B FA 4C 8B F1 FF 90 ? ? ? ?")
        .Has("lea rdx, [rax+0x*]; call [rbx+0x*]; test al, al; jz 0x*; mov rax, [rsi]; xor r8d, r8d; mov rdx, rdi; mov rcx, rsi; call [rax+0x*]")
        .Or()
        .Pattern("48 89 5C 24 10 48 89 6C 24 18 56 57 41 56 48 83 EC 40 48 8B 01 48 8B FA 41 0F B6 E8 4C 8B F1 FF 90 ? ? ? ?")
        .Has("lea rdx, [rax+0x*]; call rbx; test al, al; jz 0x*; mov rax, [rsi]; mov r8d, ebp; mov rdx, rdi; mov rcx, rsi; call [rax+0x*]")
        .Or()
        .Pattern("48 89 5C 24 08 48 89 6C 24 10 44 88 4C 24 20 56 57 41 56 48 83 EC 40 48 8B 01 48 8B FA 41 0F B6 E8 4C 8B F1 FF 90 ? ? ? ?")
        .Has("lea rdx, [rax+0x*]; call rbx; test al, al; jz 0x*; mov rax, [rsi]; mov r8d, ebp; mov rdx, rdi; mov rcx, rsi; call [rax+0x*]")
        .Or()
        .Pattern("48 8B C4 48 89 58 08 48 89 68 10 48 89 70 18 44 88 48 20 57 41 56 41 57 48 83 EC 40 48 8B 01 48 8B FA 41 0F B6 E8 4C 8B F1 FF 90 ? ? ? ?")
        .Has("lea rdx, [rax+0x*]; call rbx; test al, al; jz 0x*; mov rax, [rsi]; mov r8d, ebp; mov rdx, rdi; mov rcx, rsi; call [rax+0x*]")
        .Or()
        .Pattern("48 89 5C 24 10 48 89 6C 24 18 48 89 74 24 20 57 41 56 41 57 48 83 EC 40 48 8B 01 41 8A E9 45 0F B6 F8 48 8B FA 4C 8B F1 FF 90 ? ? ? ?")
        .Has("mov rbx, [rdi+0x*]; mov rcx, rbx; mov rax, [rbx]; call [rax+0x*]")
        .Or()
        .String("AFortAthenaVehicle::ForceEnterSeat")
        .Start()
        .Or()
        .Pattern("48 89 5C 24 10 48 89 6C 24 18 48 89 74 24 20 57 41 56 41 57 48 83 EC 40 48 8B 01 41 8A E9 45 0F B6 F8 48 8B FA 4C 8B F1 FF 90 ? ? ? ?")
        .Has("mov rdx, [rdi+0x*]; mov rax, rdx; neg rax; sbb rbx, rbx")
        .Or()
        .Pattern("48 89 5C 24 10 48 89 6C 24 18 56 57 41 56 48 83 EC 40 48 8B 01 48 8B FA 41 0F B6 E8 4C 8B F1 FF 90 ? ? ? ?")
        .Has("lea rdx, [rax+0x*]; call [rbx+0x*]; test al, al; jz 0x*; mov rax, [rsi]; mov r8d, ebp; mov rdx, rdi; mov rcx, rsi; call [rax+0x*]")
        .Or()
        .Pattern("48 89 5C 24 10 48 89 6C 24 18 48 89 74 24 20 57 41 56 41 57 48 83 EC 40 48 8B 01 41 0F B6 E9 45 0F B6 F8 48 8B FA 4C 8B F1 FF 90 ? ? ? ?")
        .Has("lea rdx, [rax+0x*]; call rbx; test al, al; jz 0x*; mov rax, [rsi]; mov r8d, r15d; mov rdx, rdi; mov rcx, rsi; call [rax+0x*]")
        .Or()
        .String(TEXT("[%s] Pawn=%s Seat=%s"))
        .Start()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortAthenaVehicle:ForceEnterSeat"))
        .Optional()
        .Get();

    if (!ForceEnterSeatBody)
        return false;

    static auto ForceEnterSeat = Anchor::Optional<bool (*)(AFortAthenaVehicle*, AFortPlayerPawn*, EVehicleSeats, bool)>(TEXT("AFortAthenaVehicle::ForceEnterSeat"))
        .At(ForceEnterSeatBody)
        .Has("lea rdx, [0x*]; mov rcx, r*; call [rax+0x*]; test al, al")
        .Get();

    if (ForceEnterSeat)
        return ForceEnterSeat(this, Pawn, Seat, bIgnoreDBNOCheck);

    static auto CanContainPlayers = Anchor::VirtualFunction<bool (*)(const IFortVehicleInterface*)>(TEXT("IFortVehicleInterface::CanContainPlayers"))
        .At(ForceEnterSeatBody)
        .Find("lea rsi, [r14+0x*]; mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("lea r*, [r*+0x*]; mov rax, [r*]; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("lea rcx, [r*+0x*]; mov rax, [rcx]; call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("lea r*, [r*+0x*]; mov rcx, r*; mov rax, [r*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    static auto GameplayTags = Anchor::Function<const uint8* (*)()>(TEXT("UFortGlobals::GameplayTags"))
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov rcx, rdi; lea rdx, [rax+0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov rcx, r*; lea rdx, [rax+0x*]; call rbx")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov *, 0x*; mov rcx, r*; lea rdx, [r*+r*]; call rbx")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; lea rdx, [rax+0x*]; mov rcx, r*; call rbx")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov *, 0x*; lea rdx, [r*+r*]; mov rcx, r*; call rbx")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov rcx, r*; mov *, 0x*; lea rdx, [r*+r*]; call rbx")
        .Target()
        .Get();

    static auto AthenaEnterVehicle = Anchor::Offset(TEXT("FFortGlobalGameplayTags::AthenaEnterVehicle"))
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov rcx, rdi; lea rdx, [rax+0x*]")
        .Find("lea rdx, [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov rcx, r*; lea rdx, [rax+0x*]; call rbx")
        .Find("lea rdx, [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov *, 0x*; mov rcx, r*; lea rdx, [r*+r*]; call rbx")
        .Find("mov *, 0x*")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; lea rdx, [rax+0x*]; mov rcx, r*; call rbx")
        .Find("lea rdx, [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov *, 0x*; lea rdx, [r*+r*]; mov rcx, r*; call rbx")
        .Find("mov *, 0x*")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call 0x*; mov rcx, r*; mov *, 0x*; lea rdx, [r*+r*]; call rbx")
        .Find("mov *, 0x*")
        .Get();

    static auto CanPerformNativeAction = Anchor::VirtualFunction<bool (*)(const AFortPlayerPawn*, const FGameplayTag*)>(TEXT("AFortPawn::CanPerformNativeAction"))
        .At(ForceEnterSeatBody)
        .Find("lea rdx, [rax+0x*]; call [rbx+0x*]")
        .Find("call [rbx+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rax, [rdi]; mov rbx, [rax+0x*]")
        .Find("mov rbx, [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rax, [r*]; mov rbx, [rax+0x*]; call 0x*")
        .Find("mov rbx, [rax+0x*]")
        .Get();

    static auto CanPutPlayerInSlot = Anchor::VirtualFunction<bool (*)(const IFortVehicleInterface*, AFortPlayerPawn*, int32, bool)>(TEXT("IFortVehicleInterface::CanPutPlayerInSlot"))
        .At(ForceEnterSeatBody)
        .Find("mov rdx, rdi; mov rcx, rsi; call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov r8d, ebx; mov rcx, r*; call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov r*, r*; mov r8d, ebx; call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov r9b, 0x1")
        .Find("call [rax+0x*]; test al, al")
        .Get();

    static auto SeatPlayerInternal = Anchor::VirtualFunction<void (*)(IFortVehicleInterface*, AFortPlayerPawn*, FName&, int32)>(TEXT("IFortVehicleInterface::SeatPlayerInternal"))
        .At(ForceEnterSeatBody)
        .Find("test al, al; jz 0x*; mov rax, [r*]; lea r8, [rsp+0x*]; mov r9d, r*")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("lea r8, [rsp+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    static auto bInheritScale = Anchor::Offset(TEXT("UFortVehicleConfigs::bInheritScale"))
        .At(ForceEnterSeatBody)
        .Find("cmp byte ptr [rax+0x*], 0x0; cmovz r8, rcx")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp byte ptr [rax+0x*], r15b; cmovz r8, rcx")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], r*b; cmovz r8, rcx")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], *; cmovnz r8, rcx")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], *; lea r8, [0x*]; mov rdx, r*; cmovz r8, rcx")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], *; mov rdx, r*; cmovz r8, rcx")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmovz r8, rcx")
        .Last("cmp [rax+0x*], *")
        .Disp();

    static auto SnapToTargetNotIncludingScale = Anchor::Data<const FAttachmentTransformRules*>(TEXT("FAttachmentTransformRules::SnapToTargetNotIncludingScale"))
        .At(ForceEnterSeatBody)
        .Find("cmp byte ptr [rax+0x*], 0x0; cmovz r8, rcx")
        .Last("lea rcx, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp byte ptr [rax+0x*], r15b; cmovz r8, rcx")
        .Last("lea rcx, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], r*b; cmovz r8, rcx")
        .Last("lea rcx, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], *; cmovnz r8, rcx")
        .Last("lea r8, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], *; lea r8, [0x*]; mov rdx, r*; cmovz r8, rcx")
        .Last("lea rcx, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], *; mov rdx, r*; cmovz r8, rcx")
        .Last("lea rcx, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmovz r8, rcx")
        .Last("lea rcx, [0x*]")
        .Target()
        .Get();

    static auto SnapToTargetIncludingScale = Anchor::Data<const FAttachmentTransformRules*>(TEXT("FAttachmentTransformRules::SnapToTargetIncludingScale"))
        .At(ForceEnterSeatBody)
        .Find("cmp byte ptr [rax+0x*], 0x0; cmovz r8, rcx")
        .Last("lea r8, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp byte ptr [rax+0x*], r15b; cmovz r8, rcx")
        .Last("lea r8, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], r*b; cmovz r8, rcx")
        .Last("lea r8, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], *; cmovnz r8, rcx")
        .Last("lea rcx, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], *; lea r8, [0x*]; mov rdx, r*; cmovz r8, rcx")
        .Find("lea r8, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp [rax+0x*], *; mov rdx, r*; cmovz r8, rcx")
        .Last("lea r8, [0x*]")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmovz r8, rcx")
        .Last("lea r8, [0x*]")
        .Target()
        .Get();

    static auto AttachToActor = Anchor::Function<bool (*)(AActor*, AActor*, const FAttachmentTransformRules*, FName)>(TEXT("AActor::AttachToActor"))
        .At(ForceEnterSeatBody)
        .Find("cmovz r8, rcx; mov rcx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmovz r8, rcx; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmovnz r8, rcx; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto CharacterMovement = Anchor::Offset(TEXT("ACharacter::CharacterMovement"))
        .At(ForceEnterSeatBody)
        .Find("mov rbx, [rdi+0x*]; mov rcx, rbx; mov rax, [rbx]; call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rbx, [r*+0x*]; mov rcx, rbx; mov rax, [rbx]; call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rdx, [rdi+0x*]; mov rax, rdx; neg rax; sbb rbx, rbx")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rax, [r*+0x*]; mov ebx, *; test rax, rax; cmovnz rbx, rax; mov rcx, rbx; mov rax, [rbx]; call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rbx, [r*+0x*]; mov rax, [rbx]; mov rcx, rbx; call [rax+0x*]")
        .Disp();

    static auto StopMovementImmediately = Anchor::VirtualFunction<void (*)(UObject*)>(TEXT("UMovementComponent::StopMovementImmediately"))
        .At(ForceEnterSeatBody)
        .Find("mov rbx, [rdi+0x*]; mov rcx, rbx; mov rax, [rbx]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rbx, [r*+0x*]; mov rcx, rbx; mov rax, [rbx]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rdx, [rdi+0x*]; mov rax, rdx; neg rax; sbb rbx, rbx")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rax, [r*+0x*]; mov ebx, *; test rax, rax; cmovnz rbx, rax; mov rcx, rbx; mov rax, [rbx]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rbx, [r*+0x*]; mov rax, [rbx]; mov rcx, rbx; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    static auto ServerGetDriverPawn = Anchor::VirtualFunction<AFortPlayerPawn* (*)(const IFortVehicleInterface*)>(TEXT("IFortVehicleInterface::ServerGetDriverPawn"))
        .At(ForceEnterSeatBody)
        .Find("mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]; mov r9, [rbx]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]; mov rcx, rbx; cmp rax, rdi")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call [rax+0x*]; mov rcx, rbx; cmp rax, r*; jnz 0x*")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]; mov rdx, [rbx]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("call [rax+0x*]; cmp rax, r*; mov rcx, rbx; jnz 0x*")
        .Get();

    static auto SetMovementMode = Anchor::VirtualFunction<void (*)(UObject*, uint8, uint8)>(TEXT("UCharacterMovementComponent::SetMovementMode"))
        .At(ForceEnterSeatBody)
        .Find("mov edx, 0x6; mov rcx, rbx")
        .Find("call [r9+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp rax, rdi; jnz 0x*; call 0x*")
        .Call()
        .Is("mov rax, [rcx]; mov r8b, 0x1; mov edx, 0x6; jmp [rax+0x*]")
        .Find("jmp [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp rax, r*; jnz 0x*; call 0x*")
        .Call()
        .Is("mov rax, [rcx]; mov r8b, 0x1; mov edx, 0x6; jmp [rax+0x*]")
        .Find("jmp [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov r9, [rdx+0x*]; mov edx, 0x6")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov r9, [rdx+0x*]; lea edx, [r*+0x6]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("cmp rax, r*; mov rcx, rbx; jnz 0x*; call 0x*")
        .Call()
        .Is("mov rax, [rcx]; mov r8b, 0x1; mov edx, 0x6; jmp [rax+0x*]")
        .Find("jmp [rax+0x*]")
        .Get();

    static auto SetBase = Anchor::VirtualFunction<void (*)(AFortPlayerPawn*, USceneComponent*, FName, bool)>(TEXT("ACharacter::SetBase"))
        .At(ForceEnterSeatBody)
        .Find("mov rdx, [r14+0x*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rdx, [r*+0x*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rdx, [r*+0x*]; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov r10, [rax+0x*]; mov rax, rcx; neg rax; sbb rdx, rdx")
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov r10, [rax+0x*]; mov rax, [r*+0x*]; test rax, rax; cmovnz rdx, rax; call r10")
        .Get();

    static auto TryActivateAbilitiesByTag = Anchor::Function<bool (*)(UAbilitySystemComponent*, const FGameplayTagContainer&, bool)>(TEXT("UAbilitySystemComponent::TryActivateAbilitiesByTag"))
        .At(ForceEnterSeatBody)
        .Find("mov r8b, 0x1; lea rdx, [rsp+0x*]; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov r8b, *; lea rdx, [r*+0x*]; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov rcx, rbx; mov r8b, 0x1; lea rdx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("mov r8b, 0x1; mov rcx, rbx; lea rdx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(ForceEnterSeatBody)
        .Find("lea rdx, [rsp+0x*]; mov r8b, 0x1; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto FortVehicleInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"));
    static auto FortPlayerControllerAthena = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerControllerAthena"));
    static auto bDelayedTeleporting = FortPlayerControllerAthena ? (UBoolProperty*)FortPlayerControllerAthena->FindPropertyByName(FName(TEXT("bDelayedTeleporting"))) : nullptr;
    static auto bIsUsingJetpack = (UBoolProperty*)AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("bIsUsingJetpack")));
    static auto VehicleStateLocal = AFortPlayerPawn::StaticClass()->FindPropertyByName(FName(TEXT("VehicleStateLocal")));

    auto VehicleInterface = (IFortVehicleInterface*)GetInterfaceAddress(FortVehicleInterface);

    if (!VehicleInterface || !GameplayTags || !AttachToActor || !TryActivateAbilitiesByTag || !SnapToTargetIncludingScale || !SnapToTargetNotIncludingScale)
        return false;

    WakeUp();

    if (!Pawn || !CanContainPlayers(VehicleInterface))
        return false;

    auto Controller = Pawn->GetController();

    if (Controller && bDelayedTeleporting && Controller->IsA(FortPlayerControllerAthena) && bDelayedTeleporting->GetPropertyValue_InContainer(Controller))
        return false;

    if (!bIgnoreDBNOCheck && Pawn->GetIsDBNO())
        return false;

    if ((VehicleStateLocal ? Pawn->GetVehicleStateLocal().GetVehicle() : Pawn->GetCurrentVehicle()) || (bIsUsingJetpack && bIsUsingJetpack->GetPropertyValue_InContainer(Pawn)))
        return false;

    auto EnterVehicleTag = (const FGameplayTag*)(GameplayTags() + AthenaEnterVehicle);

    if (!CanPerformNativeAction(Pawn, EnterVehicleTag) || !CanPutPlayerInSlot(VehicleInterface, Pawn, (int32)Seat, true))
        return false;

    FName SeatName(NAME_None);
    SeatPlayerInternal(VehicleInterface, Pawn, SeatName, (int32)Seat);

    auto VehicleConfigs = (const uint8*)VehicleInterface->GetVehicleConfigs();
    AttachToActor(Pawn, this, VehicleConfigs && VehicleConfigs[bInheritScale] ? SnapToTargetIncludingScale : SnapToTargetNotIncludingScale, SeatName);

    auto MovementComponent = *(UObject**)((uint8*)Pawn + CharacterMovement);
    StopMovementImmediately(MovementComponent);
    SetMovementMode(MovementComponent, 6, ServerGetDriverPawn(VehicleInterface) == Pawn ? 1 : 2);
    SetBase(Pawn, GetRootComponent(), SeatName, true);

    if (auto AbilitySystemComponent = Pawn->GetAbilitySystemComponent())
    {
        FGameplayTagContainer TagContainer;
        TagContainer.AddTag(*EnterVehicleTag);

        TryActivateAbilitiesByTag(AbilitySystemComponent, TagContainer, true);
    }

    return true;
}

float AFortAthenaVehicle::ModifyIncomingDamage(float Damage, const FGameplayTagContainer& InTags, const FGameplayEffectContextHandle& EffectContext, AController* EventInstigator, AActor* DamageCauser)
{
    DETOUR(AFortAthenaVehicle, ModifyIncomingDamage, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts")) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ModifyIncomingDamage"))
        .Has("call [rax+0x80]; test al, al")
        .Find("setnz *")
        .Find("mov rdx, [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::ModifyIncomingDamage"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts")) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ModifyIncomingDamage"))
        .Find("bt rax, 0x8")
        .Find("setnz *")
        .Find("mov rdx, [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::ModifyIncomingDamage"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts")) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ModifyIncomingDamage"))
        .Find("add [*+0x20], *; mov rcx, *; mov rax, [*]; mov rdx, [rax+0x*]")
        .Find("mov rdx, [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::ModifyIncomingDamage"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts")) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ModifyIncomingDamage"))
        .Find("add [*+0x20], *; mov rax, [*]; mov rcx, *; mov rdx, [rax+0x*]")
        .Find("mov rdx, [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::ModifyIncomingDamage"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts")) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ModifyIncomingDamage"))
        .Find("add [*+0x20], *; mov r8, *; mov rax, [*]; mov rcx, *; mov rdx, [rax+0x*]")
        .Find("mov rdx, [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::ModifyIncomingDamage"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts")) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ModifyIncomingDamage"))
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::ModifyIncomingDamage"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts")) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ModifyIncomingDamage"))
        .Find("setnz *")
        .Find("mov rdx, [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::ModifyIncomingDamage"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
        .Optional()
        .Inline());

    const float ModifiedDamage = Original(Damage, InTags, EffectContext, EventInstigator, DamageCauser);

    if (ModifiedDamage > 0.0f)
        AbsorbDamageIntoDamagablePart(Damage, EffectContext);

    return ModifiedDamage;
}

void AFortAthenaVehicle::AbsorbDamageIntoDamagablePart(float Damage, const FGameplayEffectContextHandle& EffectContext)
{
    static auto ShapeName = FVehicleDamageablePart::StaticStruct()->FindPropertyByName(FName(TEXT("ShapeName")));

    auto HitResult = EffectContext.GetHitResult();
    auto BulletCollisionComponent = GetVehicleBulletCollisionComponent();

    if (Config::bLogReplication)
        UE_LOG(LogVelora, Log, TEXT("Vehicle part hit %s damage %f hit %d component %s bullet component %s element %d parts %d"), *GetName(), Damage, HitResult != nullptr, HitResult && HitResult->GetComponent().Get() ? *HitResult->GetComponent().Get()->GetName() : TEXT("none"), BulletCollisionComponent ? *BulletCollisionComponent->GetName() : TEXT("none"), HitResult ? (int32)HitResult->GetElementIndex() : -1, GetDamageableParts().Num());

    if (!HasAuthority() || !HitResult || !BulletCollisionComponent || HitResult->GetComponent().Get() != BulletCollisionComponent)
        return;

    auto& DamageableParts = GetDamageableParts();

    if (!DamageableParts.Num())
    {
        SetupDamageableParts();

        if (DamageableParts.Num())
            OnRep_DamageableParts(TRuntimeSizedArray<FVehicleDamageablePart>());
    }

    auto BodyInstance = ShapeName ? BulletCollisionComponent->GetBodyInstance(NAME_None, true) : nullptr;
    auto BodySetup = BodyInstance ? BodyInstance->GetBodySetup() : nullptr;

    for (int32 Index = 0; Index < DamageableParts.Num(); Index++)
    {
        const int32 ShapeIndex = !ShapeName ? DamageableParts[Index].ShapeIndex : BodySetup ? BodySetup->GetAggGeom().GetElementIndexByName(ShapeName->GetPropertyValue_InContainer<FName>(&DamageableParts[Index])) : INDEX_NONE;

        if (ShapeIndex != HitResult->GetElementIndex() || DamageableParts[Index].Health <= 0.0f)
            continue;

        const TRuntimeSizedArray<FVehicleDamageablePart> PrevDamageableParts = DamageableParts;

        DamageableParts[Index].Health = FMath::Max(DamageableParts[Index].Health - Damage, 0.0f);

        OnRep_DamageableParts(PrevDamageableParts);
        ForceNetUpdate();

        return;
    }
}

void AFortAthenaVehicle::DestroyAllDamageableParts()
{
    auto& DamageableParts = GetDamageableParts();
    const TRuntimeSizedArray<FVehicleDamageablePart> PrevDamageableParts = DamageableParts;

    for (auto& Part : DamageableParts)
    {
        if (Part.Health > 0.0f)
            Part.Health = 0.0f;
    }

    OnRep_DamageableParts(PrevDamageableParts);
    ForceNetUpdate();
}

void AFortAthenaVehicle::execDestroyAllDamageableParts(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortAthenaVehicle, execDestroyAllDamageableParts, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:DestroyAllDamageableParts"))
        .Find("mov [*+0x20], *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortAthenaVehicle:DestroyAllDamageableParts"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortAthenaVehicle:DestroyAllDamageableParts")));

    Stack.Code += !!Stack.Code;

    DestroyAllDamageableParts();
}

void AFortAthenaVehicle::RepairAllDamageableParts(float NewHealth)
{
    DETOUR(AFortAthenaVehicle, RepairAllDamageableParts, Anchor::Hook()
        .If(Anchor::Address()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
            .Find("jmp [*+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
            .Is("ret*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
            .Find("setnz *; add [*+0x20], *; mov rax, [*]; call [rax+0x*]")
            .Find("call [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
            .Is("ret*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
            .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov rax, [*]; call [rax+0x*]")
            .Find("call [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
            .Is("ret*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
            .Find("add [*+0x20], *; mov rax, [*]; call [rax+0x*]")
            .Find("call [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
            .Is("ret*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
            .Find("add [*+0x20], *; movss xmm1, *; mov rax, [*]; mov rcx, *; call [rax+0x*]")
            .Find("call [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"))
            .Is("ret*")
            .Get() != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("jmp [*+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::RepairAllDamageableParts"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("setnz *; add [*+0x20], *; mov rax, [*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::RepairAllDamageableParts"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov rax, [*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::RepairAllDamageableParts"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("add [*+0x20], *; mov rax, [*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::RepairAllDamageableParts"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("add [*+0x20], *; movss xmm1, *; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortAthenaVehicle::RepairAllDamageableParts"))
        .InChildVTables(AFortAthenaVehicle::StaticClass()), Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("jmp [*+0x*]")
        .Entry(TEXT("/Script/ValetRuntime.Default__FortDagwoodVehicle"))
        .Find("call 0x*")
        .IsTarget("ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("setnz *; add [*+0x20], *; mov rax, [*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/ValetRuntime.Default__FortDagwoodVehicle"))
        .Find("call 0x*")
        .IsTarget("ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov rax, [*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/ValetRuntime.Default__FortDagwoodVehicle"))
        .Find("call 0x*")
        .IsTarget("ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/ValetRuntime.Default__FortDagwoodVehicle"))
        .Find("pop r*; jmp 0x*")
        .Find("jmp 0x*")
        .IsTarget("ret*")
        .Optional()
        .AtCall());

    static auto FortVehicleInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"));
    static auto Function = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle:RepairAllDamageableParts"));
    static auto bHasNewHealth = Function && Function->FindPropertyByName(FName(TEXT("NewHealth"))) != nullptr;

    auto VehicleInterface = HasAuthority() ? (IFortVehicleInterface*)GetInterfaceAddress(FortVehicleInterface) : nullptr;
    auto VehicleConfigs = VehicleInterface ? VehicleInterface->GetVehicleConfigs() : nullptr;

    if (!VehicleConfigs)
        return;

    auto& DamageableParts = GetDamageableParts();
    const auto& PartConfigs = VehicleConfigs->GetDamageableParts();
    const TRuntimeSizedArray<FVehicleDamageablePart> PrevDamageableParts = DamageableParts;

    for (auto& Part : DamageableParts)
    {
        if (Part.ConfigIndex >= 0 && Part.ConfigIndex < PartConfigs.Num())
            Part.Health = bHasNewHealth ? FMath::Min(NewHealth, PartConfigs[Part.ConfigIndex].GetMaxHealth()) : PartConfigs[Part.ConfigIndex].GetMaxHealth();
    }

    OnRep_DamageableParts(PrevDamageableParts);
    ForceNetUpdate();
}

void AFortAthenaVehicle::SetupToggleableShapeCollision()
{
    DETOUR(AFortAthenaVehicle, SetupToggleableShapeCollision, Anchor::Hook()
        .Body(TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts"))
        .VirtualIs(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"), "lea rdx, [rcx+0x*]; jmp %t")
        .LogSlot(TEXT("AFortAthenaVehicle::SetupToggleableShapeCollision"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RefreshDamageableParts"))
        .Find("jmp 0x*")
        .Target()
        .Is("lea rdx, [rcx+0x*]; jmp 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:RefreshDamageableParts"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *; lea rdx, [rcx+0x*]; jmp 0x*")
        .FieldPattern("48 8D 91 %o E9", AFortAthenaVehicle::StaticClass() ? AFortAthenaVehicle::StaticClass()->FindPropertyByName(FName(TEXT("DamageableParts"))) : nullptr)
        .Reference("lea r*, [0x*]")
        .Target()
        .Optional()
        .Inline());

    SetupDamageableParts();

    Original();
}

void AFortAthenaVehicle::SetupDamageableParts()
{
    static auto FortVehicleInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"));
    static auto BoneName = FVehicleDamageablePart::StaticStruct()->FindPropertyByName(FName(TEXT("BoneName")));
    static auto ShapeName = FVehicleDamageablePart::StaticStruct()->FindPropertyByName(FName(TEXT("ShapeName")));

    auto& DamageableParts = GetDamageableParts();
    auto VehicleInterface = (IFortVehicleInterface*)GetInterfaceAddress(FortVehicleInterface);
    auto VehicleConfigs = HasAuthority() && !DamageableParts.Num() && VehicleInterface ? VehicleInterface->GetVehicleConfigs() : nullptr;
    auto BulletCollisionComponent = VehicleConfigs ? GetVehicleBulletCollisionComponent() : nullptr;
    auto BodyInstance = BulletCollisionComponent ? BulletCollisionComponent->GetBodyInstance(NAME_None, true) : nullptr;
    auto BodySetup = BodyInstance ? BodyInstance->GetBodySetup() : nullptr;

    if (BodySetup)
    {
        auto SkeletalMeshComponent = VehicleInterface->GetSkeletalMeshComponent();
        const auto& PartConfigs = VehicleConfigs->GetDamageableParts();

        for (int32 ConfigIndex = 0; ConfigIndex < PartConfigs.Num(); ConfigIndex++)
        {
            const int32 ShapeIndex = BodySetup->GetAggGeom().GetElementIndexByName(PartConfigs[ConfigIndex].GetShapeName());

            if (ShapeIndex == INDEX_NONE)
                continue;

            auto& Part = DamageableParts[DamageableParts.AddUninitialized()];

            memset(&Part, 0, FVehicleDamageablePart::GetTypeSize());
            FVehicleDamageablePart::StaticStruct()->InitializeStruct(&Part);
            Part.ConfigIndex = ConfigIndex;

            if (BoneName)
            {
                BoneName->SetPropertyValue_InContainer<FName>(&Part, PartConfigs[ConfigIndex].GetBoneName());
            }
            else
            {
                Part.BoneIndex = SkeletalMeshComponent ? SkeletalMeshComponent->GetBoneIndex(PartConfigs[ConfigIndex].GetBoneName()) : INDEX_NONE;
            }

            if (ShapeName)
            {
                ShapeName->SetPropertyValue_InContainer<FName>(&Part, PartConfigs[ConfigIndex].GetShapeName());
            }
            else
            {
                Part.ShapeIndex = ShapeIndex;
            }

            Part.Health = PartConfigs[ConfigIndex].GetbStartsDisabled() ? 0.0f : PartConfigs[ConfigIndex].GetMaxHealth();
            Part.SetbConsideredCriticalHit(PartConfigs[ConfigIndex].GetbConsideredCriticalHit());
        }
    }
}

void AFortAthenaVehicle::OnRep_DamageableParts(const TRuntimeSizedArray<FVehicleDamageablePart>& PrevDamageableParts)
{
    static auto OnRep_DamageableParts = Anchor::Function<void (*)(AFortAthenaVehicle*, const TRuntimeSizedArray<FVehicleDamageablePart>&)>(TEXT("AFortAthenaVehicle::OnRep_DamageableParts"))
        .Body(TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts"))
        .Get();

    OnRep_DamageableParts(this, PrevDamageableParts);
}

TRuntimeSizedArray<FVehicleDamageablePart>& AFortAthenaVehicle::GetDamageableParts()
{
    static auto DamageableParts = StaticClass()->FindPropertyByName(FName(TEXT("DamageableParts")));

    return *DamageableParts->ContainerPtrToValuePtr<TRuntimeSizedArray<FVehicleDamageablePart>>(this);
}

UPrimitiveComponent* AFortAthenaVehicle::GetVehicleBulletCollisionComponent() const
{
    static auto bInlined = Anchor::Exists()
        .Body(TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts"))
        .Find("mov e*, [r*+0x*]; call 0x*; mov r8d, e*; mov rdx, rax; mov rcx, r*; call 0x*")
        .Or()
        .Body(TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts"))
        .Find("mov e*, [r*+0x*]; mov rax, [0x*]; test rax, rax; jz 0x*; lea rdx, [rsp+0x*]; mov [rdx], rax; mov rcx, r*; mov r8d, e*; call 0x*")
        .Or()
        .Body(TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts"))
        .FieldFind("mov r8d, [r*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("BulletCollisionComponentTag"))))
        .Get();

    if (bInlined)
    {
        static auto BulletCollisionComponentTag = StaticClass()->FindPropertyByName(FName(TEXT("BulletCollisionComponentTag")));

        return BulletCollisionComponentTag ? (UPrimitiveComponent*)FindComponentByTag(UPrimitiveComponent::StaticClass(), TGameLayout<FName>::Load(BulletCollisionComponentTag->ContainerPtrToValuePtr<FName>(this))) : nullptr;
    }

    static auto GetVehicleBulletCollisionComponent =Anchor::Function<UPrimitiveComponent* (*)(const AFortAthenaVehicle*)>(TEXT("AFortAthenaVehicle::GetVehicleBulletCollisionComponent"))
        .Body(TEXT("/Script/FortniteGame.FortAthenaVehicle:OnRep_DamageableParts"))
        .Find("call 0x*")
        .Target()
        .Get();

    return GetVehicleBulletCollisionComponent(this);
}

void AFortAthenaVehicle::ServerSetMoveStickAcceleratesVehicles_Implementation(bool bNewValue)
{
    DETOUR(AFortAthenaVehicle, ServerSetMoveStickAcceleratesVehicles_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ServerSetMoveStickAcceleratesVehicles"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bMoveStickAcceleratesVehicles = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bMoveStickAcceleratesVehicles")));

    bMoveStickAcceleratesVehicles->SetPropertyValue_InContainer(this, bNewValue);
}

void AFortAthenaVehicle::ServerSetIgnoreAllFallingDamage_Implementation(bool InIgnoreAllFallingDamage)
{
    DETOUR(AFortAthenaVehicle, ServerSetIgnoreAllFallingDamage_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ServerSetIgnoreAllFallingDamage"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bIgnoreAllFallingDamage = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIgnoreAllFallingDamage")));

    bIgnoreAllFallingDamage->SetPropertyValue_InContainer(this, InIgnoreAllFallingDamage);
}

void AFortAthenaVehicle::ServerSetIgnoreNextFallingDamage_Implementation(bool InIgnoreNextFallingDamage)
{
    DETOUR(AFortAthenaVehicle, ServerSetIgnoreNextFallingDamage_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:ServerSetIgnoreNextFallingDamage"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortAthenaVehicle"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bIgnoreNextFallingDamage = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIgnoreNextFallingDamage")));

    bIgnoreNextFallingDamage->SetPropertyValue_InContainer(this, InIgnoreNextFallingDamage);
}

void AFortAthenaVehicle::MulticastVehicleInputStateUnreliable(const FFortAthenaVehicleInputStateUnreliable& InputState, AFortPlayerPawn* Pawn)
{
    static auto MulticastVehicleInputStateUnreliable = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicle:MulticastVehicleInputStateUnreliable"));
    static auto MulticastVehicleInputStateUnreliable_Implementation = Anchor::VirtualFunction<void (*)(AFortAthenaVehicle*, const FFortAthenaVehicleInputStateUnreliable&, AFortPlayerPawn*)>(TEXT("AFortAthenaVehicle::MulticastVehicleInputStateUnreliable_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:MulticastVehicleInputStateUnreliable"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Get();

    struct
    {
        FFortAthenaVehicleInputStateUnreliable InputState;
        AFortPlayerPawn* Pawn;
    } Parms{ InputState, Pawn };

    CallRemoteFunction(MulticastVehicleInputStateUnreliable, &Parms, nullptr, nullptr);
    MulticastVehicleInputStateUnreliable_Implementation(this, InputState, Pawn);
}

void AFortAthenaVehicle::SetExploded(bool bNewExploded)
{
    static auto SetExploded = Anchor::Function<void (*)(AFortAthenaVehicle*, bool)>(TEXT("AFortAthenaVehicle::SetExploded"))
        .FieldPattern("48 89 44 24 48 8A 81 %b 89 C1 80 E1 01 38 CA 74", (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bExploded"))))
        .Start()
        .Get();

    SetExploded(this, bNewExploded);
}

float AFortAthenaVehicle::GetSelfDestructCleanupDelay() const
{
    static auto GetSelfDestructCleanupDelay = Anchor::VirtualFunction<float (*)(const AFortAthenaVehicle*)>(TEXT("AFortAthenaVehicle::GetSelfDestructCleanupDelay"))
        .Exec(TEXT("/Script/FortniteGame.FortAthenaVehicle:GetSelfDestructCleanupDelay"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Get();

    return GetSelfDestructCleanupDelay(this);
}
