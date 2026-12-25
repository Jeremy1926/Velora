#include "pch.h"
#include "Online/FortGameSession.h"
#include "Online/FortPlaylistManager.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CommandLine.h"
#include "UObject/Class.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "FortGlobals.h"
#include "Config.h"
#include "Scanner.h"
#include "Detour.h"

PATCH(AFortGameSession, ValidatePlayer, Anchor::Patch()
    .If(!::Anchor::Exists().String(TEXT("NoReservation")).Start().Find("call 0x*; mov *, eax; test al, al; jnz 0x*; mov rcx, *; mov rdx, *; mov r8b, 0x2; call 0x*").Get())
    .Optional()
    .String(TEXT("No reservation in game."))
    .Last("jnz 0x*")
    .FirstTo("jnz")
    .Jump(), Anchor::Patch()
    .If(!::Anchor::Exists().String(TEXT("NoReservation")).Start().Find("call 0x*; mov *, eax; test al, al; jnz 0x*; mov rcx, *; mov rdx, *; mov r8b, 0x2; call 0x*").Get())
    .Optional()
    .String(TEXT("No reservation in game."))
    .Last("jnz 0x*")
    .Target()
    .Find("call 0x*; test al, al; jnz 0x*")
    .Find("jnz 0x*")
    .Jump(), Anchor::Patch()
    .String(TEXT("No reservation in game."))
    .Start()
    .Find("mov rdx, *; mov rcx, *; call 0x*; test al, al; jnz 0x*; call 0x*")
    .Optional()
    .Find("jnz 0x*")
    .Jump(), Anchor::Patch()
    .String(TEXT("NoReservation"))
    .Start()
    .Find("call 0x*; mov *, eax; test al, al; jnz 0x*; mov rcx, *; mov rdx, *; mov r8b, 0x2; call 0x*")
    .Optional()
    .Last("mov rcx, *; mov rdx, *; call 0x*; test al, al; jz 0x*; test *, *; jnz 0x*")
    .Find("jz 0x*")
    .BranchToNext("*", 1))

bool AFortGameSession::ValidateAuth(const FUniqueNetIdRepl& UniqueId, uint8 AuthType)
{
    DETOUR(AFortGameSession, ValidateAuth, Anchor::Hook()
        .String(TEXT("NoReservation"))
        .Start()
        .Find("call 0x*; mov *, eax; test al, al; jnz 0x*; mov rcx, *; mov rdx, *; mov r8b, 0x2; call 0x*")
        .Optional()
        .AtCall());

    Original(UniqueId, AuthType);

    return true;
}

void AFortGameSession::OpenMatchLevel(const UObject* WorldContextObject)
{
    TCHAR Playlist[256];
    wcscpy_s(Playlist, Config::Playlist);

    if (auto Arg = wcsstr(FCommandLine::Get(), TEXT("-playlist=")))
    {
        Arg = wcschr(Arg, '=') + 1;
        wcsncpy_s(Playlist, Arg, wcscspn(Arg, TEXT(" ")));
    }

    TCHAR Options[256] = {};
    FString Map;

    if (auto PlaylistClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlaylistAthena")))
    {
        static auto PreloadPersistentLevel = PlaylistClass->FindPropertyByName(FName(TEXT("PreloadPersistentLevel")));
        static auto MaxSquadSize = PlaylistClass->FindPropertyByName(FName(TEXT("MaxSquadSize")));
        static auto PlaylistName = PlaylistClass->FindPropertyByName(FName(TEXT("PlaylistName")));

        auto PlaylistData = Config::bReload && PreloadPersistentLevel ? StaticLoadObject(PlaylistClass, nullptr, TEXT("/BlastBerry/Playlists/Playlist_BlastBerrySolo.Playlist_BlastBerrySolo")) : nullptr;

        if (!PlaylistData && Config::bReload && PreloadPersistentLevel)
            PlaylistData = StaticLoadObject(PlaylistClass, nullptr, TEXT("/BlastBerry/Playlists/Playlist_BlastBerrySquad.Playlist_BlastBerrySquad"));

        if (!PlaylistData && Config::bReload)
            UE_LOG(LogVelora, Warning, TEXT("No Reload playlist in this build, opening %s"), Playlist);

        if (PlaylistData)
            Map = PreloadPersistentLevel->ContainerPtrToValuePtr<TSoftObjectPtr<UWorld>>(PlaylistData)->GetLongPackageName();
        else
            PlaylistData = StaticLoadObject(PlaylistClass, nullptr, Playlist);

        if (!PlaylistData)
        {
            auto PlaylistName = wcsrchr(Playlist, '.');
            PlaylistData = UKismetSystemLibrary::GetSoftObjectReferenceFromPrimaryAssetId(FPrimaryAssetId{ { PlaylistClass->GetFName() }, FName(PlaylistName ? PlaylistName + 1 : Playlist) }).LoadSynchronous();
        }

        if (PlaylistData)
        {
            UE_LOG(LogVelora, Log, TEXT("Playlist %s"), *PlaylistData->GetName());
        }
        else
        {
            UE_LOG(LogVelora, Error, TEXT("Could not load playlist %s, the game takes its default playlist"), Playlist);
        }

        if (PlaylistData)
        {
            auto Value = [&](const TCHAR* Name)
            {
                return *PlaylistClass->FindPropertyByName(FName(Name))->ContainerPtrToValuePtr<int32>(PlaylistData);
            };

            if (MaxSquadSize)
                swprintf_s(Options, TEXT("playlistId=%d?MaxPlayers=%d?MaxTeamSize=%d?SquadSizes=%d"), Value(TEXT("PlaylistId")), Value(TEXT("MaxPlayers")), Value(TEXT("MaxTeamSize")), *MaxSquadSize->ContainerPtrToValuePtr<int32>(PlaylistData));
            else
                swprintf_s(Options, TEXT("playlistId=%d?MaxPlayers=%d?MaxTeamSize=%d"), Value(TEXT("PlaylistId")), Value(TEXT("MaxPlayers")), Value(TEXT("MaxTeamSize")));

            if (PlaylistName)
            {
                wcscat_s(Options, TEXT("?Playlist="));
                wcscat_s(Options, *PlaylistName->GetPropertyValue_InContainer<FName>(PlaylistData).ToString());
            }
        }
    }
    else
    {
        int32 PlaylistId = wcsstr(Playlist, TEXT("Playlist_DefaultDuo")) ? 10 : wcsstr(Playlist, TEXT("Playlist_DefaultSquad")) ? 9 : 2;
        int32 MaxTeamCount;
        int32 MaxTeamSize;
        int32 MaxSquadSize;
        int32 MaxPlayers;

        if (UFortPlaylistManager::GetMaxTeamInfoForPlaylist(nullptr, PlaylistId, MaxTeamCount, MaxTeamSize, MaxSquadSize, MaxPlayers))
            swprintf_s(Options, TEXT("playlistId=%d?MaxPlayers=%d?MaxTeamSize=%d?SquadSizes=%d"), PlaylistId, MaxPlayers, MaxTeamSize, MaxSquadSize);
        else
            swprintf_s(Options, TEXT("playlistId=%d"), PlaylistId);
    }

    auto BRMapFullName = UFortGlobals::Get()->GetBRMapFullName();

    UGameplayStatics::OpenLevel(WorldContextObject, FName(!Map.IsEmpty() ? *Map : BRMapFullName ? **BRMapFullName : Config::Map), true, FString(Options));
}

void AFortGameSession::Restart()
{
    if (!Config::bRestartAfterMatch)
        return;

    OpenMatchLevel(this);
}
