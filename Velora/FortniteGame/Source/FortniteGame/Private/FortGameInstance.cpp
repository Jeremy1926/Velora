#include "pch.h"
#include "FortGameInstance.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "Scanner.h"

UFortPlaylistManager* UFortGameInstance::GetPlaylistManager() const
{
    static auto PlaylistManager = GetClass()->FindPropertyByName(FName(TEXT("PlaylistManager")));

    return *PlaylistManager->ContainerPtrToValuePtr<UFortPlaylistManager*>(this);
}

UUpdateManager* UFortGameInstance::GetUpdateManager() const
{
    static auto UpdateManager = GetClass()->FindPropertyByName(FName(TEXT("UpdateManager")));

    return *UpdateManager->ContainerPtrToValuePtr<UUpdateManager*>(this);
}

TSharedPtr<IAnalyticsProvider>* UFortGameInstance::GetServerAnalyticsProvider()
{
    static auto ServerAnalyticsProvider = Anchor::Offset(TEXT("UFortGameInstance::ServerAnalyticsProvider"))
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Call()
        .Is("lea rax, [rcx+0x*]; ret")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]")
        .Is("lea *, [*+0x*]; mov r8b, 0x1")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]")
        .Is("lea *, [*+0x*]; mov r8b, r*")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]")
        .Is("lea *, [*+0x*]; mov rcx, *; call 0x*")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]")
        .Is("lea *, [*+0x*]; mov r8b, sil")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]")
        .Is("lea *, [*+0x*]; mov r8b, dil")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]")
        .Is("lea *, [*+0x*]; mov rdx, r*; call 0x*")
        .Or()
        .String("AnalyticsET")
        .Start()
        .Reference("call 0x*; mov rax, [rsp+0x*]; lea *, [rax+0x*]")
        .Find("lea *, [rax+0x*]")
        .Or()
        .String(TEXT("%s|[EMPTY]"))
        .Start()
        .Reference("call 0x*")
        .Find("*")
        .Or()
        .String("AnalyticsET")
        .Start()
        .Reference("call 0x*")
        .Find("*")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]")
        .Is("lea *, [*+0x*]; mov rdx, r*; mov rcx, r*; call 0x*")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("mov r8b, 0x1; lea *, [*+0x*]; call 0x*")
        .Find("lea *, [*+0x*]")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]")
        .Is("lea *, [*+0x*]; mov rdx, r*; mov r8b, 0x1; mov rcx, r*; call 0x*")
        .Sum();

    return ServerAnalyticsProvider > 0 ? (TSharedPtr<IAnalyticsProvider>*)((uint8_t*)this + ServerAnalyticsProvider) : nullptr;
}

TSharedPtr<IAnalyticsProvider>* UFortGameInstance::GetServerEsportsAnalyticsProvider()
{
    static auto ServerEsportsAnalyticsProvider = Anchor::Offset(TEXT("UFortGameInstance::ServerEsportsAnalyticsProvider"))
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .SameCall(6, 2)
        .Call(5)
        .Is("lea rax, [rcx+0x*]; ret")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]", 2)
        .Is("lea *, [*+0x*]; xor r8d, r8d")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("xor r8d, r8d; mov rdx, *; lea *, [*+0x*]")
        .Find("lea *, [*+0x*]")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]; mov rdx, *; xor r8d, r8d; mov rcx, *; call 0x*")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea *, [*+0x*]; xor r8d, r8d")
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("lea rbx, [r*+0x*]", 2)
        .Or()
        .String(TEXT("Changing GameSessionId from '%s' to '%s'"))
        .Find("cmp *, 0x1; jnz *")
        .Find("xor r8d, r8d; lea *, [*+0x*]")
        .Find("lea *, [*+0x*]")
        .Optional()
        .Disp();

    return ServerEsportsAnalyticsProvider ? (TSharedPtr<IAnalyticsProvider>*)((uint8_t*)this + ServerEsportsAnalyticsProvider) : nullptr;
}

TSharedPtr<FFortLoadingScreenManager, ESPMode::ThreadSafe>* UFortGameInstance::GetLoadingScreenManager()
{
    static auto LoadingScreenManager = Anchor::Offset(TEXT("UFortGameInstance::LoadingScreenManager"))
        .String(TEXT("Gamephase Step: %s"))
        .Optional()
        .Start()
        .Find("call 0x*")
        .Is("call 0x*; test al, al; jz 0x*")
        .Target()
        .Find("mov rcx, [r*+0x*]; mov r*, [r*+0x*]; test rcx, rcx")
        .Find("mov r*, [r*+0x*]")
        .Or()
        .String(TEXT("Gamephase Step: %s"))
        .Start()
        .Find("call 0x*")
        .Is("call 0x*; xor *, *; test al, al; jz 0x*")
        .Target()
        .Find("mov rcx, [r*+0x*]; mov r*, [r*+0x*]; test rcx, rcx")
        .Find("mov r*, [r*+0x*]")
        .Or()
        .String(TEXT("Gamephase Step: %s"))
        .Start()
        .Find("call 0x*")
        .Is("call 0x*; xor *, *; test al, al; jz 0x*")
        .Target()
        .Find("mov rcx, [r*+0x*]; test rcx, rcx; mov r*, [r*+0x*]")
        .Find("mov r*, [r*+0x*]")
        .Or()
        .String(TEXT("Gamephase Step: %s"))
        .Start()
        .Find("call 0x*")
        .Is("call 0x*; test al, al; jz 0x*")
        .Target()
        .Find("mov rax, [rbx+0x*]; mov [*], rax; mov rax, [rbx+0x*]")
        .Or()
        .String(TEXT("Gamephase Step: %s"))
        .Start()
        .Find("movzx *, byte ptr [*+0x40]; test *, *; jz 0x*")
        .Start()
        .Find("mov rcx, [r*+0x*]; mov r*, [r*+0x*]; test rcx, rcx")
        .Find("mov r*, [r*+0x*]")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortGlobalUIContext:IsCurrentlyShowingLoadingScreen"))
        .Find("mov rax, [rbx+0x*]; mov [*], rax; mov rax, [rbx+0x*]")
        .Disp();

    return LoadingScreenManager > 0 ? (TSharedPtr<FFortLoadingScreenManager, ESPMode::ThreadSafe>*)((uint8_t*)this + LoadingScreenManager) : nullptr;
}
