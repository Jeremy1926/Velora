#include "pch.h"
#include "Building/BuildingGameplayActorSpawnMachine.h"
#include "Athena/FortGameModeAthena.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/FortPlayerStateAthena.h"
#include "Athena/Vehicles/FortAthenaVehicle.h"
#include "Athena/Vehicles/FortVehicleInterface.h"
#include "Pawns/FortPlayerPawn.h"
#include "Items/FortInventory.h"
#include "Items/FortWorldItemDefinition.h"
#include "FortInteractInterface.h"
#include "FortKismetLibrary.h"
#include "GameplayEffectTypes.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Delegates/MulticastDelegateBase.h"
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Math/UnrealMathUtility.h"
#include "Templates/Casts.h"
#include "TimerManager.h"
#include "UObject/Class.h"
#include "UObject/ScriptInterface.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"
#include "Detour.h"

struct BGA_Athena_SCMachine_C_eventTriggerRespawnFX_Parms
{
    AFortPlayerPawn* PhaseInPawn;
    bool bEnhancedResurrection;
};

struct FPendingResurrection
{
    TWeakObjectPtr<ABuildingGameplayActorSpawnMachine> SpawnMachine;
    TWeakObjectPtr<AFortPlayerControllerAthena> PlayerController;
};

struct FPendingNextPlayer
{
    TWeakObjectPtr<ABuildingGameplayActorSpawnMachine> SpawnMachine;
    float Time;
};

struct FPendingSkydiveCheck
{
    TWeakObjectPtr<ABuildingGameplayActorSpawnMachine> SpawnMachine;
    TWeakObjectPtr<AFortPlayerPawn> Player;
    float Time;
};

static TArray<FPendingResurrection> PendingResurrections;

static TArray<FPendingNextPlayer> PendingNextPlayers;

static TArray<FPendingSkydiveCheck> PendingSkydiveChecks;

UClass* ABuildingGameplayActorSpawnMachine::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine"));

    return Class;
}

void ABuildingGameplayActorSpawnMachine::HandleOnResurrectTimerComplete()
{
    DETOUR(ABuildingGameplayActorSpawnMachine, HandleOnResurrectTimerComplete, Anchor::Hook()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; xor esi, esi")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("and dword ptr [rsp+0x*], 0x0; lea rax, [0x*]; mov [rsp+0x*], rax")
        .Find("lea rax, [0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("and dword ptr [rsp+0x*], 0x0; lea rax, [0x*]; xor r8d, r8d; mov [rsp+0x*], rax")
        .Find("lea rax, [0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("and dword ptr [rsp+0x*], 0x0; lea rax, [0x*]; lea rcx, *; mov [rsp+0x*], rax")
        .Find("lea rax, [0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; xor edi, edi")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rsp+0x*], e*; lea r8, [rsp+0x*]; mov [rsp+0x*], rax")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rsp+0x*], e*; mov [rsp+0x*], rax; lea r8, *")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; and dword ptr [rsp+0x*], 0x0; lea r8, [rsp+0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; lea rdx, [rsp+0x*]; mov [rsp+0x*], rax")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; xor r8d, r8d; mov [rsp+0x*], rax")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov qword ptr [rsp+0x*], 0x0; lea rcx, [rsp+0x*]; mov [rsp+0x*], rax")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; *; xor edi, edi")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rbp-0x*], rax; movaps xmm6, xmm0")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; lea r8, [rbp-0x*]; mov rdx, *; mov [rbp-0x*], rax")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov ecx, [rsp+0x*]; mov rdx, *; and dword ptr [rsp+0x*], 0x0; lea r8, [rsp+0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; *; *; *; mov [rbp-0x*], rax")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; *; *; mov [rbp-0x*], rax")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rsp+0x*], rax; mov [rsp+0x*], e*")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rbp-0x*], rax; mov rdx, r*; movaps xmm1, [rbp-0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; movaps xmm6, xmm0; mov [rbp-0x*], rax")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; lea r8, [rbp-0x*]; mov [rbp-0x*], rax")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rbp-0x*], rax; movaps xmm1, [rbp-0x*]; lea r8, [rbp-0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; and dword ptr [rbp-0x*], 0x0; mov [rbp-0x*], rax; movaps xmm6, xmm0; movaps xmm1, [rbp-0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("mov dword ptr [rsp+0x*], 0xbf800000")
        .Last("lea rax, [0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; movss [rsp+0x28], xmm0")
        .Last("lea rax, [0x*]")
        .IsTarget("ret*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("add r*, 0x*; lea rax, [0x*]; mov [r*], rax; mov dword ptr [r*+0x8], 0x0; movss [rsp+0x20], xmm0")
        .Find("lea rax, [0x*]")
        .IsTarget("ret*")
        .Optional()
        .AtReference());

    static auto GetGameAccountId = Anchor::Function<FUniqueNetIdRepl* (*)(const AFortPlayerController*, FUniqueNetIdRepl*)>(TEXT("AFortPlayerController::GetGameAccountId"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerController:GetGameAccountId"))
        .Get();
    static auto bContainsInlined = Anchor::Exists()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("add r*, 0x*; lea rax, [0x*]; mov [r*], rax; mov dword ptr [r*+0x8], 0x0; movss [rsp+0x20], xmm0")
        .Get();
    static auto Contains = Anchor::Optional<bool (*)(const TArray<FUniqueNetIdRepl>*, const FUniqueNetIdRepl&)>(TEXT("TArray<FUniqueNetIdRepl>::Contains"))
        .If(!bContainsInlined)
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rax, [rdi]; mov rcx, rdi; call [rax+0x*]; test al, al")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .If(!bContainsInlined)
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]; test al, al")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .If(!bContainsInlined)
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rax, [r14]; mov rcx, r14; call [rax+0x*]; test al, al")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .If(!bContainsInlined)
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rax, [r15]; mov rcx, r15; call [rax+0x*]; test al, al")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .If(!bContainsInlined)
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rdx, [rax]; mov rcx, rax; call [rdx+0x*]; test al, al")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .If(!bContainsInlined)
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rdx, [*]; call [rdx+0x*]; test al, al")
        .Find("call 0x*", 2)
        .Target()
        .Get();

    if (!HasAuthority() || GetSpawnMachineState() != ESpawnMachineState::Active)
        return;

    for (auto PlayerState : GetWorld()->GetGameState()->GetPlayerArray())
    {
        auto PlayerStateAthena = Cast<AFortPlayerStateAthena>(PlayerState);
        auto PlayerController = PlayerStateAthena ? Cast<AFortPlayerControllerAthena>(PlayerStateAthena->GetOwner()) : nullptr;

        if (!PlayerController || (GetSquadId() != INDEX_NONE ? PlayerStateAthena->GetSquadId() != GetSquadId() : PlayerStateAthena->GetTeamIndex() != GetActiveTeam()) || PlayerController->IsPlayerAlive())
            continue;

        bool bResurrecting = false;

        for (auto& PendingResurrection : PendingResurrections)
            bResurrecting |= PendingResurrection.PlayerController.Get() == PlayerController;

        if (bResurrecting)
            continue;

        FUniqueNetIdRepl GameAccountId;
        GetGameAccountId(PlayerController, &GameAccountId);

        bool bContains = Contains && Contains(&GetPlayerIdsForResurrection(), GameAccountId);

        for (int32 Index = 0; !Contains && Index < GetPlayerIdsForResurrection().Num(); Index++)
            bContains |= GetPlayerIdsForResurrection()[Index] == GameAccountId;

        if (!bContains)
            continue;

        PlayerController->RespawnPlayerAfterDeath(FGameplayTag::RequestGameplayTag(FName(TEXT("Respawn.Reason.RebootVan")), false), RebootPlayersInAir(), false);

        PendingResurrections.Add(FPendingResurrection{ this, PlayerController });

        auto ResurrectTimerHandle = FTimerManager::CanSetTimers() ? GetResurrectTimerHandle() : nullptr;

        if (ResurrectTimerHandle)
            GetWorld()->GetTimerManager().SetTimer(*ResurrectTimerHandle, this, &ABuildingGameplayActorSpawnMachine::HandleOnResurrectTimerComplete, GetResurrectionNextPlayerDelay().GetValueAtLevel(0.0f));
        else
            PendingNextPlayers.Add(FPendingNextPlayer{ this, GetWorld()->GetTimeSeconds() + GetResurrectionNextPlayerDelay().GetValueAtLevel(0.0f) });

        return;
    }

    static auto RemoveAll = Anchor::Function<void (*)(FMulticastDelegateBase<FWeakObjectPtr>*, const void*)>(TEXT("FMulticastDelegateBase::RemoveAll"))
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Log(TEXT("ABuildingGameplayActorSpawnMachine::HandleOnTeamWipedOut"))
        .Find("lea rcx, [rdi+0x*]")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov rdx, rdi; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov r8, *; mov [rsp+0x*], rax")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov rdx, rdi; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rsp+0x*], rax")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov rdx, rdi; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov r8, *; mov [rsp+0x*], rax")
        .Target()
        .Find("lea rcx, [rax+0x*]; mov rdx, rdi; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Find("lea rcx, [rax+0x*]; mov rdx, rdi; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Find("lea rcx, [rdx+0x*]; mov rdx, rdi; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], r*")
        .Target()
        .Find("lea rcx, [r*+0x*]; mov rdx, rdi; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Find("add rcx, 0x*; mov rdx, rdi; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], r*")
        .Target()
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], e*; mov [rsp+0x*], rcx")
        .Target()
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rsp+0x*], rax")
        .Target()
        .Find("mov rdx, rbx; lea rcx, [rax+0x*]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea r9, [rsp+0x*]; lea rax, [0x*]")
        .Find("lea rax, [0x*]")
        .Target()
        .Find("lea rcx, [rax+0x*]; mov rdx, rbx; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; and [rsp+0x*], *; mov [rsp+0x*], rcx")
        .Target()
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; lea r9, [rsp+0x*]; mov [rsp+0x*], rax")
        .Target()
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; lea rdx, [rbp-0x*]; mov r8, *; mov [rsp+0x*], rax")
        .Target()
        .Find("mov rdx, rbx; lea rcx, [rax+0x*]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; *; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; *; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; *; *; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; *; mov [rsp+0x*], rax")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; *; *; *; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Call()
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("add rcx, 0x*; lea rax, [0x*]; lea r9, [rsp+0x*]; mov [r9], rax")
        .Find("lea rax, [0x*]")
        .Target()
        .Find("add rcx, 0x*; mov rdx, rsi; call 0x*")
        .Call()
        .Get();

    static auto OnTeamWipedOut = Anchor::Offset(TEXT("ABuildingGameplayActorSpawnMachine::HandleOnTeamWipedOut"))
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Find("lea rcx, [rdi+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov rdx, rdi; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov r8, *; mov [rsp+0x*], rax")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov rdx, rdi; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rsp+0x*], rax")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov rdx, rdi; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov r8, *; mov [rsp+0x*], rax")
        .Target()
        .Find("lea rcx, [rax+0x*]; mov rdx, rdi; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Find("lea rcx, [rax+0x*]; mov rdx, rdi; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Find("lea rcx, [rdx+0x*]; mov rdx, rdi; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], r*")
        .Target()
        .Find("lea rcx, [r*+0x*]; mov rdx, rdi; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Find("add rcx, 0x*; mov rdx, rdi; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], r*")
        .Target()
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], e*; mov [rsp+0x*], rcx")
        .Target()
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; mov [rsp+0x*], rax")
        .Target()
        .Find("mov rdx, rbx; lea rcx, [rax+0x*]; call 0x*")
        .Find("lea rcx, [rax+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea r9, [rsp+0x*]; lea rax, [0x*]")
        .Find("lea rax, [0x*]")
        .Target()
        .Find("lea rcx, [rax+0x*]; mov rdx, rbx; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; and [rsp+0x*], *; mov [rsp+0x*], rcx")
        .Target()
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Find("lea rcx, [r*+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; lea r9, [rsp+0x*]; mov [rsp+0x*], rax")
        .Target()
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Find("lea rcx, [r*+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; lea rdx, [rbp-0x*]; mov r8, *; mov [rsp+0x*], rax")
        .Target()
        .Find("mov rdx, rbx; lea rcx, [rax+0x*]; call 0x*")
        .Find("lea rcx, [rax+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; *; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Find("lea rcx, [r*+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; *; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; *; *; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Find("lea rcx, [r*+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Find("lea rcx, [r*+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rax, [0x*]; *; mov [rsp+0x*], rax")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("lea rcx, [0x*]; *; *; *; mov [rsp+0x*], rcx")
        .Target()
        .Is("mov [rsp+0x8], rbx; push rdi")
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("add rcx, 0x*; lea rax, [0x*]; lea r9, [rsp+0x*]; mov [r9], rax")
        .Get();

    if (auto GameMode = Cast<AFortGameModeAthena>(GetWorld()->GetAuthGameMode()))
        RemoveAll((FMulticastDelegateBase<FWeakObjectPtr>*)((uint8_t*)GameMode + OnTeamWipedOut), this);

    OnResurrectionCompleted();
}

void ABuildingGameplayActorSpawnMachine::OnResurrectionCompleted()
{
    static auto OnResurrectionCompleted = Anchor::Optional<void (*)(ABuildingGameplayActorSpawnMachine*)>(TEXT("ABuildingGameplayActorSpawnMachine::OnResurrectionCompleted"))
        .If(!Scanner::Event(TEXT("OnResurrectionCompleted")).Has("cmp dl, [rcx+0x*]"))
        .Event(TEXT("OnResurrectionCompleted"))
        .Get();

    if (OnResurrectionCompleted)
    {
        OnResurrectionCompleted(this);

        return;
    }

    ProcessEvent(FindFunctionChecked(FName(TEXT("OnResurrectionCompleted"))), nullptr);
}

void ABuildingGameplayActorSpawnMachine::OnPlayerPawnResurrected(AFortPlayerPawn* PlayerPawn)
{
    static auto DelayBeforeSkydiveCheck = GetClass()->FindPropertyByName(FName(TEXT("DelayBeforeSkydiveCheck")));
    const float SkydiveCheckDelay = !DelayBeforeSkydiveCheck ? 0.0f : DelayBeforeSkydiveCheck->GetElementSize() == sizeof(double) ? (float)*DelayBeforeSkydiveCheck->ContainerPtrToValuePtr<double>(this) : *DelayBeforeSkydiveCheck->ContainerPtrToValuePtr<float>(this);

    if (!PlayerPawn)
        return;

    KnockPlayerPawns(PlayerPawn);
    KnockVehicles();
    TriggerRespawnFX(PlayerPawn);
    GiveWeaponsAndResources(UFortKismetLibrary::GetFortPlayerControllerFromActor(PlayerPawn));

    if (!DelayBeforeSkydiveCheck)
    {
        SkydiveIfAirborne(PlayerPawn);
    }
    else if (FTimerManager::CanSetTimers())
    {
        FTimerHandle SkydiveCheckTimerHandle{};

        GetWorld()->GetTimerManager().SetTimer(SkydiveCheckTimerHandle, FTimerDelegate::CreateUObject(this, &ABuildingGameplayActorSpawnMachine::SkydiveIfStillAirborne, TWeakObjectPtr<AFortPlayerPawn>(PlayerPawn)), SkydiveCheckDelay, false);
    }
    else
    {
        PendingSkydiveChecks.Add(FPendingSkydiveCheck{ this, PlayerPawn, GetWorld()->GetTimeSeconds() + SkydiveCheckDelay });
    }
}

void ABuildingGameplayActorSpawnMachine::SkydiveIfStillAirborne(TWeakObjectPtr<AFortPlayerPawn> Player)
{
    if (auto PlayerPawn = Player.Get())
        SkydiveIfAirborne(PlayerPawn);
}

bool ABuildingGameplayActorSpawnMachine::RebootPlayersInAir() const
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine:RebootPlayersInAir")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine:RebootPlayersInAir"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine:RebootPlayersInAir")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine:RebootPlayersInAir"))
        .Find("setnz *; add r*, r*")
        .Get();

    if (bInlined)
    {
        static auto RebootInAir = Anchor::Data<const int32*>(TEXT("ABuildingGameplayActorSpawnMachine::RebootPlayersInAir value"))
            .Exec(TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine:RebootPlayersInAir"))
            .Find("add [*+0x20], *")
            .Find("cmp dword ptr [0x*], 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine:RebootPlayersInAir"))
            .Find("setnz *; add r*, r*")
            .Find("cmp dword ptr [0x*], 0x*")
            .Target()
            .Get();

        static auto RebootInAirValue = (int32)Anchor::Offset(TEXT("ABuildingGameplayActorSpawnMachine::RebootPlayersInAir compare"))
            .Exec(TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine:RebootPlayersInAir"))
            .Find("add [*+0x20], *")
            .Find("cmp dword ptr [0x*], 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine:RebootPlayersInAir"))
            .Find("setnz *; add r*, r*")
            .Find("cmp dword ptr [0x*], 0x*")
            .Imm();

        return RebootInAir && *RebootInAir == RebootInAirValue;
    }

    static auto RebootPlayersInAir = Anchor::Function<bool (*)(const ABuildingGameplayActorSpawnMachine*)>(TEXT("ABuildingGameplayActorSpawnMachine::RebootPlayersInAir"))
        .Native(TEXT("/Script/FortniteGame.BuildingGameplayActorSpawnMachine:RebootPlayersInAir"))
        .Get();

    return RebootPlayersInAir(this);
}

void ABuildingGameplayActorSpawnMachine::KnockPlayerPawns(AFortPlayerPawn* IgnoreKnock)
{
    TArray<AActor*> OverlappingActors;
    GetBlockingVolume()->GetOverlappingActors(OverlappingActors, AFortPlayerPawn::StaticClass());

    for (auto OverlappingActor : OverlappingActors)
    {
        auto PlayerPawn = OverlappingActor != IgnoreKnock ? Cast<AFortPlayerPawn>(OverlappingActor) : nullptr;

        if (!PlayerPawn)
            continue;

        const FVector KnockDirection = GetActorForwardVector().RotateAngleAxis(FMath::FRandRange(0.0f, 360.0f), FVector(0.0f, 0.0f, 1.0f)) * GetXYKnockAmountPlayer();

        PlayerPawn->LaunchCharacter(FVector(KnockDirection.X, KnockDirection.Y, GetZKnockAmountPlayer()), true, true);
    }
}

void ABuildingGameplayActorSpawnMachine::KnockVehicles()
{
    static auto FortVehicleInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"));
    static auto FortCharacterVehicle = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortCharacterVehicle"));

    for (auto VehicleClass : { AFortAthenaVehicle::StaticClass(), FortCharacterVehicle })
    {
        if (!VehicleClass)
            continue;

        TArray<AActor*> OverlappingActors;
        GetBlockingVolume()->GetOverlappingActors(OverlappingActors, VehicleClass);

        for (auto OverlappingActor : OverlappingActors)
        {
            auto VehicleInterface = FortVehicleInterface ? (IFortVehicleInterface*)OverlappingActor->GetInterfaceAddress(FortVehicleInterface) : nullptr;
            const AActor* Vehicle = FortVehicleInterface ? (VehicleInterface ? VehicleInterface->GetVehicleActorPtrConst() : nullptr) : Cast<AFortAthenaVehicle>(OverlappingActor);

            if (!Vehicle)
                continue;

            const FVector KnockDirection = GetActorForwardVector().RotateAngleAxis(FMath::FRandRange(0.0f, 360.0f), FVector(0.0f, 0.0f, 1.0f)) * GetXYKnockAmountVehicle();

            UFortKismetLibrary::BroadcastAbilityImpactAtLocation(this, nullptr, const_cast<AActor*>(Vehicle), FVector(KnockDirection.X, KnockDirection.Y, GetZKnockAmountVehicle()), 777.0f, FName(NAME_None), false);
        }
    }
}

void ABuildingGameplayActorSpawnMachine::TriggerRespawnFX(AFortPlayerPawn* PhaseInPawn)
{
    static auto TriggerRespawnFX = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Game/Athena/Items/EnvironmentalItems/SCMachine/BGA_Athena_SCMachine.BGA_Athena_SCMachine_C:TriggerRespawnFX"));
    static auto BP_VictoryDrone_C = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Game/Blueprints/Adventures/SpawnTeleporter/BP_VictoryDrone.BP_VictoryDrone_C"));

    BGA_Athena_SCMachine_C_eventTriggerRespawnFX_Parms Parms{ PhaseInPawn };

    if (TriggerRespawnFX)
        CallRemoteFunction(TriggerRespawnFX, &Parms, nullptr, nullptr);

    FTransform SpawnTransform;
    SpawnTransform.SetLocation(GetPadCollision()->GetComponentLocation());
    SpawnTransform.SetRotation(GetActorRotation().Quaternion());

    auto VictoryDrone = BP_VictoryDrone_C ? UGameplayStatics::BeginDeferredActorSpawnFromClass(this, BP_VictoryDrone_C, SpawnTransform, ESpawnActorCollisionHandlingMethod::AlwaysSpawn, nullptr) : nullptr;

    if (!VictoryDrone)
        return;

    for (auto PropertyName : { TEXT("TeleportIn"), TEXT("IsAthena"), TEXT("InLobby") })
    {
        if (auto Property = (UBoolProperty*)VictoryDrone->GetClass()->FindPropertyByName(FName(PropertyName)))
            Property->SetPropertyValue_InContainer(VictoryDrone, true);
    }

    VictoryDrone = UGameplayStatics::FinishSpawningActor(VictoryDrone, SpawnTransform);

    if (!VictoryDrone)
        return;

    VictoryDrone->SetLifeSpan(2.25f);
    VictoryDrone->K2_AttachToActor(PhaseInPawn, FName(NAME_None), EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepRelative, true);
}

void ABuildingGameplayActorSpawnMachine::GiveWeaponsAndResources(AFortPlayerController* FortPC)
{
    static auto FortInventoryOwnerInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortInventoryOwnerInterface"));

    TArray<FFortItemEntry> LootToDrop;

    if (!UFortKismetLibrary::PickLootDrops(&LootToDrop, GetGrantedItemsLootTier(), 0, -1))
        return;

    for (auto& ItemEntry : LootToDrop)
    {
        auto ItemDefinition = Cast<UFortWorldItemDefinition>(ItemEntry.GetItemDefinition());

        if (!ItemDefinition)
            continue;

        TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner;
        InventoryOwner.SetObject(FortPC);
        InventoryOwner.SetInterface(FortPC ? FortPC->GetInterfaceAddress(FortInventoryOwnerInterface) : nullptr);

        UFortKismetLibrary::GiveItemToInventoryOwner(InventoryOwner, ItemDefinition, ItemEntry.GetCount(), true);
    }
}

void ABuildingGameplayActorSpawnMachine::SkydiveIfAirborne(AFortPlayerPawn* Player)
{
    const FVector Start = Player->GetActorLocation();

    TArray<AActor*> ActorsToIgnore;
    FHitResult OutHit;
    const bool bHit = UKismetSystemLibrary::LineTraceSingle(this, Start, Start + FVector(0.0f, 0.0f, GetHeightCheckForSkydive()), ETraceTypeQuery::TraceTypeQuery7, false, ActorsToIgnore, EDrawDebugTrace::None, OutHit, true, FLinearColor(1.0f, 0.0f, 0.0f, 1.0f), FLinearColor(0.0f, 1.0f, 0.0f, 1.0f), 5.0f);

    if (!bHit || OutHit.GetActor().Get() != this)
        Player->BeginSkydiving(false);
}

void ABuildingGameplayActorSpawnMachine::TickPendingResurrections()
{
    for (int32 Index = PendingResurrections.Num() - 1; Index >= 0; Index--)
    {
        auto SpawnMachine = PendingResurrections[Index].SpawnMachine.Get();
        auto PlayerController = PendingResurrections[Index].PlayerController.Get();

        if (SpawnMachine && PlayerController && !PlayerController->IsPlayerAlive())
            continue;

        PendingResurrections.RemoveAt(Index);

        if (!SpawnMachine || !PlayerController)
            continue;

        if (auto GameMode = Cast<AFortGameModeAthena>(SpawnMachine->GetWorld()->GetAuthGameMode()))
            GameMode->AddToAlivePlayers(PlayerController);

        if (auto PlayerState = Cast<AFortPlayerStateAthena>(PlayerController->GetPlayerState()))
            PlayerState->PlayerPawnRebooted();

        SpawnMachine->OnPlayerPawnResurrected(PlayerController->GetMyFortPawn());
    }

    for (int32 Index = PendingSkydiveChecks.Num() - 1; Index >= 0; Index--)
    {
        auto SpawnMachine = PendingSkydiveChecks[Index].SpawnMachine.Get();
        auto Player = PendingSkydiveChecks[Index].Player.Get();

        if (SpawnMachine && Player && SpawnMachine->GetWorld()->GetTimeSeconds() < PendingSkydiveChecks[Index].Time)
            continue;

        PendingSkydiveChecks.RemoveAt(Index);

        if (SpawnMachine && Player)
            SpawnMachine->SkydiveIfAirborne(Player);
    }

    for (int32 Index = PendingNextPlayers.Num() - 1; Index >= 0; Index--)
    {
        auto SpawnMachine = PendingNextPlayers[Index].SpawnMachine.Get();

        if (SpawnMachine && SpawnMachine->GetWorld()->GetTimeSeconds() < PendingNextPlayers[Index].Time)
            continue;

        PendingNextPlayers.RemoveAt(Index);

        if (SpawnMachine)
            SpawnMachine->HandleOnResurrectTimerComplete();
    }
}

FTimerHandle* ABuildingGameplayActorSpawnMachine::GetResurrectTimerHandle()
{
    static auto DefaultObject = StaticClass()->GetDefaultObject(false);
    static auto InteractInterface = IFortInteractInterface::StaticClass() ? (uint8*)DefaultObject->GetInterfaceAddress(IFortInteractInterface::StaticClass()) : nullptr;
    static auto PointerOffset = InteractInterface ? (int32)(InteractInterface - (uint8*)DefaultObject) : 0;
    static char Adjust[48] = {};
    static auto AdjustLength = snprintf(Adjust, sizeof(Adjust), "lea r*, [r*-0x%x]", PointerOffset);
    static auto bInterfaceThis = PointerOffset > 0 && Anchor::Exists()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find(std::string_view(Adjust, AdjustLength))
        .Get();
    static auto ResurrectTimerHandle = Anchor::Offset(TEXT("ABuildingGameplayActorSpawnMachine::ResurrectTimerHandle"))
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; movss [rsp+0x28], xmm0")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; mov rcx, rbx; movaps xmm3, xmm6")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; mov dword ptr [rsp+0x3c], 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; mov [rsp+0x38], *; lea rcx, [rsp+0x38]; mov [rsp+0x20], rcx")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("mov rdx, [rsp+0x*]; movaps xmm3, xmm6; movss [rsp+0x28], xmm0; add rdx, 0x*")
        .Find("add rdx, 0x*")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; mov r8, rax; and word ptr [rsp+0x*], 0x0")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Last("lea rdx, [r*+0x*]; mov rcx, rbx; movaps xmm3, xmm6")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Last("lea rdx, [r*+0x*]; mov r8, rax; mov rcx, rbx; movaps xmm3, xmm6")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; mov rcx, rbx; mov r8, rax; movaps xmm3, xmm6")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; mov dword ptr [rbp-0x*], 0xbf800000; movaps xmm3, xmm6")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("mov rcx, rbx; lea rdx, [r*+0x*]; mov dword ptr [rsp+0x*], 0x*; movaps xmm3, xmm6")
        .Find("lea rdx, [r*+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("mov dword ptr [rsp+0x*], 0xbf800000; lea rdx, [r*+0x*]; mov r8, rax; movaps xmm3, xmm6")
        .Find("lea rdx, [r*+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; mov rcx, rbx; mov dword ptr [rsp+0x*], 0xbf800000; movaps xmm3, xmm6")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; mov rcx, rbx; mov dword ptr [rsp+0x*], 0xbf800000; mov r8, rax")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("lea rdx, [r*+0x*]; mov r8, rax; mov [rsp+0x20], rcx; mov rcx, rbx; mov dword ptr [rsp+0x*], 0xbf800000")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Find("mov dword ptr [rsp+0x*], 0xbf800000")
        .Find("call 0x*")
        .Last("lea rdx, [r*+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("add r*, 0x*; lea rax, [0x*]; mov [r*], rax; mov dword ptr [r*+0x8], 0x0; movss [rsp+0x20], xmm0")
        .Get();

    return ResurrectTimerHandle ? (FTimerHandle*)((uint8*)this + ResurrectTimerHandle + (bInterfaceThis ? PointerOffset : 0)) : nullptr;
}

TArray<FUniqueNetIdRepl>& ABuildingGameplayActorSpawnMachine::GetPlayerIdsForResurrection()
{
    static auto PlayerIdsForResurrection = GetClass()->FindPropertyByName(FName(TEXT("PlayerIdsForResurrection")));

    return *PlayerIdsForResurrection->ContainerPtrToValuePtr<TArray<FUniqueNetIdRepl>>(this);
}

int32 ABuildingGameplayActorSpawnMachine::GetSquadId() const
{
    static auto SquadId = GetClass()->FindPropertyByName(FName(TEXT("SquadId")));

    return SquadId ? *SquadId->ContainerPtrToValuePtr<uint8>(this) : INDEX_NONE;
}

uint8 ABuildingGameplayActorSpawnMachine::GetActiveTeam() const
{
    static auto ActiveTeam = GetClass()->FindPropertyByName(FName(TEXT("ActiveTeam")));

    return *ActiveTeam->ContainerPtrToValuePtr<uint8>(this);
}

ESpawnMachineState ABuildingGameplayActorSpawnMachine::GetSpawnMachineState() const
{
    static auto SpawnMachineState = GetClass()->FindPropertyByName(FName(TEXT("SpawnMachineState")));

    return *SpawnMachineState->ContainerPtrToValuePtr<ESpawnMachineState>(this);
}

FScalableFloat& ABuildingGameplayActorSpawnMachine::GetResurrectionNextPlayerDelay()
{
    static auto ResurrectionNextPlayerDelay = GetClass()->FindPropertyByName(FName(TEXT("ResurrectionNextPlayerDelay")));

    return *ResurrectionNextPlayerDelay->ContainerPtrToValuePtr<FScalableFloat>(this);
}

UCapsuleComponent* ABuildingGameplayActorSpawnMachine::GetBlockingVolume() const
{
    static auto BlockingVolume = GetClass()->FindPropertyByName(FName(TEXT("BlockingVolume")));

    return *BlockingVolume->ContainerPtrToValuePtr<UCapsuleComponent*>(this);
}

UStaticMeshComponent* ABuildingGameplayActorSpawnMachine::GetPadCollision() const
{
    static auto PadCollision = GetClass()->FindPropertyByName(FName(TEXT("PadCollision")));

    return *PadCollision->ContainerPtrToValuePtr<UStaticMeshComponent*>(this);
}

FName ABuildingGameplayActorSpawnMachine::GetGrantedItemsLootTier() const
{
    static auto GrantedItemsLootTier = GetClass()->FindPropertyByName(FName(TEXT("GrantedItemsLootTier")));

    return GrantedItemsLootTier->GetPropertyValue_InContainer<FName>(this);
}

float ABuildingGameplayActorSpawnMachine::GetHeightCheckForSkydive() const
{
    static auto HeightCheckForSkydive = GetClass()->FindPropertyByName(FName(TEXT("HeightCheckForSkydive")));

    return HeightCheckForSkydive->GetElementSize() == sizeof(double) ? (float)*HeightCheckForSkydive->ContainerPtrToValuePtr<double>(this) : *HeightCheckForSkydive->ContainerPtrToValuePtr<float>(this);
}

float ABuildingGameplayActorSpawnMachine::GetXYKnockAmountPlayer() const
{
    static auto XYKnockAmountPlayer = GetClass()->FindPropertyByName(FName(TEXT("XYKnockAmountPlayer")));

    return XYKnockAmountPlayer->GetElementSize() == sizeof(double) ? (float)*XYKnockAmountPlayer->ContainerPtrToValuePtr<double>(this) : *XYKnockAmountPlayer->ContainerPtrToValuePtr<float>(this);
}

float ABuildingGameplayActorSpawnMachine::GetZKnockAmountPlayer() const
{
    static auto ZKnockAmountPlayer = GetClass()->FindPropertyByName(FName(TEXT("ZKnockAmountPlayer")));

    return ZKnockAmountPlayer->GetElementSize() == sizeof(double) ? (float)*ZKnockAmountPlayer->ContainerPtrToValuePtr<double>(this) : *ZKnockAmountPlayer->ContainerPtrToValuePtr<float>(this);
}

float ABuildingGameplayActorSpawnMachine::GetXYKnockAmountVehicle() const
{
    static auto XYKnockAmountVehicle = GetClass()->FindPropertyByName(FName(TEXT("XYKnockAmountVehicle")));

    return XYKnockAmountVehicle->GetElementSize() == sizeof(double) ? (float)*XYKnockAmountVehicle->ContainerPtrToValuePtr<double>(this) : *XYKnockAmountVehicle->ContainerPtrToValuePtr<float>(this);
}

float ABuildingGameplayActorSpawnMachine::GetZKnockAmountVehicle() const
{
    static auto ZKnockAmountVehicle = GetClass()->FindPropertyByName(FName(TEXT("ZKnockAmountVehicle")));

    return ZKnockAmountVehicle->GetElementSize() == sizeof(double) ? (float)*ZKnockAmountVehicle->ContainerPtrToValuePtr<double>(this) : *ZKnockAmountVehicle->ContainerPtrToValuePtr<float>(this);
}
