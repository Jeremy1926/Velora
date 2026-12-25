#include "pch.h"
#include "Athena/FortGameStateAthena.h"
#include "Config.h"
#include "Athena/AI/AthenaAISystem.h"
#include "Athena/FortGameModeAthena.h"
#include "Athena/GameStateComponents/FortGameStateComponent_BattleRoyaleGamePhaseLogic.h"
#include "Athena/FortSafeZoneIndicator.h"
#include "Athena/Vehicles/FortAthenaVehicleSpawner.h"
#include "Athena/Vehicles/FortVehicleManager.h"
#include "Building/BuildingContainer.h"
#include "Building/BuildingItemWeaponUpgradeActor.h"
#include "FortAthenaLivingWorldManager.h"
#include "FortAthenaLivingWorldVolume.h"
#include "FortGameFeatureData.h"
#include "GameDataBR.h"
#include "Items/FortLootPackage.h"
#include "Online/FortPlaylistManager.h"
#include "Kismet/GameplayStatics.h"
#include "HAL/IConsoleManager.h"
#include "Engine/CurveTable.h"
#include "Engine/World.h"
#include "Math/UnrealMathUtility.h"
#include "Misc/CoreMiscDefines.h"
#include "Templates/Casts.h"
#include "UObject/AssetPtr.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

PATCH(AFortGameStateAthena, BeginPlay, Anchor::Patch()
    .String(TEXT("GS BeginPlay"))
    .Optional()
    .Start()
    .Find("mov dl, 0x1; mov rcx, rax; mov r8, [rax]; call [r8+0x50]")
    .Or()
    .String(TEXT("GS BeginPlay"))
    .Start()
    .Find("mov dl, 0x1; mov r8, [rcx+0x50]; mov rcx, rax; call r8")
    .Or()
    .String(TEXT("GS BeginPlay"))
    .Start()
    .Find("mov r8, [rax]; mov dl, 0x1; mov rcx, rax; call [r8+0x50]")
    .Or()
    .String(TEXT("GS BeginPlay"))
    .Start()
    .Find("mov dl, r*b; mov r8, [rcx+0x50]; mov rcx, rax; call r8")
    .Or()
    .String(TEXT("GS BeginPlay"))
    .Start()
    .Find("mov dl, r*b; mov r8, [rcx+0x58]; mov rcx, rax; call r8")
    .Or()
    .String(TEXT("GS BeginPlay"))
    .Start()
    .Find("mov rcx, [rax]; mov r8, [rcx+0x50]; mov dl, r*b; mov rcx, rax; call r8")
    .Or()
    .String(TEXT("GS BeginPlay"))
    .Start()
    .Find("mov dl, r*b; mov rcx, [rax]; mov r8, [rcx+0x50]; mov rcx, rax; call r8")
    .Or()
    .String(TEXT("GS BeginPlay"))
    .Start()
    .Find("mov r8, [rcx+0x40]; mov rcx, rax; call r8; test rax, rax; jz 0x*")
    .Find("jz 0x*")
    .Or()
    .String(TEXT("GS BeginPlay"))
    .Start()
    .Find("jz 0x*; mov r8, [rax]; mov rcx, rax; mov dl, 0x1; call [r8+0x58]")
    .JumpOver("call *"))

template<>
UEnum* StaticEnum<EAthenaGamePhaseStep>()
{
    static auto Enum = (UEnum*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.EAthenaGamePhaseStep"));

    return Enum;
}

UClass* AFortGameStateAthena::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGameStateAthena"));

    return Class;
}

AFortGameplayMutator* AFortGameStateAthena::GetMutatorByClass_Implementation(const AActor* ContextActor, TSubclassOf<AFortGameplayMutator> MutatorClass)
{
    static auto GetMutatorByClass = Anchor::VirtualFunction<AFortGameplayMutator* (*)(AFortGameStateAthena*, const AActor*, TSubclassOf<AFortGameplayMutator>)>(TEXT("AFortGameStateAthena::GetMutatorByClass_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetMutatorByClass"))
        .Find("setnz *")
        .Find("add [*+0x20], *; cmp byte ptr [0x*], 0x0; mov rax, [r*]; mov rbx, [rax+0x*]")
        .Find("mov rbx, [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetMutatorByClass"))
        .Find("setnz *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetMutatorByClass"))
        .Find("setnz *")
        .Find("mov *, [rax+0x*]")
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetMutatorByClass"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov rcx, *; call *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetMutatorByClass"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov [r8], *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetMutatorByClass"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; call r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetMutatorByClass"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov rdx, *; mov rcx, *; call r*")
        .Get();

    if (bClassByAddress)
        return GetMutatorByClass.As<AFortGameplayMutator* (*)(AFortGameStateAthena*, const AActor*, const TSubclassOf<AFortGameplayMutator>*)>()(this, ContextActor, &MutatorClass);

    return GetMutatorByClass(this, ContextActor, MutatorClass);
}

TMulticastDelegate<void, APlayerState*>* AFortGameStateAthena::GetNotifyOnPlayerStateAdded()
{
    static auto NotifyOnPlayerStateAdded = Anchor::Data<TMulticastDelegate<void, APlayerState*>*>(TEXT("AFortGameStateAthena::NotifyOnPlayerStateAdded"))
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortGameStateAthena"), "mov [rsp+0x8], rbx; mov [rsp+0x18], rbp; mov [rsp+0x20], rsi; push rdi; sub rsp, 0x20; mov rsi, rcx; mov rbx, rdx; lea rcx, [0x*]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortGameStateAthena"), "mov [rsp+0x8], rbx; mov [rsp+0x18], rbp; mov [rsp+0x20], rsi; push rdi; sub rsp, 0x20; mov rbp, rcx; mov rbx, rdx; lea rcx, [0x*]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortGameStateAthena"), "mov [rsp+0x8], rbx; mov [rsp+0x18], rbp; push rsi; push rdi; push r14; sub rsp, 0x20; mov eax, [0x*]; mov rbx, rdx")
        .Find("jns 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortGameStateAthena"), "mov [rsp+0x8], rbx; mov [rsp+0x18], rbp; push rsi; push rdi; push r14; sub rsp, 0x20; mov rbp, rcx; mov rbx, rdx; lea rcx, [0x*]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortGameStateAthena"), "mov rax, rsp; mov [rax+0x8], rbx; mov [rax+0x10], rbp; mov [rax+0x18], rsi; mov [rax+0x20], rdi; push r14; sub rsp, 0x20; mov rbp, rcx; mov rbx, rdx; lea rcx, [0x*]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortGameStateAthena"), "mov [rsp+0x10], rbx; mov [rsp+0x18], rbp; mov [rsp+0x20], rsi; push rdi; sub rsp, 0x20; mov rbp, rcx; mov rbx, rdx; lea rcx, [0x*]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return NotifyOnPlayerStateAdded;
}

TMulticastDelegate<void, APlayerState*>* AFortGameStateAthena::GetNotifyOnPlayerStateRemoved()
{
    auto NotifyOnPlayerStateAdded = GetNotifyOnPlayerStateAdded();

    return NotifyOnPlayerStateAdded ? NotifyOnPlayerStateAdded + 1 : nullptr;
}

EAthenaGamePhase AFortGameStateAthena::GetGamePhase() const
{
    static auto GamePhase = GetClass()->FindPropertyByName(FName(TEXT("GamePhase")));

    if (!GamePhase)
    {
        auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this);

        return GamePhaseLogic ? GamePhaseLogic->GetGamePhase() : EAthenaGamePhase::None;
    }

    return *GamePhase->ContainerPtrToValuePtr<EAthenaGamePhase>(this);
}

int32 AFortGameStateAthena::GetTeamsLeft() const
{
    static auto TeamsLeft = GetClass()->FindPropertyByName(FName(TEXT("TeamsLeft")));

    return *TeamsLeft->ContainerPtrToValuePtr<int32>(this);
}

EAthenaGamePhaseStep AFortGameStateAthena::GetGamePhaseStep() const
{
    static auto GamePhaseStep = GetClass()->FindPropertyByName(FName(TEXT("GamePhaseStep")));

    if (!GamePhaseStep)
    {
        auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this);

        return GamePhaseLogic ? GamePhaseLogic->GetGamePhaseStep() : EAthenaGamePhaseStep{};
    }

    return *GamePhaseStep->ContainerPtrToValuePtr<EAthenaGamePhaseStep>(this);
}

int32 AFortGameStateAthena::GetSafeZonePhase() const
{
    static auto SafeZonePhase = GetClass()->FindPropertyByName(FName(TEXT("SafeZonePhase")));
    static auto bPlaylistStoppedSafeZonePhases = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bPlaylistStoppedSafeZonePhases")));

    if (!SafeZonePhase)
    {
        auto SafeZoneIndicator = GetSafeZoneIndicator();

        return SafeZoneIndicator ? FMath::Max(SafeZoneIndicator->GetCurrentPhase() + (bPlaylistStoppedSafeZonePhases && bPlaylistStoppedSafeZonePhases->GetPropertyValue_InContainer(this) ? 1 : 0), 0) : 0;
    }

    return *SafeZonePhase->ContainerPtrToValuePtr<uint8>(this);
}

AFortSafeZoneIndicator* AFortGameStateAthena::GetSafeZoneIndicator() const
{
    static auto SafeZoneIndicator = GetClass()->FindPropertyByName(FName(TEXT("SafeZoneIndicator")));

    if (!SafeZoneIndicator)
    {
        auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this);

        return GamePhaseLogic ? GamePhaseLogic->GetSafeZoneIndicator() : nullptr;
    }

    return *SafeZoneIndicator->ContainerPtrToValuePtr<AFortSafeZoneIndicator*>(this);
}

void AFortGameStateAthena::SetSafeZoneIndicator(AFortSafeZoneIndicator* InSafeZoneIndicator)
{
    static auto SafeZoneIndicator = GetClass()->FindPropertyByName(FName(TEXT("SafeZoneIndicator")));

    if (SafeZoneIndicator)
        *SafeZoneIndicator->ContainerPtrToValuePtr<AFortSafeZoneIndicator*>(this) = InSafeZoneIndicator;
}

float AFortGameStateAthena::GetSafeZonePauseTime() const
{
    static auto SafeZonePauseTime = GetClass()->FindPropertyByName(FName(TEXT("SafeZonePauseTime")));

    return SafeZonePauseTime ? *SafeZonePauseTime->ContainerPtrToValuePtr<float>(this) : -1.0f;
}

bool AFortGameStateAthena::IsSafeZoneTimerPaused() const
{
    static auto IsSafeZoneTimerPaused = Anchor::VirtualFunction<bool (*)(const AFortGameStateAthena*)>(TEXT("AFortGameStateAthena::IsSafeZoneTimerPaused"))
        .String(TEXT("AFortGameStateAthena::StartPlaylistTimer(%f) Set PlaylistSecondsRemainingCount to: %d"))
        .Start()
        .Find("call [rax+0x*]; test al, al")
        .Get();

    return IsSafeZoneTimerPaused(this);
}

void AFortGameStateAthena::SetSafeZoneTimerPaused(bool bPaused)
{
    DETOUR(AFortGameStateAthena, SetSafeZoneTimerPaused, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(AFortSafeZoneIndicator, OnSafeZoneTimerPauseChanged))
        .String(TEXT("PAUSESAFEZONE"))
        .Find("setz dl; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov dl, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Inline());

    const bool bWasPaused = IsSafeZoneTimerPaused();

    Original(bPaused);

    if (bWasPaused == bPaused)
        return;

    if (auto SafeZoneIndicator = GetSafeZoneIndicator())
        SafeZoneIndicator->OnSafeZoneTimerPauseChanged(bPaused && GetSafeZonePauseTime() >= 0.0f);
}

void AFortGameStateAthena::StartPlaylistTimer(float Seconds, bool bOption)
{
    DETOUR(AFortGameStateAthena, StartPlaylistTimer, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(AFortSafeZoneIndicator, OnSafeZoneTimerPauseChanged))
        .String(TEXT("AFortGameStateAthena::StartPlaylistTimer(%f) Set PlaylistSecondsRemainingCount to: %d"))
        .Start()
        .Optional()
        .Inline());

    static auto PlaylistSecondsRemainingCount = (int32)Anchor::Offset(TEXT("AFortGameStateAthena::PlaylistSecondsRemainingCount"))
        .String(TEXT("AFortGameStateAthena::StartPlaylistTimer(%f) Set PlaylistSecondsRemainingCount to: %d"))
        .Start()
        .Find("cvttss2si eax, xmm0")
        .Find("*")
        .Or()
        .String(TEXT("AFortGameStateAthena::StartPlaylistTimer(%f) Set PlaylistSecondsRemainingCount to: %d"))
        .Start()
        .Find("cvttss2si r9d, xmm0")
        .Find("*")
        .Disp();

    Original(Seconds, bOption);

    if (PlaylistSecondsRemainingCount <= 0 || *(int32*)((uint8_t*)this + PlaylistSecondsRemainingCount) <= 0 || !IsSafeZoneTimerPaused())
        return;

    if (auto SafeZoneIndicator = GetSafeZoneIndicator())
        SafeZoneIndicator->OnSafeZoneTimerPauseChanged(GetSafeZonePauseTime() >= 0.0f);
}

const void* AFortGameStateAthena::GetGamePhaseLogicSafeZoneInterface() const
{
    static auto SafeZoneInterface = Anchor::Offset(TEXT("UFortGameStateComponent_BattleRoyaleGamePhaseLogic::SafeZoneInterface"))
        .If(::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortSafeZoneBlueprintLibrary:GetSafeZoneNextCenter")).Find("call [rax+0x60]").Get())
        .Native(TEXT("/Script/FortniteGame.FortSafeZoneBlueprintLibrary:GetGlobalSafeZoneInterface"))
        .Find("lea rdx, [rax+0x*]")
        .Or()
        .If(::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortSafeZoneBlueprintLibrary:GetSafeZoneNextCenter")).Find("call [rax+0x60]").Get())
        .Native(TEXT("/Script/FortniteGame.FortSafeZoneBlueprintLibrary:GetGlobalSafeZoneInterface"))
        .Find("jnz 0x*")
        .Target()
        .Find("add r*, 0x*")
        .Optional()
        .Get();

    if (!UFortAthenaLivingWorldManager::HasEventRuntimes() && (SafeZoneInterface <= 0 || GetSafeZoneInterface()))
        return nullptr;

    auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this);

    return GamePhaseLogic ? (const uint8*)GamePhaseLogic + (SafeZoneInterface > 0 ? SafeZoneInterface : UActorComponent::StaticClass()->GetPropertiesSize()) : nullptr;
}

const void* AFortGameStateAthena::GetSafeZoneInterface() const
{
    static auto SafeZoneInterface = Anchor::Offset(TEXT("AFortGameStateAthena::SafeZoneInterface"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetValidLocation"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/LagerRuntime.Default__FortAthenaPatrolPathPointProvider"), TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface"))
        .Find("call 0x*")
        .Target()
        .Find("add rcx, 0x*")
        .Imm();

    return SafeZoneInterface > 0 ? (const uint8*)this + SafeZoneInterface : nullptr;
}

EFortSafeZoneState AFortGameStateAthena::GetSafeZoneState() const
{
    static auto GetSafeZoneState = Anchor::VirtualFunction<EFortSafeZoneState (*)(const void*)>(TEXT("AFortGameStateAthena::GetSafeZoneState"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetValidLocation"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/LagerRuntime.Default__FortAthenaPatrolPathPointProvider"), TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface"))
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Get();

    if (auto GamePhaseLogicSafeZoneInterface = GetGamePhaseLogicSafeZoneInterface())
        return (*(EFortSafeZoneState (***)(const void*))GamePhaseLogicSafeZoneInterface)[0x20 / sizeof(void*)](GamePhaseLogicSafeZoneInterface);

    auto SafeZoneInterface = GetSafeZoneInterface();

    return SafeZoneInterface ? GetSafeZoneState(SafeZoneInterface) : EFortSafeZoneState::None;
}

FVector AFortGameStateAthena::GetSafeZoneCenter() const
{
    static auto GetSafeZoneCenter = Anchor::VirtualFunction<TGameValue<FVector>* (*)(const void*, TGameValue<FVector>*)>(TEXT("AFortGameStateAthena::GetSafeZoneCenter"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetValidLocation"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/LagerRuntime.Default__FortAthenaPatrolPathPointProvider"), TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface"))
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Get();

    TGameValue<FVector> SafeZoneCenter;

    if (auto GamePhaseLogicSafeZoneInterface = GetGamePhaseLogicSafeZoneInterface())
        (*(void (***)(const void*, TGameValue<FVector>*))GamePhaseLogicSafeZoneInterface)[0x50 / sizeof(void*)](GamePhaseLogicSafeZoneInterface, &SafeZoneCenter);
    else if (auto SafeZoneInterface = GetSafeZoneInterface())
        GetSafeZoneCenter(SafeZoneInterface, &SafeZoneCenter);

    return SafeZoneCenter.Get();
}

float AFortGameStateAthena::GetSafeZoneRadius() const
{
    static auto GetSafeZoneRadius = Anchor::VirtualFunction<float (*)(const void*)>(TEXT("AFortGameStateAthena::GetSafeZoneRadius"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetValidLocation"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/LagerRuntime.Default__FortAthenaPatrolPathPointProvider"), TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface"))
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 3)
        .Get();

    if (auto GamePhaseLogicSafeZoneInterface = GetGamePhaseLogicSafeZoneInterface())
        return (*(float (***)(const void*))GamePhaseLogicSafeZoneInterface)[0x48 / sizeof(void*)](GamePhaseLogicSafeZoneInterface);

    auto SafeZoneInterface = GetSafeZoneInterface();

    return SafeZoneInterface ? GetSafeZoneRadius(SafeZoneInterface) : 0.0f;
}

UObject* AFortGameStateAthena::GetCurrentPlaylist() const
{
    static auto CurrentPlaylistData = GetClass()->FindPropertyByName(FName(TEXT("CurrentPlaylistData")));
    static auto CurrentPlaylistInfo = GetClass()->FindPropertyByName(FName(TEXT("CurrentPlaylistInfo")));
    static auto BasePlaylist = CurrentPlaylistInfo ? ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.PlaylistPropertyArray")))->FindPropertyByName(FName(TEXT("BasePlaylist"))) : nullptr;
    static auto OverridePlaylist = CurrentPlaylistInfo ? ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.PlaylistPropertyArray")))->FindPropertyByName(FName(TEXT("OverridePlaylist"))) : nullptr;

    if (!CurrentPlaylistInfo)
        return *CurrentPlaylistData->ContainerPtrToValuePtr<UObject*>(this);

    auto PlaylistInfo = CurrentPlaylistInfo->ContainerPtrToValuePtr<void>(this);

    if (OverridePlaylist && *OverridePlaylist->ContainerPtrToValuePtr<UObject*>(PlaylistInfo))
        return *OverridePlaylist->ContainerPtrToValuePtr<UObject*>(PlaylistInfo);

    return *BasePlaylist->ContainerPtrToValuePtr<UObject*>(PlaylistInfo);
}

int32 AFortGameStateAthena::GetAvgPlayerMMR() const
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
        .Find("setnz *; add r*, r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
        .Find("cmp byte ptr [0x*], 0x0; mov eax, 0x*; jz 0x*; mov eax, [0x*]")
        .Get();

    if (bInlined)
    {
        static auto DefaultMMR = (int32)Anchor::Offset(TEXT("AFortGameStateAthena::GetAvgPlayerMMR default"))
            .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
            .Find("add [*+0x20], *")
            .Find("mov eax, 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
            .Find("setnz *; add r*, r*")
            .Find("mov eax, 0x*")
            .Imm();

        static auto bOverrideMMR = Anchor::Data<const uint8*>(TEXT("AFortGameStateAthena::GetAvgPlayerMMR override"))
            .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
            .Find("add [*+0x20], *")
            .Find("cmp byte ptr [0x*], 0x0")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
            .Find("setnz *; add r*, r*")
            .Find("cmp byte ptr [0x*], 0x0")
            .Target()
            .Get();

        static auto OverrideMMR = Anchor::Data<const int32*>(TEXT("AFortGameStateAthena::GetAvgPlayerMMR value"))
            .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
            .Find("add [*+0x20], *")
            .Find("cmovnz eax, [0x*]")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
            .Find("setnz *; add r*, r*")
            .Find("cmovnz eax, [0x*]")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
            .Find("cmp byte ptr [0x*], 0x0; mov eax, 0x*; jz 0x*; mov eax, [0x*]")
            .Find("mov eax, [0x*]")
            .Target()
            .Get();

        return bOverrideMMR && OverrideMMR && *bOverrideMMR ? *OverrideMMR : DefaultMMR;
    }

    static auto GetAvgPlayerMMR = Anchor::Function<int32 (*)(const AFortGameStateAthena*)>(TEXT("AFortGameStateAthena::GetAvgPlayerMMR"))
        .Native(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAvgPlayerMMR"))
        .Get();

    return GetAvgPlayerMMR(this);
}

AFortAthenaMapInfo* AFortGameStateAthena::GetMapInfo() const
{
    static auto MapInfo = GetClass()->FindPropertyByName(FName(TEXT("MapInfo")));

    return MapInfo ? *MapInfo->ContainerPtrToValuePtr<AFortAthenaMapInfo*>(this) : nullptr;
}

void AFortGameStateAthena::PostInitializeComponents()
{
    DETOUR(AFortGameStateAthena, PostInitializeComponents, Anchor::Hook()
        .String(TEXT("UEFNProjectsComponent"))
        .Start()
        .Inline());

    Original();

    static auto BattleRoyaleGamePhaseLogicClass = StaticClass()->FindPropertyByName(FName(TEXT("BattleRoyaleGamePhaseLogicClass")));

    if (!BattleRoyaleGamePhaseLogicClass || !HasAuthority() || FindComponentByClass<UFortGameStateComponent_BattleRoyaleGamePhaseLogic>())
        return;

    if (UClass* GamePhaseLogicClass = *BattleRoyaleGamePhaseLogicClass->ContainerPtrToValuePtr<TSubclassOf<UFortGameStateComponent_BattleRoyaleGamePhaseLogic>>(this))
        NewObject<UFortGameStateComponent_BattleRoyaleGamePhaseLogic>(this, GamePhaseLogicClass, FName(TEXT("GamePhaseLogic")))->RegisterComponent();
}

void AFortGameStateAthena::OnPlaylistLootTableAssetsDataLoadCompleted()
{
    DETOUR(AFortGameStateAthena, OnPlaylistLootTableAssetsDataLoadCompleted, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicleSpawner:SpawnVehicle")) || ABuildingItemWeaponUpgradeActor::StaticClass())
        .FieldPattern("66 C7 ? %o 01 00", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Start()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicleSpawner:SpawnVehicle")) || ABuildingItemWeaponUpgradeActor::StaticClass())
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 48 8B BB", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Start()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Start()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 48 8B CB C6 83 %o 01 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Start()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 ? 8B CB C6 83 %o 01 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Start()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicleSpawner:SpawnVehicle")) || ABuildingItemWeaponUpgradeActor::StaticClass())
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 ? 8B BB", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Start()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicleSpawner:SpawnVehicle")) || ABuildingItemWeaponUpgradeActor::StaticClass())
        .String(TEXT("Playlist loot table data load completed."))
        .FieldFind("mov byte ptr [*+%x], 0x1", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Start()
        .Inline());

    static auto bBroadcastsCurrentPlaylistLoaded = Anchor::Exists()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 48 8B CB C6 83 %o 01 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 ? 8B BB ? ? 00 00 ? 85 FF 75 ? ? 8B BB ? ? 00 00 ? 85 FF 74 ? ? 8B CB ? 8D 54 24 ? E8 ? ? ? ? ? 8B C0 8B 57 ? ? 8D 8B ? ? 00 00 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 ? 8B CB C6 83 %o 01 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 ? 8B BB ? ? 00 00 ? 85 FF 75 ? ? 8B BB ? ? 00 00 ? 85 FF 74 ? ? 8D 54 24 ? ? 8B CB E8 ? ? ? ? 8B 57 ? ? 8B C0 ? 8D 8B ? ? 00 00 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 ? 8B BB ? ? 00 00 ? 85 FF 75 ? ? 8B BB ? ? 00 00 ? 85 FF 74 ? ? 8B CB ? 8D 54 24 ? E8 ? ? ? ? ? 8D 8B ? ? 00 00 8B 57 ? ? 8B C0 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 ? 8B BB ? ? 00 00 ? 85 FF 75 ? ? 8B BB ? ? 00 00 ? 85 FF 74 ? ? 8D 54 24 ? ? 8B CB E8 ? ? ? ? ? 8B C0 8B 57 ? ? 8D 8B ? ? 00 00 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 ? 8B BB ? ? 00 00 ? 85 FF 75 ? ? 8B BB ? ? 00 00 ? 85 FF 74 ? ? 8D 54 24 ? ? 8B CB E8 ? ? ? ? ? 8D 8B ? ? 00 00 8B 57 ? ? 8B C0 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 ? 8B BB ? ? 00 00 ? 85 FF 75 ? ? 8B BB ? ? 00 00 ? 85 FF 74 ? ? 8B CB ? 8D 54 24 ? E8 ? ? ? ? 8B 57 ? ? 8D 8B ? ? 00 00 ? 8B C0 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .FieldPattern("C6 83 ? ? 00 00 00 C6 83 %o 01 ? 8B BB ? ? 00 00 ? 85 FF 75 ? ? 8B BB ? ? 00 00 ? 85 FF 74 ? ? 8D 54 24 ? ? 8B CB E8 ? ? ? ? 8B 57 ? ? 8D 8B ? ? 00 00 ? 8B C0 E8", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .String(TEXT("Playlist loot table data load completed."))
        .FieldFind("lea rbx, [rsi+%x]", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("OnCurrentPlaylistLoaded"))))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .String(TEXT("Playlist loot table data load completed."))
        .FieldFind("lea rdi, [rsi+%x]", AFortGameStateAthena::StaticClass()->FindPropertyByName(FName(TEXT("OnCurrentPlaylistLoaded"))))
        .Get();

    if (UFortAthenaLivingWorldManager::GetEventInstancesOffset() > 0 || UFortAthenaLivingWorldManager::HasEventRuntimes())
    {
        auto LagerManagerClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Lager/Lager/LagerManager.LagerManager_C"));
        auto LivingWorldManager = (UFortAthenaLivingWorldManager*)FindComponentByClass(UFortAthenaLivingWorldManager::StaticClass());

        if (!LivingWorldManager && LagerManagerClass && UFortAthenaLivingWorldManager::HasEventRuntimes() && HasAuthority())
            LivingWorldManager = (UFortAthenaLivingWorldManager*)AddComponentByClass(LagerManagerClass, false, FTransform::Identity, false);

        if (Config::bLogLivingWorld)
            UE_LOG(LogVelora, Log, TEXT("LivingWorld manager: %s"), LivingWorldManager ? *LivingWorldManager->GetName() : TEXT("missing"));

        if (LivingWorldManager)
        {
            LivingWorldManager->SetCachedGameState(this);

            if (auto CachedWorld = LivingWorldManager->GetCachedWorld())
                *CachedWorld = GetWorld();

            auto& PrimaryComponentTick = LivingWorldManager->GetPrimaryComponentTick();

            if (DETOUR_ORIGINAL(UFortAthenaLivingWorldManager, TickComponent) && !PrimaryComponentTick.GetbCanEverTick())
            {
                PrimaryComponentTick.SetbCanEverTick(true);
                PrimaryComponentTick.SetbStartWithTickEnabled(true);
                LivingWorldManager->RegisterComponentTickFunctions(true);
            }

            FScriptDelegate OnCurrentPlaylistLoadedDelegate;
            OnCurrentPlaylistLoadedDelegate.BindUFunction(LivingWorldManager, FName(TEXT("OnCurrentPlaylistLoaded")));
            GetOnCurrentPlaylistLoaded().AddUnique(OnCurrentPlaylistLoadedDelegate);

            TArray<AActor*> LivingWorldVolumes;
            UGameplayStatics::GetAllActorsOfClass(this, AFortAthenaLivingWorldVolume::StaticClass(), LivingWorldVolumes);

            for (auto LivingWorldVolume : LivingWorldVolumes)
            {
                FScriptDelegate VolumeOnCurrentPlaylistLoadedDelegate;
                VolumeOnCurrentPlaylistLoadedDelegate.BindUFunction(LivingWorldVolume, FName(TEXT("OnCurrentPlaylistLoaded")));
                GetOnCurrentPlaylistLoaded().AddUnique(VolumeOnCurrentPlaylistLoadedDelegate);
            }
        }
    }

    if (!bBroadcastsCurrentPlaylistLoaded)
    {
        if (auto GameMode = Cast<AFortGameModeAthena>(GetWorld()->GetAuthGameMode()))
            GameMode->PerformAsyncLoadForGameFeatureLootData();
    }

    RollLootGroups();

    Original();

    if (UFortAthenaLivingWorldManager::HasEventRuntimes())
    {
        auto LivingWorldManager = (UFortAthenaLivingWorldManager*)FindComponentByClass(UFortAthenaLivingWorldManager::StaticClass());

        if (LivingWorldManager && LivingWorldManager->GetConfig() && !LivingWorldManager->IsComponentTickEnabled())
            LivingWorldManager->RegisterStaticPointProviders();
    }

    TArray<AActor*> BuildingContainers;
    UGameplayStatics::GetAllActorsOfClass(this, ABuildingContainer::StaticClass(), BuildingContainers);

    for (auto Actor : BuildingContainers)
    {
        auto BuildingContainer = (ABuildingContainer*)Actor;

        if (BuildingContainer->GetStartAlreadySearched_Athena())
            BuildingContainer->SpawnLoot(nullptr);
    }

    if (StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaVehicleSpawner:SpawnVehicle")))
    {
        AFortVehicleManager* VehicleManager = nullptr;

        if (AFortVehicleManager::GetVehicleManager(this, VehicleManager))
        {
            VehicleManager->UpdateVehicleSpawns();
        }
        else
        {
            TArray<AActor*> VehicleSpawners;
            UGameplayStatics::GetAllActorsOfClass(this, AFortAthenaVehicleSpawner::StaticClass(), VehicleSpawners);

            for (auto VehicleSpawner : VehicleSpawners)
                ((AFortAthenaVehicleSpawner*)VehicleSpawner)->CheckForSelfSpawn();
        }
    }

    if (bBroadcastsCurrentPlaylistLoaded)
        return;

    if (ABuildingItemWeaponUpgradeActor::StaticClass())
    {
        TArray<AActor*> WeaponUpgradeActors;
        UGameplayStatics::GetAllActorsOfClass(this, ABuildingItemWeaponUpgradeActor::StaticClass(), WeaponUpgradeActors);

        for (auto WeaponUpgradeActor : WeaponUpgradeActors)
            ((ABuildingItemWeaponUpgradeActor*)WeaponUpgradeActor)->AthenaPostApplyPlaylistDataTables();
    }
}

void AFortGameStateAthena::ApplyPlaylistDataTables()
{
    DETOUR(AFortGameStateAthena, ApplyPlaylistDataTables, Anchor::Hook()
        .If(!::Anchor::Exists().String(TEXT("Default.Parachute.DeployTraceForGroundDistance")).Get())
        .String(TEXT("PLAYLIST: Preparing to apply Data Tables and Curves in AFortGameModeAthena::ApplyPlaylistDataTables(), PlaylistName is %s (Server Only)"))
        .Start()
        .Optional()
        .Inline());

    Original();

    static auto AthenaGameDataTable = GetClass()->FindPropertyByName(FName(TEXT("AthenaGameDataTable")));
    auto GameData = AthenaGameDataTable ? *AthenaGameDataTable->ContainerPtrToValuePtr<UCurveTable*>(this) : nullptr;

    if (!GameData)
        return;

    static const FString GliderRedeployContext(TEXT("HotfixWorkAround for Glider Redeploy"));
    static const FString AutoDeployContext(TEXT("HotfixWorkAround for Auto Deploy Height from Bus"));
    static const FString NeutralEditingContext(TEXT("HotfixWorkAround for Allow Neutral Editing"));
    static const FString RebootVanContext(TEXT("HotfixWorkAround for Spawn Reboot Van Hotfix"));

    auto Apply = [this, GameData](const TCHAR* RowName, const FString& ContextString, const TCHAR* PropertyName)
    {
        auto Property = GetClass()->FindPropertyByName(FName(PropertyName));

        if (auto Curve = GameData->FindCurve(FName(RowName), ContextString); Curve && Property)
            *Property->ContainerPtrToValuePtr<float>(this) = Curve->Eval(0.0f);
    };

    Apply(TEXT("Default.GliderRedeploy.CanRedeploy"), GliderRedeployContext, TEXT("DefaultGliderRedeployCanRedeploy"));
    Apply(TEXT("Default.RedeployGlider.LateralVelocityMult"), GliderRedeployContext, TEXT("DefaultRedeployGliderLateralVelocityMult"));
    Apply(TEXT("Default.RedeployGlider.HeightLimit"), GliderRedeployContext, TEXT("DefaultRedeployGliderHeightLimit"));
    Apply(TEXT("Default.Parachute.DeployTraceForGroundDistance"), AutoDeployContext, TEXT("DefaultParachuteDeployTraceForGroundDistance"));
    Apply(TEXT("AllowNeutralEditing"), NeutralEditingContext, TEXT("DefaultAllowNeutralWallEditing"));
    Apply(TEXT("Default.SCMachine.HotfixOn"), RebootVanContext, TEXT("DefaultRebootMachineHotfix"));
    Apply(TEXT("SignalInStormRegenSpeedCN"), GliderRedeployContext, TEXT("SignalInStormRegenSpeed"));
    Apply(TEXT("SignalInStormLostSpeedCN"), GliderRedeployContext, TEXT("SignalInStormLostSpeed"));

    if (auto Curve = GameData->FindCurve(FName(TEXT("DamageVulnerabilityInStormCN")), GliderRedeployContext))
    {
        const TCHAR* Levels[] = { TEXT("StormCNDamageVulnerabilityLevel0"), TEXT("StormCNDamageVulnerabilityLevel1"), TEXT("StormCNDamageVulnerabilityLevel2"), TEXT("StormCNDamageVulnerabilityLevel3") };

        for (int32 Level = 0; Level < 4; Level++)
        {
            if (auto Property = GetClass()->FindPropertyByName(FName(Levels[Level])))
                *Property->ContainerPtrToValuePtr<float>(this) = Curve->Eval((float)Level);
        }
    }
}

FGameplayTagContainer AFortGameStateAthena::GetAthenaPlaylistContextTags() const
{
    static auto GetAthenaPlaylistContextTags = Anchor::Function<FGameplayTagContainer* (*)(const AFortGameStateAthena*, FGameplayTagContainer*)>(TEXT("AFortGameStateAthena::GetAthenaPlaylistContextTags"))
        .String(TEXT(" - Adding preload object: '%s'"))
        .Start()
        .Find("call 0x*; mov rcx, rax; lea rdx, [*]; call 0x*; lea rdx, [*]; mov rcx, *; call 0x*")
        .Call(3)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAthenaPlaylistContextTags"))
        .Find("cmp *, cl; jz 0x*; lea rdx, [r*+0x*]; lea rcx, [rsp+0x*]; call 0x*")
        .Pattern("48 89 5C 24 08 57 48 83 EC 20 33 C0 48 8B DA 48 89 02 48 8B F9 48 89 42 08 48 89 42 10 48 89 42 18 38 81 ? ? ? ? 74 ? 48 8D 91 ? ? ? ? 48 8B CB E8")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:GetAthenaPlaylistContextTags"))
        .Call(1)
        .Optional()
        .Get();

    FGameplayTagContainer PlaylistContextTags;

    if (GetAthenaPlaylistContextTags)
        GetAthenaPlaylistContextTags(this, &PlaylistContextTags);

    return PlaylistContextTags;
}

const FGameplayTagContainer* AFortGameStateAthena::GetRolledLootGroupTags() const
{
    static auto RolledLootGroupTags = FFortGameFeatureLootTableData::HasLootGroupData() ? GetClass()->FindPropertyByName(FName(TEXT("RolledLootGroupTags"))) : nullptr;

    return RolledLootGroupTags ? RolledLootGroupTags->ContainerPtrToValuePtr<FGameplayTagContainer>(this) : nullptr;
}

void AFortGameStateAthena::RollLootGroups()
{
    auto RolledLootGroupTags = (FGameplayTagContainer*)GetRolledLootGroupTags();

    if (!RolledLootGroupTags || !HasAuthority() || RolledLootGroupTags->GetGameplayTagArray().Num() > 0)
        return;

    TArray<UFortLootGroupWeightedRollingData*> LootGroupDatas;

    if (auto DefaultLootGroupData = UGameDataBR::Get()->GetDefaultLootGroupData())
        LootGroupDatas.Add(DefaultLootGroupData);

    const FGameplayTagContainer PlaylistTags = GetAthenaPlaylistContextTags();
    TArray<UFortGameFeatureData*> GameFeatureDatas;
    UFortGameFeatureData::GetActiveGameFeatureDatas(GameFeatureDatas);

    for (auto GameFeatureData : GameFeatureDatas)
    {
        if (GameFeatureData)
            GameFeatureData->GetLootGroupDataForPlaylist(PlaylistTags, LootGroupDatas);
    }

    for (auto LootGroupData : LootGroupDatas)
        LootGroupData->RollLootGroups(*RolledLootGroupTags);
}

FMulticastScriptDelegate& AFortGameStateAthena::GetOnCurrentPlaylistLoaded()
{
    static auto OnCurrentPlaylistLoaded = GetClass()->FindPropertyByName(FName(TEXT("OnCurrentPlaylistLoaded")));

    return *OnCurrentPlaylistLoaded->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this);
}

FMulticastScriptDelegate* AFortGameStateAthena::GetGamePhaseStepChanged()
{
    static auto GamePhaseStepChanged = GetClass()->FindPropertyByName(FName(TEXT("GamePhaseStepChanged")));

    return GamePhaseStepChanged ? GamePhaseStepChanged->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this) : nullptr;
}

FGameMemberInfoArray& AFortGameStateAthena::GetGameMemberInfoArray()
{
    static auto GameMemberInfoArray = GetClass()->FindPropertyByName(FName(TEXT("GameMemberInfoArray")));

    return *GameMemberInfoArray->ContainerPtrToValuePtr<FGameMemberInfoArray>(this);
}

void AFortGameStateAthena::NotifyGameMemberAdded(uint8 SquadId, uint8 TeamIndex, const FUniqueNetIdRepl& MemberUniqueId)
{
    static auto NotifyGameMemberAdded = Anchor::Optional<void (*)(AFortGameStateAthena*, uint8, uint8, const FUniqueNetIdRepl&)>(TEXT("AFortGameStateAthena::NotifyGameMemberAdded"))
        .String("AFortGameStateAthena::NotifyGameMemberAdded")
        .Find("jmp 0x*")
        .Target()
        .Start()
        .Or()
        .String("AFortGameStateAthena::NotifyGameMemberAdded")
        .Start()
        .Or()
        .FieldPattern("? 8A 41 0D ? 8D 49 10 ? 8B C2 8A 51 0C ? 8B 88 %o E9", FGameMemberInfoArray::StaticStruct() ? FGameMemberInfoArray::StaticStruct()->FindPropertyByName(FName(TEXT("OwningGameState"))) : nullptr)
        .Find("jmp 0x*")
        .Target()
        .Has("mov rdx, r9; *; call 0x*")
        .Or()
        .FieldPattern("? 8A 41 0D ? 8D 49 10 ? 8B C2 8A 51 0C ? 8B 88 %o E9", FGameMemberInfoArray::StaticStruct() ? FGameMemberInfoArray::StaticStruct()->FindPropertyByName(FName(TEXT("OwningGameState"))) : nullptr)
        .Find("jmp 0x*")
        .Target()
        .Has("mov rdx, r9; *; *; call 0x*")
        .Or()
        .FieldPattern("? 8A 41 0D ? 8D 49 10 ? 8B C2 8A 51 0C ? 8B 88 %o E9", FGameMemberInfoArray::StaticStruct() ? FGameMemberInfoArray::StaticStruct()->FindPropertyByName(FName(TEXT("OwningGameState"))) : nullptr)
        .Find("jmp 0x*")
        .Target()
        .Has("mov rdx, r9; *; *; *; call 0x*")
        .Or()
        .String(TEXT("[%s] Didn't find existing player state with UniqueId: %s, in team: %d, and in squad: %d"))
        .Start()
        .Get();

    if (NotifyGameMemberAdded)
        NotifyGameMemberAdded(this, SquadId, TeamIndex, MemberUniqueId);
}

bool AFortGameStateAthena::GetPlaylistDataIsLoaded() const
{
    static auto bPlaylistDataIsLoaded = GetClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded")));

    return *bPlaylistDataIsLoaded->ContainerPtrToValuePtr<bool>(this);
}

bool AFortGameStateAthena::GetIsLargeTeamGame() const
{
    static auto bIsLargeTeamGame = GetClass()->FindPropertyByName(FName(TEXT("bIsLargeTeamGame")));

    return *bIsLargeTeamGame->ContainerPtrToValuePtr<bool>(this);
}

bool AFortGameStateAthena::IsCreativeOrPlaygroundModePlaylist() const
{
    static auto IsCreativeOrPlaygroundModePlaylist = Anchor::Function<bool (*)(const AFortGameStateAthena*)>(TEXT("AFortGameStateAthena::IsCreativeOrPlaygroundModePlaylist"))
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:IsCreativeOrPlaygroundModePlaylist"))
        .Call(1)
        .Get();

    return IsCreativeOrPlaygroundModePlaylist(this);
}

bool AFortGameStateAthena::IsBattleLabModePlaylist() const
{
    static auto IsBattleLabModePlaylist = Anchor::Function<bool (*)(UObject*)>(TEXT("UFortPlaylistAthenaHelper::IsBattleLabModePlaylist"))
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:IsBattleLabModePlaylist"))
        .Call(1)
        .Get();

    return IsBattleLabModePlaylist(GetCurrentPlaylist());
}

AFortVolumeManager* AFortGameStateAthena::GetVolumeManager() const
{
    static auto VolumeManager = GetClass()->FindPropertyByName(FName(TEXT("VolumeManager")));

    return *VolumeManager->ContainerPtrToValuePtr<AFortVolumeManager*>(this);
}

void AFortGameStateAthena::SetSafeZonesStartTime(float InSafeZonesStartTime)
{
    static auto SafeZonesStartTime = GetClass()->FindPropertyByName(FName(TEXT("SafeZonesStartTime")));

    if (SafeZonesStartTime)
        *SafeZonesStartTime->ContainerPtrToValuePtr<float>(this) = InSafeZonesStartTime;

    if (auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this))
        GamePhaseLogic->SetSafeZonesStartTime(InSafeZonesStartTime);
}

const FScalableFloat* AFortGameStateAthena::GetSafeZoneDamageAttribute() const
{
    static auto SafeZoneDamageAttribute = GetClass()->FindPropertyByName(FName(TEXT("SafeZoneDamageAttribute")));

    if (!SafeZoneDamageAttribute)
    {
        auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this);

        return GamePhaseLogic ? &GamePhaseLogic->GetSafeZoneDamageAttribute() : nullptr;
    }

    return SafeZoneDamageAttribute->ContainerPtrToValuePtr<FScalableFloat>(this);
}

ESafeZoneStartUp AFortGameStateAthena::GetSafeZoneStartUp() const
{
    static auto SafeZoneStartUp = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlaylistAthena")))->FindPropertyByName(FName(TEXT("SafeZoneStartUp")));

    auto Playlist = GetCurrentPlaylist();

    return Playlist ? *SafeZoneStartUp->ContainerPtrToValuePtr<ESafeZoneStartUp>(Playlist) : ESafeZoneStartUp::UseDefaultGameBehavior;
}

void AFortGameStateAthena::SetCurrentPlaylistName(FName PlaylistName)
{
    static auto CurrentPlaylistData = GetClass()->FindPropertyByName(FName(TEXT("CurrentPlaylistData")));
    static auto CurrentPlaylistInfo = GetClass()->FindPropertyByName(FName(TEXT("CurrentPlaylistInfo")));
    static auto BasePlaylist = CurrentPlaylistInfo ? ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.PlaylistPropertyArray")))->FindPropertyByName(FName(TEXT("BasePlaylist"))) : nullptr;
    static auto PlaylistReplicationKey = CurrentPlaylistInfo ? ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.PlaylistPropertyArray")))->FindPropertyByName(FName(TEXT("PlaylistReplicationKey"))) : nullptr;
    static auto bPlaylistDataIsLoaded = GetClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsLoaded")));
    static auto bPlaylistDataIsActivelyLoading = GetClass()->FindPropertyByName(FName(TEXT("bPlaylistDataIsActivelyLoading")));
    static auto AirCraftBehavior = GetClass()->FindPropertyByName(FName(TEXT("AirCraftBehavior")));
    static auto GamePhaseLogicAirCraftBehavior = !AirCraftBehavior && UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass() ? UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass()->FindPropertyByName(FName(TEXT("AirCraftBehavior"))) : nullptr;
    static auto PlaylistNameProperty = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlaylist")))->FindPropertyByName(FName(TEXT("PlaylistName")));
    static auto PlaylistAirCraftBehavior = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlaylistAthena")))->FindPropertyByName(FName(TEXT("AirCraftBehavior")));
    static auto PlaylistAISettings = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlaylistAthena")))->FindPropertyByName(FName(TEXT("AISettings")));

    auto PlaylistInfo = CurrentPlaylistInfo ? CurrentPlaylistInfo->ContainerPtrToValuePtr<void>(this) : nullptr;
    auto& Playlist = PlaylistInfo ? *BasePlaylist->ContainerPtrToValuePtr<UObject*>(PlaylistInfo) : *CurrentPlaylistData->ContainerPtrToValuePtr<UObject*>(this);

    if (Playlist && PlaylistNameProperty->GetPropertyValue_InContainer<FName>(Playlist) == PlaylistName && (*bPlaylistDataIsLoaded->ContainerPtrToValuePtr<bool>(this) || *bPlaylistDataIsActivelyLoading->ContainerPtrToValuePtr<bool>(this)))
        return;

    auto World = GetWorld();
    auto GameMode = World ? Cast<AFortGameModeAthena>(World->GetAuthGameMode()) : nullptr;

    if (!GameMode || !GameMode->GetPlaylistManager())
    {
        UE_LOG(LogVelora, Error, TEXT("No playlist manager for playlist %s"), *PlaylistName.ToString());
        return;
    }

    auto NewPlaylist = GameMode->GetPlaylistManager()->GetAthenaPlaylist(PlaylistName);

    if (!NewPlaylist)
    {
        UE_LOG(LogVelora, Error, TEXT("Could not find playlist %s"), *PlaylistName.ToString());
        return;
    }

    if (PlaylistInfo)
    {
        auto& ReplicationKey = *PlaylistReplicationKey->ContainerPtrToValuePtr<int32>(PlaylistInfo);

        ReplicationKey++;
        Playlist = NewPlaylist;

        if (ReplicationKey == INDEX_NONE)
            ReplicationKey++;
    }
    else
    {
        Playlist = NewPlaylist;
    }

    if (AirCraftBehavior)
        *AirCraftBehavior->ContainerPtrToValuePtr<uint8>(this) = *PlaylistAirCraftBehavior->ContainerPtrToValuePtr<uint8>(NewPlaylist);
    else if (auto GamePhaseLogic = GamePhaseLogicAirCraftBehavior ? UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this) : nullptr)
        *GamePhaseLogicAirCraftBehavior->ContainerPtrToValuePtr<uint8>(GamePhaseLogic) = *PlaylistAirCraftBehavior->ContainerPtrToValuePtr<uint8>(NewPlaylist);

    if (auto AISettings = !PlaylistAISettings ? nullptr : PlaylistAISettings->GetSize() == sizeof(void*) ? *PlaylistAISettings->ContainerPtrToValuePtr<UAthenaAISettings*>(NewPlaylist) : (UAthenaAISettings*)PlaylistAISettings->ContainerPtrToValuePtr<TSoftObjectPtr<UObject>>(NewPlaylist)->LoadSynchronous())
    {
        static auto AIServices = ((UObject*)AISettings)->GetClass()->FindPropertyByName(FName(TEXT("AIServices")));
        static auto PlayerBotsServiceClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.AthenaAIServicePlayerBots"));

        bool bHasPlayerBotsService = !AIServices || !PlayerBotsServiceClass || !UFortAthenaLivingWorldManager::HasEventRuntimes();

        for (int32 Index = 0; !bHasPlayerBotsService && Index < AIServices->ContainerPtrToValuePtr<TArray<UClass*>>(AISettings)->Num(); Index++)
            bHasPlayerBotsService = (*AIServices->ContainerPtrToValuePtr<TArray<UClass*>>(AISettings))[Index] && (*AIServices->ContainerPtrToValuePtr<TArray<UClass*>>(AISettings))[Index]->IsChildOf(PlayerBotsServiceClass);

        for (int32 Index = 0; !bHasPlayerBotsService && Index < AIServices->ContainerPtrToValuePtr<TArray<UClass*>>(AISettings)->Num(); Index++)
        {
            if ((*AIServices->ContainerPtrToValuePtr<TArray<UClass*>>(AISettings))[Index])
                continue;

            (*AIServices->ContainerPtrToValuePtr<TArray<UClass*>>(AISettings))[Index] = PlayerBotsServiceClass;
            bHasPlayerBotsService = true;

            if (auto AISystem = Cast<UAthenaAISystem>(GetWorld()->GetAISystem()))
                AISystem->CreateAIPopulationTracker();
        }

        GameMode->OverrideAISettings(AISettings);
    }

    if (PlaylistInfo)
        OnRep_CurrentPlaylistInfo();
    else
        OnRep_CurrentPlaylistData();

    StreamAdditionalPlaylistLevels();
}

void AFortGameStateAthena::OnRep_CurrentPlaylistData()
{
    static auto OnRep_CurrentPlaylistData = Anchor::Function<void (*)(AFortGameStateAthena*)>(TEXT("AFortGameStateAthena::OnRep_CurrentPlaylistData"))
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:OnRep_CurrentPlaylistData"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    OnRep_CurrentPlaylistData(this);
}

void AFortGameStateAthena::OnRep_CurrentPlaylistInfo()
{
    static auto OnRep_CurrentPlaylistInfo = Anchor::Function<void (*)(AFortGameStateAthena*)>(TEXT("AFortGameStateAthena::OnRep_CurrentPlaylistInfo"))
        .Exec(TEXT("/Script/FortniteGame.FortGameStateAthena:OnRep_CurrentPlaylistInfo"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    OnRep_CurrentPlaylistInfo(this);
}

void AFortGameStateAthena::StreamAdditionalPlaylistLevels()
{
    static auto CurrentPlaylistData = GetClass()->FindPropertyByName(FName(TEXT("CurrentPlaylistData")));
    static auto CurrentPlaylistInfo = GetClass()->FindPropertyByName(FName(TEXT("CurrentPlaylistInfo")));
    static auto BasePlaylist = CurrentPlaylistInfo ? ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.PlaylistPropertyArray")))->FindPropertyByName(FName(TEXT("BasePlaylist"))) : nullptr;
    static auto OverridePlaylist = CurrentPlaylistInfo ? ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.PlaylistPropertyArray")))->FindPropertyByName(FName(TEXT("OverridePlaylist"))) : nullptr;
    static auto AdditionalLevels = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlaylist")))->FindPropertyByName(FName(TEXT("AdditionalLevels")));
    static auto AdditionalLevelsServerOnly = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlaylist")))->FindPropertyByName(FName(TEXT("AdditionalLevelsServerOnly")));

    auto PlaylistInfo = CurrentPlaylistInfo ? CurrentPlaylistInfo->ContainerPtrToValuePtr<void>(this) : nullptr;
    auto Playlist = PlaylistInfo ? *OverridePlaylist->ContainerPtrToValuePtr<UObject*>(PlaylistInfo) : *CurrentPlaylistData->ContainerPtrToValuePtr<UObject*>(this);

    if (PlaylistInfo && !Playlist)
        Playlist = *BasePlaylist->ContainerPtrToValuePtr<UObject*>(PlaylistInfo);

    if (!HasAuthority() || !Playlist)
        return;

    for (auto& Level : *AdditionalLevels->ContainerPtrToValuePtr<TArray<TAssetPtr<UWorld>>>(Playlist))
    {
        if (!Level.IsNull())
            StartStreamingAdditionalPlaylistLevel(FName(*Level.GetLongPackageName()), false);
    }

    if (!AdditionalLevelsServerOnly)
        return;

    for (auto& Level : *AdditionalLevelsServerOnly->ContainerPtrToValuePtr<TArray<TAssetPtr<UWorld>>>(Playlist))
    {
        if (!Level.IsNull())
            StartStreamingAdditionalPlaylistLevel(FName(*Level.GetLongPackageName()), true);
    }
}

bool AFortGameStateAthena::AmmoDroppedFromContainersForWeaponPickup()
{
    static auto bAmmoDroppedFromContainersForWeaponPickup = IConsoleManager::Get().FindConsoleVariable(TEXT("Athena.bAmmoDroppedFromContainersForWeaponPickup"));

    return bAmmoDroppedFromContainersForWeaponPickup && bAmmoDroppedFromContainersForWeaponPickup->GetInt() == 1;
}

UScriptStruct* FGameMemberInfo::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.GameMemberInfo"));

    return Struct;
}

int32 FGameMemberInfo::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

FUniqueNetIdRepl& FGameMemberInfo::GetMemberUniqueId()
{
    static auto MemberUniqueId = StaticStruct()->FindPropertyByName(FName(TEXT("MemberUniqueId")));

    return *MemberUniqueId->ContainerPtrToValuePtr<FUniqueNetIdRepl>(this);
}

UScriptStruct* FGameMemberInfoArray::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.GameMemberInfoArray"));

    return Struct;
}

TArray<FGameMemberInfo>& FGameMemberInfoArray::GetMembers()
{
    static auto Members = StaticStruct()->FindPropertyByName(FName(TEXT("Members")));

    return *Members->ContainerPtrToValuePtr<TArray<FGameMemberInfo>>(this);
}

bool AFortGameStateAthena::AdjustedGravityMultiplier(AFortPawn* Pawn, float& NewGravityVal, float& NewVehicleGravityVal, float& NewJumpZ, float& NewJumpHorizontalAcceleration, float& NewJumpHorizontalVelocity)
{
    static auto AdjustedGravityMultiplier = Anchor::Function<bool (*)(AFortGameStateAthena*, AFortPawn*, float*, float*, float*, float*, float*)>(TEXT("AFortGameStateAthena::AdjustedGravityMultiplier"))
        .Native(TEXT("/Script/FortniteGame.FortPawn:SetGravityJumpMultipliers"))
        .CallSite()
        .Last("call 0x*; test al, al; jz *")
        .Call()
        .Or()
        .Pattern("49 8B F0 49 8B F9 4C 8B C1 B3 01 44 8A CB 48 8D 48 B8 E8 ? ? ? ? 48 8B AC 24 B0 00 00 00 4C 8B B4 24 A8 00 00 00 48 8B 4C 24 60 48 85 C9 74 ? 48 8B 01 4C 8B C7 4C 8B 8C 24 A0 00 00 00 48 8B D6 48 89 6C 24 28 4C 89 74 24 20 FF 90 ? ? 00 00 3C 02")
        .Start()
        .Or()
        .Pattern("49 8B F8 4C 8B B4 24 ? ? ? ? 4C 8B C1 4C 8B BC 24 ? ? ? ? 48 8D 4C 24 ? 49 8B F1 B3 01 44 8A CB E8 ? ? ? ? 48 8B 8C 24 ? ? ? ? 48 85 C9 74 ? 48 8B 01 4C 8B CD 4C 89 7C 24 28 4C 8B C6 48 8B D7 4C 89 74 24 20 FF 90 ? ? 00 00 3C 02")
        .Start()
        .Or()
        .Pattern("4C 8B C1 49 8B F1 48 8D 4C 24 30 B3 01 44 8A CB E8 ? ? ? ? 48 8B 8C 24 C0 00 00 00 48 85 C9 74 ? 48 8B 01 4C 8B CD 4C 8B C6 4C 89 74 24 20 48 8B D7 FF 90 ? ? 00 00 3C 02")
        .Start()
        .Or()
        .Pattern("49 8B D8 48 8B AC 24 ? ? ? ? 4C 8B C1 4C 8B B4 24 ? ? ? ? 48 8D 4C 24 ? 49 8B F9 41 B1 01 E8 ? ? ? ? 48 8B 8C 24 ? ? ? ? 48 85 C9 74 ? 0F 1F 44 00 00 48 8B 01 4C 8B CE 4C 89 74 24 28 4C 8B C7 48 8B D3 48 89 6C 24 20 FF 90 ? ? 00 00 3C 02")
        .Start()
        .Or()
        .String("UFortAthenaMutatorUtilities::ApplyGravityMutator")
        .Find("call 0x*; test al, al; jz *")
        .Call()
        .Or()
        .Pattern("? 8B F1 ? 8B AC 24 ? ? 00 00 ? 8B F8 ? 8B B4 24 ? ? 00 00 ? 8B C1 B3 01 ? 8D 4C 24 ? ? 8A CB E8 ? ? ? ? ? 8B 8C 24 ? ? 00 00 ? 85 C9 74 ? ? 8B 01 ? 8B D7 ? 8B CD ? 8B C6 ? 89 74 24 20 FF 90 ? ? 00 00 3C 02")
        .Start()
        .Or()
        .Pattern("? 8B AC 24 ? ? 00 00 B3 01 ? 8B F1 ? 8B F8 ? 8B B4 24 ? ? 00 00 ? 8B C1 ? 8D 4C 24 ? ? 8A CB E8 ? ? ? ? ? 8B 8C 24 ? ? 00 00 ? 85 C9 74 ? ? 8B 01 ? 8B CD ? 8B D7 ? 8B C6 ? 89 74 24 20 FF 90 ? ? 00 00 3C 02")
        .Start()
        .Or()
        .Pattern("? 8B AC 24 ? ? 00 00 ? 8B F8 B3 01 ? 8B C1 ? 8B B4 24 ? ? 00 00 ? 8B F1 ? 8D 4C 24 ? ? 8A CB E8 ? ? ? ? ? 8B 8C 24 ? ? 00 00 ? 85 C9 74 ? ? 8B 01 ? 8B CD ? 89 74 24 20 ? 8B C6 ? 8B D7 FF 90 ? ? 00 00 3C 02")
        .Start()
        .Or()
        .Pattern("B3 01 ? 8B AC 24 ? ? 00 00 ? 8B F1 ? 8B F8 ? 8B B4 24 ? ? 00 00 ? 8B C1 ? 8D 4C 24 ? ? 8A CB E8 ? ? ? ? ? 8B 8C 24 ? ? 00 00 ? 85 C9 74 ? ? 8B 01 ? 89 74 24 20 ? 8B CD ? 8B C6 ? 8B D7 FF 90 ? ? 00 00 3C 02")
        .Start()
        .Get();

    return AdjustedGravityMultiplier(this, Pawn, &NewGravityVal, &NewVehicleGravityVal, &NewJumpZ, &NewJumpHorizontalAcceleration, &NewJumpHorizontalVelocity);
}

void AFortGameStateAthena::ShouldDropOrDestroyItem(bool* bCurrentCanDropValue, bool* bCurrentCanDestroyValue, AController* Controller, const UFortWorldItemDefinition* ItemDef)
{
    static auto ShouldDropOrDestroyItem = Anchor::Function<void (*)(AFortGameStateAthena*, bool*, bool*, AController*, const UFortWorldItemDefinition*)>(TEXT("AFortGameStateAthena::ShouldDropOrDestroyItem"))
        .At(DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .Find("mov [rsp+0x20], rbx")
        .Find("call 0x*")
        .Target()
        .Get();

    ShouldDropOrDestroyItem(this, bCurrentCanDropValue, bCurrentCanDestroyValue, Controller, ItemDef);
}

AFortBroadcastSpectatorInfo* AFortGameStateAthena::GetBroadcastSpectatorInfo() const
{
    static auto BroadcastSpectatorInfo = GetClass()->FindPropertyByName(FName(TEXT("BroadcastSpectatorInfo")));

    return *BroadcastSpectatorInfo->ContainerPtrToValuePtr<AFortBroadcastSpectatorInfo*>(this);
}

AFortSpecialActorReplicationInfo* AFortGameStateAthena::GetSpecialActorData() const
{
    static auto SpecialActorData = GetClass()->FindPropertyByName(FName(TEXT("SpecialActorData")));

    return SpecialActorData ? *SpecialActorData->ContainerPtrToValuePtr<AFortSpecialActorReplicationInfo*>(this) : nullptr;
}
