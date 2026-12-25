#include "pch.h"
#include "FortGameStateComponent_BlastBerryManager.h"
#include "Athena/FortPlayerStateAthena.h"
#include "Containers/Set.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/GameStateBase.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortGameStateComponent_BlastBerryManager::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/BlastBerryRuntime.FortGameStateComponent_BlastBerryManager"));

    return Class;
}

UFortGameStateComponent_BlastBerryManager* UFortGameStateComponent_BlastBerryManager::Get(const UObject* WorldContextObject)
{
    auto World = WorldContextObject && StaticClass() ? WorldContextObject->GetWorld() : nullptr;
    auto GameState = World ? (AActor*)World->GetGameState() : nullptr;

    return GameState ? (UFortGameStateComponent_BlastBerryManager*)GameState->FindComponentByClass(StaticClass()) : nullptr;
}

void UFortGameStateComponent_BlastBerryManager::HandleTeamRemovedFromGame(uint8 TeamId)
{
    static auto bInlinedInModifyTeamLives = Anchor::Exists()
        .String(TEXT("[%s] Team Removed from Game: TeamId=%d"))
        .Start()
        .FieldHas("mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("TeamLives"))))
        .Get();

    if (bInlinedInModifyTeamLives)
    {
        static auto RespawnPendingPlayerStates = StaticClass()->FindPropertyByName(FName(TEXT("RespawnPendingPlayerStates")));

        AActor* Owner = GetOwner();

        if (!Owner || !Owner->HasAuthority() || !RespawnPendingPlayerStates)
            return;

        auto& PendingPlayerStates = *RespawnPendingPlayerStates->ContainerPtrToValuePtr<TArray<AFortPlayerStateAthena*>>(this);

        for (int32 Index = PendingPlayerStates.Num() - 1; Index >= 0; Index--)
        {
            if (PendingPlayerStates[Index] && PendingPlayerStates[Index]->GetTeamIndex() == TeamId)
                PendingPlayerStates.RemoveAt(Index);
        }

        static auto TimerHandleSize = ((UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.TimerHandle")))->GetPropertiesSize();
        static auto Layout = FScriptSet::GetScriptLayout(sizeof(AFortPlayerStateAthena*) + TimerHandleSize, alignof(AFortPlayerStateAthena*));

        for (auto TimersMapName : { TEXT("ActiveViewTargetValidationTimersMap"), TEXT("RespawnTimeLimitTimersMap") })
        {
            auto TimersMap = StaticClass()->FindPropertyByName(FName(TimersMapName));
            auto Timers = TimersMap ? TimersMap->ContainerPtrToValuePtr<FScriptSet>(this) : nullptr;

            for (int32 Index = 0; Timers && Index < Timers->GetMaxIndex(); Index++)
            {
                auto Pair = Timers->IsValidIndex(Index) ? Timers->GetData(Index, Layout) : nullptr;
                auto PlayerState = Pair ? *(AFortPlayerStateAthena**)Pair : nullptr;

                if (PlayerState && PlayerState->GetTeamIndex() == TeamId)
                    UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(this, *(FTimerHandle*)(Pair + sizeof(PlayerState)));
            }
        }

        return;
    }

    static auto HandleTeamRemovedFromGame = Anchor::Function<void (*)(UFortGameStateComponent_BlastBerryManager*, uint8)>(TEXT("UFortGameStateComponent_BlastBerryManager::HandleTeamRemovedFromGame"))
        .String("UFortGameStateComponent_BlastBerryManager::HandleTeamRemovedFromGame")
        .Start()
        .Or()
        .String(TEXT("[%s] Team Removed from Game: TeamId=%d"))
        .Start()
        .Get();

    HandleTeamRemovedFromGame(this, TeamId);
}

float UFortGameStateComponent_BlastBerryManager::GetServerTimeForRespawnsDisabled() const
{
    static auto ServerTimeForRespawnsDisabled = GetClass()->FindPropertyByName(FName(TEXT("ServerTimeForRespawnsDisabled")));

    return ServerTimeForRespawnsDisabled ? *ServerTimeForRespawnsDisabled->ContainerPtrToValuePtr<float>(this) : 0.0f;
}
