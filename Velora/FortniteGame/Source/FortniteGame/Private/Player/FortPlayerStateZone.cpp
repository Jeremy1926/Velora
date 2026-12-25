#include "pch.h"
#include "Player/FortPlayerStateZone.h"
#include "Abilities/FortAbilitySystemComponent.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"
#include "FortGameData.h"
#include "GameFramework/GameStateBase.h"
#include "HAL/IConsoleManager.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Templates/Casts.h"
#include "TimerManager.h"
#include "UObject/Class.h"
#include "UObject/ScriptDelegates.h"
#include "UObject/ScriptInterface.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* AFortPlayerStateZone::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerStateZone"));

    return Class;
}

void AFortPlayerStateZone::TickSimulatedAttributes(UWorld* World)
{
    auto GameState = World ? World->GetGameState() : nullptr;

    if (!GameState)
        return;

    for (auto PlayerState : GameState->GetPlayerArray())
    {
        if (auto PlayerStateZone = Cast<AFortPlayerStateZone>(PlayerState))
            PlayerStateZone->UpdateSimulatedAttributes();
    }
}

void AFortPlayerStateZone::BeginPlay()
{
    DETOUR(AFortPlayerStateZone, BeginPlay, Anchor::Hook()
        .If(DETOUR_ORIGINAL(AFortPlayerStateZone, Tick))
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .Caller()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .LogSlot(TEXT("AActor::BeginPlay"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerStateZone"))
        .Or()
        .If(DETOUR_ORIGINAL(AFortPlayerStateZone, Tick))
        .String(TEXT("ReceiveBeginPlay"))
        .Find("lea *, [0x*]")
        .Target()
        .Reference("mov ?dx, *")
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .LogSlot(TEXT("AActor::BeginPlay"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerStateZone"))
        .Inline());

    auto& PrimaryActorTick = GetPrimaryActorTick();

    if (IsA(StaticClass()) && !PrimaryActorTick.GetbCanEverTick())
    {
        PrimaryActorTick.SetbCanEverTick(true);
        PrimaryActorTick.SetbStartWithTickEnabled(true);
    }

    Original();
}

void AFortPlayerStateZone::Tick(float DeltaSeconds)
{
    static auto SimulatedAttributeArray = StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.SimulatedAttributeArray"));

    DETOUR(AFortPlayerStateZone, Tick, Anchor::Hook()
        .If(StaticClass() && SimulatedAttributeArray)
        .At(Scanner::Virtual<const void*>(&((AActor*)AActor::StaticClass()->GetDefaultObject(false))->GetPrimaryActorTick(), sizeof(void*)))
        .Find("mulss xmm1, *")
        .Find("call [*+0x*]")
        .Entry(AActor::StaticClass()->GetDefaultObject(false))
        .Find("call [*+0x*]")
        .Or()
        .If(StaticClass() && SimulatedAttributeArray)
        .At(Scanner::Virtual<const void*>(&((AActor*)AActor::StaticClass()->GetDefaultObject(false))->GetPrimaryActorTick(), sizeof(void*)))
        .Call()
        .Find("mulss xmm1, *")
        .Find("call [*+0x*]")
        .Entry(AActor::StaticClass()->GetDefaultObject(false))
        .Find("call [*+0x*]")
        .InChildVTablesCounted(StaticClass()));

    if (DETOUR_ORIGINAL(AFortPlayerStateZone, Tick))
        Original(DeltaSeconds);

    if (HasAuthority())
        UpdateSimulatedAttributes();
}

void AFortPlayerStateZone::UpdateSimulatedAttributes()
{
    static auto SimulatedAttributes = StaticClass()->FindPropertyByName(FName(TEXT("SimulatedAttributes")));
    static auto SimulatedAttributeArray = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.SimulatedAttributeArray"));
    static auto TrackedAttributes = SimulatedAttributeArray ? SimulatedAttributeArray->FindPropertyByName(FName(TEXT("TrackedAttributes"))) : nullptr;
    static auto OwningPlayerState = SimulatedAttributeArray ? SimulatedAttributeArray->FindPropertyByName(FName(TEXT("OwningPlayerState"))) : nullptr;
    static auto Owner = SimulatedAttributeArray ? SimulatedAttributeArray->FindPropertyByName(FName(TEXT("Owner"))) : nullptr;
    static auto SimulatedAttributeOwnerInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.SimulatedAttributeOwnerInterface"));
    static auto FortAttributeSet = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAttributeSet"));
    static auto GetSimulatedAttributes = Anchor::VirtualFunction<void (*)(UAttributeSet*, TArray<FSimulatedAttributeEntry>&)>(TEXT("UFortAttributeSet::GetSimulatedAttributes"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGliderPackSet"), [](const Anchor::FCode& Entry) { return Entry.Has("movaps xmm2, xmm6; lea rcx, [rsp+0x*]; mov rdx, rax; call 0x*; mov rdx, rax; mov rcx, rdi; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGliderPackSet"), [](const Anchor::FCode& Entry) { return Entry.Has("movaps xmm2, xmm6; mov rdx, rax; lea rcx, [rsp+0x*]; call 0x*; mov rdx, rax; mov rcx, rdi; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGliderPackSet"), [](const Anchor::FCode& Entry) { return Entry.Has("movaps xmm2, xmm6; mov rdx, rax; lea rcx, [rsp+0x*]; call 0x*; mov rcx, rdi; mov rdx, rax; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGliderPackSet"), [](const Anchor::FCode& Entry) { return Entry.Has("movaps xmm2, xmm6; lea rcx, [rsp+0x*]; mov rdx, rax; call 0x*; mov rcx, rdi; mov rdx, rax; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGliderPackSet"), [](const Anchor::FCode& Entry) { return Entry.Has("lea rcx, [rsp+0x*]; movaps xmm2, xmm6; mov rdx, rax; call 0x*; mov rdx, rax; mov rcx, rdi; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGliderPackSet"), [](const Anchor::FCode& Entry) { return Entry.Has("mov rdx, rax; movaps xmm2, xmm6; lea rcx, [rsp+0x*]; call 0x*; mov rdx, rax; mov rcx, rdi; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGliderPackSet"), [](const Anchor::FCode& Entry) { return Entry.Has("mov rdx, rax; movaps xmm2, xmm6; lea rcx, [rsp+0x*]; call 0x*; mov rcx, rdi; mov rdx, rax; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGliderPackSet"), [](const Anchor::FCode& Entry) { return Entry.Has("lea rcx, [rsp+0x*]; movaps xmm2, xmm6; mov rdx, rax; call 0x*; mov rcx, rdi; mov rdx, rax; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGliderPackSet"), [](const Anchor::FCode& Entry) { return Entry.Has("mov rcx, r*; mov rdx, r*; movaps xmm2, xmm6; call 0x*; mov rcx, r*; mov rdx, r*; call 0x*"); })
        .Optional()
        .Get();

    if (!SimulatedAttributes || !TrackedAttributes || !FortAttributeSet || !GetSimulatedAttributes)
        return;

    auto AbilitySystemComponent = GetAbilitySystemComponent();

    if (!AbilitySystemComponent)
        return;

    static auto SpawnedAttributes = AbilitySystemComponent->GetClass()->FindPropertyByName(FName(TEXT("SpawnedAttributes")));

    if (!SpawnedAttributes)
        return;

    auto Array = SimulatedAttributes->ContainerPtrToValuePtr<FFastArraySerializer>(this);
    auto& Tracked = *TrackedAttributes->ContainerPtrToValuePtr<TArray<FSimulatedAttributeEntry>>(Array);
    TArray<FSimulatedAttributeEntry> Current;
    bool bChanged = false;

    if (OwningPlayerState)
        *OwningPlayerState->ContainerPtrToValuePtr<AFortPlayerStateZone*>(Array) = this;

    if (auto OwnerInterface = Owner && SimulatedAttributeOwnerInterface ? GetInterfaceAddress(SimulatedAttributeOwnerInterface) : nullptr)
    {
        Owner->ContainerPtrToValuePtr<FScriptInterface>(Array)->SetObject(this);
        Owner->ContainerPtrToValuePtr<FScriptInterface>(Array)->SetInterface(OwnerInterface);
    }

    for (auto AttributeSet : *SpawnedAttributes->ContainerPtrToValuePtr<TArray<UAttributeSet*>>(AbilitySystemComponent))
    {
        if (AttributeSet && AttributeSet->IsA(FortAttributeSet))
            GetSimulatedAttributes(AttributeSet, Current);
    }

    for (int32 Index = Tracked.Num() - 1; Index >= 0; Index--)
    {
        bool bStillTracked = false;

        for (auto& Entry : Current)
            bStillTracked |= Entry.Attribute == Tracked[Index].Attribute;

        if (bStillTracked)
            continue;

        Tracked.RemoveAt(Index);
        Array->MarkArrayDirty();
        bChanged = true;
    }

    for (auto& Entry : Current)
    {
        int32 TrackedIndex = INDEX_NONE;

        for (int32 Index = 0; Index < Tracked.Num(); Index++)
        {
            if (Tracked[Index].Attribute == Entry.Attribute)
                TrackedIndex = Index;
        }

        if (TrackedIndex == INDEX_NONE)
        {
            TrackedIndex = Tracked.Add(Entry);
            Array->MarkItemDirty(Tracked[TrackedIndex]);
            bChanged = true;
        }
        else if (Tracked[TrackedIndex].CurrentValue != Entry.CurrentValue)
        {
            Tracked[TrackedIndex].CurrentValue = Entry.CurrentValue;
            Array->MarkItemDirty(Tracked[TrackedIndex]);
            bChanged = true;
        }
    }

    if (bChanged)
        ForceNetUpdate();
}

bool AFortPlayerStateZone::IsPlayerDead() const
{
    static auto IsPlayerDead = Anchor::VirtualFunction<bool (*)(const AFortPlayerStateZone*)>(TEXT("AFortPlayerStateZone::IsPlayerDead"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateZone:IsPlayerDead"))
        .Find("call [rax+0x*]")
        .Get();

    return IsPlayerDead(this);
}

void AFortPlayerStateZone::BeginSpectating(AFortPlayerStateZone* PlayerToSpectate)
{
    static auto BeginSpectating = Anchor::Function<void (*)(AFortPlayerStateZone*, AFortPlayerStateZone*)>(TEXT("AFortPlayerStateZone::BeginSpectating"))
        .String(TEXT("BeginSpectating: Attempting to spectate self!"))
        .Start()
        .Get();

    BeginSpectating(this, PlayerToSpectate);
}

void AFortPlayerStateZone::SetOvershieldBarVisible_Implementation(bool NewVisible)
{
    DETOUR(AFortPlayerStateZone, SetOvershieldBarVisible_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateZone:SetOvershieldBarVisible"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerStateZone"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto EnableTacticalOvershield = Anchor::Data<int32*>(TEXT("Fort.Athena.EnableTacticalOvershield"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateZone:ShouldOvershieldBarBeVisible"))
        .Find("cmp dword ptr [0x*], 0x0")
        .Target()
        .Get();

    static auto bOvershieldBarVisible = StaticClass()->FindPropertyByName(FName(TEXT("bOvershieldBarVisible")));
    static auto OnOvershieldVisibilityChanged = StaticClass()->FindPropertyByName(FName(TEXT("OnOvershieldVisibilityChanged")));

    if (!EnableTacticalOvershield || *EnableTacticalOvershield <= 0)
        return;

    *bOvershieldBarVisible->ContainerPtrToValuePtr<bool>(this) = NewVisible;
    OnOvershieldVisibilityChanged->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this)->ProcessMulticastDelegate<UObject>(&NewVisible);
}

void AFortPlayerStateZone::EndSpectating()
{
    static auto EndSpectating = Anchor::Function<void (*)(AFortPlayerStateZone*)>(TEXT("AFortPlayerStateZone::EndSpectating"))
        .Smallest(TEXT("EndSpectating"))
        .Start()
        .Get();

    EndSpectating(this);
}

void AFortPlayerStateZone::ServerRequestTeamMemberStateChange_Implementation(ETeamMemberState NewState)
{
    DETOUR(AFortPlayerStateZone, ServerRequestTeamMemberStateChange_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateZone:ServerRequestTeamMemberStateChange"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerStateZone"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto GetMarkerTypeForTeamMemberState = Anchor::Function<uint8 (*)(ETeamMemberState)>(TEXT("GetMarkerTypeForTeamMemberState"))
        .Body(TEXT("/Script/FortniteGame.FortPlayerStateZone:OnRep_ReplicatedTeamMemberState"))
        .Find("mov cl, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateZone:OnRep_ReplicatedTeamMemberState"))
        .Find("mov cl, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto GetDefaultMarkerTimeToLive = Anchor::Function<float (*)(uint8)>(TEXT("GetDefaultMarkerTimeToLive"))
        .Pattern("48 83 EC 28 0F B6 C1 FF C8 83 F8 ? 0F 87 ? ? ? ? 0F 57 C0 48 8D 0D ? ? ? ? 48 63 04 81 48 01 C8 FF E0")
        .Get();

    static auto GetMarkedActorDisplayInfo = Anchor::Function<const uint8* (*)(UObject*, uint8)>(TEXT("UFortMarkerDetailsTable::GetMarkedActorDisplayInfo"))
        .Pattern("41 56 56 57 53 48 83 EC 38 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 30 88 54 24 2F 4C 8B 35 ? ? ? ? 4D 85 F6 74 ? 89 D3 48 89 CE 31 FF 4C 89 F1 31 D2 E8")
        .Get();

    static auto ResetTimeOnServer = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.TeamMemberStateResetTimeOnServer"));
    static auto ReplicatedTeamMemberState = StaticClass()->FindPropertyByName(FName(TEXT("ReplicatedTeamMemberState")));
    static auto TeamMemberStateRepTime = StaticClass()->FindPropertyByName(FName(TEXT("TeamMemberStateRepTime")));

    if (!HasAuthority())
        return;

    auto& CurrentState = *ReplicatedTeamMemberState->ContainerPtrToValuePtr<ETeamMemberState>(this);
    auto& RepTime = *TeamMemberStateRepTime->ContainerPtrToValuePtr<float>(this);
    const float TimeSeconds = GetWorld()->GetTimeSeconds();

    if (NewState == CurrentState && ResetTimeOnServer && TimeSeconds < ResetTimeOnServer->GetFloat() + RepTime)
        return;

    CurrentState = NewState;
    ForceNetUpdate();
    RepTime = TimeSeconds;

    auto& TimerHandle = *(FTimerHandle*)(((uint64)(&RepTime + 1) + alignof(FTimerHandle) - 1) & ~(uint64)(alignof(FTimerHandle) - 1));

    UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(this, TimerHandle);

    if (NewState == ETeamMemberState::None || !FTimerManager::CanSetTimers())
        return;

    static auto MarkerDetailsTable = UFortGameData::Get()->GetClass()->FindPropertyByName(FName(TEXT("MarkerDetailsTable")));
    static auto CustomTimeToLive = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.MarkedActorDisplayInfo")))->FindPropertyByName(FName(TEXT("CustomTimeToLive")));

    const auto MarkerType = GetMarkerTypeForTeamMemberState(NewState);
    auto TimeToLive = GetDefaultMarkerTimeToLive(MarkerType);
    auto DetailsTable = MarkerDetailsTable->ContainerPtrToValuePtr<TSoftObjectPtr<UObject>>(UFortGameData::Get())->LoadSynchronous();
    auto DisplayInfo = DetailsTable ? GetMarkedActorDisplayInfo(DetailsTable, MarkerType) : nullptr;

    if (DisplayInfo && *CustomTimeToLive->ContainerPtrToValuePtr<float>(DisplayInfo) >= 0.0f)
        TimeToLive = *CustomTimeToLive->ContainerPtrToValuePtr<float>(DisplayInfo);

    GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &AFortPlayerStateZone::ResetTeamMemberState, TimeToLive);
}

void AFortPlayerStateZone::ResetTeamMemberState()
{
    static auto ReplicatedTeamMemberState = StaticClass()->FindPropertyByName(FName(TEXT("ReplicatedTeamMemberState")));

    if (!HasAuthority())
        return;

    *ReplicatedTeamMemberState->ContainerPtrToValuePtr<ETeamMemberState>(this) = ETeamMemberState::None;
    ForceNetUpdate();
}
