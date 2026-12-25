#include "pch.h"
#include "FortAthenaLivingWorldPlayerTracker.h"
#include "FortAthenaLivingWorldConfigData.h"
#include "AI/FortAthenaAIBotController.h"
#include "Athena/FortGameModeAthena.h"
#include "Athena/FortGameStateAthena.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Engine/World.h"
#include "Pawns/FortPlayerPawn.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

void (*FFortAthenaLivingWorldPlayerTracker::GetCreateCommonInternal())(TBVTree<FSimpleBVTreeElement>*)
{
    static auto CreateCommonInternal = Anchor::Function<void (*)(TBVTree<FSimpleBVTreeElement>*)>(TEXT("TBVTree<FSimpleBVTreeElement>::CreateCommonInternal"))
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldDensityGridIDSelector")) != nullptr)
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"))
        .Start()
        .Find("lea r*, [rbx+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jnz 0x*; mov rcx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rbx; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldDensityGridIDSelector")) != nullptr)
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"))
        .Start()
        .Find("lea r*, [rbx+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rbp, [rsp+0x*]; mov rcx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rbx; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldDensityGridIDSelector")) != nullptr)
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"))
        .Start()
        .Find("mov [rsp+0x20], r10; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jnz 0x*; mov rcx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rsi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"))
        .Start()
        .Find("lea rdx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r1*; call 0x*; cmp qword ptr [r1*], 0x0")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"))
        .Start()
        .Find("lea rdx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [rsp+0x*]; call 0x*; mov rcx, r13")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"))
        .Start()
        .Find("lea rdx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [rbp-0x*]; call 0x*; mov rcx, r15")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"), "lea rsi, [0x*]; cmp [0x*], bpl")
        .Start()
        .Find("lea rdx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [rbp-0x*]; call 0x*; mov rcx, r1*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"))
        .Start()
        .Find("lea rdx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [rsp+0x*]; call 0x*; mov rcx, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"), "lea rsi, [0x*]")
        .Start()
        .Find("lea r8, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [rbp-0x*]; call 0x*; mov rcx, r1*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortAI_UpdateSpatialLookups"), "lea rsi, [0x*]")
        .Start()
        .Find("lea r8, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, [rbp-0x*]; call 0x*; mov rbx, [rsp+0x*]; mov rcx, r1*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Get();

    return CreateCommonInternal;
}

template<>
void TBVTree<FSimpleBVTreeElement>::RecreateTree(const TArray<FSimpleBVTreeElement>& InElements)
{
    Nodes.Reset();
    NodeBoundingBoxes.Reset();

    if (UE::LWC::IsEnabled())
    {
        auto& GameElements = (TArray<TSimpleBVTreeElement<FVector3d>>&)Elements;
        GameElements.Reset();

        for (auto& Element : InElements)
            GameElements.Add({ Element.Index, FVector3d(Element.Location) });
    }
    else
    {
        Elements = InElements;
    }

    FFortAthenaLivingWorldPlayerTracker::GetCreateCommonInternal()(this);
}

UScriptStruct* FFortAthenaLivingWorldPlayerTracker::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPlayerTracker"));

    return Struct;
}

bool FFortAthenaLivingWorldPlayerTracker::HasEventRuntimeAnchors()
{
    static auto bHasProperties = StaticStruct() && StaticStruct()->FindPropertyByName(FName(TEXT("TrackedBotControllers"))) && (StaticStruct()->FindPropertyByName(FName(TEXT("TrackedPlayerPawns"))) || StaticStruct()->FindPropertyByName(FName(TEXT("TrackedPawns")))) && StaticStruct()->FindPropertyByName(FName(TEXT("TrackedPlayerControllers")));

    return bHasProperties && (const void*)GetCreateCommonInternal() != (const void*)&Anchor::Private::NullFunction;
}

TSet<const AFortAthenaAIBotController*>& FFortAthenaLivingWorldPlayerTracker::GetTrackedBotControllers()
{
    static auto TrackedBotControllers = StaticStruct()->FindPropertyByName(FName(TEXT("TrackedBotControllers")));

    return *TrackedBotControllers->ContainerPtrToValuePtr<TSet<const AFortAthenaAIBotController*>>(this);
}

TArray<const AFortPlayerPawn*>& FFortAthenaLivingWorldPlayerTracker::GetTrackedPlayerPawns()
{
    static auto TrackedPlayerPawns = StaticStruct()->FindPropertyByName(FName(TEXT("TrackedPlayerPawns"))) ? StaticStruct()->FindPropertyByName(FName(TEXT("TrackedPlayerPawns"))) : StaticStruct()->FindPropertyByName(FName(TEXT("TrackedPawns")));

    return *TrackedPlayerPawns->ContainerPtrToValuePtr<TArray<const AFortPlayerPawn*>>(this);
}

TArray<const AController*>& FFortAthenaLivingWorldPlayerTracker::GetTrackedPlayerControllers()
{
    static auto TrackedPlayerControllers = StaticStruct()->FindPropertyByName(FName(TEXT("TrackedPlayerControllers")));

    return *TrackedPlayerControllers->ContainerPtrToValuePtr<TArray<const AController*>>(this);
}

TBVTree<FSimpleBVTreeElement>& FFortAthenaLivingWorldPlayerTracker::GetTrackedPlayerBVTree()
{
    static auto Listeners = StaticStruct()->FindPropertyByName(FName(TEXT("Listeners")));

    if (Listeners)
        return *(TBVTree<FSimpleBVTreeElement>*)(Listeners->ContainerPtrToValuePtr<TArray<FWeakObjectPtr>>(this) + 1);

    return *(TBVTree<FSimpleBVTreeElement>*)(&GetTrackedPlayerControllers() + 1);
}

int32& FFortAthenaLivingWorldPlayerTracker::GetMinNumberOfPlayers()
{
    return *(int32*)(&GetTrackedPlayerBVTree() + 1);
}

float& FFortAthenaLivingWorldPlayerTracker::GetTimeSinceLastRefresh()
{
    static auto TrackDeadPlayers = UFortAthenaLivingWorldConfigData::StaticClass()->FindPropertyByName(FName(TEXT("TrackDeadPlayers")));

    if (TrackDeadPlayers)
        return *(float*)(&GetMinNumberOfPlayers() + 2);

    return *(float*)(&GetMinNumberOfPlayers() + 1);
}

bool& FFortAthenaLivingWorldPlayerTracker::GetbHasSelectedPlayerBots()
{
    return *(bool*)(&GetTimeSinceLastRefresh() + 1);
}

void FFortAthenaLivingWorldPlayerTracker::UpdateTimeSinceLastRefresh(float DeltaTime)
{
    GetTimeSinceLastRefresh() += DeltaTime;
}

void FFortAthenaLivingWorldPlayerTracker::RefreshTree(UWorld* World, const AFortGameStateAthena* GameState)
{
    static auto BusLocked = (EAthenaGamePhaseStep)StaticEnum<EAthenaGamePhaseStep>()->GetValueByName(FName(TEXT("EAthenaGamePhaseStep::BusLocked")));

    GetTimeSinceLastRefresh() = 0.0f;

    auto& TrackedBotControllers = GetTrackedBotControllers();
    auto GameMode = Cast<AFortGameModeAthena>(World->GetAuthGameMode());

    if (!GetbHasSelectedPlayerBots() && GameState->GetGamePhaseStep() >= BusLocked && GameMode)
    {
        const int32 NumAlivePlayers = GameMode->GetAlivePlayers().Num();

        if (NumAlivePlayers < GetMinNumberOfPlayers())
        {
            const int32 NumBotsToTrack = GetMinNumberOfPlayers() - NumAlivePlayers;

            for (auto BotController : GameMode->GetAliveBots())
            {
                if (!BotController)
                    continue;

                TrackedBotControllers.Add(BotController);

                if (TrackedBotControllers.Num() >= NumBotsToTrack)
                    break;
            }

            GetbHasSelectedPlayerBots() = TrackedBotControllers.Num() >= NumBotsToTrack;
        }
        else
        {
            GetbHasSelectedPlayerBots() = true;
        }
    }

    if (!GameMode)
        return;

    auto& TrackedPlayerControllers = GetTrackedPlayerControllers();
    auto& TrackedPlayerPawns = GetTrackedPlayerPawns();
    const int32 NumToTrack = GameMode->GetAlivePlayers().Num() + TrackedBotControllers.Num();
    TArray<FSimpleBVTreeElement> TreeElements;

    TreeElements.Reserve(NumToTrack);
    TrackedPlayerControllers.Empty(NumToTrack);
    TrackedPlayerPawns.Empty(NumToTrack);

    for (auto PlayerController : GameMode->GetAlivePlayers())
    {
        auto PlayerPawn = PlayerController ? PlayerController->GetMyFortPawn() : nullptr;

        if (!PlayerPawn)
            continue;

        TrackedPlayerControllers.Add(PlayerController);
        TrackedPlayerPawns.Add(PlayerPawn);
        TreeElements.Add({ TrackedPlayerControllers.Num() - 1, PlayerPawn->GetActorLocation() });
    }

    for (auto BotController : GameMode->GetAliveBots())
    {
        if (!BotController || !TrackedBotControllers.Num() || !TrackedBotControllers.Contains(BotController))
            continue;

        auto PlayerBotPawn = BotController->GetPlayerBotPawn();

        if (!PlayerBotPawn)
            continue;

        TrackedPlayerControllers.Add(BotController);
        TrackedPlayerPawns.Add(PlayerBotPawn);
        TreeElements.Add({ TrackedPlayerControllers.Num() - 1, PlayerBotPawn->GetActorLocation() });
    }

    GetTrackedPlayerBVTree().RecreateTree(TreeElements);
}

void FFortAthenaLivingWorldPlayerTracker::GetNumberOfPlayerPawnInRange(const FVector& Origin, float MaxRadius, const TArrayView<const float>& SquaredRadii, const TArrayView<int32>& OutNumberOfPlayerInRadius, TArray<FSimpleBVTreeElement>& ScratchPad)
{
    static auto GetNumberOfPlayerPawnInRange = Anchor::Function<void (*)(FFortAthenaLivingWorldPlayerTracker*, const TGameValue<FVector>&, float, const TArrayView<const float>&, const TArrayView<int32>&, TArray<FSimpleBVTreeElement>&)>(TEXT("FFortAthenaLivingWorldPlayerTracker::GetNumberOfPlayerPawnInRange"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:IsEnabled"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/LagerRuntime.Default__FortAthenaLivingWorldVolume"), TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface"))
        .Find("movdqa [*], xmm*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Get();

    if (GetNumberOfPlayerPawnInRange)
    {
        GetNumberOfPlayerPawnInRange(this, Origin, MaxRadius, SquaredRadii, OutNumberOfPlayerInRadius, ScratchPad);
        return;
    }

    for (int32 Index = 0; Index < OutNumberOfPlayerInRadius.Num(); Index++)
        OutNumberOfPlayerInRadius[Index] = 0;

    for (auto PlayerPawn : GetTrackedPlayerPawns())
    {
        if (!PlayerPawn)
            continue;

        const float DistanceSquared = (PlayerPawn->GetActorLocation() - Origin).SizeSquared();

        for (int32 Index = 0; Index < OutNumberOfPlayerInRadius.Num() && Index < SquaredRadii.Num(); Index++)
        {
            if (DistanceSquared <= SquaredRadii[Index])
                OutNumberOfPlayerInRadius[Index]++;
        }
    }
}
