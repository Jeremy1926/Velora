#include "pch.h"
#include "Components/FortControllerComponent_Aircraft.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/FortPlayerStateAthena.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortControllerComponent_Aircraft::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortControllerComponent_Aircraft"));

    return Class;
}

bool UFortControllerComponent_Aircraft::IsInAircraft() const
{
    static auto CurrentAircraft = Anchor::Offset(TEXT("UFortControllerComponent_Aircraft::CurrentAircraft"))
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Aircraft:IsInAircraft"))
        .Optional()
        .Find("cmp qword ptr [rcx+0x*], 0x0; setnz al")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Aircraft:IsInAircraft"))
        .Find("cmp qword ptr [rcx+0x*], 0x0; setnz [r8]")
        .Disp();

    if (CurrentAircraft > 0)
        return *(void**)((uint8_t*)this + CurrentAircraft) != nullptr;

    static auto InAircraft = Anchor::Offset(TEXT("UFortControllerComponent_Aircraft::IsInAircraft"))
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Aircraft:IsInAircraft"))
        .FirstOf("movzx eax, byte ptr [rcx+0x*]", "mov al, [rcx+0x*]")
        .Disp();

    return *((uint8_t*)this + InAircraft);
}

bool& UFortControllerComponent_Aircraft::GetIsAttemptingAircraftJump()
{
    static auto bIsAttemptingAircraftJump = Anchor::Offset(TEXT("UFortControllerComponent_Aircraft::bIsAttemptingAircraftJump"))
        .String(TEXT("FortGameModeAthena::FinishRestartPlayer -- Found potential teleport spot. Retrying."))
        .Start()
        .Find("cmp [rax+0x*], *")
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"), [](const Anchor::FCode& Entry) { return Entry.Has("call [rax+0x*]; test rax, rax; jz 0x*; *; cmp byte ptr [rax+0x*], 0x1; *; jnz 0x*; test r*, r*; jz 0x*; mov rax, [r*+0x*]; lea rdx, [rsp+0x*]; mov [rdx+0x10], rax"); })
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; *; cmp byte ptr [rax+0x*], 0x1; *; jnz 0x*; test r*, r*; jz 0x*; mov rax, [r*+0x*]; lea rdx, [rsp+0x*]; mov [rdx+0x10], rax")
        .Find("cmp byte ptr [rax+0x*], 0x1")
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"), [](const Anchor::FCode& Entry) { return Entry.Has("call [rax+0x*]; test rax, rax; jz 0x*; xor *, *; xor *, *; cmp byte ptr [rax+0x*], 0x1; jnz 0x*; test bpl, bpl; mov rcx, *; jz 0x*"); })
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; xor *, *; xor *, *; cmp byte ptr [rax+0x*], 0x1; jnz 0x*; test bpl, bpl; mov rcx, *; jz 0x*")
        .Find("cmp byte ptr [rax+0x*], 0x1")
        .Disp();

    return *(bool*)((uint8_t*)this + bIsAttemptingAircraftJump);
}

void UFortControllerComponent_Aircraft::SetIsAttemptingAircraftJump(bool bIsAttemptingAircraftJump)
{
    static auto AttemptingAircraftJumpFlags = Anchor::Offset(TEXT("UFortControllerComponent_Aircraft::AttemptingAircraftJumpFlags"))
        .String(TEXT("FortGameModeAthena::FinishRestartPlayer -- Found potential teleport spot. Retrying."))
        .Start()
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; xor *, *; test byte ptr [rax+0x*], 0x*")
        .Find("test byte ptr [rax+0x*], 0x*")
        .Optional()
        .Disp();

    static auto AttemptingAircraftJumpMask = (uint8)Anchor::Offset(TEXT("UFortControllerComponent_Aircraft::AttemptingAircraftJumpMask"))
        .String(TEXT("FortGameModeAthena::FinishRestartPlayer -- Found potential teleport spot. Retrying."))
        .Start()
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; xor *, *; test byte ptr [rax+0x*], 0x*")
        .Find("test byte ptr [rax+0x*], 0x*")
        .Optional()
        .Imm();

    if (AttemptingAircraftJumpFlags <= 0)
    {
        GetIsAttemptingAircraftJump() = bIsAttemptingAircraftJump;
        return;
    }

    auto& Flags = *((uint8*)this + AttemptingAircraftJumpFlags);
    Flags = bIsAttemptingAircraftJump ? Flags | AttemptingAircraftJumpMask : Flags & ~AttemptingAircraftJumpMask;
}

void UFortControllerComponent_Aircraft::ServerAttemptAircraftJump_Implementation(TGameValue<FRotator> GameClientRotation)
{
    DETOUR(UFortControllerComponent_Aircraft, ServerAttemptAircraftJump_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Aircraft:ServerAttemptAircraftJump"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Aircraft"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Aircraft:ServerAttemptAircraftJump"))
        .Find("call [*+0x*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Aircraft"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Aircraft:ServerAttemptAircraftJump"))
        .Find("call r8; test al, al")
        .Find("call [*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Aircraft"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Aircraft:ServerAttemptAircraftJump"))
        .Find("setnz *")
        .Find("call [*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Aircraft"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Aircraft")));

    const FRotator ClientRotation = GameClientRotation.Get();
    auto PlayerController = Cast<AFortPlayerController>(GetOwner());

    if (!PlayerController)
        return;

    SetIsAttemptingAircraftJump(true);

    if (IsInAircraft())
    {
        PlayerController->SetStateName(NAME_Inactive);
        PlayerController->SetAirSpawnControlRotation(ClientRotation);
        PlayerController->ServerRestartPlayer_Implementation();
        PlayerController->SetControlRotation(ClientRotation);
    }

    SetIsAttemptingAircraftJump(false);

    auto PlayerControllerAthena = Cast<AFortPlayerControllerAthena>(PlayerController);
    auto PlayerState = PlayerControllerAthena ? Cast<AFortPlayerStateAthena>(PlayerControllerAthena->GetPlayerState()) : nullptr;

    if (!PlayerState || PlayerControllerAthena->GetSkydiveLeader() != PlayerState)
        return;

    for (auto OtherPlayerState : GetWorld()->GetGameState()->GetPlayerArray())
    {
        auto SquadMember = Cast<AFortPlayerStateAthena>(OtherPlayerState);

        if (!SquadMember || SquadMember == PlayerState || SquadMember->GetSquadId() != PlayerState->GetSquadId())
            continue;

        if (auto OtherPlayerController = Cast<AFortPlayerControllerAthena>(SquadMember->GetOwner()))
        {
            if (auto AircraftComponent = OtherPlayerController->FindComponentByClass<UFortControllerComponent_Aircraft>())
                AircraftComponent->ServerAttemptAircraftJump_Implementation(ClientRotation);
        }
    }
}
