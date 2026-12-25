#include "pch.h"
#include "FortGameState.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* AFortGameState::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGameState"));

    return Class;
}

EFortGameplayState AFortGameState::GetGameplayState() const
{
    static auto GameplayState = GetClass()->FindPropertyByName(FName(TEXT("GameplayState")));

    return *GameplayState->ContainerPtrToValuePtr<EFortGameplayState>(this);
}

UScriptStruct* FPlaylistStreamedLevelData::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.PlaylistStreamedLevelData"));

    return Struct;
}

int32 FPlaylistStreamedLevelData::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

bool FPlaylistStreamedLevelData::GetbIsFinishedStreaming() const
{
    static auto bIsFinishedStreaming = StaticStruct()->FindPropertyByName(FName(TEXT("bIsFinishedStreaming")));

    return *bIsFinishedStreaming->ContainerPtrToValuePtr<bool>(this);
}

const TRuntimeSizedArray<FPlaylistStreamedLevelData>& AFortGameState::GetAdditonalPlaylistLevels() const
{
    static auto AdditonalPlaylistLevels = Anchor::Offset(TEXT("AFortGameState::AdditonalPlaylistLevels"))
        .Native(TEXT("/Script/FortniteGame.FortGameState:OnFinishedShowingAdditionalPlaylistLevel"))
        .Find("movsxd rax, dword ptr [rcx+0x*]; test rax, rax; jle 0x*; mov rcx, [rsi+0x*]; shl rax, 0x4")
        .Find("mov rcx, [rsi+0x*]")
        .Or()
        .String(TEXT("PLAYLIST: Garbage Collection is being left alone by both Hotfix and Playlist: %s, it remains at %f"))
        .Find("lea rcx, [0x*]; call 0x*; mov rdx, rbx; call 0x*")
        .Pattern("4C 63 8B ? ? 00 00 4C 8B 83 ? ? 00 00 44 8A 93 ? 01 00 00 49 C1 E1 04")
        .Find("mov r8, [rbx+0x*]")
        .Or()
        .String(TEXT("PLAYLIST: Garbage Collection is being left alone by both Hotfix and Playlist: %s, it remains at %f"))
        .Call(3)
        .Find("test al, al; jz 0x*; mov rax, [rbx+0x*]; movsxd *, dword ptr [rbx+0x*]")
        .Find("mov rax, [rbx+0x*]")
        .Or()
        .Pattern("63 8B ? ? 00 00 4C 8B 83 ? ? 00 00 ? C1 E1 04 44 8A 93 ? 01 00 00")
        .Find("mov r8, [rbx+0x*]")
        .Or()
        .Pattern("63 8B ? ? 00 00 ? 8B 83 ? ? 00 00 ? 8A 93 ? 01 00 00 ? C1 E1 04")
        .Find("mov r8, [rbx+0x*]")
        .Or()
        .Pattern("63 8B ? ? 00 00 ? C1 E1 04 ? 8B 83 ? ? 00 00 ? 8A 93 ? 01 00 00")
        .Find("mov r8, [rbx+0x*]")
        .Or()
        .Pattern("63 8B ? ? 00 00 ? 8B 83 ? ? 00 00 ? C1 E1 04 ? 8A 93 ? 01 00 00")
        .Find("mov r8, [rbx+0x*]")
        .Or()
        .String(TEXT("PLAYLIST: Garbage Collection is being left alone by both Hotfix and Playlist: %s, it remains at %f"))
        .Call(3)
        .Find("mov *, [rcx+0x*]")
        .Or()
        .String(TEXT("PLAYLIST: Garbage Collection is being left alone by both Hotfix and Playlist: %s, it remains at %f"))
        .Call(3)
        .Find("mov *, [rdi+0x*]")
        .Or()
        .String(TEXT("PLAYLIST: Garbage Collection is being left alone by both Hotfix and Playlist: %s, it remains at %f"))
        .Call(3)
        .Find("mov *, [rbx+0x*]")
        .Or()
        .String(TEXT("PLAYLIST: Failed to locate valid level to be streamed %s"))
        .Start()
        .Find("movsxd r9, dword ptr [r*+0x8]")
        .Last("lea r*, [r*+0x*]")
        .Disp();

    return *(const TRuntimeSizedArray<FPlaylistStreamedLevelData>*)((const uint8*)this + AdditonalPlaylistLevels);
}

bool AFortGameState::AreAllAdditionalPlaylistLevelsLoaded() const
{
    for (auto& LevelData : GetAdditonalPlaylistLevels())
    {
        if (LevelData.StreamingLevel && !LevelData.GetbIsFinishedStreaming())
            return false;
    }

    return true;
}

bool AFortGameState::AreAllAdditionalPlaylistLevelsVisible() const
{
    static auto AreAllAdditionalPlaylistLevelsVisible = Anchor::Function<bool (*)(const AFortGameState*)>(TEXT("AFortGameState::AreAllAdditionalPlaylistLevelsVisible"))
        .Pattern("80 FA 03 74 08 43 80 7C 08 0D 00 75 ? 4F 8B 14 08 4D 85 D2 74 ? 4D 8B 92 ? 01 00 00 4D 85 D2 74")
        .Start()
        .Or()
        .String(TEXT("PLAYLIST: Garbage Collection is being left alone by both Hotfix and Playlist: %s, it remains at %f"))
        .Find("lea rcx, [0x*]; call 0x*; mov rdx, rbx; call 0x*")
        .Pattern("4C 63 8B ? ? 00 00 4C 8B 83 ? ? 00 00 44 8A 93 ? 01 00 00 49 C1 E1 04")
        .Start()
        .Or()
        .Pattern("63 8B ? ? 00 00 4C 8B 83 ? ? 00 00 ? C1 E1 04 44 8A 93 ? 01 00 00")
        .Start()
        .Or()
        .Pattern("63 8B ? ? 00 00 ? 8B 83 ? ? 00 00 ? 8A 93 ? 01 00 00 ? C1 E1 04")
        .Start()
        .Or()
        .Pattern("63 8B ? ? 00 00 ? C1 E1 04 ? 8B 83 ? ? 00 00 ? 8A 93 ? 01 00 00")
        .Start()
        .Or()
        .Pattern("63 8B ? ? 00 00 ? 8B 83 ? ? 00 00 ? C1 E1 04 ? 8A 93 ? 01 00 00")
        .Start()
        .Or()
        .String(TEXT("PLAYLIST: Garbage Collection is being left alone by both Hotfix and Playlist: %s, it remains at %f"))
        .Call(3)
        .Get();

    return AreAllAdditionalPlaylistLevelsVisible(this);
}

AFortWorldManager* AFortGameState::GetWorldManager() const
{
    static auto WorldManager = GetClass()->FindPropertyByName(FName(TEXT("WorldManager")));

    return *WorldManager->ContainerPtrToValuePtr<AFortWorldManager*>(this);
}

AFortPoiManager* AFortGameState::GetPoiManager() const
{
    static auto PoiManager = StaticClass()->FindPropertyByName(FName(TEXT("PoiManager")));

    return PoiManager ? *PoiManager->ContainerPtrToValuePtr<AFortPoiManager*>(this) : nullptr;
}

int32 AFortGameState::GetTeamCount() const
{
    static auto TeamCount = GetClass()->FindPropertyByName(FName(TEXT("TeamCount")));

    return *TeamCount->ContainerPtrToValuePtr<int32>(this);
}

void AFortGameState::StartStreamingAdditionalPlaylistLevel(FName LevelName, bool bIsServerOnly)
{
    static auto StartStreamingAdditionalPlaylistLevel = Anchor::Function<void (*)(AFortGameState*, FName, bool)>(TEXT("AFortGameState::StartStreamingAdditionalPlaylistLevel"))
        .String(TEXT("PLAYLIST: Failed to locate valid level to be streamed %s"))
        .Start()
        .Get();

    StartStreamingAdditionalPlaylistLevel(this, LevelName, bIsServerOnly);
}

void AFortGameState::StartMatchStartTimer()
{
    static auto MatchStartTime = GetClass()->FindPropertyByName(FName(TEXT("MatchStartTime")));
    static auto RealMatchStartTime = GetClass()->FindPropertyByName(FName(TEXT("RealMatchStartTime")));

    *MatchStartTime->ContainerPtrToValuePtr<float>(this) = GetServerWorldTimeSeconds();
    *RealMatchStartTime->ContainerPtrToValuePtr<double>(this) = GetServerWorldRealTimeSeconds();
}

double AFortGameState::GetServerWorldRealTimeSeconds() const
{
    static auto GetServerWorldRealTimeSeconds = Anchor::Function<double (*)(const AFortGameState*)>(TEXT("AFortGameState::GetServerWorldRealTimeSeconds"))
        .Native(TEXT("/Script/FortniteGame.FortGameState:GetServerWorldRealTimeSeconds"))
        .Is("push rbx; sub rsp, 0x20; cmp byte ptr [0x*], 0x1")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortGameState:GetServerWorldRealTimeSeconds"))
        .Is("push rbx; sub rsp, 0x20; mov rbx, rcx; cmp byte ptr [0x*], 0x1")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:GetServerWorldRealTimeSeconds"))
        .Find("test rax, rax; jz 0x*; mov rcx, rax; call 0x*; cvtsd2ss xmm0, xmm0")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto RealTimeSeconds = Anchor::Offset(TEXT("UWorld::RealTimeSeconds"))
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortGameState:GetServerWorldRealTimeSeconds")).Find("cmp byte ptr [0x*], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortGameState:GetServerWorldRealTimeSeconds"))
        .Find("test rax, rax; jz 0x*; movsd xmm0, qword ptr [rax+0x*]; addsd xmm0, [*+0x*]")
        .Find("movsd xmm0, qword ptr [rax+0x*]")
        .Optional()
        .Disp();

    static auto ServerWorldRealTimeSecondsDelta = StaticClass()->FindPropertyByName(FName(TEXT("ServerWorldRealTimeSecondsDelta")));

    if (auto World = RealTimeSeconds > 0 && ServerWorldRealTimeSecondsDelta ? GetWorld() : nullptr)
        return *(const double*)((const uint8*)World + RealTimeSeconds) + *ServerWorldRealTimeSecondsDelta->ContainerPtrToValuePtr<double>(this);

    return GetServerWorldRealTimeSeconds ? GetServerWorldRealTimeSeconds(this) : GetServerWorldTimeSeconds();
}
