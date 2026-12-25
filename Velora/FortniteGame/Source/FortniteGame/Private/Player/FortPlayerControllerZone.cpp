#include "pch.h"
#include "Player/FortPlayerControllerZone.h"
#include "Player/FortPlayerState.h"
#include "Player/FortPlayerStateZone.h"
#include "Online/Iris/FortIrisHelper.h"
#include "Pawns/FortPlayerPawn.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "Athena/FortPoiManager.h"
#include "Athena/Vehicles/FortVehicleInterface.h"
#include "Items/FortInventory.h"
#include "FortGameState.h"
#include "FortGlobals.h"
#include "FortRuntimeOptions.h"
#include "Abilities/FortAbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "GameplayTagContainer.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/World.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"
#include "Detour.h"
#include "Config.h"

UScriptStruct* FFortPlayerDeathReport::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerDeathReport"));

    return Struct;
}

AFortPlayerState* FFortPlayerDeathReport::GetKillerPlayerState() const
{
    static auto KillerPlayerState = StaticStruct()->FindPropertyByName(FName(TEXT("KillerPlayerState")));

    return *KillerPlayerState->ContainerPtrToValuePtr<AFortPlayerState*>(this);
}

AFortPawn* FFortPlayerDeathReport::GetKillerPawn() const
{
    static auto KillerPawn = StaticStruct()->FindPropertyByName(FName(TEXT("KillerPawn")));
    static auto bWeakKillerPawn = KillerPawn->IsWeakObjectProperty();

    if (bWeakKillerPawn)
        return (AFortPawn*)KillerPawn->ContainerPtrToValuePtr<FWeakObjectPtr>(this)->Get();

    return *KillerPawn->ContainerPtrToValuePtr<AFortPawn*>(this);
}

UFortWeaponItemDefinition* FFortPlayerDeathReport::GetKillerWeapon() const
{
    static auto KillerWeapon = StaticStruct()->FindPropertyByName(FName(TEXT("KillerWeapon")));
    static auto bItemEntry = KillerWeapon && KillerWeapon->GetSize() > sizeof(void*);

    if (bItemEntry)
        return (UFortWeaponItemDefinition*)((FFortItemEntry*)KillerWeapon->ContainerPtrToValuePtr<void>(this))->GetItemDefinition();

    return KillerWeapon ? *KillerWeapon->ContainerPtrToValuePtr<UFortWeaponItemDefinition*>(this) : nullptr;
}

UClass* AFortPlayerControllerZone::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerControllerZone"));

    return Class;
}

FSimpleMulticastDelegate& AFortPlayerControllerZone::GetOnPlayerPlaceChanged()
{
    static auto OnPlayerPlaceChanged = Anchor::Offset(TEXT("AFortPlayerControllerZone::OnPlayerPlaceChanged"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov *, [*+0x*]; test *, *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("lea rcx, [*+0x*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov r9b, 0x1")
        .FindEither("add r*, 0x*; *; inc [r*+0x14]", "lea r*, [r*+0x*]; *; inc [r*+0x14]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov *, [*+0x*]; test *, *; jz 0x*")
        .Find("lea rcx, [*+0x*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jmp 0x*")
        .Target()
        .Find("test al, al; jz 0x*; add rbx, 0x*")
        .Find("add rbx, 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov *, [*+0x*]; test *, *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("test al, al; jz 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [*+0x*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jmp 0x*")
        .Target()
        .Find("sub rbx, *; xor r14b, r14b; inc [rbx+0x14]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jmp 0x*")
        .Target()
        .Find("add rbx, 0x*; xor r14b, r14b; inc [rbx+0x14]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov r9b, 0x1")
        .Find("lea r*, [r*+0x*]; inc [r*+0x14]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*; mov rcx, rax; call 0x*; jmp 0x*")
        .Target()
        .Is("lea rax, [rcx+0x*]; ret")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jz 0x*")
        .Target()
        .Find("lea e*, [rcx+0x1]; mov [r*+0x*], e*")
        .Find("lea r*, [r*+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:OnRep_Place"))
        .Find("jz 0x*")
        .Target()
        .Find("call 0x*; mov rcx, rax; call 0x*; jmp 0x*")
        .Target()
        .Is("lea rax, [rcx+0x*]; ret")
        .Get();

    return *(FSimpleMulticastDelegate*)((uint8*)this + OnPlayerPlaceChanged);
}

decltype(AFortPlayerControllerZone::GameServerAcknowledgePossession) AFortPlayerControllerZone::GameServerAcknowledgePossession = nullptr;

void AFortPlayerControllerZone::ServerAcknowledgePossession_Implementation(APawn* P)
{
    auto bInitializeGameplay = P && !GetAcknowledgedPawn();

    Super::ServerAcknowledgePossession_Implementation(P);

    if (Config::bLogReplication)
        UE_LOG(LogVelora, Log, TEXT("Acknowledged pawn %s for %s, initialize abilities %d"), P ? *P->GetName() : TEXT("none"), *GetName(), (int32)(bInitializeGameplay && UFortGlobals::HasInitializePlayerGameplayAbilities()));

    if (bInitializeGameplay && UFortGlobals::HasInitializePlayerGameplayAbilities())
    {
        static auto AbilitySystemInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.AbilitySystemInterface"));

        if (auto PlayerState = GetPlayerState())
            UFortGlobals::InitializePlayerGameplayAbilities((IAbilitySystemInterface*)PlayerState->GetInterfaceAddress(AbilitySystemInterface), GetPlayerAbilitySetBR());
    }

    if (GameServerAcknowledgePossession)
        (this->*GameServerAcknowledgePossession)(P);
}

void AFortPlayerControllerZone::ServerRestartPlayer_Implementation()
{
    static auto bServerRestartPlayerStripped = Anchor::Exists()
        .Exec(TEXT("/Script/Engine.PlayerController:ServerRestartPlayer"))
        .Find("sbb r*, *")
        .Find("jmp [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Get();

    static auto ServerRestartPlayer = Anchor::VirtualFunction<void (*)(AFortPlayerControllerZone*)>(TEXT("AFortPlayerControllerZone::ServerRestartPlayer_Implementation"))
        .Exec(TEXT("/Script/Engine.PlayerController:ServerRestartPlayer"))
        .Find("jmp [rax+*]")
        .Get(bServerRestartPlayerStripped ? TEXT("/Script/Engine.Default__PlayerController") : TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"));

    ServerRestartPlayer(this);

    if (!bServerRestartPlayerStripped)
        return;

    if (auto SpectateAfterDeathTimerHandle = GetSpectateAfterDeathTimerHandle())
        UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(this, *SpectateAfterDeathTimerHandle);

    if (auto FortPlayerState = Cast<AFortPlayerStateZone>(GetPlayerState()))
        FortPlayerState->EndSpectating();
}

void AFortPlayerControllerZone::ServerSpectateActor_Implementation(AActor* NewViewTarget, bool bAllowStateChange)
{
    DETOUR(AFortPlayerControllerZone, ServerSpectateActor_Implementation, Anchor::Hook()
        .If(::Anchor::Exists().Event(TEXT("ClientSetViewTarget")).VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov rdx, rdi; mov rcx, rsi; movdqu *; ").Or().Event(TEXT("ClientSetViewTarget")).VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov rcx, rsi; ").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerSpectateActor"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .If(::Anchor::Exists().VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; sub rsp, 0x40; movups xmm0, [r8]; mov rax, [rcx]; mov rdi, r8; lea r8, [rsp+0x20]; mov rbx, rdx; movaps [rsp+0x20], xmm0; mov rsi, rcx; call [rax+0x*]; mov rax, [rsi]; mov rcx, rsi; movups xmm0, [rdi]; mov edx, [0x*]").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerSpectateActor"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .If(::Anchor::Exists().Event(TEXT("ClientSetViewTarget")).VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov rdx, rdi; movdqu *; ").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerSpectateActor"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .If(::Anchor::Exists().VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "push rsi; push rdi; push rbx; sub rsp, 0x50; mov rsi, r8; mov rdi, rdx; mov rbx, rcx; mov rax, [0x*]; xor rax, rsp; mov [rsp+0x48], rax; movups xmm0, [r8]; lea r8, [rsp+0x30]; movaps [r8], xmm0; mov rax, [rcx]; call [rax+0x*]; movups xmm0, [rsi]; lea r8, [rsp+0x20]; movaps [r8], xmm0; mov rcx, rbx; mov rdx, rdi; call 0x*").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerSpectateActor"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .If(::Anchor::Exists().VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "push rsi; push rdi; push rbx; sub rsp, 0x50; mov rsi, r8; mov rdi, rdx; mov rbx, rcx; mov rax, [0x*]; xor rax, rsp; mov [rsp+0x48], rax; movups xmm0, [r8]; lea r8, [rsp+0x30]; movaps [r8], xmm0; mov rax, [rcx]; call [rax+0x*]; movups xmm0, [rsi]; lea r8, [rsp+0x20]; movaps [r8], xmm0; mov rcx, rbx; mov rdx, rdi; call 0x*").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerSpectateActor"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .If(::Anchor::Exists().VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "push rsi; push rdi; push rbx; sub rsp, 0x50; mov rsi, r8; mov rdi, rdx; mov rbx, rcx; mov rax, [0x*]; xor rax, rsp; mov [rsp+0x48], rax; movups xmm0, [r8]; lea r8, [rsp+0x30]; movaps [r8], xmm0; mov rax, [rcx]; call [rax+0x*]; movups xmm0, [rsi]; lea r8, [rsp+0x20]; movaps [r8], xmm0; mov rcx, rbx; mov rdx, rdi; call 0x*").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerSpectateActor"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Optional()
        .InChildVTablesCounted(StaticClass()));

    if (!bAllowStateChange && GetStateName() != FName(TEXT("Spectating")))
    {
        UE_LOG(LogVelora, Log, TEXT("AFortPlayerControllerZone::ServerSpectateActor_Implementation Aborted, unable to set Player Controler [%s]'s Spectate Target to [%s] because state change is NOT allowed."), *GetName(), NewViewTarget ? *NewViewTarget->GetName() : TEXT("NULL"));
        return;
    }

    if (!CanSpectateActor(NewViewTarget))
    {
        UE_LOG(LogVelora, Log, TEXT("AFortPlayerControllerZone::ServerSpectateActor_Implementation Aborted, unable to set Player Controler [%s]'s Spectate Target to [%s] because CanSpectateActor() failed."), *GetName(), NewViewTarget ? *NewViewTarget->GetName() : TEXT("NULL"));
        return;
    }

    auto FortPlayerState = Cast<AFortPlayerStateZone>(GetPlayerState());

    if (!FortPlayerState || !NewViewTarget)
        return;

    if (ShouldSuicideOnSpectate(NewViewTarget))
    {
        UE_LOG(LogVelora, Warning, TEXT("%s used ServerSpectateActor() while still alive, requesting suicide!"), *GetName());
        ServerSuicide_Implementation();
    }

    AFortPlayerStateZone* TargetPlayerState = nullptr;

    if (auto ViewPawn = Cast<APawn>(NewViewTarget))
    {
        TargetPlayerState = Cast<AFortPlayerStateZone>(ViewPawn->GetPlayerState());

        auto PlayerPawn = TargetPlayerState ? nullptr : Cast<AFortPlayerPawn>(ViewPawn);

        if (PlayerPawn && PlayerPawn->GetCurrentVehicle())
        {
            auto VehicleInterface = PlayerPawn->GetVehicleInterface();

            if (auto VehicleController = VehicleInterface ? VehicleInterface->GetVehicleController(PlayerPawn) : nullptr)
                TargetPlayerState = Cast<AFortPlayerStateZone>(VehicleController->GetPlayerState());

            if (auto VehiclePawn = Cast<AFortPlayerPawnAthena>(PlayerPawn->GetCurrentVehicle()))
                NewViewTarget = VehiclePawn;
        }

        if (TargetPlayerState && UFortRuntimeOptions::Get().GetEnableSpectatorUpdates())
            FortPlayerState->BeginSpectating(TargetPlayerState);
    }

    auto OldViewTarget = GetViewTarget();

    ChangeState(FName(TEXT("Spectating")));
    ClientGotoState(FName(TEXT("Spectating")));
    SetViewTargetAndNotifyClient(NewViewTarget, FViewTargetTransitionParams());

    if (auto IrisHelper = UFortIrisHelper::Get())
        IrisHelper->OnPlayerControllerViewTargetChanged(this, OldViewTarget, NewViewTarget);

    UE_LOG(LogVelora, Log, TEXT("[Spectate] %s now spectating %s (player state %s, spectator updates %d)"), *GetName(), *NewViewTarget->GetName(), TargetPlayerState ? *TargetPlayerState->GetName() : TEXT("none"), (int32)UFortRuntimeOptions::Get().GetEnableSpectatorUpdates());

    if (auto World = GetWorld())
    {
        if (auto GameState = Cast<AFortGameState>(World->GetGameState()))
        {
            if (auto PoiManager = GameState->GetPoiManager())
                PoiManager->CheckPlayerControllerWithPoiGrid(this);
        }
    }
}

void AFortPlayerControllerZone::ServerSpectatePlayerState_Implementation(AFortPlayerStateZone* PlayerToSpectate, bool bAllowStateChange)
{
    DETOUR(AFortPlayerControllerZone, ServerSpectatePlayerState_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerSpectatePlayerState"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerSpectatePlayerState"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Optional()
        .InChildVTablesCounted(StaticClass()));

    if (auto CurrentPawn = PlayerToSpectate && !PlayerToSpectate->IsPlayerDead() ? PlayerToSpectate->GetCurrentPawn() : nullptr)
        ServerSpectateActor_Implementation(CurrentPawn, bAllowStateChange);
}

bool AFortPlayerControllerZone::CanSpectateActor(AActor* InActor)
{
    static auto CanSpectateActor = Anchor::VirtualFunction<bool (*)(AFortPlayerControllerZone*, AActor*)>(TEXT("AFortPlayerControllerZone::CanSpectateActor"))
        .String("AFortPlayerControllerZone::FollowPlayer")
        .Start()
        .Find("call [rax+0x*]; test al, al; jnz 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:FollowPlayer"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("call [rax+0x*]; test al, al; jnz 0x*")
        .Or()
        .String(TEXT("[%s] For player [%s] unable to find current spectate target PlayerIndex when executing follow type [%d]."))
        .Start()
        .Find("call [rax+0x*]; test al, al; jnz 0x*")
        .Or()
        .String(TEXT("[%s] For player [%s] unable to find current spectate target PlayerIndex when executing follow type [%d]."))
        .Find("call [rax+0x*]; *; test al, al; jz 0x*")
        .Or()
        .String(TEXT("[%s] For player [%s] unable to find current spectate target PlayerIndex when executing follow type [%d]."))
        .Find("call [rax+0x*]; *; test al, al; jnz 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerGameplay:FollowPlayer"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov rdx, r*; call [rax+0x*]; lea r*, [0x*]; test al, al; jnz 0x*")
        .Find("call [rax+0x*]")
        .Get();

    return CanSpectateActor(this, InActor);
}

bool AFortPlayerControllerZone::ShouldSuicideOnSpectate(AActor* NewViewTarget)
{
    static auto ShouldSuicideOnSpectate = Anchor::VirtualFunction<bool (*)(AFortPlayerControllerZone*, AActor*)>(TEXT("AFortPlayerControllerZone::ShouldSuicideOnSpectate"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateZone:IsPlayerDead"))
        .Find("call [rax+0x*]")
        .VirtualSlotCaller(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "mov rax, [rcx]; ")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateZone:IsPlayerDead"))
        .Find("call [rax+0x*]")
        .VirtualSlotCaller(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "mov rax, [r10]; mov rcx, r10; ")
        .Optional()
        .Get();

    return ShouldSuicideOnSpectate && ShouldSuicideOnSpectate(this, NewViewTarget);
}

void AFortPlayerControllerZone::StartSpectateAfterDeathTimer()
{
    DETOUR(AFortPlayerControllerZone, StartSpectateAfterDeathTimer, Anchor::Hook()
        .If(DETOUR_ORIGINAL(AFortPlayerControllerZone, ServerSpectateActor_Implementation) != nullptr)
        .String(TEXT("Deaths"))
        .Find("add rcx, 0x4; cmp rcx, rdx; jnz 0x*; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Or()
        .String(TEXT("Deaths"))
        .Find("test al, al; jnz 0x*; mov rcx, rdi; call 0x*; mov rcx, rdi; call 0x*; test al, al")
        .Find("call 0x*")
        .Or()
        .String(TEXT("Deaths"))
        .Find("mov rcx, rsi; call 0x*; mov rcx, rsi; call 0x*; test al, al; jz 0x*; mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]")
        .Find("call 0x*")
        .Optional()
        .AtCall());

    auto PlayerToSpectateOnDeath = GetPlayerToSpectateOnDeath();

    UE_LOG(LogVelora, Log, TEXT("[Spectate] %s died, starting the spectate after death timer (preferred target %s)"), *GetName(), PlayerToSpectateOnDeath ? *PlayerToSpectateOnDeath->GetName() : TEXT("none"));

    Original();
}

APawn* AFortPlayerControllerZone::GetPlayerToSpectateOnDeath() const
{
    static auto PlayerToSpectateOnDeath = StaticClass()->FindPropertyByName(FName(TEXT("PlayerToSpectateOnDeath")));

    return *PlayerToSpectateOnDeath->ContainerPtrToValuePtr<APawn*>(this);
}

void AFortPlayerControllerZone::OnPawnDied(AFortPlayerPawn* KilledPawn, float Damage, const FGameplayTagContainer& InTags, const FGameplayEffectContextHandle& EffectContext, AController* EventInstigator, AActor* DamageCauser, AController* DBNOFinisher)
{
    DETOUR(AFortPlayerControllerZone, OnPawnDied, Anchor::Hook((void*)+[](AFortPlayerControllerZone* PlayerController, AFortPlayerPawn* KilledPawn, float Damage, const FGameplayTagContainer& InTags, const FGameplayEffectContextHandle& EffectContext, AController* EventInstigator, AActor* DamageCauser, AController* DBNOFinisher)
        {
            PlayerController->OnPawnDied(KilledPawn, Damage, InTags, EffectContext, EventInstigator, DamageCauser, DBNOFinisher);
        })
        .String(TEXT("Deaths"))
        .Start()
        .Find("movaps xmm6, xmm*")
        .Is("movaps xmm6, xmm2")
        .Start()
        .Or()
        .String(TEXT("Deaths"))
        .Start()
        .Find("movaps xmm6, xmm*")
        .Is("movaps xmm6, xmm1")
        .Start()
        .With((void*)+[](AFortPlayerControllerZone* PlayerController, float Damage, const FGameplayTagContainer& InTags, const FGameplayEffectContextHandle& EffectContext, AController* EventInstigator, AActor* DamageCauser)
        {
            PlayerController->OnPawnDied(PlayerController->GetMyFortPawn(), Damage, InTags, EffectContext, EventInstigator, DamageCauser, nullptr);
        })
        .Optional()
        .Inline());

    static auto bKilledPawn = Anchor::Exists()
        .String(TEXT("Deaths"))
        .Start()
        .Find("movaps xmm6, xmm*")
        .Is("movaps xmm6, xmm2")
        .Get();

    if (bKilledPawn)
        ((void (*)(AFortPlayerControllerZone*, AFortPlayerPawn*, float, const FGameplayTagContainer&, const FGameplayEffectContextHandle&, AController*, AActor*, AController*))DETOUR_ORIGINAL(AFortPlayerControllerZone, OnPawnDied))(this, KilledPawn, Damage, InTags, EffectContext, EventInstigator, DamageCauser, DBNOFinisher);
    else
        ((void (*)(AFortPlayerControllerZone*, float, const FGameplayTagContainer&, const FGameplayEffectContextHandle&, AController*, AActor*))DETOUR_ORIGINAL(AFortPlayerControllerZone, OnPawnDied))(this, Damage, InTags, EffectContext, EventInstigator, DamageCauser);

    static auto EarnedElimination = FGameplayTag::RequestGameplayTag(FName(TEXT("Event.EarnedElimination")), false);

    if (!EarnedElimination.IsValid() || !EventInstigator || EventInstigator == this)
        return;

    auto PlayerState = Cast<AFortPlayerState>(EventInstigator->GetPlayerState());
    auto AbilitySystemComponent = PlayerState ? PlayerState->GetAbilitySystemComponent() : nullptr;

    if (!AbilitySystemComponent)
        return;

    FGameplayEventData Payload;
    Payload.Instigator = EventInstigator;
    Payload.Target = KilledPawn;
    AbilitySystemComponent->HandleGameplayEvent(EarnedElimination, &Payload);
}

void AFortPlayerControllerZone::OnPawnRevived(AController* EventInstigator)
{
    static auto OnPawnRevived = Anchor::VirtualFunction<void (*)(AFortPlayerControllerZone*, AController*)>(TEXT("AFortPlayerControllerZone::OnPawnRevived"))
        .Event(TEXT("ClientOnPawnRevived"))
        .Log(TEXT("AFortPlayerControllerZone::ClientOnPawnRevived"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Or()
        .Event(TEXT("ClientOnPawnRevived"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Or()
        .String(TEXT("RevivesFromTeammate"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Get();

    OnPawnRevived(this, EventInstigator);
}

void AFortPlayerControllerZone::ApplyDeathDurabilityPenalty(float DurabilityPenalty)
{
    static auto bApplyDeathDurabilityPenalty = Anchor::Exists()
        .Event(TEXT("ClientOnPawnRevived"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .SlotShift(this, sizeof(void*))
        .Is("mov r11, rsp; push r13; sub rsp, *; mov r13, rcx; movaps [rsp+*], xmm7; mov rcx, [rcx+*]; movaps xmm7, xmm1")
        .Or()
        .Event(TEXT("ClientOnPawnRevived"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .SlotShift(this, sizeof(void*))
        .Is("mov r11, rsp; push r13; sub rsp, *; mov r13, rcx; movaps [rsp+*], xmm7; mov rcx, [rcx+*]; movaps xmm7, xmm1")
        .Get();

    static auto ApplyDeathDurabilityPenalty = Anchor::VirtualFunction<void (*)(AFortPlayerControllerZone*, float)>(TEXT("AFortPlayerControllerZone::OnPawnRevived"))
        .Event(TEXT("ClientOnPawnRevived"))
        .Log(TEXT("AFortPlayerControllerZone::ClientOnPawnRevived"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Or()
        .Event(TEXT("ClientOnPawnRevived"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Or()
        .String(TEXT("RevivesFromTeammate"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Get(sizeof(void*));

    if (bApplyDeathDurabilityPenalty)
        ApplyDeathDurabilityPenalty(this, DurabilityPenalty);
}

FFortPlayerDeathReport& AFortPlayerControllerZone::GetPlayerDeathReport()
{
    static auto PlayerDeathReport = GetClass()->FindPropertyByName(FName(TEXT("PlayerDeathReport")));

    return *PlayerDeathReport->ContainerPtrToValuePtr<FFortPlayerDeathReport>(this);
}

void AFortPlayerControllerZone::ServerRequestSeatChange_Implementation(int32 TargetSeatIndex)
{
    DETOUR(AFortPlayerControllerZone, ServerRequestSeatChange_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerRequestSeatChange"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto FortVehicleInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleInterface"));

    auto PlayerPawn = Cast<AFortPlayerPawn>(GetPawn());
    auto Vehicle = PlayerPawn ? PlayerPawn->GetCurrentVehicle() : nullptr;

    if (auto VehicleInterface = Vehicle ? (IFortVehicleInterface*)Vehicle->GetInterfaceAddress(FortVehicleInterface) : nullptr)
        VehicleInterface->RequestSeatChange(this, TargetSeatIndex);
}

void AFortPlayerControllerZone::ServerAttemptExitVehicle_Implementation()
{
    DETOUR(AFortPlayerControllerZone, ServerAttemptExitVehicle_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ServerAttemptExitVehicle"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto VehicleOccupant = (uint8*)this + AFortPlayerController::StaticClass()->GetSuperStruct()->GetPropertiesSize() + 4 * sizeof(void*);

    static auto AttemptExitVehicle = Anchor::VirtualFunction<void (*)(void*)>(TEXT("AFortPlayerController::AttemptExitVehicle"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:RemoveActiveEffectsWithTags"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call 0x*; mov [*], eax")
        .Target()
        .InVirtual(*(const void* const* const*)VehicleOccupant, TEXT("AFortPlayerController::AttemptExitVehicle"))
        .Optional()
        .Get();

    if (AttemptExitVehicle)
        AttemptExitVehicle(VehicleOccupant);
}

FTimerHandle* AFortPlayerControllerZone::GetSpectateAfterDeathTimerHandle()
{
    static auto SpectateAfterDeathTimerHandle = Anchor::Offset(TEXT("AFortPlayerControllerZone::SpectateAfterDeathTimerHandle"))
        .Event(TEXT("ClientOnPawnRevived"))
        .Find("lea rdx, [r*+0x*]; call 0x*")
        .Or()
        .Event(TEXT("ClientOnPawnRevived"))
        .Find("lea rdx, [r*+0x*]; mov rcx, rax; call 0x*")
        .Or()
        .Event(TEXT("ClientOnPawnRevived"))
        .Find("lea r*, [r*+0x*]; mov rcx, r*; mov rdx, r*; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:SpectateOnDeath"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Find("mov rcx, [rcx]; lea rdx, [r*+0x*]; mov r*, [rdx]")
        .Find("lea rdx, [r*+0x*]")
        .Disp();

    return SpectateAfterDeathTimerHandle > 0 ? (FTimerHandle*)((uint8*)this + SpectateAfterDeathTimerHandle) : nullptr;
}
