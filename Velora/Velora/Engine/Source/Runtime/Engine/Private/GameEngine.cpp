#include "pch.h"
#include "Engine/GameEngine.h"
#include "Pawns/FortPawn.h"
#include "Weapons/FortWeaponModItemDefinition.h"
#include "Engine/GameInstance.h"
#include "BaseServiceMcp.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerState.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Templates/Casts.h"
#include "Player/FortPlayerController.h"
#include "Player/FortPlayerStateZone.h"
#include "Athena/FortGameModeAthena.h"
#include "Athena/FortGameStateAthena.h"
#include "Athena/GameStateComponents/FortGameStateComponent_BattleRoyaleGamePhaseLogic.h"
#include "Athena/FortAthenaMapInfo.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/FortSafeZoneIndicator.h"
#include "Athena/FortServerBotManagerAthena.h"
#include "Items/FortInventory.h"
#include "Items/FortResourceItemDefinition.h"
#include "Items/FortWorldItem.h"
#include "Pawns/FortPlayerPawn.h"
#include "Weapons/FortWeapon.h"
#include "FortGameData.h"
#include "FortKismetLibrary.h"
#include "GameplayEffectTypes.h"
#include "Athena/Abilities/FortGameplayAbilityAthena_PeriodicItemGrant.h"
#include "Athena/ControllerComponents/FortControllerComponent_TransientQuests.h"
#include "Components/FortControllerComponent_RechargeWeapons.h"
#include "Building/BGAConsumableSpawner.h"
#include "EnvironmentQuery/EnvQueryInstanceBlueprintWrapper.h"
#include "Building/BuildingGameplayActorTransientQuest.h"
#include "Building/BuildingItemCollectorActor.h"
#include "Building/BuildingGameplayActorSpawnMachine.h"
#include "Building/BuildingGameplayActorSentry.h"
#include "FortAthenaLivingWorldManager.h"
#include "AbandonedCampsiteManager.h"
#include "FriendChestNative.h"
#include "Conversation/FortConversationTaskNode_SupplyDrop.h"
#include "Online/FortGameSession.h"
#include "Engine/NetDriver.h"
#include "Misc/OutputDeviceRedirector.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "ContentStreaming.h"
#include "HAL/IConsoleManager.h"
#include "Interfaces/IAnalyticsProvider.h"
#include "Misc/Guid.h"
#include "HAL/PlatformProperties.h"
#include "Misc/EngineVersion.h"
#include "FortGameFeaturePluginManager.h"
#include "FortGameInstance.h"
#include "FortLoadingScreenManager.h"
#include "Analytics/FortAnalytics.h"
#include "CoreGlobals.h"
#include "Config.h"
#include "GUI.h"
#include "Scanner.h"
#include "Detour.h"

UGameInstance* UGameEngine::GetGameInstance() const
{
    static auto GameInstance = GetClass()->FindPropertyByName(FName(TEXT("GameInstance")));

    return *GameInstance->ContainerPtrToValuePtr<UGameInstance*>(this);
}

void UGameEngine::Tick(float DeltaSeconds, bool bIdleMode)
{
    DETOUR(UGameEngine, Tick, Anchor::Hook()
        .String(TEXT("Slow GT frame detected (GT frame %u, delta time %f s)"))
        .Start()
        .Or()
        .String(TEXT("Slow GT frame detected (GT frame %llu, delta time %f s)"))
        .Start()
        .Inline());

    const TCHAR* State = TEXT("Loading");

    if (!GIsServer && Config::bGUI && !FGUI::bStartServer)
    {
        State = TEXT("Not Started");
    }
    else if (auto GameFeaturePluginManager = GIsServer ? nullptr : UFortGameFeaturePluginManager::Get(); GameFeaturePluginManager && !GameFeaturePluginManager->LoadDeferredBuiltInGameFeaturePlugins())
    {
        State = TEXT("Loading Plugins");
    }
    else if (!GIsServer)
    {
        auto GameInstance = GetGameInstance();

        GIsClient = false;
        GIsServer = true;

        extern bool& GIsAllowingParticles;
        GIsAllowingParticles = false;

        if (auto DisableGameplayCues = IConsoleManager::Get().FindConsoleVariable(TEXT("AbilitySystem.DisableGameplayCues")))
            DisableGameplayCues->Set(TEXT("1"), ECVF_SetByCode);

        if (auto AllowEncryption = IConsoleManager::Get().FindConsoleVariable(TEXT("net.AllowEncryption")))
            AllowEncryption->Set(TEXT("1"), ECVF_SetByCode);

        IStreamingManager::Get().RemoveStreamingViews(RemoveStreamingViews_All);
        IStreamingManager::Get().Tick(0.0f);

        if (auto WorldContext = GameInstance->GetWorldContext())
            WorldContext->SetRunAsDedicated(true);

        auto FortGameInstance = static_cast<UFortGameInstance*>(GameInstance);

        if (auto LoadingScreenManager = FortGameInstance->GetLoadingScreenManager(); LoadingScreenManager && LoadingScreenManager->IsValid())
        {
            (*LoadingScreenManager)->HideLoadingScreen();
            *LoadingScreenManager = TSharedPtr<FFortLoadingScreenManager, ESPMode::ThreadSafe>();
        }

        if (auto ServerAnalyticsProvider = FortGameInstance->GetServerAnalyticsProvider())
        {
            *ServerAnalyticsProvider = UFortAnalytics::CreateAnalyticsProvider(FString(), FString(), FString(FPlatformProperties::IniPlatformName()), EAnalyticsProviderType::ServerGameInstance, FString());
            (*ServerAnalyticsProvider)->StartSession();
        }

        if (auto ServerEsportsAnalyticsProvider = FortGameInstance->GetServerEsportsAnalyticsProvider())
        {
            *ServerEsportsAnalyticsProvider = UFortAnalytics::CreateAnalyticsProvider(FString(), FString(), FString(FPlatformProperties::IniPlatformName()), EAnalyticsProviderType::EsportsServerGameInstance, FString());

            auto SessionGuid = FGuid::NewGuid();
            TCHAR SessionID[39];
            swprintf_s(SessionID, TEXT("{%08X-%04X-%04X-%04X-%04X%08X}"), SessionGuid.A, SessionGuid.B >> 16, SessionGuid.B & 0xFFFF, SessionGuid.C >> 16, SessionGuid.C & 0xFFFF, SessionGuid.D);

            (*ServerEsportsAnalyticsProvider)->SetSessionID(FString(SessionID));
        }

        static auto bCloseOnPlayAttempt = Anchor::Optional<bool*>(TEXT("AntiCheatVars::bCloseOnPlayAttempt"))
            .String(TEXT("PollingVHK"))
            .Start()
            .Find("mov byte ptr [0x*], 0x1")
            .Target()
            .Get();

        if (bCloseOnPlayAttempt)
            *bCloseOnPlayAttempt = false;

        if (auto LocalPlayer = GameInstance->GetFirstGamePlayer())
        {
            auto PlayerController = LocalPlayer->GetPlayerController();

            if (auto PlayerState = PlayerController ? PlayerController->GetPlayerState() : nullptr)
                FBaseServiceMcp::CacheHostEOSAuth(PlayerState->GetUniqueId());

            if (PlayerController && !DETOUR_ORIGINAL(UWorld, BeginTearingDown))
            {
                if (auto Pawn = PlayerController->GetPawn())
                    Pawn->Destroy(true);

                PlayerController->Destroy(true);
            }
            else if (PlayerController)
            {
                FrontendPlayer = LocalPlayer;
            }

            LocalPlayer->AddToRoot();
            GameInstance->GetLocalPlayers().RemoveSingle(LocalPlayer);
        }

        AFortGameSession::OpenMatchLevel(GameInstance);
    }
    else if (auto World = GetGameInstance()->GetWorld())
    {
        static AFortGameModeAthena* AssignedGameMode = nullptr;

        auto GameMode = Cast<AFortGameModeAthena>(World->GetAuthGameMode());

        if (GameMode && GameMode != AssignedGameMode && GameMode->GetMatchState() == MatchState::WaitingToStart)
        {
            if (!World->GetNetDriver())
            {
                FURL URL{};
                World->Listen(URL);
            }

            if (!World->GetServerStreamingLevelsVisibility())
                World->SetServerStreamingLevelsVisibility(AServerStreamingLevelsVisibility::SpawnServerActor(World));

            TCHAR WarmupRequiredPlayerCount[16];
            swprintf_s(WarmupRequiredPlayerCount, TEXT("%d"), Config::WarmupRequiredPlayerCount);

            TMap<FString, FString> MatchOptions;
            MatchOptions.Add(TEXT("match.option.warmupRequiredPlayerCount"), WarmupRequiredPlayerCount);

            GameMode->OnGivenMatchAssignment(MatchOptions);
            GameMode->GetWarmupRequiredPlayerCount() = Config::WarmupRequiredPlayerCount;
            AssignedGameMode = GameMode;
        }

        if (!DETOUR_ORIGINAL(UEnvQueryInstanceBlueprintWrapper, OnQueryFinished))
            ABGAConsumableSpawner::TickPendingSpawns();

        if (!DETOUR_ORIGINAL(ABuildingItemCollectorActor, GrantOutput))
            ABuildingItemCollectorActor::TickPendingOutputs();

        ABuildingGameplayActorSpawnMachine::TickPendingResurrections();

        if (!FTimerManager::CanSetTimers())
        {
            ABuildingGameplayActorSentry::TickPendingAggros();
            UFortGameplayAbilityAthena_PeriodicItemGrant::TickItemAwardTimers();
            UFortServerBotManagerAthena::TickBotBrainActivationTimers();
            UFortConversationTaskNode_SupplyDrop::TickPendingSupplyDrops();
            ABuildingGameplayActorTransientQuest::TickInteractionTextUpdates();
            AFriendChestNative::TickActivationTimers();
        }

        UFortControllerComponent_TransientQuests::TickPlayerBountyThreatLevelUpdates();
        AAbandonedCampsiteManager::TickDeferredCampsiteSpawns();

        if (!DETOUR_ORIGINAL(AFortPlayerStateZone, BeginPlay))
            AFortPlayerStateZone::TickSimulatedAttributes(World);

        if (!DETOUR_ORIGINAL(UFortControllerComponent_RechargeWeapons, TickComponent))
            UFortControllerComponent_RechargeWeapons::TickRechargingWeapons(World, DeltaSeconds);

        if ((UFortAthenaLivingWorldManager::GetEventInstancesOffset() > 0 || UFortAthenaLivingWorldManager::HasEventRuntimes()) && World->GetGameState())
        {
            auto LivingWorldManager = (UFortAthenaLivingWorldManager*)World->GetGameState()->FindComponentByClass(UFortAthenaLivingWorldManager::StaticClass());

            if (LivingWorldManager && !LivingWorldManager->GetPrimaryComponentTick().GetbCanEverTick())
                LivingWorldManager->TickComponent(DeltaSeconds, LEVELTICK_All, nullptr);
        }

        if (auto GameStateBase = World->GetGameState())
        {
            for (auto PlayerState : GameStateBase->GetPlayerArray())
            {
                if (auto PlayerController = PlayerState ? Cast<AFortPlayerController>(PlayerState->GetOwner()) : nullptr)
                {
                    PlayerController->SetInfiniteAmmo(Config::bInfiniteAmmo);
                    PlayerController->SetBuildFree(Config::bInfiniteMaterials);
                }
            }
        }

        if (auto GameState = Cast<AFortGameStateAthena>(World->GetGameState()))
        {
            static auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass();

            auto GamePhaseLogicComponent = GamePhaseLogic && GameMode ? UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(GameState) : nullptr;

            if (GamePhaseLogicComponent)
            {
                if (!DETOUR_ORIGINAL(UFortGameStateComponent_BattleRoyaleGamePhaseLogic, TickComponent))
                    GamePhaseLogicComponent->TickComponent(DeltaSeconds, LEVELTICK_All, nullptr);

                if (FGUI::bStartBus && GamePhaseLogicComponent->GetGamePhase() == EAthenaGamePhase::Warmup)
                    GamePhaseLogicComponent->StartAircraftPhase(false);
            }

            if (FGUI::bStartBus && GameMode && !GamePhaseLogic && GameState->GetGamePhase() == EAthenaGamePhase::Warmup)
                GameMode->StartAircraftPhase(false);

            FGUI::bStartBus = false;

            if (GameMode && GameMode->GetSafeZoneIndicator())
            {
                if (Config::bPauseSafeZone != GameMode->IsSafeZonePaused())
                    GameMode->SetSafeZonePaused(Config::bPauseSafeZone);

                if (FGUI::bStartShrinkSafeZone)
                    GameMode->StartShrinkSafeZone();

                if (FGUI::bSkipShrinkSafeZone)
                    GameMode->SkipShrinkSafeZone();
            }

            FGUI::bStartShrinkSafeZone = false;
            FGUI::bSkipShrinkSafeZone = false;

            auto MapInfo = Config::bLategame && GameMode && (!GamePhaseLogic || GamePhaseLogicComponent) && GameMode->GetSafeZoneLocations().Num() > 5 ? GameState->GetMapInfo() : nullptr;
            auto SafeZoneRadius = MapInfo ? MapInfo->GetSafeZoneRadius() : nullptr;
            static auto BusLocked = (EAthenaGamePhaseStep)StaticEnum<EAthenaGamePhaseStep>()->GetValueByName(FName(TEXT("EAthenaGamePhaseStep::BusLocked")));

            if (SafeZoneRadius && (GamePhaseLogicComponent ? GamePhaseLogicComponent->GetGamePhase() : GameState->GetGamePhase()) == EAthenaGamePhase::Aircraft && GameState->GetGamePhaseStep() >= BusLocked)
            {
                auto Center = TGameLayout<FVector>::Load((uint8*)GameMode->GetSafeZoneLocations().GetData() + 5 * TGameLayout<FVector>::Size());
                auto bAllJumped = true;

                for (auto PlayerState : GameState->GetPlayerArray())
                {
                    auto PlayerController = PlayerState ? Cast<AFortPlayerControllerAthena>(PlayerState->GetOwner()) : nullptr;

                    if (!PlayerController || PlayerController->GetPawn())
                        continue;

                    PlayerController->ServerAttemptAircraftJump(PlayerController->GetControlRotation());

                    if (auto Pawn = PlayerController->GetPawn())
                    {
                        auto Offset = FMath::VRand() * FMath::FRandRange(0.f, SafeZoneRadius->GetValueAtLevel(5.f) * 0.5f);

                        Pawn->TeleportTo(FVector(Center.X + Offset.X, Center.Y + Offset.Y, Pawn->GetActorLocation().Z), Pawn->GetActorRotation(), false, true);

                        auto MyFortPawn = PlayerController->GetMyFortPawn();

                        for (auto ResourceType : { EFortResourceType::Wood, EFortResourceType::Stone, EFortResourceType::Metal })
                        {
                            if (auto ResourceItemDefinition = UFortGameData::Get()->GetResourceItemDefinition(ResourceType))
                            {
                                auto ResourceItem = (UFortWorldItem*)PlayerController->K2_FindExistingItemForDefinition(ResourceItemDefinition, false);

                                UFortKismetLibrary::K2_GiveItemToPlayer(PlayerController, ResourceItemDefinition, ResourceItemDefinition->GetMaxStackSize(MyFortPawn ? MyFortPawn->GetAbilitySystemComponent() : nullptr) - (ResourceItem ? ResourceItem->GetItemEntry().GetCount() : 0));
                            }
                        }
                    }
                    else
                    {
                        bAllJumped = false;
                    }
                }

                if (bAllJumped)
                {
                    GameState->SetSafeZonesStartTime(GameState->GetServerWorldTimeSeconds());

                    if (GamePhaseLogicComponent)
                        GamePhaseLogicComponent->StartSafeZonesPhase(false);
                    else
                        GameMode->StartSafeZonesPhase(false);
                }
            }

            auto SafeZoneIndicator = SafeZoneRadius && (GamePhaseLogicComponent ? GamePhaseLogicComponent->GetGamePhase() : GameState->GetGamePhase()) == EAthenaGamePhase::SafeZones ? GameMode->GetSafeZoneIndicator() : nullptr;
            static auto SafeZonePhase = AFortGameModeAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZonePhase")));

            if (SafeZoneIndicator && (DETOUR_ORIGINAL(AFortGameModeAthena, StartNewSafeZonePhase) || !SafeZonePhase) && GameMode->GetSafeZonePhase() < 5)
            {
                SafeZoneIndicator->SetNextCenter(TGameLayout<FVector>::Load((uint8*)GameMode->GetSafeZoneLocations().GetData() + 4 * TGameLayout<FVector>::Size()));
                SafeZoneIndicator->SetRadius(SafeZoneRadius->GetValueAtLevel(4.f));
                GameMode->SetSafeZonePhase(4);
                GameMode->StartNewSafeZonePhase(-1);
            }

            switch (GameState->GetGamePhase())
            {
            case EAthenaGamePhase::Aircraft:
            case EAthenaGamePhase::SafeZones:
                State = TEXT("Match Started");

                if (Config::bRestartAfterMatch && GameMode == AssignedGameMode && !GameState->GetPlayerArray().Num() && GameMode->GetFortGameSession())
                {
                    AssignedGameMode = nullptr;
                    GameMode->GetFortGameSession()->Restart();
                }

                break;
            case EAthenaGamePhase::EndGame:
                State = TEXT("Match Ended");
                AssignedGameMode = nullptr;
                break;
            default:
                State = TEXT("Joinable");
                break;
            }
        }
    }

    static const FString Build = []
    {
        auto& Version = FEngineVersion::Current();
        auto Branch = Version.GetBranch();
        auto Release = wcsstr(*Branch, TEXT("Release-"));

        TCHAR Label[64];

        if (Release && iswdigit(Release[8]))
            swprintf_s(Label, TEXT("FN %s, UE %hu.%hu"), Release + 8, Version.GetMajor(), Version.GetMinor());
        else
            swprintf_s(Label, TEXT("CL %u, UE %hu.%hu"), Version.GetChangelist(), Version.GetMajor(), Version.GetMinor());

        return FString(Label);
    }();

    static const TCHAR* LastState = nullptr;

    if (State != LastState)
    {
        TCHAR Title[128];
        swprintf_s(Title, TEXT("Velora (%s): %s"), *Build, State);
        SetConsoleTitleW(Title);
        FGUI::SetTitle(Title);

        LastState = State;
    }

    if (!DETOUR_ORIGINAL(AFortPawn, UnequipCurrentWeapon))
        AFortWeapon::FlushPendingUnequipRemovals();

    Original(DeltaSeconds, bIdleMode);
}
