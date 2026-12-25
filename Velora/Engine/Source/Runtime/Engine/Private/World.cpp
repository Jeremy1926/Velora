#include "pch.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/NetDriver.h"
#include "Engine/Level.h"
#include "Engine/LevelStreaming.h"
#include "Engine/GameEngine.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "CoreGlobals.h"
#include "Logging/LogMacros.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Config.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UWorld::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.World"));

    return Class;
}

AGameModeBase* UWorld::GetAuthGameMode() const
{
    static auto AuthorityGameMode = GetClass()->FindPropertyByName(FName(TEXT("AuthorityGameMode")));

    return *AuthorityGameMode->ContainerPtrToValuePtr<AGameModeBase*>(this);
}

AGameStateBase* UWorld::GetGameState() const
{
    static auto GameState = GetClass()->FindPropertyByName(FName(TEXT("GameState")));

    return *GameState->ContainerPtrToValuePtr<AGameStateBase*>(this);
}

UObject* UWorld::GetSubsystemBase(UClass* SubsystemClass) const
{
    static auto SubsystemCollection = Anchor::Offset(TEXT("UWorld::SubsystemCollection"))
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; lea *, [rax+0x*]")
        .Find("lea *, [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; mov rdx, r*; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea r*, [rcx+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call [rax+0x*]; mov *, rax; test rax, rax; jz 0x*")
        .Find("lea rdx, [rbp-0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea r*, [rcx+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call 0x*; mov r*, rax; mov [r*], r*")
        .Last("sub r*, 0xffffffff*")
        .Or()
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call 0x*; mov r*, rax; mov [r*], r*")
        .Last("add r*, 0x*")
        .Or()
        .Native(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("add r*, 0x*; mov rcx, r*; add rsp, 0x*")
        .Or()
        .Native(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("add r*, 0x*; lea rdx, [rsp+0x*]; mov rcx, r*; call 0x*")
        .Or()
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("lea rcx, [rsi+0x*]; mov rdx, rdi; call 0x*; mov rbx, rax; mov [r14], rbx")
        .Get();
    static auto GetSubsystemInternal = Anchor::Function<UObject* (*)(void*, UClass*)>(TEXT("FSubsystemCollectionBase::GetSubsystemInternal"))
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; lea *, [rax+0x*]; test *, *; jz 0x*; call 0x*; test rax, rax; jz 0x*; lea rdx, [rax+0x*]")
        .Find("mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; lea *, [rax+0x*]")
        .Find("lea *, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; mov rdx, r*; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call [rax+0x*]; mov *, rax; test rax, rax; jz 0x*")
        .Find("lea rdx, [rbp-0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("call 0x*; mov r*, rax; mov [r*], r*")
        .Target()
        .Or()
        .Native(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("add r*, 0x*; mov rcx, r*; add rsp, 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/Engine.SubsystemBlueprintLibrary:GetWorldSubsystem"))
        .Find("add r*, 0x*; lea rdx, [rsp+0x*]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, rsi; add rsp, 0x*; pop rbx; pop rdi; pop rsi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return GetSubsystemInternal((uint8*)this + SubsystemCollection, SubsystemClass);
}

UAISystemBase* UWorld::GetAISystem() const
{
    static auto AISystem = GetClass()->FindPropertyByName(FName(TEXT("AISystem")));

    return *AISystem->ContainerPtrToValuePtr<UAISystemBase*>(this);
}

UGameInstance* UWorld::GetGameInstance() const
{
    static auto OwningGameInstance = GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance")));

    return *OwningGameInstance->ContainerPtrToValuePtr<UGameInstance*>(this);
}

FTimerManager& UWorld::GetTimerManager() const
{
    static auto bInlined = Anchor::Exists()
        .Native(TEXT("/Script/Engine.KismetSystemLibrary:K2_SetTimerDelegate"))
        .FieldFind("mov *, [*+%x]; test *, *; jz 0x*; mov *, [*+0x*]; jmp 0x*", GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance"))))
        .Or()
        .String(TEXT("SetTimer passed a bad function (%s) or object (%s)"))
        .Start()
        .FieldFind("mov *, [*+%x]; test *, *; jz 0x*; mov *, [*+0x*]; jmp 0x*", GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance"))))
        .Or()
        .Native(TEXT("/Script/Engine.KismetSystemLibrary:K2_SetTimerDelegate"))
        .FieldFind("mov *, [*+%x]; test *, *; jz 0x*; add *, 0x*", GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance"))))
        .Get();

    if (bInlined)
    {
        static auto GameInstanceTimerManager = Anchor::Offset(TEXT("UGameInstance::TimerManager"))
            .Native(TEXT("/Script/Engine.KismetSystemLibrary:K2_SetTimerDelegate"))
            .FieldFind("mov *, [*+%x]; test *, *; jz 0x*; mov *, [*+0x*]; jmp 0x*", GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance"))))
            .Find("mov *, [*+0x*]")
            .Or()
            .String(TEXT("SetTimer passed a bad function (%s) or object (%s)"))
            .Start()
            .FieldFind("mov *, [*+%x]; test *, *; jz 0x*; mov *, [*+0x*]; jmp 0x*", GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance"))))
            .Find("mov *, [*+0x*]")
            .Or()
            .Native(TEXT("/Script/Engine.KismetSystemLibrary:K2_SetTimerDelegate"))
            .FieldFind("mov *, [*+%x]; test *, *; jz 0x*; add *, 0x*", GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance"))))
            .Find("add *, 0x*")
            .Get();
        static auto TimerManager = Anchor::Offset(TEXT("UWorld::TimerManager"))
            .Native(TEXT("/Script/Engine.KismetSystemLibrary:K2_SetTimerDelegate"))
            .FieldFind("mov *, [*+%x]; test *, *; jz 0x*; mov *, [*+0x*]; jmp 0x*", GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance"))))
            .Find("jz 0x*")
            .Target()
            .Is("mov *, [*+0x*]")
            .Or()
            .String(TEXT("SetTimer passed a bad function (%s) or object (%s)"))
            .Start()
            .FieldFind("mov *, [*+%x]; test *, *; jz 0x*; mov *, [*+0x*]; jmp 0x*", GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance"))))
            .Find("jz 0x*")
            .Target()
            .Is("mov *, [*+0x*]")
            .Or()
            .Native(TEXT("/Script/Engine.KismetSystemLibrary:K2_SetTimerDelegate"))
            .FieldFind("mov *, [*+%x]; test *, *; jz 0x*; add *, 0x*", GetClass()->FindPropertyByName(FName(TEXT("OwningGameInstance"))))
            .Find("jz 0x*")
            .Target()
            .Is("add *, 0x*")
            .Get();

        auto GameInstance = GetGameInstance();

        return **(FTimerManager**)(GameInstance ? (uint8*)GameInstance + GameInstanceTimerManager : (uint8*)this + TimerManager);
    }

    static auto GetTimerManager = Anchor::Function<FTimerManager* (*)(const UWorld*)>(TEXT("UWorld::GetTimerManager"))
        .Native(TEXT("/Script/Engine.KismetSystemLibrary:K2_SetTimerDelegate"))
        .Find("mov [rsp+0x20], *")
        .Last("call 0x*")
        .Last("call 0x*")
        .IsTarget("mov rax, [rcx+0x*]; test rax, rax; jz 0x*; mov rax, [rax+0x*]; ret")
        .Target()
        .Or()
        .String(TEXT("SetTimer passed a bad function (%s) or object (%s)"))
        .Start()
        .Find("mov [rsp+0x20], *")
        .Last("call 0x*")
        .Last("call 0x*")
        .IsTarget("mov rax, [rcx+0x*]; test rax, rax; jz 0x*; mov rax, [rax+0x*]; ret")
        .Target()
        .Get();

    return *GetTimerManager(this);
}

AGameNetworkManager* UWorld::GetNetworkManager() const
{
    static auto NetworkManager = GetClass()->FindPropertyByName(FName(TEXT("NetworkManager")));

    return *NetworkManager->ContainerPtrToValuePtr<AGameNetworkManager*>(this);
}

ULevel* UWorld::GetPersistentLevel() const
{
    static auto PersistentLevel = GetClass()->FindPropertyByName(FName(TEXT("PersistentLevel")));

    return *PersistentLevel->ContainerPtrToValuePtr<ULevel*>(this);
}

ULevel* UWorld::GetCurrentLevelPendingVisibility() const
{
    static auto CurrentLevelPendingVisibility = GetClass()->FindPropertyByName(FName(TEXT("CurrentLevelPendingVisibility")));

    return *CurrentLevelPendingVisibility->ContainerPtrToValuePtr<ULevel*>(this);
}

const TArray<ULevelStreaming*>& UWorld::GetStreamingLevels() const
{
    static auto StreamingLevels = GetClass()->FindPropertyByName(FName(TEXT("StreamingLevels")));

    return *StreamingLevels->ContainerPtrToValuePtr<TArray<ULevelStreaming*>>(this);
}

ULevel* UWorld::GetCurrentLevelPendingInvisibility() const
{
    static auto CurrentLevelPendingInvisibility = GetClass()->FindPropertyByName(FName(TEXT("CurrentLevelPendingInvisibility")));

    return *CurrentLevelPendingInvisibility->ContainerPtrToValuePtr<ULevel*>(this);
}

bool UWorld::IsMakingLevelVisible(const ULevel* Level) const
{
    static auto MakingVisibleLevels = GetClass()->FindPropertyByName(FName(TEXT("MakingVisibleLevels")));

    if (MakingVisibleLevels)
        return MakingVisibleLevels->ContainerPtrToValuePtr<TArray<const ULevel*>>(this)->Contains(Level);

    return Level == GetCurrentLevelPendingVisibility();
}

bool UWorld::IsMakingLevelInvisible(const ULevel* Level) const
{
    static auto MakingInvisibleLevels = GetClass()->FindPropertyByName(FName(TEXT("MakingInvisibleLevels")));

    if (MakingInvisibleLevels)
        return MakingInvisibleLevels->ContainerPtrToValuePtr<TArray<const ULevel*>>(this)->Contains(Level);

    return Level == GetCurrentLevelPendingInvisibility();
}

float UWorld::GetTimeSeconds() const
{
    static auto TimeSeconds = Anchor::Offset(TEXT("UWorld::TimeSeconds"))
        .Native(TEXT("/Script/Engine.GameplayStatics:GetTimeSeconds"))
        .Find("movss xmm0, dword ptr [rax+*]")
        .Or()
        .Native(TEXT("/Script/Engine.GameplayStatics:GetTimeSeconds"))
        .Find("movsd xmm0, qword ptr [rax+*]")
        .Or()
        .Exec(TEXT("/Script/Engine.GameplayStatics:GetTimeSeconds"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("movsd xmm0, qword ptr [rax+*]")
        .Or()
        .Exec(TEXT("/Script/Engine.GameplayStatics:GetTimeSeconds"))
        .Find("setnz cl; add rcx, rax; mov [*+0x20], rcx")
        .Find("movsd xmm0, qword ptr [rax+*]")
        .Disp();
    static auto bDoubleTimeSeconds = Anchor::Exists()
        .Native(TEXT("/Script/Engine.GameplayStatics:GetTimeSeconds"))
        .Find("movsd xmm0, qword ptr [rax+*]")
        .Or()
        .Exec(TEXT("/Script/Engine.GameplayStatics:GetTimeSeconds"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("movsd xmm0, qword ptr [rax+*]")
        .Or()
        .Exec(TEXT("/Script/Engine.GameplayStatics:GetTimeSeconds"))
        .Find("setnz cl; add rcx, rax; mov [*+0x20], rcx")
        .Find("movsd xmm0, qword ptr [rax+*]")
        .Get();

    return bDoubleTimeSeconds ? (float)*(double*)((uint8_t*)this + TimeSeconds) : *(float*)((uint8_t*)this + TimeSeconds);
}

AWorldSettings* UWorld::GetWorldSettings(bool bCheckStreamingPesistent, bool bChecked) const
{
    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/Engine.GameplayStatics:GetGlobalTimeDilation"))
        .Find("setnz *; add r*, r*")
        .Find("mov rax, [rax+0x*]; test rax, rax; jz 0x*; mov r*, [rax+0x*]; movss xmm0, dword ptr [r*+0x*]")
        .Or()
        .Native(TEXT("/Script/Engine.GameplayStatics:GetGlobalTimeDilation"))
        .Find("mov rax, [rax+0x*]; test rax, rax; jz 0x*; mov r*, [rax+0x*]; movss xmm0, dword ptr [r*+0x*]")
        .Get();

    if (bInlined)
    {
        static auto WorldSettings = ULevel::StaticClass()->FindPropertyByName(FName(TEXT("WorldSettings")));
        static auto LevelStreamingPersistent = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.LevelStreamingPersistent"));

        auto PersistentLevel = GetPersistentLevel();

        if (!PersistentLevel)
            return nullptr;

        auto Result = *WorldSettings->ContainerPtrToValuePtr<AWorldSettings*>(PersistentLevel);

        if (bCheckStreamingPesistent)
        {
            auto& StreamingLevels = GetStreamingLevels();

            if (StreamingLevels.Num() > 0 && StreamingLevels[0] && StreamingLevels[0]->IsA(LevelStreamingPersistent))
            {
                if (auto Level = StreamingLevels[0]->GetLoadedLevel())
                    Result = *WorldSettings->ContainerPtrToValuePtr<AWorldSettings*>(Level);
            }
        }

        return Result;
    }

    static auto GetWorldSettings = Anchor::Function<AWorldSettings* (*)(const UWorld*, bool, bool)>(TEXT("UWorld::GetWorldSettings"))
        .Native(TEXT("/Script/Engine.GameplayStatics:GetGlobalTimeDilation"))
        .Call(2)
        .Get();

    return GetWorldSettings(this, bCheckStreamingPesistent, bChecked);
}

UNetDriver* UWorld::GetNetDriver() const
{
    static auto NetDriver = GetClass()->FindPropertyByName(FName(TEXT("NetDriver")));

    return *NetDriver->ContainerPtrToValuePtr<UNetDriver*>(this);
}

UNetDriver* UWorld::GetDemoNetDriver() const
{
    static auto DemoNetDriver = GetClass()->FindPropertyByName(FName(TEXT("DemoNetDriver")));

    return *DemoNetDriver->ContainerPtrToValuePtr<UNetDriver*>(this);
}

ENetMode UWorld::InternalGetNetMode() const
{
    DETOUR(UWorld, InternalGetNetMode, Anchor::Hook()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("cmp [*+0x38], *; jz 0x*")
        .Find("mov rcx, *; call 0x*; mov ebx, eax; lea eax, [rbx-0x1]")
        .Call()
        .Reference("jmp 0x*; int3")
        .Start()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, rax; call 0x*")
        .Call()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, *; call 0x*; mov ebx, eax; lea eax, [rbx-0x1]")
        .Call()
        .Or()
        .Pattern("48 83 EC 28 48 83 79 38 00 4C 8B C1 75 ? 48 8B 91 F0 00 00 00")
        .Or()
        .Pattern("48 83 EC 28 48 83 79 38 00 48 8B D1 75 ? 48 8B 89 ? ? 00 00 48 85 C9 74 ? 80 B9 ? ? 00 00 00 75 ? 48 8B 81 ? ? 00 00 48 85 C0 74 ? 83 B8 34 01 00 00 01 74 ? 48 8B 01 FF 90 ? ? 00 00 84 C0 0F 85 ? ? ? ? B8 03 00 00 00 48 83 C4 28 C3")
        .Or()
        .Pattern("56 48 83 EC 20 BE 03 00 00 00 48 83 79 ? 00 75 ? 48 89 C8 48 8B 89 ? ? 00 00 48 85 C9 74 ? 80 B9 ? ? 00 00 00 75")
        .Or()
        .Pattern("48 83 EC 28 48 83 79 38 00 48 8B D1 74 ? B8 03 00 00 00 48 83 C4 28 C3 48 8B 89 ? ? 00 00")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Reference("jmp 0x*; int3")
        .Start()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Reference("jmp 0x*")
        .Start()
        .Is("*; mov rdx, rcx; cmp qword ptr [rcx+0x*], *")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Reference("jmp 0x*")
        .Start()
        .Is("*; cmp qword ptr [rcx+0x*], *; mov rdx, rcx")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Is("*; cmp qword ptr [rcx+0x*], *; mov rdx, rcx")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Is("*; mov rdx, rcx; cmp qword ptr [rcx+0x*], *")
        .Inline());

    if (GetNetDriver() != nullptr)
    {
        return GetNetDriver()->GetNetMode();
    }

    return Original();
}

ENetMode UWorld::AttemptDeriveFromURL() const
{
    DETOUR(UWorld, AttemptDeriveFromURL, Anchor::Hook()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, rax; call 0x*")
        .Call()
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, *; call 0x*; mov ebx, eax; lea eax, [rbx-0x1]")
        .Call()
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Pattern("48 83 EC 28 48 83 79 38 00 4C 8B C1 75 ? 48 8B 91 F0 00 00 00")
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Pattern("48 83 EC 28 48 83 79 38 00 48 8B D1 75 ? 48 8B 89 ? ? 00 00 48 85 C9 74 ? 80 B9 ? ? 00 00 00 75 ? 48 8B 81 ? ? 00 00 48 85 C0 74 ? 83 B8 34 01 00 00 01 74 ? 48 8B 01 FF 90 ? ? 00 00 84 C0 0F 85 ? ? ? ? B8 03 00 00 00 48 83 C4 28 C3")
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Pattern("56 48 83 EC 20 BE 03 00 00 00 48 83 79 ? 00 75 ? 48 89 C8 48 8B 89 ? ? 00 00 48 85 C9 74 ? 80 B9 ? ? 00 00 00 75")
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Pattern("48 83 EC 28 48 83 79 38 00 48 8B D1 74 ? B8 03 00 00 00 48 83 C4 28 C3 48 8B 89 ? ? 00 00")
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, rax; call 0x*")
        .Call()
        .Find("test rax, rax; jz 0x*; mov rcx, rax; jmp 0x*; jmp 0x*")
        .Find("jmp 0x*", 2)
        .Target()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("cmp [*+0x38], *; jz 0x*")
        .Find("mov rcx, *; call 0x*; mov ebx, eax; lea eax, [rbx-0x1]")
        .Call()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Reference("jmp 0x*; int3")
        .Target()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Reference("jmp 0x*")
        .Start()
        .Is("*; mov rdx, rcx; cmp qword ptr [rcx+0x*], *")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Reference("jmp 0x*")
        .Start()
        .Is("*; cmp qword ptr [rcx+0x*], *; mov rdx, rcx")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Is("*; cmp qword ptr [rcx+0x*], *; mov rdx, rcx")
        .Find("mov rcx, rdx; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, rax; call 0x*")
        .Call()
        .Find("add rsp, 0x*; mov rcx, rdx; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Is("*; mov rdx, rcx; cmp qword ptr [rcx+0x*], *")
        .Find("mov rcx, rdx; add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Pattern("56 48 83 EC 20 BE 03 00 00 00 48 83 79 ? 00 75 ? 48 89 C8 48 8B 89 ? ? 00 00 48 85 C9 74 ? 80 B9 ? ? 00 00 00 75")
        .Find("mov rcx, rax; add rsp, 0x*; pop rsi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Optional()
        .Inline());

    if (GetNetDriver() != nullptr)
    {
        return GetNetDriver()->GetNetMode();
    }

    return Original();
}

PATCH(UWorld, PatchInlinedNetMode, UWorld::PatchInlinedNetMode())

int32 UWorld::PatchInlinedNetMode()
{
    static auto TailCall = Anchor::Data<const uint8*>(TEXT("UWorld::InternalGetNetMode tail call"))
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, rax; call 0x*")
        .Call()
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, *; call 0x*; mov ebx, eax; lea eax, [rbx-0x1]")
        .Call()
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Or()
        .Pattern("48 83 EC 28 48 83 79 38 00 4C 8B C1 75 ? 48 8B 91 F0 00 00 00")
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Or()
        .Pattern("48 83 EC 28 48 83 79 38 00 48 8B D1 75 ? 48 8B 89 ? ? 00 00 48 85 C9 74 ? 80 B9 ? ? 00 00 00 75 ? 48 8B 81 ? ? 00 00 48 85 C0 74 ? 83 B8 34 01 00 00 01 74 ? 48 8B 01 FF 90 ? ? 00 00 84 C0 0F 85 ? ? ? ? B8 03 00 00 00 48 83 C4 28 C3")
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Or()
        .Pattern("56 48 83 EC 20 BE 03 00 00 00 48 83 79 ? 00 75 ? 48 89 C8 48 8B 89 ? ? 00 00 48 85 C9 74 ? 80 B9 ? ? 00 00 00 75")
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Or()
        .Pattern("48 83 EC 28 48 83 79 38 00 48 8B D1 74 ? B8 03 00 00 00 48 83 C4 28 C3 48 8B 89 ? ? 00 00")
        .Find("add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, rax; call 0x*")
        .Call()
        .Find("test rax, rax; jz 0x*; mov rcx, rax; jmp 0x*; jmp 0x*")
        .Find("jmp 0x*", 2)
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("cmp [*+0x38], *; jz 0x*")
        .Find("mov rcx, *; call 0x*; mov ebx, eax; lea eax, [rbx-0x1]")
        .Call()
        .Reference("jmp 0x*; int3")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Reference("jmp 0x*; int3")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Reference("jmp 0x*")
        .Start()
        .Is("*; mov rdx, rcx; cmp qword ptr [rcx+0x*], *")
        .Find("jmp 0x*")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Reference("jmp 0x*")
        .Start()
        .Is("*; cmp qword ptr [rcx+0x*], *; mov rdx, rcx")
        .Find("jmp 0x*")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Is("*; cmp qword ptr [rcx+0x*], *; mov rdx, rcx")
        .Find("mov rcx, rdx; jmp 0x*")
        .Find("jmp 0x*")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("mov rcx, rax; call 0x*")
        .Call()
        .Find("add rsp, 0x*; mov rcx, rdx; jmp 0x*")
        .Find("jmp 0x*")
        .Or()
        .String(TEXT("Failed to determine if OSS is server in PIE, OSS requests will fail"))
        .Start()
        .Find("call 0x*; cmp eax, 0x2")
        .Call()
        .Is("*; mov rdx, rcx; cmp qword ptr [rcx+0x*], *")
        .Find("mov rcx, rdx; add rsp, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Or()
        .Pattern("56 48 83 EC 20 BE 03 00 00 00 48 83 79 ? 00 75 ? 48 89 C8 48 8B 89 ? ? 00 00 48 85 C9 74 ? 80 B9 ? ? 00 00 00 75")
        .Find("mov rcx, rax; add rsp, 0x*; pop rsi; jmp 0x*")
        .Find("jmp 0x*")
        .Optional()
        .Get();

    static auto NetDriver = StaticClass()->FindPropertyByName(FName(TEXT("NetDriver")));

    if (!TailCall || !NetDriver || NetDriver->GetOffset_ForInternal() >= 0x80)
        return 0;

    auto AttemptDeriveFromURL = Anchor::FCode(TailCall).Target();

    char CompareText[48];
    char RegisterCompareText[48];
    char CallText[40];
    char JumpText[40];
    snprintf(CompareText, sizeof(CompareText), "cmp qword ptr [*+0x%x], *", (uint32)NetDriver->GetOffset_ForInternal());
    snprintf(RegisterCompareText, sizeof(RegisterCompareText), "cmp [*+0x%x], *", (uint32)NetDriver->GetOffset_ForInternal());
    snprintf(CallText, sizeof(CallText), "call 0x%llx", (unsigned long long)AttemptDeriveFromURL);
    snprintf(JumpText, sizeof(JumpText), "jmp 0x%llx", (unsigned long long)AttemptDeriveFromURL);

    auto Image = Anchor::Base();
    auto Headers = (IMAGE_NT_HEADERS*)(Image + ((IMAGE_DOS_HEADER*)Image)->e_lfanew);
    auto Sections = IMAGE_FIRST_SECTION(Headers);
    int32 NumPatched = 0;

    for (int32 Index = 0; Index < Headers->FileHeader.NumberOfSections; Index++)
    {
        if (!(Sections[Index].Characteristics & IMAGE_SCN_MEM_EXECUTE))
            continue;

        for (auto Address = Image + Sections[Index].VirtualAddress; Address + 0x10 < Image + Sections[Index].VirtualAddress + Sections[Index].Misc.VirtualSize; Address++)
        {
            if ((Address[0] & 0xF8) != 0x48 || (Address[1] != 0x83 && Address[1] != 0x39) || (Address[2] & 0xC0) != 0x40 || Address[(Address[2] & 0x7) == 0x4 ? 4 : 3] != (uint8)NetDriver->GetOffset_ForInternal())
                continue;

            Anchor::FCode Compare(Address);

            if (!Compare.Is(CompareText) && !Compare.Is(RegisterCompareText))
                continue;

            if (Address < TailCall && TailCall - Address < 0x100)
                continue;

            auto Branch = Compare.Find("*");

            for (int32 Count = 0; Count < 6 && Branch.Get() && !Branch.Is("jz 0x*") && !Branch.Is("jnz 0x*") && !Branch.Is("jmp *") && !Branch.Is("call *") && !Branch.Is("ret*"); Count++)
                Branch = Branch.Find("*");

            if (!Branch.Get() || (!Branch.Is("jz 0x*") && !Branch.Is("jnz 0x*")))
                continue;

            Anchor::FCode Code(Branch.Is("jz 0x*") ? Branch.Target() : Branch.Find("*").Get());
            bool bReachesFallback = false;

            for (int32 Count = 0; Count < 14 && Code.Get() && !bReachesFallback; Count++)
            {
                if (Code.Is(CallText) || Code.Is(JumpText))
                {
                    bReachesFallback = true;
                }
                else if (Code.Is("jmp *") || Code.Is("ret*") || Code.Is("int3"))
                {
                    break;
                }
                else if (Code.Is("jz 0x*") || Code.Is("jnz 0x*"))
                {
                    Anchor::FCode Target(Code.Target());

                    for (int32 TargetCount = 0; TargetCount < 8 && Target.Get() && !bReachesFallback; TargetCount++)
                    {
                        bReachesFallback = Target.Is(CallText) || Target.Is(JumpText);

                        if (Target.Is("jmp *") || Target.Is("ret*") || Target.Is("int3"))
                            break;

                        Target = Target.Find("*");
                    }
                }

                Code = Code.Find("*");
            }

            if (!bReachesFallback)
                continue;

            if (Branch.Is("jz 0x*"))
                *Branch.Get() == 0x0F ? Anchor::Patch(TEXT("UWorld::InternalGetNetMode inlined"), Branch.Get(), { 0x90, 0xE9 }) : Anchor::Patch(TEXT("UWorld::InternalGetNetMode inlined"), Branch.Get(), { 0xEB });
            else
                *Branch.Get() == 0x0F ? Anchor::Patch(TEXT("UWorld::InternalGetNetMode inlined"), Branch.Get(), { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 }) : Anchor::Patch(TEXT("UWorld::InternalGetNetMode inlined"), Branch.Get(), { 0x90, 0x90 });

            NumPatched++;
        }
    }

    UE_LOG(LogVelora, Log, TEXT("Patched %d inlined UWorld::InternalGetNetMode"), NumPatched);

    return NumPatched;
}

AServerStreamingLevelsVisibility* UWorld::GetServerStreamingLevelsVisibility() const
{
    static auto ServerStreamingLevelsVisibility = GetClass()->FindPropertyByName(FName(TEXT("ServerStreamingLevelsVisibility")));

    return ServerStreamingLevelsVisibility ? *ServerStreamingLevelsVisibility->ContainerPtrToValuePtr<AServerStreamingLevelsVisibility*>(this) : nullptr;
}

void UWorld::SetServerStreamingLevelsVisibility(AServerStreamingLevelsVisibility* InServerStreamingLevelsVisibility)
{
    static auto ServerStreamingLevelsVisibility = GetClass()->FindPropertyByName(FName(TEXT("ServerStreamingLevelsVisibility")));

    if (ServerStreamingLevelsVisibility)
        *ServerStreamingLevelsVisibility->ContainerPtrToValuePtr<AServerStreamingLevelsVisibility*>(this) = InServerStreamingLevelsVisibility;
}

AServerStreamingLevelsVisibility* AServerStreamingLevelsVisibility::SpawnServerActor(const UWorld* World)
{
    static auto SpawnServerActor = Anchor::Function<AServerStreamingLevelsVisibility* (*)(const UWorld*)>(TEXT("AServerStreamingLevelsVisibility::SpawnServerActor"))
        .String(TEXT("sorting actor list"))
        .Find("test *, 0x60000000; jnz *; mov r8b, 0x1; lea rdx, [*]; call 0x*")
        .Call()
        .Reference("call 0x*; add *, 0x8")
        .Start()
        .Or()
        .Pattern("48 83 EC 28 80 B9 ? ? 00 00 03 75 ? 48 81 C1 ? ? 00 00 45 84 C0 74 ? 4C 8B C2 45 33 C9")
        .Reference("call 0x*; add *, 0x8")
        .Start()
        .Or()
        .String(TEXT("sorting actor list"))
        .Start()
        .Find("mov r8b, 0x1; mov rcx, [*+0xc0]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Reference("call 0x*; add *, 0x8")
        .Start()
        .Or()
        .String(TEXT("ServerStreamingLevelsVisibility"))
        .Start()
        .Reference("call 0x*; mov ecx, [rax+0x*]")
        .Start()
        .Or()
        .String(TEXT("ServerStreamingLevelsVisibility"))
        .Start()
        .Reference("call 0x*; mov eax, [rax+0x*]; mov [*], eax")
        .Start()
        .Or()
        .Pattern("8A 97 ? ? 00 00 89 D1 80 E1 FD 80 F9 01 0F 94 C1 80 C2 FB 80 FA 02 0F 92 C2 FF C8 31 F6 83 F8 01")
        .Start()
        .Optional()
        .Get();

    return SpawnServerActor ? SpawnServerActor(World) : nullptr;
}

void UWorld::SetNetDriver(UNetDriver* NewDriver)
{
    static auto NetDriver = GetClass()->FindPropertyByName(FName(TEXT("NetDriver")));

    *NetDriver->ContainerPtrToValuePtr<UNetDriver*>(this) = NewDriver;
}

void UWorld::SetNextSwitchCountdown(float InNextSwitchCountdown)
{
    static auto NextSwitchCountdown = Anchor::Offset(TEXT("UWorld::NextSwitchCountdown"))
        .String(TEXT("Server switch level: %s"))
        .Start()
        .Find("subss *")
        .Find("movss [*], xmm*")
        .Or()
        .String(TEXT("Server switch level: %s"))
        .Last("subss *")
        .Find("movss [*], xmm*")
        .Disp();

    if (NextSwitchCountdown > 0)
        *(float*)((uint8_t*)this + NextSwitchCountdown) = InNextSwitchCountdown;
}

FLevelCollection* UWorld::FindCollectionByType(const ELevelCollectionType InType)
{
    static auto FindCollectionByType = Anchor::Optional<FLevelCollection* (*)(UWorld*, ELevelCollectionType)>(TEXT("UWorld::FindCollectionByType"))
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("xor edx, edx; mov rcx, *")
        .Call()
        .Get();
    static auto bInlinedFindCollectionByType = Anchor::Exists()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("call r8")
        .Find("call [rax+0x*]; mov rcx, [r*+0x*]; movsxd *, dword ptr [r*+0x*]; imul *, *, 0x*")
        .Get();

    if (FindCollectionByType && !bInlinedFindCollectionByType)
        return FindCollectionByType(this, InType);

    static auto LevelCollections = Anchor::Offset(TEXT("UWorld::LevelCollections"))
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("call r8")
        .Find("call [rax+0x*]; mov rcx, [r*+0x*]; movsxd *, dword ptr [r*+0x*]; imul *, *, 0x*")
        .Find("mov rcx, [r*+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("call r8")
        .Find("call [rax+0x*]")
        .Find("movsxd rax, dword ptr [r*+0x*]")
        .Find("mov rcx, [r*+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Start()
        .Find("movsxd *, dword ptr [*+0x*]; test *, *; jz *; mov *, [*+0x*]; imul *, *, 0x*; cmp byte ptr [*], 0x0")
        .Find("mov *, [*+0x*]")
        .Disp();

    static auto LevelCollectionSize = Anchor::Offset(TEXT("FLevelCollection size"))
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("call r8")
        .Find("call [rax+0x*]")
        .Find("imul r*, r*, 0x*")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Start()
        .Find("movsxd *, dword ptr [*+0x*]; test *, *; jz *; mov *, [*+0x*]; imul *, *, 0x*; cmp byte ptr [*], 0x0")
        .Find("imul *, *, 0x*")
        .Imm();

    if (LevelCollections <= 0 || LevelCollectionSize <= 0)
        return nullptr;

    auto& Collections = *(TArray<uint8>*)((uint8*)this + LevelCollections);

    for (int32 Index = 0; Index < Collections.Num(); Index++)
    {
        auto Collection = (FLevelCollection*)(Collections.GetData() + Index * LevelCollectionSize);

        if (Collection->GetType() == InType)
            return Collection;
    }

    return nullptr;
}

void UWorld::InitializeActorsForPlay(const FURL& InURL, bool bResetTime, FRegisterComponentContext* Context)
{
    DETOUR(UWorld, InitializeActorsForPlay, Anchor::Hook()
        .If(::Anchor::String(TEXT("Bringing up level for play took: %f")).Start().Get() != ::Anchor::String(TEXT("Loading Map %s")).Start().Get())
        .String(TEXT("Bringing up level for play took: %f"))
        .Start()
        .Optional()
        .Inline());

    if (!GIsClient && !GetNetDriver())
        Listen(const_cast<FURL&>(InURL));

    Original(InURL, bResetTime, Context);
}

void UWorld::UpdateWorldComponents(bool bRerunConstructionScripts, bool bCurrentLevelOnly, FRegisterComponentContext* Context)
{
    DETOUR(UWorld, UpdateWorldComponents, Anchor::Hook()
        .String(TEXT("Loading Map %s"))
        .Start()
        .Find("lea r9, [*]; mov rcx, *; mov r8b, 0x1; xor edx, edx; call 0x*")
        .Find("call 0x*")
        .Or()
        .String(TEXT("Loading Map %s"))
        .Start()
        .Find("lea r9, [*]; mov r8b, 0x1; mov rcx, *; xor edx, edx; call 0x*")
        .Find("call 0x*")
        .Or()
        .String(TEXT("Loading Map %s"))
        .Start()
        .Find("call 0x*; cmp [r*+0x*], r*b; jnl 0x*; mov rax, [r*+0x*]; test rax, rax")
        .Optional()
        .AtCall());

    if (!GIsClient && !GetNetDriver())
    {
        FURL URL{};
        Listen(URL);
    }

    Original(bRerunConstructionScripts, bCurrentLevelOnly, Context);
}

bool UWorld::Listen(FURL& InURL)
{
    DETOUR(UWorld, Listen, Anchor::Hook()
        .String(TEXT("LoadMap: failed to Listen(%s)"))
        .Last("call 0x*; test al, al")
        .Is("call 0x*; test al, al; jnz *")
        .Optional()
        .AtCall());

    if (GetNetDriver())
    {
        GEngine->BroadcastNetworkFailure(this, GetNetDriver(), ENetworkFailure::NetDriverAlreadyExists);
        return false;
    }

    if (GEngine->CreateNamedNetDriver(this, NAME_GameNetDriver, NAME_GameNetDriver))
    {
        SetNetDriver(GEngine->FindNamedNetDriver(this, NAME_GameNetDriver));
        GetNetDriver()->SetWorld(this);

        FLevelCollection* const SourceCollection = FindCollectionByType(ELevelCollectionType::DynamicSourceLevels);

        if (SourceCollection)
            SourceCollection->SetNetDriver(GetNetDriver());

        FLevelCollection* const StaticCollection = FindCollectionByType(ELevelCollectionType::StaticLevels);

        if (StaticCollection)
            StaticCollection->SetNetDriver(GetNetDriver());
    }

    if (GetNetDriver() == nullptr)
    {
        GEngine->BroadcastNetworkFailure(this, nullptr, ENetworkFailure::NetDriverCreateFailure);
        return false;
    }

    FString Error;

    InURL.Port = Config::Port;

    if (!GetNetDriver()->InitListen(this, InURL, false, Error))
    {
        GEngine->BroadcastNetworkFailure(this, GetNetDriver(), ENetworkFailure::NetDriverListenFailure, Error);
        static auto& LogWorld = *Anchor::Data<FLogCategoryBase*>(TEXT("LogWorld"))
            .String(TEXT("LogWorld"), "lea rdx, [0x*]; mov r8b, *; mov r9b, *; call 0x*; lea rcx, [0x*]; call 0x*")
            .Last("lea rcx, [0x*]")
            .Target()
            .Or()
            .String(TEXT("Bringing %s up for play (max tick rate %i) at %s"))
            .Last("movzx *, byte ptr [0x*]")
            .Target()
            .Or()
            .String(TEXT("Bringing %s up for play (max tick rate %i) at %s"))
            .Find("call 0x*; cmp byte ptr [0x*], 0x5")
            .Find("cmp byte ptr [0x*], 0x5")
            .Target()
            .Or()
            .String(TEXT("Bringing %s up for play (max tick rate %i) at %s"))
            .Find("lea rcx, [0x*]; lea rdx, [0x*]; lea r8, [rsp+0x*]; mov r9, r*; call 0x*")
            .Find("lea rdx, [0x*]")
            .Target()
            .Or()
            .String(TEXT("Bringing %s up for play (max tick rate %i) at %s"))
            .Last("cmp al, 0x5; setb al")
            .Last("mov rax, [0x*]; jmp 0x*")
            .Target()
            .Or()
            .String(TEXT("Bringing %s up for play (max tick rate %i) at %s"))
            .Find("mov [rsp+0x20], e*; lea rdx, [0x*]; mov rcx, r*; mov r8, r*; call 0x*")
            .Find("lea rdx, [0x*]")
            .Target()
            .Or()
            .String(TEXT("Bringing %s up for play (max tick rate %i) at %s"))
            .Find("lea rcx, [0x*]")
            .Target()
            .Or()
            .String(TEXT("LogWorld"))
            .Find("lea rcx, [0x*]")
            .Target()
            .Get();

        UE_LOG(LogWorld, Log, TEXT("Failed to listen: %s"), *Error);
        GetNetDriver()->SetWorld(nullptr);
        SetNetDriver(nullptr);

        FLevelCollection* SourceCollection = FindCollectionByType(ELevelCollectionType::DynamicSourceLevels);

        if (SourceCollection)
            SourceCollection->SetNetDriver(nullptr);

        FLevelCollection* StaticCollection = FindCollectionByType(ELevelCollectionType::StaticLevels);

        if (StaticCollection)
            StaticCollection->SetNetDriver(nullptr);

        return false;
    }

    static bool LanPlay = FParse::Param(FCommandLine::Get(), TEXT("lanplay"));

    if (!LanPlay && (GetNetDriver()->GetMaxInternetClientRate() < GetNetDriver()->GetMaxClientRate()) && (GetNetDriver()->GetMaxInternetClientRate() > 2500))
        GetNetDriver()->SetMaxClientRate(GetNetDriver()->GetMaxInternetClientRate());

    GetNetDriver()->SetClampListenServerTickRate(true);

    SetNextSwitchCountdown(GetNetDriver()->GetServerTravelPause());

    return true;
}

void UWorld::BeginTearingDown()
{
    DETOUR(UWorld, BeginTearingDown, Anchor::Hook()
        .If(::Anchor::String(TEXT("BeginTearingDown for %s")).Start().Get() != ::Anchor::String(TEXT("LoadMap: %s")).Start().Get())
        .String(TEXT("BeginTearingDown for %s"))
        .Start()
        .Or()
        .If(::Anchor::String(TEXT("BeginTearingDown called twice for %s!")).Start().Get() != ::Anchor::String(TEXT("Loading Map %s")).Start().Get())
        .String(TEXT("BeginTearingDown called twice for %s!"))
        .Start()
        .Optional()
        .Inline());

    Original();

    auto LocalPlayer = UGameEngine::FrontendPlayer;
    auto PlayerController = LocalPlayer ? LocalPlayer->GetPlayerController() : nullptr;

    if (!PlayerController || PlayerController->GetWorld() != this)
        return;

    UGameEngine::FrontendPlayer = nullptr;

    if (auto Pawn = PlayerController->GetPawn())
        Pawn->Destroy(true);

    PlayerController->Destroy(true);
}

bool UWorld::AreActorsInitialized() const
{
    static auto AreActorsInitialized = Anchor::Function<bool (*)(const UWorld*)>(TEXT("UWorld::AreActorsInitialized"))
        .Pattern("33 C0 38 81 ? ? 00 00 7D ? 48 8B 49 30 48 85 C9 74 ? 39 81 ? ? 00 00 74 ? B0 01 C3")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortTimeOfDayManager:UpdatePostProcessVolumes"))
        .Find("mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("80 B9 ? ? 00 00 00 7D ? 48 8B 41 30 48 85 C0 74 ? 83 B8 ? ? 00 00 00 74 ? B0 01 C3 32 C0 C3")
        .Or()
        .Pattern("F6 81 ? ? 00 00 40 74 ? 48 8B 41 38 48 85 C0 74 ? 83 78 ? 00 0F 95 C0")
        .Or()
        .Pattern("F6 81 ? ? 00 00 40 74 ? 48 8B 41 ? 48 85 C0 74 ? 83 B8 ? ? 00 00 00 0F 95 C0")
        .Get();

    return AreActorsInitialized(this);
}

UWorld::FOnActorsInitialized& UWorld::GetOnActorsInitialized()
{
    static auto OnActorsInitialized = Anchor::Offset(TEXT("UWorld::OnActorsInitialized"))
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea rcx, [*+0x*]; lea rdx, [*]; mov [*], *; mov [*], *; call 0x*; lea rdx, [*]; lea rcx, [0x*]; call 0x*")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea rcx, [*+0x*]; mov [*], *; lea rdx, [*]; mov [*], *; call 0x*; lea rdx, [*]; lea rcx, [0x*]; call 0x*")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea rcx, [*+0x*]; lea rdx, [*]; mov [*], *; mov [*], *; call 0x*; mov ecx, [0x*]")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea rcx, [*+0x*]; mov [*], *; lea rdx, [*]; mov byte ptr [*], 0x1; call 0x*; lea rdx, [*]; lea rcx, [0x*]; call 0x*")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea rcx, [*+0x*]; mov byte ptr [*], 0x1; lea rdx, [*]; call 0x*; lea rcx, [0x*]; lea rdx, [*]; call 0x*")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea rcx, [*+0x*]; mov byte ptr [*], 0x1; lea rdx, [*]; call 0x*; lea rdx, [*]; lea rcx, [0x*]; call 0x*")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea rcx, [*+0x*]; mov [*], *; mov byte ptr [*], 0x1; lea rdx, [*]; call 0x*; lea rcx, [0x*]; lea rdx, [*]; call 0x*")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea r*, [r*+0x*]; mov r*b, [*]; inc [r*+0x14]")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("mov r*b, *; lea r*, [r*+0x*]; inc [r*+0x14]")
        .Find("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea r*, [r*+0x*]; mov r*b, [*]; mov r*b, r*b; inc [r*+0x14]")
        .Or()
        .String(TEXT("Bringing up level for play took: %f"))
        .Last("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*; lea rcx, [0x*]; mov rdx, r*; call 0x*")
        .Disp();

    return *(FOnActorsInitialized*)((uint8*)this + OnActorsInitialized);
}
