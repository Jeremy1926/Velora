#include "pch.h"
#include "Athena/FortGameModeAthena.h"
#include "Athena/FortGameStateAthena.h"
#include "Athena/GameStateComponents/FortGameStateComponent_BattleRoyaleGamePhaseLogic.h"
#include "FortGameStateZone.h"
#include "Athena/FortAthenaMapInfo.h"
#include "Athena/FortSafeZoneIndicator.h"
#include "Athena/FortSafeZoneIndicatorFuture.h"
#include "Conversation/FortConversationTaskNode_ShowFutureStormCircle.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "Athena/FortPlayerStateAthena.h"
#include "Athena/Vehicles/FortAthenaVehicle.h"
#include "Athena/AI/AthenaAISystem.h"
#include "Athena/AI/AthenaAIPerceptionManager.h"
#include "Athena/Modifiers/FortAthenaMutator_GameModeBase.h"
#include "Athena/FortServerBotManagerAthena.h"
#include "Online/FortGameSession.h"
#include "Athena/Cosmetics/AthenaPickaxeItemDefinition.h"
#include "Building/BuildingContainer.h"
#include "Building/BGAConsumableSpawner.h"
#include "Building/BuildingItemCollectorActor.h"
#include "Building/BuildingSMActor.h"
#include "Building/FortVolumeManager.h"
#include "Weapons/FortMountedWeaponInterface.h"
#include "Weapons/FortWeapon.h"
#include "UObject/UObjectArray.h"
#include "Items/FortPickup.h"
#include "Player/FortPlayerState.h"
#include "Player/FortTeamPrivateInfo.h"
#include "Items/FortInventory.h"
#include "Items/FortWorldItemDefinition.h"
#include "FortniteGame.h"
#include "FortGameData.h"
#include "FortGameFeatureData.h"
#include "FortGlobals.h"
#include "Engine/DataTable.h"
#include "Abilities/FortAbilitySet.h"
#include "Abilities/FortAbilitySystemComponent.h"
#include "Abilities/FortGameplayAbility.h"
#include "GameplayAbilitySpec.h"
#include "GameplayEffectTypes.h"
#include "FortKismetLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameEngine.h"
#include "Engine/GameInstance.h"
#include "Engine/NetDriver.h"
#include "Engine/NetConnection.h"
#include "Online/Iris/FortIrisHelper.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Controller.h"
#include "Math/IntVector.h"
#include "Math/UnrealMathUtility.h"
#include "UObject/WeakObjectPtr.h"
#include "HAL/IConsoleManager.h"
#include "Templates/Casts.h"
#include "Logging/LogMacros.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "Scanner.h"
#include "Detour.h"
#include "Config.h"

PATCH(AFortGameModeAthena, HandlePostSafeZonePhaseChanged, Anchor::Patch()
    .Exec(TEXT("/Script/FortniteGame.FortGameModeAthena:HandlePostSafeZonePhaseChanged"))
    .Optional()
    .Find("jmp 0x*")
    .Target()
    .Find("call 0x*; test al, al; jz 0x*")
    .Find("test al, al")
    .JumpOver("jz 0x*"))

UClass* AFortGameModeAthena::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGameModeAthena"));

    return Class;
}

TMulticastDelegate<void, AFortGameModeAthena*>& AFortGameModeAthena::GetNotifyPlaylistDataLoaded()
{
    static auto NotifyPlaylistDataLoaded = Anchor::Data<TMulticastDelegate<void, AFortGameModeAthena*>*>(TEXT("AFortGameModeAthena::NotifyPlaylistDataLoaded"))
        .String(TEXT("PLAYLIST: Playlist Object finished loading its assets and GameMode can now use the assets AFortGameModeAthena::OnPlaylistDataLoaded(), PlaylistName is %s (Server Only)"))
        .Start()
        .Find("lea rcx, [0x*]; call 0x*; mov rdx, rdi; call 0x*")
        .Find("mov rdx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("jmp 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PLAYLIST: Playlist Object finished loading its assets and GameMode can now use the assets AFortGameModeAthena::OnPlaylistDataLoaded(), PlaylistName is %s (Server Only)"))
        .Start()
        .Find("lea rcx, [0x*]; call 0x*; mov rdx, rdi; call 0x*")
        .Find("mov rdx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PLAYLIST: Playlist Object finished loading its assets and GameMode can now use the assets AFortGameModeAthena::OnPlaylistDataLoaded(), PlaylistName is %s (Server Only)"))
        .Start()
        .Find("lea rcx, [0x*]; call 0x*; mov rdx, rbx; call 0x*")
        .Find("mov rdx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("jmp 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PLAYLIST: Playlist Object finished loading its assets and GameMode can now use the assets AFortGameModeAthena::OnPlaylistDataLoaded(), PlaylistName is %s (Server Only)"))
        .Start()
        .Find("lea rcx, [0x*]; call 0x*; mov rdx, rbx; call 0x*")
        .Find("mov rdx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PLAYLIST: Playlist Object finished loading its assets and GameMode can now use the assets AFortGameModeAthena::OnPlaylistDataLoaded(), PlaylistName is %s (Server Only)"))
        .Start()
        .Find("lea rcx, [0x*]; call 0x*; mov ecx, [0x*]; xor *, *; mov edx, [0x*]; inc ecx")
        .Find("mov rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PLAYLIST: Playlist Object finished loading its assets and GameMode can now use the assets AFortGameModeAthena::OnPlaylistDataLoaded(), PlaylistName is %s (Server Only)"))
        .Start()
        .Find("call 0x*; mov rdx, rdi; call 0x*")
        .Find("mov rdx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PLAYLIST: Playlist Object finished loading its assets and GameMode can now use the assets AFortGameModeAthena::OnPlaylistDataLoaded(), PlaylistName is %s (Server Only)"))
        .Start()
        .Find("lea rcx, [0x*]; xor edx, edx; call 0x*; mov rdx, r*; call 0x*")
        .Find("mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PLAYLIST: Playlist Object finished loading its assets and GameMode can now use the assets AFortGameModeAthena::OnPlaylistDataLoaded(), PlaylistName is %s (Server Only)"))
        .Start()
        .Find("lea rcx, [0x*]; xor edx, edx; call 0x*; jmp 0x*")
        .Target()
        .Get();

    return *NotifyPlaylistDataLoaded;
}

TMulticastDelegate<void, AFortLiveSpectatorController*>& AFortGameModeAthena::GetNotifyLiveSpectatorJoined()
{
    static auto NotifyLiveSpectatorJoined = Anchor::Data<TMulticastDelegate<void, AFortLiveSpectatorController*>*>(TEXT("AFortGameModeAthena::NotifyLiveSpectatorJoined"))
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Find("mov rdx, rbx; mov [rax+*], rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Caller()
        .Find("mov rdx, rbx; mov [rax+*], rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("jmp 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Caller()
        .Find("mov rdx, rbx; mov [rax+*], rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Find("lea rcx, [rax+*]; call 0x*; mov rdx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Find("mov rdx, *; mov [rax+*], *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Find("mov [rax+*], *; jz 0x*; mov rcx, *; call 0x*; mov rdx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Find("mov [rax+*], *; mov ecx, [0x*]; mov edx, [0x*]; inc ecx")
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Find("call 0x*; mov rdx, rdi; call 0x*")
        .Find("mov rdx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Has("call [rax+0x60]")
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Find("call 0x*; mov rdx, rbx; call 0x*")
        .Find("mov rdx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Has("call [rax+0x60]")
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin"))
        .Start()
        .Find("lea rcx, [0x*]; mov rdx, rsi; call 0x*")
        .Target()
        .Or()
        .String(TEXT("PlayerJoin,%s,%d,%d"))
        .Start()
        .Find("call 0x*; mov rcx, rsi; call 0x*; mov rcx, rdi; mov rdx, rsi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]; cmp dword ptr [rax+*], 0x0")
        .Target()
        .Get();

    return *NotifyLiveSpectatorJoined;
}

static TMulticastDelegate<void, AFortPlayerStateAthena*, uint8> StrippedNotifyPlayerStateSquadAssignment;

TMulticastDelegate<void, AFortPlayerStateAthena*, uint8>* AFortGameModeAthena::GetNotifyPlayerStateSquadAssignment()
{
    static auto NotifyPlayerStateSquadAssignment = Anchor::Data<TMulticastDelegate<void, AFortPlayerStateAthena*, uint8>*>(TEXT("AFortGameModeAthena::NotifyPlayerStateSquadAssignment"))
        .String(TEXT("PlacePlayerOnTeam for %s Current: %d Actual: %d"))
        .Start()
        .Caller()
        .Find("lea rcx, [0x*]")
        .Target()
        .Optional()
        .Get();

    return NotifyPlayerStateSquadAssignment ? NotifyPlayerStateSquadAssignment : &StrippedNotifyPlayerStateSquadAssignment;
}

TMulticastDelegate<void, TSubclassOf<AFortPawn>>& AFortGameModeAthena::GetNotifyNewAIClass()
{
    static auto NotifyNewAIClass = Anchor::Data<TMulticastDelegate<void, TSubclassOf<AFortPawn>>*>(TEXT("AFortGameModeAthena::NotifyNewAIClass"))
        .Exec(TEXT("/Script/FortniteGame.FortGameModeAthena:AddAIClassToReplicationGraph"))
        .Find("cmp rax, 0x1; sbb rax, *")
        .Call()
        .Find("lea rcx, [rsp+0x*]; call 0x*; mov r*, [rsp+0x*]; xor r*, rsp")
        .Call()
        .Find("mov rax, [0x*]; cmp dword ptr [rax+*], 0x0")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameModeAthena:AddAIClassToReplicationGraph"))
        .Find("add [*+0x20], *")
        .Find("lea rdx, [*]; call 0x*; add rsp, 0x*; pop *; ret")
        .Call()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortGameModeAthena:AddAIClassToReplicationGraph"))
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameModeAthena:AddAIClassToReplicationGraph"))
        .Find("setnz cl; *; add rcx, rax; mov [*+0x20], rcx")
        .Find("mov rax, [0x*]")
        .Target()
        .Get();

    return *NotifyNewAIClass;
}

TMulticastDelegate<void, AActor*, AFortInventory*>& AFortGameModeAthena::GetNotifyAddReplicatedNonPlayerInventory()
{
    static auto NotifyAddReplicatedNonPlayerInventory = Anchor::Data<TMulticastDelegate<void, AActor*, AFortInventory*>*>(TEXT("AFortGameModeAthena::NotifyAddReplicatedNonPlayerInventory"))
        .Exec(TEXT("/Script/Engine.Actor:RemoveTickPrerequisiteComponent"))
        .Find("cmp rax, 0x1; sbb rax, *")
        .Find("call [rax+*]")
        .SlotShift(TEXT("/Script/Engine.Default__Actor"), 0x8)
        .Entry(TEXT("/Script/CraftingRuntime.Default__CraftingObjectBGA"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Caller()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .Entry(TEXT("/Script/CraftingRuntime.Default__CraftingObjectBGA"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .Entry(TEXT("/Script/CraftingRuntime.Default__CraftingObjectBGA"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return *NotifyAddReplicatedNonPlayerInventory;
}

TMulticastDelegate<void, AActor*, AFortInventory*>& AFortGameModeAthena::GetNotifyRemoveReplicatedNonPlayerInventory()
{
    static auto NotifyRemoveReplicatedNonPlayerInventory = Anchor::Data<TMulticastDelegate<void, AActor*, AFortInventory*>*>(TEXT("AFortGameModeAthena::NotifyRemoveReplicatedNonPlayerInventory"))
        .Exec(TEXT("/Script/Engine.Actor:RemoveTickPrerequisiteComponent"))
        .Find("cmp rax, 0x1; sbb rax, *")
        .Find("call [rax+*]")
        .SlotShift(TEXT("/Script/Engine.Default__Actor"), 0x10)
        .Entry(TEXT("/Script/CraftingRuntime.Default__CraftingObjectBGA"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Caller()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .SlotShift(TEXT("/Script/Engine.Default__Actor"), 0x8)
        .Entry(TEXT("/Script/CraftingRuntime.Default__CraftingObjectBGA"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .SlotShift(TEXT("/Script/Engine.Default__Actor"), 0x8)
        .Entry(TEXT("/Script/CraftingRuntime.Default__CraftingObjectBGA"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return *NotifyRemoveReplicatedNonPlayerInventory;
}

void AFortGameModeAthena::FinishWorldInitialization()
{
    DETOUR(AFortGameModeAthena, FinishWorldInitialization, Anchor::Hook()
        .String(TEXT("bEnableMeshNetwork"))
        .Start()
        .Caller()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"))
        .Or()
        .If(!::Anchor::Exists()
            .String(TEXT("Can't find a FortAthenaMapInfo placed in map.  Skipping warmup and aircraft phases."))
            .Start()
            .SlotIn(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"))
            .Entry(TEXT("/Script/FortniteGame.Default__FortGamePvPBase"))
            .CallIn(::Anchor::Address()
                .String(TEXT("Can't find a FortAthenaMapInfo placed in map.  Skipping warmup and aircraft phases."))
                .Start()
                .Get())
            .Get())
        .String(TEXT("Can't find a FortAthenaMapInfo placed in map.  Skipping warmup and aircraft phases."))
        .Start()
        .Or()
        .If(!::Anchor::Exists()
            .String(TEXT("bEnableMeshNetwork"))
            .Start()
            .Caller()
            .SlotIn(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"))
            .Entry(TEXT("/Script/FortniteGame.Default__FortGamePvPBase"))
            .CallIn(::Anchor::Address()
                .String(TEXT("bEnableMeshNetwork"))
                .Start()
                .Caller()
                .Get())
            .Get())
        .String(TEXT("bEnableMeshNetwork"))
        .Start()
        .Caller()
        .Inline());

    AFortGameModeZone::FinishWorldInitialization();

    Original();
}

void AFortGameModeAthena::CreateAIDirector()
{
    DETOUR(AFortGameModeAthena, CreateAIDirector, Anchor::Hook()
        .If(!::Anchor::Exists()
            .String(TEXT("AFortGameModeAthena::CreateAIDirector setting initial MaxActiveAlive override to %i"))
            .Start()
            .Find("call 0x*; mov rax, [rbx+0x*]")
            .Get())
        .String(TEXT("AFortGameModeAthena::CreateAIDirector setting initial MaxActiveAlive override to %i"))
        .Optional()
        .Start()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"), "mov rax, [rcx+0x*]; test rax, rax; jz 0x*; test byte ptr [rax+0x30], 0x1; jz 0x*; mov rax, [rcx+0x*]; test rax, rax; jz 0x*; mov edx, [rcx+0x*]; test edx, edx; jle 0x*; mov [rax+0xdd0], edx")
        .Inline());

    AFortGameModeZone::CreateAIDirector();

    Original();
}

void AFortGameModeAthena::InitGameState()
{
    DETOUR(AFortGameModeAthena, InitGameState, Anchor::Hook()
        .If(AFortGameModeAthena::StaticClass()->FindPropertyByName(FName(TEXT("ServerBotManagerClass"))) != nullptr)
        .String(TEXT("&AFortGameModeAthena::OnGamePhaseStepChanged"))
        .Start()
        .Inline());

    Original();

    UClass* ServerBotManagerClass = GetServerBotManagerClass();
    auto ServerBotManager = NewObject<UFortServerBotManagerAthena>(this, ServerBotManagerClass ? ServerBotManagerClass : UFortServerBotManagerAthena::StaticClass());

    ServerBotManager->GetCachedGameMode() = this;
    ServerBotManager->GetCachedGameState() = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());

    if (auto AISystem = Cast<UAthenaAISystem>(GetWorld()->GetAISystem()))
        ServerBotManager->SetCachedAIPopulationTracker(AISystem->GetAIPopulationTracker());

    if (auto ServerBotManagerField = GetServerBotManager())
        *ServerBotManagerField = ServerBotManager;

    ServerBotManager->SetBotBrainActivationTimer();

    if (auto PhoebeEnable = Config::bPlayerBots ? nullptr : IConsoleManager::Get().FindConsoleVariable(TEXT("Phoebe.Enable")))
        PhoebeEnable->Set(TEXT("0"), ECVF_SetByCode);
}

bool AFortGameModeAthena::ReadyToStartMatch_Implementation()
{
    DETOUR(AFortGameModeAthena, ReadyToStartMatch_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/Engine.GameMode:ReadyToStartMatch"))
        .Find("call [rax+*]")
        .HasVirtual(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"), "call 0x*; xor al, al")
        .Or()
        .Exec(TEXT("/Script/Engine.GameMode:ReadyToStartMatch"))
        .Find("cmp rax, 0x1; sbb rax, *; mov [rdx+0x20], rax; mov rax, [rcx]; call [rax+*]")
        .Find("call [rax+*]")
        .HasVirtual(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"), "cmp *, *; jz 0x*; xor eax, eax; add rsp, *; *")
        .Optional()
        .InChildVTables(StaticClass()));

    if (GetWorldIsReady() && GetMatchState() == MatchState::WaitingToStart)
    {
        auto GameStateAthena = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());

        if (GameStateAthena && GameStateAthena->GetPlaylistDataIsLoaded())
        {
            auto VolumeManager = GameStateAthena->GetVolumeManager();

            if (GameStateAthena->AreAllAdditionalPlaylistLevelsLoaded() && GameStateAthena->AreAllAdditionalPlaylistLevelsVisible() && (!VolumeManager || !VolumeManager->IsInSpawningStartup()))
            {
                auto GameModeBaseMutator = AFortAthenaMutator_GameModeBase::StaticClass() ? Cast<AFortAthenaMutator_GameModeBase>(GameStateAthena->GetMutatorByClass_Implementation(this, AFortAthenaMutator_GameModeBase::StaticClass())) : nullptr;

                if (GameModeBaseMutator && GameModeBaseMutator->GetAutomaticallyFinishInitialization())
                    GameModeBaseMutator->FinishMutatorInitializationAndUnpauseWarmup();

                return CountReadyPlayers() >= GetWarmupRequiredPlayerCount();
            }
        }
    }

    return false;
}

void AFortGameModeAthena::HandleMatchHasStarted()
{
    DETOUR(AFortGameModeAthena, HandleMatchHasStarted, Anchor::Hook()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass() != nullptr)
        .String(TEXT("BugLoc"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__GameMode"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"))
        .Inline());

    Original();

    if (auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this))
        GamePhaseLogic->HandleMatchHasStarted();
}

void AFortGameModeAthena::ScoreboardMatchStartedOrEndedHelper()
{
    DETOUR(AFortGameModeAthena, ScoreboardMatchStartedOrEndedHelper, Anchor::Hook()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass() != nullptr)
        .String(TEXT("MatchEnded,%s,%s"))
        .Start()
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass() != nullptr)
        .String(TEXT("MatchEnded"), "lea *, [0x*]")
        .Start()
        .Inline());

    if (auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this))
        GamePhaseLogic->SetGamePhase(EAthenaGamePhase::EndGame);

    Original();
}

int32 AFortGameModeAthena::CountReadyPlayers()
{
    static auto CountReadyPlayers = Anchor::Function<int32 (*)(AFortGameModeAthena*, bool)>(TEXT("AFortGameModeAthena::CountReadyPlayers"))
        .At(DETOUR_ORIGINAL(AFortGameModeAthena, ReadyToStartMatch_Implementation))
        .Find("call 0x*")
        .Target()
        .Get();
    static auto bDropsCount = Anchor::Exists()
        .At(DETOUR_ORIGINAL(AFortGameModeAthena, ReadyToStartMatch_Implementation))
        .Find("call 0x*")
        .Target()
        .Find("adc *, 0x0")
        .Find("jl 0x*; add rsp, 0x*")
        .Get();

    if (!bDropsCount)
        return CountReadyPlayers(this, false);

    int32 NumReadyPlayers = 0;

    for (auto PlayerState : GetWorld()->GetGameState()->GetPlayerArray())
    {
        auto PlayerController = PlayerState ? Cast<AFortPlayerController>(PlayerState->GetOwner()) : nullptr;

        if (PlayerController && PlayerController->IsReadyToStartMatch() && !PlayerState->IsSpectator())
            NumReadyPlayers++;
    }

    return NumReadyPlayers;
}

APawn* AFortGameModeAthena::SpawnDefaultPawnFor_Implementation(AController* NewPlayer, AActor* StartSpot)
{
    DETOUR(AFortGameModeAthena, SpawnDefaultPawnFor_Implementation, Anchor::Hook()
        .String(TEXT("SpawnDefaultPawnFor: Failed due to no world"))
        .Start()
        .Or()
        .String(TEXT("FortGameModeAthena:%hs: Failed due to no start spot."))
        .Start()
        .Or()
        .String(TEXT("[%s] FortGameModeAthena:: Failed due to no start spot."))
        .Start()
        .Inline());

    auto PlayerController = Cast<AFortPlayerControllerAthena>(NewPlayer);

    if (!PlayerController)
    {
        UE_LOG(LogFort, Warning, TEXT("SpawnDefaultPawnFor: Failed due to no player controller"));
        return nullptr;
    }

    if (!StartSpot)
    {
        UE_LOG(LogFort, Warning, TEXT("SpawnDefaultPawnFor: Failed due to no start spot"));
        return nullptr;
    }

    if (!GetDefaultPawnClassForController(NewPlayer))
    {
        UE_LOG(LogFort, Warning, TEXT("SpawnDefaultPawnFor: Failed due to no default pawn class"));
        return nullptr;
    }

    if (!GetWorld())
    {
        UE_LOG(LogFort, Warning, TEXT("SpawnDefaultPawnFor: Failed due to no world"));
        return nullptr;
    }

    const bool bCreatedWorldInventory = !PlayerController->GetWorldInventory();

    if (bCreatedWorldInventory)
    {
        auto WorldInventoryClass = PlayerController->GetWorldInventoryClass();

        FActorSpawnParameters SpawnParameters;
        SpawnParameters.Owner = PlayerController;

        PlayerController->SetWorldInventory((AFortInventory*)GetWorld()->SpawnActor(WorldInventoryClass && WorldInventoryClass->IsChildOf(AFortInventory::StaticClass()) ? WorldInventoryClass : AFortInventory::StaticClass(), nullptr, nullptr, SpawnParameters));

        if (PlayerController->GetWorldInventory())
            PlayerController->GetWorldInventory()->GetInventoryType() = EFortInventoryType::World;
    }

    if (GetWorld()->GetNetDriver() && GetWorld()->GetNetDriver()->GetReplicationSystem())
    {
        auto IrisHelper = UFortIrisHelper::Get();

        if (Config::bLogReplication)
        {
            UE_LOG(LogVelora, Log, TEXT("World inventory %s for %s, created here %d, iris helper %s"), PlayerController->GetWorldInventory() ? *PlayerController->GetWorldInventory()->GetName() : TEXT("none"), *PlayerController->GetName(), (int32)bCreatedWorldInventory, IrisHelper ? *IrisHelper->GetName() : TEXT("none"));
        }

        if (IrisHelper)
            IrisHelper->OnPlayerControllerInventorySwitched(PlayerController);
    }

    auto Pawn = AGameModeBase::SpawnDefaultPawnFor_Implementation(NewPlayer, StartSpot);
    auto PlayerState = Cast<AFortPlayerState>(NewPlayer->GetPlayerState());

    if (Pawn && PlayerState)
    {
        auto bInitializeGameplay = PlayerState->GetWorldPlayerId() == -1;

        if (bInitializeGameplay)
        {
            int32 WorldPlayerId = 0;

            for (auto OtherPlayerState : GetWorld()->GetGameState()->GetPlayerArray())
            {
                if (auto FortPlayerState = Cast<AFortPlayerState>(OtherPlayerState))
                    WorldPlayerId = FMath::Max(WorldPlayerId, FortPlayerState->GetWorldPlayerId() + 1);
            }

            PlayerState->SetWorldPlayerId(WorldPlayerId);
        }

        if (Config::bLogReplication && bInitializeGameplay)
        {
            auto NetDriver = GetWorld()->GetNetDriver();
            auto NetConnection = PlayerController->GetNetConnection();
            auto GameState = GetWorld()->GetGameState();

            if (NetDriver && NetDriver->GetReplicationSystem())
            {
                UE_LOG(LogVelora, Log, TEXT("Warmup pawn %s for %s, iris"), *Pawn->GetName(), *PlayerController->GetName());
            }
            else if (NetDriver && NetConnection && GameState)
            {
                UE_LOG(LogVelora, Log, TEXT("Warmup pawn %s for %s, GameState channel %d"), *Pawn->GetName(), *PlayerController->GetName(), (int32)(NetConnection->GetActorChannels().FindRef(TWeakObjectPtr<AActor>(GameState)) != nullptr));
            }
        }

        PlayerState->ApplyCharacterCustomization(Pawn);

        static auto AbilitySystemInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.AbilitySystemInterface"));

        static auto bServerAcknowledgePossessionStripped = Anchor::Exists()
            .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
            .Has("call [rax+0x80]; test al, al")
            .Find("add [*+0x20], *")
            .Find("call [rax+*]", 2)
            .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
            .Or()
            .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
            .Has("call [rax+0x80]; test al, al")
            .Find("add [*+0x20], *")
            .Find("call [rax+*]", 2)
            .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
            .Or()
            .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
            .Find("call [rax+*]", 2)
            .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
            .Or()
            .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
            .Find("call [rax+*]", 2)
            .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
            .Or()
            .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
            .Has("bt rax, 0x8")
            .Find("add [*+0x20], *")
            .Find("call [rax+*]", 2)
            .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
            .Or()
            .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
            .Find("call [rax+*]; test al, al; jnz 0x*")
            .Find("call [rax+*]")
            .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
            .Get();

        auto AbilitySet = PlayerController->GetPlayerAbilitySetBR();

        if (!AbilitySet)
            AbilitySet = UFortGameData::Get()->GetAthenaPlayerAbilitySet();

        if (AbilitySet)
        {
            for (auto& GameplayAbility : AbilitySet->GetGameplayAbilities())
            {
                if (!PlayerState->GetAbilitySystemComponent()->FindAbilitySpecFromClass((UClass*)GameplayAbility))
                    PlayerState->GetAbilitySystemComponent()->GiveAbility(FGameplayAbilitySpec(GameplayAbility.GetDefaultObject(), 1, INDEX_NONE, AbilitySet));
            }

            if (bInitializeGameplay && (!UFortGlobals::HasInitializePlayerGameplayAbilities() || !bServerAcknowledgePossessionStripped))
            {
                TScriptInterface<IAbilitySystemInterface> AbilitySystemInterfaceActor;

                AbilitySystemInterfaceActor.SetObject(PlayerState);
                AbilitySystemInterfaceActor.SetInterface(PlayerState->GetInterfaceAddress(AbilitySystemInterface));

                UFortKismetLibrary::EquipFortAbilitySet(AbilitySystemInterfaceActor, AbilitySet, nullptr);
            }
        }
        else if (bInitializeGameplay)
        {
            UE_LOG(LogVelora, Warning, TEXT("No player ability set for %s, PlayerAbilitySetBR is empty on %s and in the game data"), *PlayerController->GetName(), *PlayerController->GetClass()->GetName());
        }

        static auto bPersistentGameplayEffects = Anchor::Exists()
            .String(TEXT("STAT_Fort_GameStateZoneApplyingPersistentEffects"))
            .Get();

        if (bInitializeGameplay && bPersistentGameplayEffects)
        {
            if (auto GameState = Cast<AFortGameStateZone>(GetWorld()->GetGameState()))
                GameState->OnAbilitySystemInterfaceReadyForPersistentGameplayEffects((IAbilitySystemInterface*)PlayerState->GetInterfaceAddress(AbilitySystemInterface));
        }

        PlayerController->GivePickaxe();

        for (auto& StartingItem : GetStartingItems())
        {
            if (!PlayerController->K2_FindExistingItemForDefinition(StartingItem.Item, false))
                UFortKismetLibrary::K2_GiveItemToPlayer(PlayerController, Cast<UFortWorldItemDefinition>(StartingItem.Item), StartingItem.Count);
        }
    }

    return Pawn;
}

void AFortGameModeAthena::PlacePlayerOnTeam(AController* Player)
{
    DETOUR(AFortGameModeAthena, PlacePlayerOnTeam, Anchor::Hook()
        .If(FGameMemberInfoArray::StaticStruct())
        .String(TEXT("PlacePlayerOnTeam for %s Current: %d Actual: %d"))
        .Start()
        .Log(TEXT("AFortGameMode::PlacePlayerOnTeam"))
        .Caller()
        .Or()
        .If(FGameMemberInfoArray::StaticStruct())
        .String(TEXT("PlacePlayerOnTeam for %s Current: %d Actual: %d"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"))
        .Inline());

    auto PlayerState = Player ? Cast<AFortPlayerStateAthena>(Player->GetPlayerState()) : nullptr;
    auto PreviousSquadId = PlayerState ? PlayerState->GetSquadId() : (uint8)0xFF;

    Original(Player);

    if (PlayerState)
        StrippedNotifyPlayerStateSquadAssignment.Broadcast(PlayerState, PreviousSquadId);

    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());

    if (!PlayerState || !GameState)
        return;

    auto& GameMemberInfoArray = GameState->GetGameMemberInfoArray();
    auto& Members = GameMemberInfoArray.GetMembers();
    auto& Member = Members[Members.AddUninitialized()];

    FMemory::Memzero(&Member, FGameMemberInfo::GetTypeSize());
    FGameMemberInfo::StaticStruct()->InitializeStruct(&Member);

    Member.SquadId = PlayerState->GetSquadId();
    Member.TeamIndex = PlayerState->GetTeamIndex();
    Member.GetMemberUniqueId() = PlayerState->GetUniqueId();

    GameMemberInfoArray.MarkItemDirty(Member);
    GameState->NotifyGameMemberAdded(Member.SquadId, Member.TeamIndex, Member.GetMemberUniqueId());
}

void AFortGameModeAthena::UpdateLatentReplicatedTeamData()
{
    DETOUR(AFortGameModeAthena, UpdateLatentReplicatedTeamData, Anchor::Hook()
        .If(Config::bLogReplication)
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"), "add rcx, %x; call 0x*", AFortTeamPrivateInfo::StaticClass() ? AFortTeamPrivateInfo::StaticClass()->FindPropertyByName(FName(TEXT("LatentTeamRepData"))) : nullptr, "cmp eax, 0x1; jg *")
        .Optional()
        .InChildVTables(StaticClass()));

    Original();

    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());

    if (!GameState)
        return;

    static float NextCheckTime = 0.0f;
    static float NextSummaryTime = 0.0f;
    static TMap<FIntVector, bool> InsideCullDistance;

    const float ServerWorldTimeSeconds = GameState->GetServerWorldTimeSeconds();

    if (ServerWorldTimeSeconds + 1.0f < NextCheckTime)
    {
        NextCheckTime = 0.0f;
        NextSummaryTime = 0.0f;
    }

    if (ServerWorldTimeSeconds < NextCheckTime)
        return;

    const bool bSummary = ServerWorldTimeSeconds >= NextSummaryTime;
    const bool bIris = GetWorld()->GetNetDriver() && GetWorld()->GetNetDriver()->GetReplicationSystem();

    NextCheckTime = ServerWorldTimeSeconds + 0.25f;

    if (bSummary)
        NextSummaryTime = ServerWorldTimeSeconds + 10.0f;

    for (auto ViewerPlayerState : GameState->GetPlayerArray())
    {
        auto Viewer = Cast<AFortPlayerStateAthena>(ViewerPlayerState);
        auto ViewerController = Viewer ? Cast<AFortPlayerControllerAthena>(Viewer->GetOwner()) : nullptr;
        auto ViewTarget = ViewerController ? ViewerController->GetViewTarget() : nullptr;

        if (!ViewTarget)
            continue;

        for (auto TeammatePlayerState : GameState->GetPlayerArray())
        {
            auto Teammate = Cast<AFortPlayerStateAthena>(TeammatePlayerState);
            auto TeammateController = Teammate && Teammate != Viewer && Teammate->GetSquadId() == Viewer->GetSquadId() ? Cast<AController>(Teammate->GetOwner()) : nullptr;
            auto TeammatePawn = TeammateController ? TeammateController->GetPawn() : nullptr;

            if (!TeammatePawn)
                continue;

            const float Distance = (TeammatePawn->GetActorLocation() - ViewTarget->GetActorLocation()).Size();
            const float CullDistance = FMath::Sqrt(TeammatePawn->GetNetCullDistanceSquared());
            const bool bInside = Distance < CullDistance;
            const FIntVector Key = { (int32)ViewerController->GetUniqueID(), (int32)TeammatePawn->GetUniqueID(), 0 };
            const bool* bWasInside = InsideCullDistance.Find(Key);

            if (bSummary || !bWasInside || *bWasInside != bInside)
            {
                UE_LOG(LogVelora, Log, TEXT("[TeamIndicator] %.2f %s viewing %s, teammate %s pawn %s at %.0f, net cull distance %.0f, %s%s"), ServerWorldTimeSeconds, *ViewerController->GetName(), *ViewTarget->GetName(), *TeammateController->GetName(), *TeammatePawn->GetName(), Distance, CullDistance, bInside ? TEXT("inside") : TEXT("outside"), bIris ? TEXT(", iris") : TEXT(""));
            }

            InsideCullDistance.Add(Key, bInside);
        }
    }

    if (!bSummary)
        return;

    static auto LatentTeamRepData = AFortTeamPrivateInfo::StaticClass() ? AFortTeamPrivateInfo::StaticClass()->FindPropertyByName(FName(TEXT("LatentTeamRepData"))) : nullptr;
    static auto LatentRepTeamDataArray = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.LatentRepTeamDataArray"));
    static auto LatentRepPlayerData = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.LatentRepPlayerData"));
    static auto PlayerData = LatentRepTeamDataArray ? LatentRepTeamDataArray->FindPropertyByName(FName(TEXT("PlayerData"))) : nullptr;
    static auto PlayerDataPlayerState = LatentRepPlayerData ? LatentRepPlayerData->FindPropertyByName(FName(TEXT("PlayerState"))) : nullptr;
    static auto LastRepLocation = LatentRepPlayerData ? LatentRepPlayerData->FindPropertyByName(FName(TEXT("LastRepLocation"))) : nullptr;

    if (!LatentTeamRepData || !PlayerData || !PlayerDataPlayerState || !LastRepLocation)
        return;

    TArray<AFortTeamPrivateInfo*> TeamPrivateInfos;

    for (auto PlayerState : GameState->GetPlayerArray())
    {
        auto FortPlayerState = Cast<AFortPlayerStateAthena>(PlayerState);
        auto TeamPrivateInfo = FortPlayerState ? FortPlayerState->GetPlayerTeamPrivate() : nullptr;

        if (!TeamPrivateInfo || TeamPrivateInfos.Contains(TeamPrivateInfo))
            continue;

        TeamPrivateInfos.Add(TeamPrivateInfo);

        auto& Entries = *PlayerData->ContainerPtrToValuePtr<TArray<uint8>>(LatentTeamRepData->ContainerPtrToValuePtr<void>(TeamPrivateInfo));

        if (Entries.Num() == 0)
        {
            UE_LOG(LogVelora, Log, TEXT("[TeamIndicator] %.2f %s latent team data has no entries"), ServerWorldTimeSeconds, *TeamPrivateInfo->GetName());
        }

        for (int32 Index = 0; Index < Entries.Num(); Index++)
        {
            auto Entry = Entries.GetData() + Index * LatentRepPlayerData->GetPropertiesSize();
            auto EntryPlayerState = Cast<AFortPlayerStateAthena>(PlayerDataPlayerState->ContainerPtrToValuePtr<FWeakObjectPtr>(Entry)->Get());
            auto EntryController = EntryPlayerState ? Cast<AController>(EntryPlayerState->GetOwner()) : nullptr;
            auto EntryPawn = EntryController ? EntryController->GetPawn() : nullptr;
            const FVector Location = LastRepLocation->GetPropertyValue_InContainer<FVector>(Entry);
            const FVector PawnLocation = EntryPawn ? EntryPawn->GetActorLocation() : FVector(ForceInitToZero);

            UE_LOG(LogVelora, Log, TEXT("[TeamIndicator] %.2f %s latent team data %d/%d: %s replicated (%.0f, %.0f, %.0f), pawn %s (%.0f, %.0f, %.0f)"), ServerWorldTimeSeconds, *TeamPrivateInfo->GetName(), Index + 1, Entries.Num(), EntryController ? *EntryController->GetName() : TEXT("None"), Location.X, Location.Y, Location.Z, EntryPawn ? *EntryPawn->GetName() : TEXT("None"), PawnLocation.X, PawnLocation.Y, PawnLocation.Z);
        }
    }
}

void AFortGameModeAthena::AddToAlivePlayers(AFortPlayerControllerAthena* PlayerController)
{
    static auto AddToAlivePlayers = Anchor::Function<void (*)(AFortGameModeAthena*, AFortPlayerControllerAthena*)>(TEXT("AFortGameModeAthena::AddToAlivePlayers"))
        .String(TEXT("FortGameModeAthena: Player [%s] added to alive players list (Team [%d]).  Player count is now [%d].  Team count is now [%d]. "))
        .Start()
        .Or()
        .String(TEXT("FortGameModeAthena::AddToAlivePlayers: Player [%s] PC [%s] added to alive players list*"))
        .Start()
        .Or()
        .String(TEXT("FortGameModeAthena::AddToAlivePlayers: Player [%s] PC [%s] doesn't have a valid PvP team*"))
        .Start()
        .Get();

    AddToAlivePlayers(this, PlayerController);
}

void AFortGameModeAthena::RemoveFromAlivePlayers(AFortPlayerControllerAthena* PC, APlayerState* RemovalInstigator, APawn* FinisherPawn, UFortWeaponItemDefinition* FinishingWeapon, EDeathCause DeathCause, bool bIsTeamSwitching)
{
    static auto RemoveFromAlivePlayers = Anchor::Function<void (*)(AFortGameModeAthena*, AFortPlayerControllerAthena*, APlayerState*, APawn*, UFortWeaponItemDefinition*, EDeathCause, bool)>(TEXT("AFortGameModeAthena::RemoveFromAlivePlayers"))
        .String(TEXT("FortGameModeAthena: Player [%s] removed from alive players list*"))
        .Start()
        .Or()
        .String(TEXT("FortGameModeAthena::RemoveFromAlivePlayers: Player [%s] PC [%s] removed from alive players list*"))
        .Start()
        .Get();

    static auto bDeathCause = Anchor::Exists()
        .At((const void*)RemoveFromAlivePlayers)
        .CallSite()
        .LastSince("mov byte ptr [rsp+0x28], *", "call 0x*")
        .Get();

    static auto bTeamSwitching = Anchor::Exists()
        .At((const void*)RemoveFromAlivePlayers)
        .CallSite()
        .LastSince("mov *[rsp+0x30], *", "call 0x*")
        .Get();

    static auto bOnlyDeathCause = Anchor::Exists()
        .At((const void*)RemoveFromAlivePlayers)
        .CallSite()
        .LastSince("mov r8b, 0x*", "call 0x*")
        .Get();

    if (bOnlyDeathCause)
        ((void (*)(AFortGameModeAthena*, AFortPlayerControllerAthena*, EDeathCause, bool))RemoveFromAlivePlayers)(this, PC, DeathCause, bIsTeamSwitching);
    else if (bTeamSwitching)
        RemoveFromAlivePlayers(this, PC, RemovalInstigator, FinisherPawn, FinishingWeapon, DeathCause, bIsTeamSwitching);
    else if (bDeathCause)
        ((void (*)(AFortGameModeAthena*, AFortPlayerControllerAthena*, APlayerState*, APawn*, UFortWeaponItemDefinition*, EDeathCause))RemoveFromAlivePlayers)(this, PC, RemovalInstigator, FinisherPawn, FinishingWeapon, DeathCause);
    else
        ((void (*)(AFortGameModeAthena*, AFortPlayerControllerAthena*, APlayerState*))RemoveFromAlivePlayers)(this, PC, RemovalInstigator);
}

void AFortGameModeAthena::OnPlaylistDataLoaded()
{
    DETOUR(AFortGameModeAthena, OnPlaylistDataLoaded, Anchor::Hook()
        .String(TEXT("PLAYLIST: Playlist Object finished loading its assets and GameMode can now use the assets AFortGameModeAthena::OnPlaylistDataLoaded(), PlaylistName is %s (Server Only)"))
        .Optional()
        .Start()
        .Inline());

    if (DETOUR_ORIGINAL(AFortGameModeAthena, OnPlaylistDataLoaded))
        Original();

    static auto bPlaylistGarbageCollection = Anchor::Exists()
        .String(TEXT("PLAYLIST: Garbage Collection is being overridden by Playlist: %s, and is setting it to %f"))
        .Get();

    if (bPlaylistGarbageCollection && GetDisableGCOnServerDuringMatch())
        IConsoleManager::Get().FindConsoleVariable(TEXT("gc.TimeBetweenPurgingPendingKillObjects"))->Set(TEXT("0"), ECVF_SetByCode);

    auto GameStateAthena = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());

    if (!DETOUR_ORIGINAL(AFortGameStateAthena, OnPlaylistLootTableAssetsDataLoadCompleted) || !GameStateAthena || GameStateAthena->GetPlaylistDataIsLoaded())
    {
        TArray<AActor*> BuildingContainers;
        UGameplayStatics::GetAllActorsOfClass(this, ABuildingContainer::StaticClass(), BuildingContainers);

        for (auto Actor : BuildingContainers)
        {
            auto BuildingContainer = (ABuildingContainer*)Actor;

            if (BuildingContainer->GetStartAlreadySearched_Athena())
                BuildingContainer->SpawnLoot(nullptr);
        }
    }

    if (auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState()))
    {
        if (auto MapInfo = GameState->GetMapInfo())
        {
            auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this);

            if (GamePhaseLogic && MapInfo->IsMapInfoValidForAircraft())
                MapInfo->InitializeFlightPath(GameState, GamePhaseLogic, false, 0.0f, 0.0f, 360.0f);

            if (GamePhaseLogic && GameState->GetCurrentPlaylist() && UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass()->FindPropertyByName(FName(TEXT("SupplyDropSpawnDataList"))))
                GamePhaseLogic->InitializeSupplyDropList(GameState->GetCurrentPlaylist(), MapInfo);

            MapInfo->SpawnLlamas();
        }
    }

    if (ABuildingItemCollectorActor::StaticClass())
    {
        TArray<AActor*> ItemCollectors;
        UGameplayStatics::GetAllActorsOfClass(this, ABuildingItemCollectorActor::StaticClass(), ItemCollectors);

        for (auto ItemCollector : ItemCollectors)
            ((ABuildingItemCollectorActor*)ItemCollector)->AthenaPostApplyPlaylistDataTables();
    }

    if (ABGAConsumableSpawner::StaticClass())
    {
        TArray<AActor*> ConsumableSpawners;
        UGameplayStatics::GetAllActorsOfClass(this, ABGAConsumableSpawner::StaticClass(), ConsumableSpawners);

        for (auto ConsumableSpawner : ConsumableSpawners)
            ((ABGAConsumableSpawner*)ConsumableSpawner)->SpawnConsumables();
    }

    if (AFortAthenaVehicle::StaticClass())
        AFortAthenaVehicle::InitializeServerImplementations();
}

void AFortGameModeAthena::OnGivenMatchAssignment(const TMap<FString, FString>& MatchOptions)
{
    DETOUR(AFortGameModeAthena, OnGivenMatchAssignment, Anchor::Hook()
        .String(TEXT("Playtest-%s"))
        .Start()
        .Log(TEXT("AFortGameMode::OnGivenMatchAssignment"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortGameMode"))
        .LogSlot(TEXT("AFortGameMode::OnGivenMatchAssignment"))
        .InChildVTables(StaticClass()));

    static auto Restart = THook(TEXT("AFortGameSession::Restart"), &AFortGameSession::Restart)
        .String(TEXT("FortGameModeAthena: Set AthenaGamePhase to [EndGame]."))
        .Start()
        .Find("lea rax, [0x*]")
        .Target()
        .Log(TEXT("AFortGameModeAthena::ReturnPlayersToLobby"))
        .Find("ret")
        .Last("call *")
        .Is("call 0x*")
        .Call()
        .Log(TEXT("AFortGameModeAthena::RestartGameSession"))
        .Find("lea rax, [0x*]")
        .Target()
        .SlotHere("sub rsp, *; mov rax, [rcx+0x*]; mov rcx, [rax+0x*]; test rcx, rcx; jz *; mov rax, [rcx]; call [rax+0x*]")
        .LogSlot(TEXT("TWeakBaseFunctorDelegateInstance::Execute"))
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortGameSession::Restart"))
        .Or()
        .String(TEXT("FortGameModeAthena: Set AthenaGamePhase to [EndGame]."))
        .Start()
        .Find("lea rax, [0x*]")
        .Target()
        .Find("ret")
        .Last("call *")
        .Is("call 0x*")
        .Call()
        .Find("lea rax, [0x*]")
        .Target()
        .SlotHere("sub rsp, *; movzx edx, byte ptr [0x*]; lea rax, [0x*]; mov rcx, [rcx+0x*]; xor r8d, r8d; test dl, dl; cmovnz rax, r8; mov [rsp+0x*], rax; mov rcx, [rcx+0x*]; test rcx, rcx; jz *; mov rax, [rcx]; call [rax+0x*]")
        .LogSlot(TEXT("TWeakBaseFunctorDelegateInstance::Execute"))
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortGameSession::Restart"))
        .Or()
        .String(TEXT("FortGameModeAthena: Set AthenaGamePhase to [EndGame]."))
        .Start()
        .Find("lea rax, [0x*]")
        .Target()
        .Find("ret")
        .Last("call *")
        .Is("call 0x*")
        .Call()
        .Find("lea rcx, [0x*]; mov rdx, *; mov [rbx], rcx")
        .Target()
        .SlotHere("mov [rsp+0x10], rbx; push rdi; sub rsp, 0x20; mov rax, [rcx+0x20]; lea rbx, [0x*]; mov dl, [0x*]")
        .LogSlot(TEXT("TWeakBaseFunctorDelegateInstance::Execute"))
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortGameSession::Restart"))
        .Or()
        .String(TEXT("FortGameModeAthena: Set AthenaGamePhase to [EndGame]."))
        .Start()
        .Find("lea rax, [0x*]")
        .Target()
        .Find("ret")
        .Last("call *")
        .Is("call 0x*")
        .Call()
        .Find("lea r8, [rsp+0x*]; mov rdx, *; mov rcx, rax; call 0x*")
        .Call()
        .Find("lea rcx, [0x*]; mov [rbx], rcx")
        .Target()
        .SlotHere("mov [rsp+0x10], rbx; push rdi; sub rsp, 0x20; mov rax, [rcx+0x20]; lea rbx, [0x*]; mov dl, [0x*]")
        .LogSlot(TEXT("TWeakBaseFunctorDelegateInstance::Execute"))
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortGameSession::Restart"))
        .Or()
        .String(TEXT("FortGameModeAthena: Set AthenaGamePhase to [EndGame]."))
        .Start()
        .Find("lea rax, [0x*]")
        .Target()
        .Find("ret")
        .Last("call *")
        .Is("call 0x*")
        .Call()
        .Find("mov rdx, *; lea rcx, [rbp-0x*]")
        .Call()
        .Find("lea rcx, [0x*]; mov rdx, *; mov [rdi], rcx")
        .Target()
        .SlotHere("sub rsp, 0x28; lea rdx, [rcx+0x20]; call 0x*; add rsp, 0x28; ret")
        .LogSlot(TEXT("TWeakBaseFunctorDelegateInstance::Execute"))
        .Call()
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortGameSession::Restart"))
        .Or()
        .String(TEXT("FortGameModeAthena: Set AthenaGamePhase to [EndGame]."))
        .Start()
        .Find("lea rax, [0x*]")
        .Target()
        .Find("ret")
        .Last("call *")
        .Is("call 0x*")
        .Call()
        .Is("jmp 0x*")
        .Target()
        .Find("mov rdx, *; lea rcx, [rbp-0x*]")
        .Call()
        .Find("lea rcx, [0x*]; mov rdx, *; mov [rdi], rcx")
        .Target()
        .SlotHere("sub rsp, 0x28; lea rdx, [rcx+0x20]; call 0x*; add rsp, 0x28; ret")
        .LogSlot(TEXT("TWeakBaseFunctorDelegateInstance::Execute"))
        .Call()
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortGameSession::Restart"))
        .Or()
        .String(TEXT("FortGameModeAthena: Set AthenaGamePhase to [EndGame]."))
        .Start()
        .Find("lea rax, [0x*]")
        .Target()
        .Find("ret")
        .Last("call *")
        .LogSlot(TEXT("AFortGameSession::Restart"))
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .String(TEXT("STAT_AFortGameModeAthena_RestartGameSession_Deferred"))
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortGameSession::Restart"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortGameSession"));

    static auto SpawnLoot = THook(TEXT("ABuildingContainer::SpawnLoot"), &ABuildingContainer::SpawnLoot)
        .Exec(TEXT("/Script/FortniteGame.BuildingContainer:BounceContainer"))
        .Find("jmp [*]")
        .LogSlot(TEXT("ABuildingContainer::BounceContainer"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__BuildingContainer"), sizeof(void*))
        .InVTable(TEXT("/Script/FortniteGame.Default__BuildingContainer"));

    static auto SecondaryInteractSpawnLoot = THook(TEXT("ABuildingSecondaryInteractContainer::SpawnLoot"), &ABuildingContainer::SpawnLoot)
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__BuildingSecondaryInteractContainer")))
        .Exec(TEXT("/Script/FortniteGame.BuildingContainer:BounceContainer"))
        .Find("jmp [*]")
        .LogSlot(TEXT("ABuildingContainer::BounceContainer"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__BuildingSecondaryInteractContainer"), sizeof(void*))
        .InVTable(TEXT("/Script/FortniteGame.Default__BuildingSecondaryInteractContainer"));

    static auto GivePickupToSlot = Anchor::Slot(TEXT("AFortPickup::GivePickupTo"))
        .String(TEXT("%s did not have PickupTargetInventoryOwnerInterface to pickup %s, already dead: %d"))
        .Start()
        .Find("jmp [*+0x*]")
        .Or()
        .FieldVirtualAny(TEXT("/Script/FortniteGame.Default__FortPickup"), ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.Actor")))->FindPropertyByName(FName(TEXT("Role"))),
            "mov [rsp+0x8], rbx; push rdi; *; mov rbx, rcx; cmp byte ptr [rcx+%x], 0x3; mov dil, r8b; jnz *; test rdx, rdx; jz *; mov dl, 0x5",
            "mov [rsp+0x8], rbx; push rdi; *; mov rbx, rcx; cmp byte ptr [rcx+%x], 0x3; mov dil, r8b; jnz *; test rdx, rdx; jz *; movss xmm2, *; mov dl, 0x5",
            "mov [rsp+0x8], rbx; push rdi; *; cmp byte ptr [rcx+%x], 0x3; mov rbx, rcx; mov dil, r8b; jnz *; test rdx, rdx; jz *; mov dl, 0x5",
            "mov [rsp+0x8], rbx; push rdi; *; cmp byte ptr [rcx+%x], 0x3; mov rbx, rcx; mov dil, r8b; jnz *; test rdx, rdx; jz *; movss xmm2, *; mov dl, 0x5")
        .Or()
        .String("Destroyed_GivePickupTo")
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPickup"))
        .Or()
        .FieldVirtualAny(TEXT("/Script/FortniteGame.Default__FortPickup"), ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.Actor")))->FindPropertyByName(FName(TEXT("Role"))),
            "mov [rsp+0x8], rbx; push rdi; sub rsp, 0x20; cmp byte ptr [rcx+%x], 0x3; mov rbx, rcx; mov dil, r8b; jnz *; test rdx, rdx; jz *")
        .Or()
        .FieldVirtualAny(TEXT("/Script/FortniteGame.Default__FortPickup"), ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.Actor")))->FindPropertyByName(FName(TEXT("Role"))),
            "cmp byte ptr [rcx+%x], 0x3; jnz *; test rdx, rdx; jz *",
            "push rbx; sub rsp, 0x20; cmp byte ptr [rcx+%x], 0x3; mov rbx, rcx; jnz *; test rdx, rdx; jz *",
            "mov [rsp+0x8], rbx; push rdi; sub rsp, 0x20; cmp byte ptr [rcx+%x], 0x3; movzx edi, r8b; mov rbx, rcx; jnz *; test rdx, rdx; jz *",
            "mov [rsp+0x8], rbx; push rdi; sub rsp, 0x20; cmp byte ptr [rcx+%x], 0x3; mov dil, r8b; mov rbx, rcx; jnz *; test rdx, rdx; jz *")
        .Or()
        .FieldVirtualAny(TEXT("/Script/FortniteGame.Default__FortPickup"), ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.Actor")))->FindPropertyByName(FName(TEXT("Role"))),
            "mov [rsp+0x8], rbx; push rdi; *; mov rbx, rcx; cmp byte ptr [rcx+%x], 0x3; mov dil, r8b; jnz *; test rdx, rdx; jz *")
        .Get();

    static auto PickupAthenaGivePickupTo = THook(TEXT("AFortPickupAthena::GivePickupTo"), &AFortPickup::GivePickupTo)
        .UseSlot(TEXT("/Script/FortniteGame.Default__FortPickupAthena"), GivePickupToSlot)
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPickupAthena"));

    static auto GivePickupTo = AFortPickup::GameGivePickupTo = THook(TEXT("AFortPickup::GivePickupTo"), &AFortPickup::GivePickupTo)
        .UseSlot(TEXT("/Script/FortniteGame.Default__FortPickup"), GivePickupToSlot)
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPickup"));

    static auto ServerHandlePickup = THook(TEXT("AFortPlayerPawnAthena::ServerHandlePickup_Implementation"), &AFortPlayerPawnAthena::ServerHandlePickup_Implementation)
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHandlePickupInfo")))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHandlePickup"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerHandlePickup_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"));

    static auto ServerHandlePickupWithSwap = THook(TEXT("AFortPlayerPawnAthena::ServerHandlePickupWithSwap_Implementation"), &AFortPlayerPawnAthena::ServerHandlePickupWithSwap_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHandlePickupWithSwap"))
        .Optional()
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerHandlePickupWithSwap_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"));

    static auto ServerHandlePickupWithRequestedSwap = THook(TEXT("AFortPlayerPawnAthena::ServerHandlePickupWithRequestedSwap_Implementation"), &AFortPlayerPawnAthena::ServerHandlePickupWithRequestedSwap_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHandlePickupWithRequestedSwap"))
        .Optional()
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerHandlePickupWithRequestedSwap_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"));

    static auto ServerHandlePickupInfo = THook(TEXT("AFortPlayerPawnAthena::ServerHandlePickupInfo_Implementation"), &AFortPlayerPawnAthena::ServerHandlePickupInfo_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHandlePickupInfo"))
        .Optional()
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerHandlePickupInfo_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHandlePickupInfo"))
        .Optional()
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerHandlePickupInfo_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHandlePickupInfo"))
        .Optional()
        .Find("add [*+0x20], *")
        .Find("call [rax+*]; test al, al")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerPawn::ServerHandlePickupInfo_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHandlePickupInfo"))
        .Optional()
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerHandlePickupInfo_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerHandlePickupInfo"))
        .Find("call r*; test al, al")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerPawn::ServerHandlePickupInfo_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"));

    static auto ServerReviveFromDBNO = THook(TEXT("AFortPlayerPawnAthena::ServerReviveFromDBNO_Implementation"), &AFortPlayerPawnAthena::ServerReviveFromDBNO_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerReviveFromDBNO"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerPawn::ServerReviveFromDBNO_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerReviveFromDBNO"))
        .Has("call [rax+*]; test al, al")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerReviveFromDBNO_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerReviveFromDBNO"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerPawn::ServerReviveFromDBNO_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerReviveFromDBNO"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerPawn::ServerReviveFromDBNO_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"));

    static auto ServerSendZiplineState = THook(TEXT("AFortPlayerPawn::ServerSendZiplineState_Implementation"), &AFortPlayerPawn::ServerSendZiplineState_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerSendZiplineState"))
        .Optional()
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerSendZiplineState_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerSendZiplineState"))
        .Optional()
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerSendZiplineState_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerSendZiplineState"))
        .Optional()
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerSendZiplineState_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:ServerSendZiplineState"))
        .Optional()
        .Find("setnz *; add r*, r*")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerPawn::ServerSendZiplineState_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"));

    static auto AttemptSpawnResources = THook(TEXT("ABuildingSMActor::AttemptSpawnResources"), (void (ABuildingSMActor::*)(AFortPawn*, float, bool))&ABuildingSMActor::AttemptSpawnResources)
        .If(!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingSMActorAttemptSpawnResourcesParams")) && !StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingAttemptSpawnResourcesParams")))
        .String("OwnedBuildingDamaged")
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("ABuildingSMActor::AttemptSpawnResources"))
        .InChildVTablesCounted(ABuildingSMActor::StaticClass());

    static auto AttemptSpawnResourcesParams = THook(TEXT("ABuildingSMActor::AttemptSpawnResources"), (void (ABuildingSMActor::*)(const FBuildingSMActorAttemptSpawnResourcesParams&))&ABuildingSMActor::AttemptSpawnResources)
        .If(!DETOUR_ORIGINAL(ABuildingSMActor, OnDamageServer) && (StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingSMActorAttemptSpawnResourcesParams")) || StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingAttemptSpawnResourcesParams"))))
        .String("OwnedBuildingDamaged")
        .Find("mov [r*-0x*], al")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("ABuildingSMActor::AttemptSpawnResources"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingSMActorAttemptSpawnResourcesParams")) || StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingAttemptSpawnResourcesParams")))
        .String("OwnedBuildingDamaged")
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("ABuildingSMActor::AttemptSpawnResources"))
        .InChildVTablesCounted(ABuildingSMActor::StaticClass());

    static auto SetupCachedHostVehicleRepped = THook(TEXT("IFortMountedWeaponInterface::SetupCachedHostVehicleRepped"), &IFortMountedWeaponInterface::SetupCachedHostVehicleRepped)
        .String(TEXT("DebugVehicleWeaponAttachment: AFortWeaponRangedForVehicle::AttachWeaponTo(Actor:%s(Role: %s))  Failed to set up MountedWeaponInfoRepped.GetHostVehicleCached()!"))
        .Optional()
        .Start()
        .Find("lea rcx, [*+0x*]; mov rdx, *; mov rax, [rcx]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("IFortMountedWeaponInterface::SetupCachedHostVehicleRepped"))
        .InInterfaceVTables(AFortWeapon::StaticClass(), (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortMountedWeaponInterface")), "ret*");

    static auto SetupCachedHostVehicleReppedOnRep = THook(TEXT("IFortMountedWeaponInterface::SetupCachedHostVehicleRepped"), &IFortMountedWeaponInterface::SetupCachedHostVehicleRepped)
        .If(!SetupCachedHostVehicleRepped)
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .FindEither("mov [rsp+0x20], e*", "mov [rsp+0x20], r*d")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 3)
        .Entry(TEXT("/Script/FortniteGame.Default__FortWeaponRangedForVehicle"))
        .Find("mov rdx, *")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("IFortMountedWeaponInterface::SetupCachedHostVehicleRepped"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .FindEither("mov [rsp+0x20], e*", "mov [rsp+0x20], r*d")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Find("mov rax, [r*]; mov r*, [rax+0x*]; mov rcx, [rsp+0x*]; xor rcx, rsp")
        .Find("mov r*, [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortWeaponRangedForVehicle"))
        .Find("mov rdx, *")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("IFortMountedWeaponInterface::SetupCachedHostVehicleRepped"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRangedForVehicle:OnRep_MountedWeaponInfoRepped"))
        .Find("jmp 0x*")
        .Target()
        .FindEither("mov [rsp+0x20], e*", "mov [rsp+0x20], r*d")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortWeaponRangedForVehicle"))
        .Find("mov rdx, *")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("IFortMountedWeaponInterface::SetupCachedHostVehicleRepped"))
        .Optional()
        .InInterfaceVTables(AFortWeapon::StaticClass(), (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortMountedWeaponInterface")), "ret*");

    static auto BeginPlay = THook(TEXT("ABuildingContainer::BeginPlay"), &ABuildingContainer::BeginPlay)
        .String(TEXT("ReceiveDestroyed"))
        .Last("lea rdx, [0x*]")
        .Last("lea rcx, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .LogSlot(TEXT("AActor::BeginPlay"))
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Log(TEXT("ENGINE_ReceiveBeginPlay"))
        .Reference("mov ?dx, *")
        .Start()
        .Log(TEXT("AActor::ReceiveBeginPlay"))
        .Caller()
        .Log(TEXT("AActor::BeginPlay"))
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .LogSlot(TEXT("AActor::BeginPlay"))
        .Or()
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .LogSlot(TEXT("AActor::BeginPlay"))
        .InVTable(TEXT("/Script/FortniteGame.Default__BuildingContainer"));

    static auto bTakesSucceeded = Anchor::Exists()
        .At(DETOUR_ORIGINAL(AFortGameModeAthena, OnGivenMatchAssignment))
        .Is("test dl, dl")
        .Get();

    static auto bStripped = Anchor::Exists()
        .At(DETOUR_ORIGINAL(AFortGameModeAthena, OnGivenMatchAssignment))
        .Is("ret*")
        .Get();

    if (bStripped)
    {
        if (auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState()))
            GameState->SetCurrentPlaylistName(GetCurrentPlaylistName());
    }
    else if (bTakesSucceeded)
        ((void (*)(AFortGameModeAthena*, bool, const TMap<FString, FString>&))DETOUR_ORIGINAL(AFortGameModeAthena, OnGivenMatchAssignment))(this, true, MatchOptions);
    else
        Original(MatchOptions);

    if (!DETOUR_ORIGINAL(AFortGameModeAthena, OnPlaylistDataLoaded))
        OnPlaylistDataLoaded();
}

TSubclassOf<AActor> AFortGameModeAthena::GetVehicleClassOverride(TSubclassOf<AActor> DefaultVehicleClass) const
{
    static auto GetVehicleClassOverride = Anchor::Function<TSubclassOf<AActor>* (*)(const AFortGameModeAthena*, TSubclassOf<AActor>*, TSubclassOf<AActor>)>(TEXT("AFortGameModeAthena::GetVehicleClassOverride"))
        .Exec(TEXT("/Script/FortniteGame.FortGameModeAthena:GetVehicleClassOverride"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov rcx, *; lea rdx, [*]; call 0x*")
        .Call()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortGameModeAthena:GetVehicleClassOverride"))
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortGameModeAthena:GetVehicleClassOverride"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov rcx, *; lea rdx, [*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameModeAthena:GetVehicleClassOverride"))
        .Find("add [*+0x20], *")
        .Find("lea rdx, [*]; lea r8, [*]; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameModeAthena:GetVehicleClassOverride"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; lea rdx, [*]; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameModeAthena:GetVehicleClassOverride"))
        .Find("lea r8, [rsp+0x*]; mov [r8], rax; lea r*, [rsp+0x*]; mov rcx, r*; mov rdx, r*; call 0x*")
        .Get();

    TSubclassOf<AActor> Result;

    if (bClassByAddress)
        return *((TSubclassOf<AActor>* (*)(const AFortGameModeAthena*, TSubclassOf<AActor>*, const TSubclassOf<AActor>*))GetVehicleClassOverride)(this, &Result, &DefaultVehicleClass);

    return *GetVehicleClassOverride(this, &Result, DefaultVehicleClass);
}

bool AFortGameModeAthena::ShouldSpawnVehicle(TSubclassOf<AFortAthenaVehicle> VehicleClass)
{
    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());

    if (!GameState)
        return false;

    if (!GameState->GetPlaylistDataIsLoaded())
        return true;

    auto MapInfo = GameState->GetMapInfo();

    if (!MapInfo)
        return false;

    for (auto& VehicleClassDetails : MapInfo->GetVehicleClassDetails())
    {
        if (VehicleClassDetails.GetVehicleClass().IsNull())
            continue;

        if (VehicleClassDetails.GetVehicleClass().LoadSynchronous() == *VehicleClass)
        {
            const float MinSpawnPercent = FMath::Clamp(VehicleClassDetails.GetVehicleMinSpawnPercent().GetValueAtLevel(0.0f) * 0.01f, 0.0f, 1.0f);
            const float MaxSpawnPercent = FMath::Clamp(VehicleClassDetails.GetVehicleMaxSpawnPercent().GetValueAtLevel(0.0f) * 0.01f, 0.0f, 1.0f);
            const float SpawnPercent = FMath::Lerp(MinSpawnPercent, MaxSpawnPercent, FMath::FRand());

            return SpawnPercent >= FMath::FRand();
        }
    }

    return false;
}

bool AFortGameModeAthena::IsMapInfoInitialized() const
{
    static auto bMapInfoInitialized = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bMapInfoInitialized")));

    return bMapInfoInitialized->GetPropertyValue_InContainer(this);
}

void AFortGameModeAthena::SetSafeZoneIndicatorShrinkTimes()
{
    DETOUR(AFortGameModeAthena, SetSafeZoneIndicatorShrinkTimes, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(AFortSafeZoneIndicator, OffsetShrinkTimesFromServerTime) && !DETOUR_ORIGINAL(AFortSafeZoneIndicator, SetShrinkDuration) && AFortSafeZoneIndicator::StaticClass() && AFortSafeZoneIndicator::StaticClass()->FindPropertyByName(FName(TEXT("TimeRemainingWhenPhasePaused"))))
        .String(TEXT("FortGameModeAthena: Starting MegaStorm on SafeZone[%d].  NumBuildingGridCellsThick=%d."))
        .Last("sar ecx, 0x1; mov [rax+0x*], ecx; mov rcx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .If(!DETOUR_ORIGINAL(AFortSafeZoneIndicator, OffsetShrinkTimesFromServerTime) && !DETOUR_ORIGINAL(AFortSafeZoneIndicator, SetShrinkDuration) && AFortSafeZoneIndicator::StaticClass() && AFortSafeZoneIndicator::StaticClass()->FindPropertyByName(FName(TEXT("TimeRemainingWhenPhasePaused"))) && AFortGameModeAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZonePhase"))))
        .String(TEXT("FortGameModeAthena: Starting MegaStorm on SafeZone[%d].  NumBuildingGridCellsThick=%d."))
        .Last("call 0x*; mov rcx, [*]; mov *, [rcx+0x*]")
        .Target()
        .Optional()
        .Inline());

    static auto WaitTimes = Anchor::Offset(TEXT("FFortSafeZoneDefinition wait times"))
        .String(TEXT("FortGameModeAthena: Starting MegaStorm on SafeZone[%d].  NumBuildingGridCellsThick=%d."))
        .Last("call 0x*; mov rcx, [*]; mov *, [rcx+0x*]")
        .Target()
        .Find("cmp eax, [rdi+0x*]; jnl 0x*; movsxd rcx, eax; mov rax, [rdi+0x*]; movss xmm0, dword ptr [rax+rcx*4]")
        .Find("mov rax, [rdi+0x*]")
        .Or()
        .String(TEXT("FortGameModeAthena: Starting MegaStorm on SafeZone[%d].  NumBuildingGridCellsThick=%d."))
        .Last("sar ecx, 0x1; mov [rax+0x*], ecx; mov rcx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rax, [rdi+0x*]; movsxd rcx, ecx; movss xmm0, dword ptr [rax+rcx*4]")
        .Or()
        .String(TEXT("FortGameModeAthena: Starting MegaStorm on SafeZone[%d].  NumBuildingGridCellsThick=%d."))
        .Last("sar ecx, 0x1; mov [rax+0x*], ecx; mov rcx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("cmp r15d, [rsi+0x*]; jnl 0x*; mov rax, [rsi+0x*]")
        .Find("mov rax, [rsi+0x*]")
        .Or()
        .String(TEXT("FortGameModeAthena: Starting MegaStorm on SafeZone[%d].  NumBuildingGridCellsThick=%d."))
        .Last("sar ecx, 0x1; mov [rax+0x*], ecx; mov rcx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("cmp eax, [rdi+0x*]; jnl 0x*; mov r8, [*+0x*]; movsxd rcx, eax; mov rax, [rdi+0x*]")
        .Find("mov rax, [rdi+0x*]")
        .Disp();

    Original();

    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());
    auto MapInfo = GameState ? GameState->GetMapInfo() : nullptr;
    auto SafeZoneIndicator = GetSafeZoneIndicator();
    static auto SafeZoneDefinition = MapInfo ? MapInfo->GetClass()->FindPropertyByName(FName(TEXT("SafeZoneDefinition"))) : nullptr;

    if (!MapInfo || !SafeZoneIndicator || !SafeZoneDefinition || WaitTimes <= 0)
        return;

    auto Definition = SafeZoneDefinition->ContainerPtrToValuePtr<uint8>(MapInfo);
    auto& SafeZoneWaitTimes = *(TArray<float>*)(Definition + WaitTimes);
    auto& SafeZoneShrinkTimes = *(TArray<float>*)(Definition + WaitTimes + sizeof(TArray<float>));
    const int32 SafeZonePhase = GetSafeZonePhase();
    const float WaitTime = SafeZonePhase >= 0 && SafeZonePhase < SafeZoneWaitTimes.Num() ? SafeZoneWaitTimes[SafeZonePhase] : 0.0f;

    if (WaitTime < 0.0f)
        return;

    SafeZoneIndicator->OffsetShrinkTimesFromServerTime(WaitTime);
    SafeZoneIndicator->SetShrinkDuration(SafeZonePhase >= 0 && SafeZonePhase < SafeZoneShrinkTimes.Num() ? SafeZoneShrinkTimes[SafeZonePhase] : 0.0f);
}

void AFortGameModeAthena::StartNewSafeZonePhase(int32 NewSafeZonePhase)
{
    DETOUR(AFortGameModeAthena, StartNewSafeZonePhase, Anchor::Hook()
        .If(AFortGameModeAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZonePhase"))))
        .String(TEXT("FortGameModeAthena: Starting MegaStorm on SafeZone[%d].  NumBuildingGridCellsThick=%d."))
        .Start()
        .Or()
        .FieldPattern("FF 86 %o", AFortGameModeAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZonePhase"))))
        .Start()
        .Optional()
        .Inline());

    static auto SafeZonePhase = GetClass()->FindPropertyByName(FName(TEXT("SafeZonePhase")));
    auto SafeZoneIndicator = GetSafeZoneIndicator();

    if (SafeZonePhase)
        Original(NewSafeZonePhase);
    else if (SafeZoneIndicator && NewSafeZonePhase < 0)
        SafeZoneIndicator->StartPhase(GetSafeZonePhase() + 1);
    else
        return;

    UFortConversationTaskNode_ShowFutureStormCircle::HandleSafeZoneUpdated();

    auto FutureReplicator = SafeZoneIndicator ? SafeZoneIndicator->GetFutureReplicator() : nullptr;

    if (!FutureReplicator)
        return;

    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());
    auto MapInfo = GameState ? GameState->GetMapInfo() : nullptr;
    auto SafeZoneRadius = MapInfo ? MapInfo->GetSafeZoneRadius() : nullptr;
    auto& SafeZoneLocations = GetSafeZoneLocations();

    if (!SafeZoneRadius || !SafeZoneLocations.Num())
        return;

    const int32 NextSafeZoneIndex = NewSafeZonePhase < 0 ? GetSafeZonePhase() : GetSafeZonePhase() + 1;
    const int32 NextNextSafeZoneIndex = FMath::Clamp(NextSafeZoneIndex + 1, 0, SafeZoneLocations.Num() - 1);

    SafeZoneIndicator->SetNextNextCenter(TGameLayout<FVector>::Load((uint8*)SafeZoneLocations.GetData() + NextNextSafeZoneIndex * TGameLayout<FVector>::Size()));
    SafeZoneIndicator->GetNextNextRadius() = SafeZoneRadius->GetValueAtLevel((float)NextNextSafeZoneIndex);

    FutureReplicator->SetNextNextCenter(SafeZoneIndicator->GetNextNextCenter());
    FutureReplicator->GetNextNextRadius() = SafeZoneIndicator->GetNextNextRadius();
    FutureReplicator->ForceNetUpdate();
}

void AFortGameModeAthena::StartSafeZones()
{
    DETOUR(AFortGameModeAthena, StartSafeZones, Anchor::Hook()
        .String(TEXT("&AFortGameModeAthena::HandlePostSafeZonePhaseChanged"))
        .Start()
        .Optional()
        .Inline());

    Original();

    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());
    auto SafeZoneIndicator = GetSafeZoneIndicator();

    if (!GameState || !SafeZoneIndicator)
        return;

    GameState->SetSafeZoneIndicator(SafeZoneIndicator);
    SafeZoneIndicator->InitializeWithMapDefaultPhases();
    SetSafeZonePhase(-1);
    StartNewSafeZonePhase(-1);
    SafeZoneInsideChecks();
}

void AFortGameModeAthena::SafeZoneInsideChecks()
{
    static auto SafeZoneInsideChecks = Anchor::Function<void (*)(AFortGameModeAthena*)>(TEXT("AFortGameModeAthena::SafeZoneInsideChecks"))
        .Body(TEXT("/Script/FortniteGame.FortGameModeAthena:SafeZoneInsideChecks"))
        .Get();

    SafeZoneInsideChecks(this);
}

FString& AFortGameModeAthena::SetUpdateSafeZonesPhaseReason(FString& Reason, const TCHAR* InReason)
{
    DETOUR(AFortGameModeAthena, SetUpdateSafeZonesPhaseReason, Anchor::Hook()
        .If(!AFortGameModeAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZonePhase"))))
        .String(TEXT("New safe zone phase will start"))
        .Start()
        .Optional()
        .AtCallsTo(::Anchor::String(TEXT("New safe zone phase will start")).Find("call 0x*").Target()));

    auto& Result = DetourAs<DetourType>(DETOUR_ORIGINAL(AFortGameModeAthena, SetUpdateSafeZonesPhaseReason))(Reason, InReason);
    auto GameMode = InReason && !wcscmp(InReason, TEXT("New safe zone phase will start")) ? Cast<AFortGameModeAthena>(static_cast<UGameEngine*>(GEngine)->GetGameInstance()->GetWorld()->GetAuthGameMode()) : nullptr;

    if (GameMode)
        GameMode->StartNewSafeZonePhase(-1);

    return Result;
}

bool AFortGameModeAthena::StartSafeZonesPhase(bool bForce)
{
    static auto StartSafeZonesPhase = Anchor::Function<bool (*)(AFortGameModeAthena*, bool)>(TEXT("AFortGameModeAthena::StartSafeZonesPhase"))
        .String(TEXT("AFortGameModeAthena::StartSafeZonesPhase: Skipping SafeZone*"))
        .Start()
        .Get();

    return StartSafeZonesPhase(this, bForce);
}

void AFortGameModeAthena::StartAircraftPhase(bool bSkippedWarmup)
{
    static auto StartAircraftPhase = Anchor::Function<void (*)(AFortGameModeAthena*, bool)>(TEXT("AFortGameModeAthena::StartAircraftPhase"))
        .String(TEXT("AFortGameModeAthena::StartAircraftPhase: Initiating aircraft phase*"))
        .Start()
        .Get();

    StartAircraftPhase(this, bSkippedWarmup);
}

bool AFortGameModeAthena::IsSafeZonePaused() const
{
    static auto bSafeZonePaused = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bSafeZonePaused")));
    static auto SafeZonePauseTime = AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZonePauseTime")));

    if (auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this))
        return GamePhaseLogic->IsSafeZoneTimerPaused();

    if (SafeZonePauseTime)
    {
        auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());

        return GameState && GameState->GetSafeZonePauseTime() >= 0.0f;
    }

    return bSafeZonePaused && bSafeZonePaused->GetPropertyValue_InContainer(this);
}

void AFortGameModeAthena::SetSafeZonePaused(bool bPaused)
{
    if (auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this))
    {
        GamePhaseLogic->SetSafeZoneTimerPaused(bPaused);
        return;
    }

    static auto SetSafeZonePaused = Anchor::Function<void (*)(AFortGameModeAthena*, bool)>(TEXT("AFortGameModeAthena::SetSafeZonePaused"))
        .String(TEXT("PAUSESAFEZONE"))
        .Find("setz dl; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    SetSafeZonePaused(this, bPaused);
}

void AFortGameModeAthena::StartShrinkSafeZone()
{
    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());
    auto SafeZoneIndicator = GetSafeZoneIndicator();

    if (GameState && SafeZoneIndicator && GameState->GetServerWorldTimeSeconds() < SafeZoneIndicator->GetSafeZoneStartShrinkTime())
        SafeZoneIndicator->OffsetShrinkTimesFromServerTime(0.0f);
}

void AFortGameModeAthena::SkipShrinkSafeZone()
{
    auto SafeZoneIndicator = GetSafeZoneIndicator();

    if (!SafeZoneIndicator)
        return;

    SafeZoneIndicator->OffsetShrinkTimesFromServerTime(0.0f);
    SafeZoneIndicator->SetShrinkDuration(0.2f);
}

int32 AFortGameModeAthena::GetSafeZonePhase() const
{
    static auto SafeZonePhase = GetClass()->FindPropertyByName(FName(TEXT("SafeZonePhase")));

    if (!SafeZonePhase)
    {
        auto SafeZoneIndicator = GetSafeZoneIndicator();

        return SafeZoneIndicator ? SafeZoneIndicator->GetCurrentPhase() : 0;
    }

    return *SafeZonePhase->ContainerPtrToValuePtr<int32>(this);
}

void AFortGameModeAthena::SetSafeZonePhase(int32 InSafeZonePhase)
{
    static auto SafeZonePhase = GetClass()->FindPropertyByName(FName(TEXT("SafeZonePhase")));

    if (SafeZonePhase)
        *SafeZonePhase->ContainerPtrToValuePtr<int32>(this) = InSafeZonePhase;
    else if (auto SafeZoneIndicator = GetSafeZoneIndicator())
        SafeZoneIndicator->SetCurrentPhase(InSafeZonePhase);
}

AFortSafeZoneIndicator* AFortGameModeAthena::GetSafeZoneIndicator() const
{
    static auto SafeZoneIndicator = GetClass()->FindPropertyByName(FName(TEXT("SafeZoneIndicator")));

    if (!SafeZoneIndicator)
    {
        auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this);

        return GamePhaseLogic ? GamePhaseLogic->GetSafeZoneIndicator() : nullptr;
    }

    return *SafeZoneIndicator->ContainerPtrToValuePtr<AFortSafeZoneIndicator*>(this);
}

TArray<FVector>& AFortGameModeAthena::GetSafeZoneLocations()
{
    static auto SafeZoneLocations = GetClass()->FindPropertyByName(FName(TEXT("SafeZoneLocations")));

    if (!SafeZoneLocations)
        return UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this)->GetSafeZoneLocations();

    return *SafeZoneLocations->ContainerPtrToValuePtr<TArray<FVector>>(this);
}

void AFortGameModeAthena::OverrideAISettings(UAthenaAISettings* InAISettings)
{
    GetAISettings() = InAISettings;

    auto World = GetWorld();
    auto AISystem = World ? Cast<UAthenaAISystem>(World->GetAISystem()) : nullptr;

    if (auto PerceptionManager = AISystem ? AISystem->GetPerceptionManager() : nullptr)
        PerceptionManager->OnAISettingsUpdated(InAISettings);

    GetAIDirector();
}

UAthenaAISettings*& AFortGameModeAthena::GetAISettings()
{
    static auto AISettings = GetClass()->FindPropertyByName(FName(TEXT("AISettings")));

    return *AISettings->ContainerPtrToValuePtr<UAthenaAISettings*>(this);
}

UFortServerBotManagerAthena** AFortGameModeAthena::GetServerBotManager()
{
    static auto ServerBotManager = GetClass()->FindPropertyByName(FName(TEXT("ServerBotManager")));

    return ServerBotManager ? ServerBotManager->ContainerPtrToValuePtr<UFortServerBotManagerAthena*>(this) : nullptr;
}

TSubclassOf<UFortServerBotManagerAthena> AFortGameModeAthena::GetServerBotManagerClass() const
{
    static auto ServerBotManagerClass = GetClass()->FindPropertyByName(FName(TEXT("ServerBotManagerClass")));

    return ServerBotManagerClass ? *ServerBotManagerClass->ContainerPtrToValuePtr<TSubclassOf<UFortServerBotManagerAthena>>(this) : TSubclassOf<UFortServerBotManagerAthena>();
}

bool AFortGameModeAthena::GetDisableGCOnServerDuringMatch() const
{
    static auto bDisableGCOnServerDuringMatch = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bDisableGCOnServerDuringMatch")));

    return bDisableGCOnServerDuringMatch->GetPropertyValue_InContainer(this);
}

int32& AFortGameModeAthena::GetWarmupRequiredPlayerCount()
{
    static auto WarmupRequiredPlayerCount = GetClass()->FindPropertyByName(FName(TEXT("WarmupRequiredPlayerCount")));

    return *WarmupRequiredPlayerCount->ContainerPtrToValuePtr<int32>(this);
}

int32 AFortGameModeAthena::GetMaxPlayerCount() const
{
    static auto MaxPlayerCount = GetClass()->FindPropertyByName(FName(TEXT("MaxPlayerCount")));

    return *MaxPlayerCount->ContainerPtrToValuePtr<int32>(this);
}

TArray<AFortPlayerControllerAthena*>& AFortGameModeAthena::GetAlivePlayers()
{
    static auto AlivePlayers = GetClass()->FindPropertyByName(FName(TEXT("AlivePlayers")));

    return *AlivePlayers->ContainerPtrToValuePtr<TArray<AFortPlayerControllerAthena*>>(this);
}

TArray<AFortAthenaAIBotController*>& AFortGameModeAthena::GetAliveBots()
{
    static auto AliveBots = GetClass()->FindPropertyByName(FName(TEXT("AliveBots")));

    return *AliveBots->ContainerPtrToValuePtr<TArray<AFortAthenaAIBotController*>>(this);
}

FName AFortGameModeAthena::RedirectLootTierGroup(FName LootTierGroup) const
{
    static auto RedirectAthenaLootTierGroups = GetClass()->FindPropertyByName(FName(TEXT("RedirectAthenaLootTierGroups")));
    static auto SupportedAthenaLootTierGroups = GetClass()->FindPropertyByName(FName(TEXT("SupportedAthenaLootTierGroups")));
    static auto RedirectLootTierGroup = Anchor::Optional<FName* (*)(const AFortGameModeAthena*, FName*, FName)>(TEXT("AFortGameModeAthena::RedirectLootTierGroup"))
        .FieldUserOf(this, "mov e*, r8d; mov r*, rdx; mov r*, rcx; add rcx, %x", RedirectAthenaLootTierGroups)
        .Or()
        .FieldUserOf(this, "mov e*, r8d; mov r*, rdx; mov r*, rcx; mov rax, [0x*]; xor rax, rsp; mov [rsp+0x*], rax; lea r*, [rcx+%x]", RedirectAthenaLootTierGroups)
        .Or()
        .FieldUserOf(this, "mov *, [*+%x]", RedirectAthenaLootTierGroups)
        .Or()
        .If(!RedirectAthenaLootTierGroups)
        .NameUserOf(this, "Loot_AthenaSupplyDrop")
        .Or()
        .FieldUserOf(this, "lea *, [rcx+%x]", RedirectAthenaLootTierGroups)
        .Or()
        .FieldUserOf(this, "mov r*, rdx; mov r*, rcx; add rcx, %x; mov edx, r8d", RedirectAthenaLootTierGroups)
        .Or()
        .FieldUserOf(this, "lea *, [*+%x]", RedirectAthenaLootTierGroups)
        .Get();

    FName Result(LootTierGroup);

    if (RedirectLootTierGroup)
    {
        RedirectLootTierGroup(this, &Result, LootTierGroup);

        return Result;
    }

    if (!RedirectAthenaLootTierGroups || !SupportedAthenaLootTierGroups)
        return Result;

    if (FName::IsOutlineNumber())
    {
        for (auto& Redirect : *RedirectAthenaLootTierGroups->ContainerPtrToValuePtr<TMap<FNameEntryId, FNameEntryId>>(this))
        {
            if (Redirect.Key == LootTierGroup.GetComparisonIndex())
                return TGameLayout<FName>::Load(&Redirect.Value);
        }
    }
    else
    {
        for (auto& Redirect : *RedirectAthenaLootTierGroups->ContainerPtrToValuePtr<TMap<FName, FName>>(this))
        {
            if (Redirect.Key == LootTierGroup)
                return Redirect.Value;
        }
    }

    auto& SupportedGroups = *SupportedAthenaLootTierGroups->ContainerPtrToValuePtr<TArray<FName>>(this);

    for (int32 GroupIndex = 0; GroupIndex < SupportedGroups.Num(); GroupIndex++)
    {
        if (TGameLayout<FName>::Load((uint8*)SupportedGroups.GetData() + GroupIndex * TGameLayout<FName>::Size()) == LootTierGroup)
            return LootTierGroup;
    }

    static auto ExternalSupportedAthenaLootTierGroups = Anchor::Data<TMap<FName, TArray<FName>>*>(TEXT("AFortGameModeAthena::ExternalSupportedAthenaLootTierGroups"))
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__UFortGameFeatureAction_LootTierGroups"), "lea rdx, [rcx+0x28]; mov rcx, [rcx+0x18]; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov r8, [0x*]")
        .Target()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__UFortGameFeatureAction_LootTierGroups"), "lea rdx, [rcx+0x28]; mov ecx, [rcx+0x18]; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov r8, [0x*]")
        .Target()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__UFortGameFeatureAction_LootTierGroups"), "lea rdx, [rcx+0x28]; mov ecx, [rcx+0x18]; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .FirstOf("lea rcx, [0x*]; add *, *; mov r8d, *; call 0x*", "lea rcx, [0x*]; add *, *; lea r8, [*]; mov edx, *; call 0x*")
        .Target()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__UFortGameFeatureAction_LootTierGroups"), "lea rdx, [rcx+0x28]; mov rcx, [rcx+0x18]; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [0x*]; add *, *; mov r8d, *; call 0x*")
        .Target()
        .Optional()
        .Get();

    if (ExternalSupportedAthenaLootTierGroups)
    {
        for (auto& ExternalGroups : *ExternalSupportedAthenaLootTierGroups)
        {
            for (int32 GroupIndex = 0; GroupIndex < ExternalGroups.Value.Num(); GroupIndex++)
            {
                if (TGameLayout<FName>::Load((uint8*)ExternalGroups.Value.GetData() + GroupIndex * TGameLayout<FName>::Size()) == LootTierGroup)
                    return LootTierGroup;
            }
        }
    }

    return FName(NAME_None);
}

void AFortGameModeAthena::PerformAsyncLoadForGameFeatureLootData()
{
    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());

    if (!GameState)
        return;

    TArray<UFortGameFeatureData*> GameFeatureDatas;
    UFortGameFeatureData::GetActiveGameFeatureDatas(GameFeatureDatas);

    if (!GameFeatureDatas.Num())
        return;

    auto PlaylistContextTags = GameState->GetAthenaPlaylistContextTags();
    auto OldNum = GetGameFeatureLootTierData().Num() + GetGameFeatureLootPackageData().Num();

    for (auto GameFeatureData : GameFeatureDatas)
    {
        if (!GameFeatureData)
            continue;

        GameFeatureData->GetLootTierDataForPlaylist(PlaylistContextTags, GetGameFeatureLootTierData());
        GameFeatureData->GetLootPackageDataForPlaylist(PlaylistContextTags, GetGameFeatureLootPackageData());
    }

    if (GetGameFeatureLootTierData().Num() + GetGameFeatureLootPackageData().Num() == OldNum)
        return;

    for (auto& LootTierData : GetGameFeatureLootTierData())
        LootTierData.LoadSynchronous();

    for (auto& LootPackageData : GetGameFeatureLootPackageData())
        LootPackageData.LoadSynchronous();

    if (auto OnPlaylistLootTablesAppliedDelegate = GetOnPlaylistLootTablesAppliedDelegate())
        OnPlaylistLootTablesAppliedDelegate->Broadcast();
}

TArray<TSoftObjectPtr<UDataTable>>& AFortGameModeAthena::GetGameFeatureLootTierData()
{
    static auto GameFeatureLootTierData = StaticClass()->FindPropertyByName(FName(TEXT("GameFeatureLootTierData")));

    return *GameFeatureLootTierData->ContainerPtrToValuePtr<TArray<TSoftObjectPtr<UDataTable>>>(this);
}

TArray<TSoftObjectPtr<UDataTable>>& AFortGameModeAthena::GetGameFeatureLootPackageData()
{
    static auto GameFeatureLootPackageData = StaticClass()->FindPropertyByName(FName(TEXT("GameFeatureLootPackageData")));

    return *GameFeatureLootPackageData->ContainerPtrToValuePtr<TArray<TSoftObjectPtr<UDataTable>>>(this);
}

FSimpleMulticastDelegate* AFortGameModeAthena::GetOnPlaylistLootTablesAppliedDelegate()
{
    static auto GameFeaturesStreamingRangedWeaponData = StaticClass()->FindPropertyByName(FName(TEXT("GameFeaturesStreamingRangedWeaponData")));
    static auto OnPlaylistLootTablesAppliedDelegate = GameFeaturesStreamingRangedWeaponData && GameFeaturesStreamingRangedWeaponData->GetOffset_ForInternal() + 0x38 <= StaticClass()->GetPropertiesSize() ? GameFeaturesStreamingRangedWeaponData->GetOffset_ForInternal() + 0x20 : 0;

    return OnPlaylistLootTablesAppliedDelegate ? (FSimpleMulticastDelegate*)((uint8*)this + OnPlaylistLootTablesAppliedDelegate) : nullptr;
}

TArray<FFortCustomRepNodeClassMapping>* AFortGameModeAthena::GetGlobalRepGraphNodeClassesToAdd()
{
    static auto GlobalRepGraphNodeClassesToAdd = StaticClass()->FindPropertyByName(FName(TEXT("GlobalRepGraphNodeClassesToAdd")));

    return GlobalRepGraphNodeClassesToAdd ? GlobalRepGraphNodeClassesToAdd->ContainerPtrToValuePtr<TArray<FFortCustomRepNodeClassMapping>>(this) : nullptr;
}
