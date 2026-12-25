#include "pch.h"
#include "Athena/AI/AthenaAISpawner.h"
#include "FortAthenaLivingWorldManager.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "GameplayTagContainer.h"
#include "Scanner.h"
#include "Detour.h"

struct _Script_FortniteGame_eventOnPawnSpawnedDynamicEvent_Parms
{
    APawn* Pawn;
    int32 RequestID;
};

void FOnPawnSpawnedDynamicEvent::ProcessMulticastDelegate(void* Parameters) const
{
    DETOUR(FOnPawnSpawnedDynamicEvent, ProcessMulticastDelegate, Anchor::Hook()
        .If(UFortAthenaLivingWorldManager::GetEventInstancesOffset() > 0)
        .String(TEXT("UAthenaAISpawner::ProcessPendingSpawnRequests error occured during the actor spawning. Outer of the request is %s."))
        .Start()
        .Find("call [rax+0x50]; lea rcx, [*+0x38]")
        .Find("call 0x*")
        .Optional()
        .AtCall());

    auto Parms = (_Script_FortniteGame_eventOnPawnSpawnedDynamicEvent_Parms*)Parameters;
    auto World = Parms->Pawn ? Parms->Pawn->GetWorld() : nullptr;
    auto GameState = World ? World->GetGameState() : nullptr;

    if (auto LivingWorldManager = GameState ? (UFortAthenaLivingWorldManager*)GameState->FindComponentByClass(UFortAthenaLivingWorldManager::StaticClass()) : nullptr)
        LivingWorldManager->OnActorSpawned(Parms->Pawn, Parms->RequestID);

    Original(Parameters);
}

int32 UAthenaAISpawner::RequestSpawn(UFortAthenaAISpawnerDataComponentList* AISpawnerComponentList, const FTransform& SpawnTransform, const TDelegate<void(AActor*, int32)>& SpawnedCallback)
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.AthenaAISpawner:RequestSpawn")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.AthenaAISpawner:RequestSpawn"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.AthenaAISpawner:RequestSpawn")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.AthenaAISpawner:RequestSpawn"))
        .Find("setnz *; add r*, r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaAISpawner:RequestSpawn"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("mov eax, [rsp+0x*]; mov rdx, [rsp+0x*]; mov [rsp+0x20], eax")
        .Get();

    if (bInlined)
    {
        static auto RequestSpawnWithCallback = Anchor::Function<int32 (*)(UAthenaAISpawner*, UFortAthenaAISpawnerDataComponentList*, const TGameValue<FTransform>*, const TDelegate<void(AActor*, int32)>*, void*, bool, int32, bool)>(TEXT("UAthenaAISpawner::RequestSpawn spawned callback"))
            .Exec(TEXT("/Script/FortniteGame.AthenaAISpawner:RequestSpawn"))
            .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
            .Find("mov eax, [rsp+0x*]; mov rdx, [rsp+0x*]; mov [rsp+0x20], eax")
            .Find("call 0x*")
            .Target()
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.AthenaAISpawner:RequestSpawn"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.AthenaAISpawner:RequestSpawn"))
            .Find("setnz *; add r*, r*")
            .Find("call 0x*")
            .Target()
            .Get();

        if (!AISpawnerComponentList)
            return -1;

        const TGameValue<FTransform> GameSpawnTransform(SpawnTransform);

        return RequestSpawnWithCallback(this, AISpawnerComponentList, &GameSpawnTransform, &SpawnedCallback, nullptr, false, INDEX_NONE, false);
    }

    static auto RequestSpawn = Anchor::Function<int32 (*)(UAthenaAISpawner*, UFortAthenaAISpawnerDataComponentList*, const TGameValue<FTransform>&)>(TEXT("UAthenaAISpawner::RequestSpawn"))
        .Native(TEXT("/Script/FortniteGame.AthenaAISpawner:RequestSpawn"))
        .Get();

    return RequestSpawn(this, AISpawnerComponentList, SpawnTransform);
}

int32 UAthenaAISpawner::RequestSpawn(UClass* ActorClass, const FTransform& SpawnTransform, const TDelegate<void(AActor*, int32)>& SpawnedCallback)
{
    static auto RequestSpawn = Anchor::Function<int32 (*)(UAthenaAISpawner*, UClass*, const TGameValue<FTransform>*, const TDelegate<void(AActor*, int32)>*, const FGameplayTag*, const void*, bool)>(TEXT("UAthenaAISpawner::RequestSpawn actor class"))
        .String(TEXT("Added async actor(class=%s) spawn request(ID=%d) at %s."))
        .Start()
        .Get();

    const TGameValue<FTransform> GameSpawnTransform(SpawnTransform);
    const FGameplayTag SpawningTag;

    return RequestSpawn(this, ActorClass, &GameSpawnTransform, &SpawnedCallback, &SpawningTag, nullptr, false);
}
