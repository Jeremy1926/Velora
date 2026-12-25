#include "pch.h"
#include "GameFramework/GameModeBase.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "Scanner.h"

UClass* AGameModeBase::GetDefaultPawnClassForController(AController* InController)
{
    static auto GetDefaultPawnClassForController = Anchor::Function<UClass* (*)(AGameModeBase*, AController*)>(TEXT("AGameModeBase::GetDefaultPawnClassForController"))
        .String(TEXT("SpawnDefaultPawnFor: Failed due to no start spot"))
        .Is("call 0x*")
        .Find("mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("SpawnDefaultPawnFor: Failed due to no start spot"))
        .Call()
        .Or()
        .String(TEXT("FortGameModeAthena:%hs: Failed due to no start spot."))
        .Call()
        .Or()
        .String(TEXT("[%s] FortGameModeAthena:: Failed due to no start spot."))
        .Find("mov rcx, r*; mov rdx, r*; call 0x*; test rax, rax; jnz 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] FortGameModeAthena:: Failed due to no start spot."))
        .Find("mov rdx, r*; mov rcx, r*; call 0x*; test rax, rax; jnz 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] FortGameModeAthena:: Failed due to no start spot."))
        .Start()
        .Find("mov rcx, r*; call 0x*; test rax, rax; jz 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] FortGameModeAthena:: Failed due to no start spot."))
        .Start()
        .Find("mov rcx, r*; mov rdx, r*; call 0x*; test rax, rax; jz 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] FortGameModeAthena:: Failed due to no start spot."))
        .Call()
        .Get();

    return GetDefaultPawnClassForController(this, InController);
}

APawn* AGameModeBase::SpawnDefaultPawnFor_Implementation(AController* NewPlayer, AActor* StartSpot)
{
    static auto SpawnDefaultPawnFor = Anchor::VirtualFunction<APawn* (*)(AGameModeBase*, AController*, AActor*)>(TEXT("AGameModeBase::SpawnDefaultPawnFor_Implementation"))
        .String(TEXT("SpawnDefaultPawnFor: Failed due to no world"))
        .Start()
        .Log(TEXT("AFortGameModeAthena::SpawnDefaultPawnFor_Implementation"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"))
        .Or()
        .String(TEXT("FortGameModeAthena:%hs: Failed due to no start spot."))
        .Start()
        .Log(TEXT("AFortGameModeAthena::SpawnDefaultPawnFor_Implementation"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"))
        .Or()
        .String(TEXT("[%s] FortGameModeAthena:: Failed due to no start spot."))
        .Start()
        .Log(TEXT("AFortGameModeAthena::SpawnDefaultPawnFor_Implementation"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortGameModeAthena"))
        .Get(TEXT("/Script/Engine.Default__GameModeBase"));

    return SpawnDefaultPawnFor(this, NewPlayer, StartSpot);
}

void AGameModeBase::RestartPlayer(AController* NewPlayer)
{
    static auto RestartPlayer = Anchor::VirtualFunction<void (*)(AGameModeBase*, AController*)>(TEXT("AGameModeBase::RestartPlayer"))
        .Exec(TEXT("/Script/Engine.GameModeBase:RestartPlayer"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.GameModeBase:RestartPlayer"))
        .Find("setnz *; add r*, r*; mov [*+0x20], r*")
        .Find("call [rax+0x*]")
        .Get();

    RestartPlayer(this, NewPlayer);
}

AGameStateBase* AGameModeBase::GetGameState() const
{
    static auto GameState = GetClass()->FindPropertyByName(FName(TEXT("GameState")));

    return *GameState->ContainerPtrToValuePtr<AGameStateBase*>(this);
}

FString& AGameModeBase::GetOptionsString()
{
    static auto OptionsString = GetClass()->FindPropertyByName(FName(TEXT("OptionsString")));

    return *OptionsString->ContainerPtrToValuePtr<FString>(this);
}
