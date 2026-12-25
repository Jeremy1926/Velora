#include "pch.h"
#include "Player/FortLiveSpectatorController.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* AFortLiveSpectatorController::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortLiveSpectatorController"));

    return Class;
}

AFortPlayerState* AFortLiveSpectatorController::GetFollowedPlayerState() const
{
    static auto FollowedPlayerState = GetClass()->FindPropertyByName(FName(TEXT("FollowedPlayerState")));

    return *FollowedPlayerState->ContainerPtrToValuePtr<AFortPlayerState*>(this);
}

void AFortLiveSpectatorController::GetRemoteClientInfos(TArray<AFortBroadcastRemoteClientInfo*>& OutRemoteClientInfos) const
{
    static auto GetRemoteClientInfos = Anchor::VirtualFunction<void (*)(const AFortLiveSpectatorController*, TArray<AFortBroadcastRemoteClientInfo*>&)>(TEXT("AFortLiveSpectatorController::GetRemoteClientInfos"))
        .Exec(TEXT("/Script/FortniteGame.FortLiveSpectatorController:ServerSetFollowedPlayer"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortLiveSpectatorController:ServerSetFollowedPlayer"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortLiveSpectatorController:ServerSetFollowedPlayer"))
        .Has("bt rax, 0x8")
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortLiveSpectatorController:ServerSetFollowedPlayer"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortLiveSpectatorController"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortLiveSpectatorController:ServerSetFollowedPlayer"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortLiveSpectatorController"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortLiveSpectatorController:ServerSetFollowedPlayer"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortLiveSpectatorController:ServerSetFollowedPlayer"))
        .Find("call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get(sizeof(void*));

    GetRemoteClientInfos(this, OutRemoteClientInfos);
}
