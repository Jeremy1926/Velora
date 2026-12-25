#include "pch.h"
#include "FortAthenaLivingWorldPointProviderInterface.h"
#include "FortAthenaLivingWorldEvent.h"
#include "FortAthenaLivingWorldEventData.h"
#include "FortAthenaLivingWorldManager.h"
#include "FortAthenaLivingWorldVolume.h"
#include "Math/UnrealMathUtility.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "GameFramework/Actor.h"
#include "GameFramework/GameStateBase.h"
#include "Engine/World.h"
#include "GameplayEffectTypes.h"
#include "Scanner.h"
#include "Detour.h"

FFortAthenaLivingWorldPointProviderFilterRules::FFortAthenaLivingWorldPointProviderFilterRules(bool bOnlyInSafeZone, bool bCheckForActorDensity, int32 ExpectedSpawnCount)
    : Data{}
{
    if (HasExpectedSpawnCount())
        GetDensityRules().ExpectedSpawnCount = ExpectedSpawnCount;

    if (HasDensityRules())
    {
        GetPlayerDistanceRules().bOnlyInSafeZone = bOnlyInSafeZone;
        GetPlayerDistanceRules().bCheckForActorDensity = bCheckForActorDensity;
        return;
    }

    GetSafeZoneRules().bOnlyInSafeZone = bOnlyInSafeZone;
    GetSafeZoneRules().bCheckForActorDensity = bCheckForActorDensity;
}

FFortAthenaLivingWorldPointProviderFilterRules::FFortAthenaLivingWorldPointProviderFilterRules(FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEventData* EventData, int32 ExpectedSpawnCount, float DensityComputationRange, float MaxActorDensity)
    : FFortAthenaLivingWorldPointProviderFilterRules(Event->GetbOnlyInSafeZone(), Event->GetbCheckForActorDensity(), ExpectedSpawnCount)
{
    if (!HasDensityRules())
        return;

    const int32 NumActorDescriptions = EventData ? FMath::Min(ExpectedSpawnCount, EventData->GetActorDescriptions().Num()) : 0;
    auto& DensityRules = GetDensityRules();
    auto& PlayerDistanceRules = GetPlayerDistanceRules();
    float DensityCostOfEvent = 0.0f;

    for (int32 Index = 0; Index < NumActorDescriptions; Index++)
    {
        auto ActorDensityValue = EventData->GetActorDescriptions()[Index].GetActorDensityValue();

        DensityCostOfEvent += ActorDensityValue ? ActorDensityValue->GetValueAtLevel(0.0f) : 0.0f;
    }

    DensityRules.DensityCostOfEvent = DensityCostOfEvent;
    DensityRules.DensityComputationRange = DensityComputationRange;
    PlayerDistanceRules.MinDistanceToPlayer = Event->GetMinDistanceToPlayer();
    PlayerDistanceRules.MaxDistanceToPlayer = Event->GetMaxDistanceToPlayer();
    PlayerDistanceRules.bCanSpawnWithoutMatchingPlayerDistance = Event->GetbCanSpawnWithoutMatchingPlayerDistance();
    PlayerDistanceRules.bOnlyInNextSafeZone = Event->GetbOnlyInNextSafeZone();
    PlayerDistanceRules.bOnlyInNextSafeZoneIfStormShrinking = Event->GetbOnlyInNextSafeZoneIfStormShrinking();

    if (!HasEventRules())
        return;

    auto& EventFilterRules = GetEventFilterRules();

    if (auto TagDensityConditions = Event->GetTagDensityConditions())
        EventFilterRules.TagDensityConditions = TArrayView<FFortAthenaLivingWorldEventTagDensityCondition>(TagDensityConditions->GetData(), TagDensityConditions->Num());

    EventFilterRules.MaxActorDensity = Event->GetMaxActorDensityOverride() < 0.0f ? MaxActorDensity : FMath::Min(Event->GetMaxActorDensityOverride(), MaxActorDensity);

    if (HasEventData())
        ((FEventDataFilterRules*)Data)->EventData = EventData;
}

UScriptStruct* FFortAthenaLivingWorldPointProviderFilterRules::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderFilterRules"));

    return Struct;
}

bool FFortAthenaLivingWorldPointProviderFilterRules::HasExpectedSpawnCount()
{
    static auto bHasExpectedSpawnCount = StaticStruct() && StaticStruct()->GetPropertiesSize() >= (int32)sizeof(FSpawnRules);

    return bHasExpectedSpawnCount;
}

bool FFortAthenaLivingWorldPointProviderFilterRules::HasDensityRules()
{
    static auto bHasDensityRules = StaticStruct() && StaticStruct()->GetPropertiesSize() >= (int32)sizeof(FDensityFilterRules);

    return bHasDensityRules;
}

bool FFortAthenaLivingWorldPointProviderFilterRules::HasEventRules()
{
    static auto bHasEventRules = StaticStruct() && StaticStruct()->GetPropertiesSize() >= (int32)sizeof(FEventFilterRules);

    return bHasEventRules;
}

bool FFortAthenaLivingWorldPointProviderFilterRules::HasEventData()
{
    static auto bHasEventData = StaticStruct() && StaticStruct()->GetPropertiesSize() >= (int32)sizeof(FEventDataFilterRules);

    return bHasEventData;
}

FFortAthenaLivingWorldPointProviderFilterRules::FSafeZoneRules& FFortAthenaLivingWorldPointProviderFilterRules::GetSafeZoneRules() const
{
    return HasExpectedSpawnCount() ? ((FSpawnRules*)Data)->SafeZoneRules : *(FSafeZoneRules*)Data;
}

FFortAthenaLivingWorldPointProviderFilterRules::FEventFilterRules& FFortAthenaLivingWorldPointProviderFilterRules::GetEventFilterRules() const
{
    return HasEventData() ? ((FEventDataFilterRules*)Data)->EventFilterRules : *(FEventFilterRules*)Data;
}

FFortAthenaLivingWorldPointProviderFilterRules::FDensityRules& FFortAthenaLivingWorldPointProviderFilterRules::GetDensityRules() const
{
    return HasEventRules() ? GetEventFilterRules().DensityRules : ((FDensityFilterRules*)Data)->DensityRules;
}

FFortAthenaLivingWorldPointProviderFilterRules::FPlayerDistanceRules& FFortAthenaLivingWorldPointProviderFilterRules::GetPlayerDistanceRules() const
{
    return HasEventRules() ? GetEventFilterRules().PlayerDistanceRules : ((FDensityFilterRules*)Data)->PlayerDistanceRules;
}

int32 FFortAthenaLivingWorldPointProviderFilterRules::GetExpectedSpawnCount() const
{
    return HasExpectedSpawnCount() ? GetDensityRules().ExpectedSpawnCount : 0;
}

bool FFortAthenaLivingWorldPointProviderFilterRules::GetbOnlyInSafeZone() const
{
    return HasDensityRules() ? GetPlayerDistanceRules().bOnlyInSafeZone : GetSafeZoneRules().bOnlyInSafeZone;
}

bool FFortAthenaLivingWorldPointProviderFilterRules::GetbCheckForActorDensity() const
{
    return HasDensityRules() ? GetPlayerDistanceRules().bCheckForActorDensity : GetSafeZoneRules().bCheckForActorDensity;
}

void FFortAthenaLivingWorldPointProviderFilterRules::SetbCheckForActorDensity(bool bCheckForActorDensity)
{
    (HasDensityRules() ? GetPlayerDistanceRules().bCheckForActorDensity : GetSafeZoneRules().bCheckForActorDensity) = bCheckForActorDensity;
}

UScriptStruct* FFortAthenaLivingWorldPointProviderSpawnLimiter::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderSpawnLimiter"));

    return Struct;
}

FFortAthenaLivingWorldPointProviderSpawnLimiter* FFortAthenaLivingWorldPointProviderSpawnLimiter::Get(const AActor* PointProvider)
{
    auto SpawnLimiter = PointProvider && StaticStruct() ? PointProvider->GetClass()->FindPropertyByName(FName(TEXT("SpawnLimiter"))) : nullptr;

    return SpawnLimiter ? (FFortAthenaLivingWorldPointProviderSpawnLimiter*)SpawnLimiter->ContainerPtrToValuePtr<void>((void*)PointProvider) : nullptr;
}

bool FFortAthenaLivingWorldPointProviderSpawnLimiter::CanSpawn(int32 ExpectedSpawnCount)
{
    static auto MaxNumberOfSpawn = StaticStruct()->FindPropertyByName(FName(TEXT("MaxNumberOfSpawn")));
    const int32 MaxSpawnCount = (int32)MaxNumberOfSpawn->ContainerPtrToValuePtr<FScalableFloat>(this)->GetValueAtLevel(0.0f);

    return MaxSpawnCount < 0 || CurrentNumberOfSpawn + ExpectedSpawnCount <= MaxSpawnCount;
}

UClass* IFortAthenaLivingWorldPointProviderInterface::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface"));

    return Class;
}

bool IFortAthenaLivingWorldPointProviderInterface::HasActorDensityComputationRadius()
{
    static auto GetValidLocation = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetValidLocation"));
    static auto bHasActorDensityComputationRadius = GetValidLocation && GetValidLocation->FindPropertyByName(FName(TEXT("ActorDensityComputationRadius")));

    return bHasActorDensityComputationRadius;
}

bool IFortAthenaLivingWorldPointProviderInterface::HasRequestEnablePointProvider()
{
    static auto RequestEnablePointProvider = StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:RequestEnablePointProvider"));

    return RequestEnablePointProvider;
}

bool IFortAthenaLivingWorldPointProviderInterface::GetValidLocation(const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter, float ActorDensityComputationRadius, FVector& OutPosition, FRotator& OutRotation) const
{
    TGameValue<FVector> GameOutPosition(OutPosition);
    TGameValue<FRotator> GameOutRotation(OutRotation);
    bool bValidLocation = false;

    if (HasActorDensityComputationRadius())
    {
        static auto GetValidLocationWithRadius = Anchor::VirtualFunction<bool (*)(const IFortAthenaLivingWorldPointProviderInterface*, const FFortAthenaLivingWorldPointProviderFilterRules&, float, TGameValue<FVector>&, TGameValue<FRotator>&)>(TEXT("IFortAthenaLivingWorldPointProviderInterface::GetValidLocation"))
            .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetValidLocation"))
            .Find("call [rax+0x*]")
            .Get();

        bValidLocation = GetValidLocationWithRadius(this, PointFilter, ActorDensityComputationRadius, GameOutPosition, GameOutRotation);
    }
    else
    {
        static auto GetValidLocation = Anchor::VirtualFunction<bool (*)(const IFortAthenaLivingWorldPointProviderInterface*, const FFortAthenaLivingWorldPointProviderFilterRules&, TGameValue<FVector>&, TGameValue<FRotator>&)>(TEXT("IFortAthenaLivingWorldPointProviderInterface::GetValidLocation"))
            .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetValidLocation"))
            .Find("call [rax+0x*]")
            .Get();

        bValidLocation = GetValidLocation(this, PointFilter, GameOutPosition, GameOutRotation);
    }

    OutPosition = GameOutPosition.Get();
    OutRotation = GameOutRotation.Get();

    return bValidLocation;
}

void IFortAthenaLivingWorldPointProviderInterface::GetFiltersTags(FGameplayTagContainer& FilterTags) const
{
    static auto GetFiltersTags = Anchor::VirtualFunction<void (*)(const IFortAthenaLivingWorldPointProviderInterface*, FGameplayTagContainer&)>(TEXT("IFortAthenaLivingWorldPointProviderInterface::GetFiltersTags"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetFiltersTags"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetFiltersTags"))
        .Find("call [rax+0x*]")
        .Get();

    GetFiltersTags(this, FilterTags);
}

void IFortAthenaLivingWorldPointProviderInterface::OnSpawnedActor(AActor* SpawnedActor, const FVector& PositionFromProvider) const
{
    static auto OnSpawnedActor = Anchor::VirtualFunction<void (*)(const IFortAthenaLivingWorldPointProviderInterface*, AActor*, const TGameValue<FVector>&)>(TEXT("IFortAthenaLivingWorldPointProviderInterface::OnSpawnedActor"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:OnSpawnedActor"))
        .Find("call [rax+0x*]")
        .Get();

    OnSpawnedActor(this, SpawnedActor, PositionFromProvider);
}

void IFortAthenaLivingWorldPointProviderInterface::OnSpawnedActorFailed()
{
    static auto OnSpawnedActorFailed = Anchor::VirtualFunction<void (*)(IFortAthenaLivingWorldPointProviderInterface*)>(TEXT("IFortAthenaLivingWorldPointProviderInterface::OnSpawnedActorFailed"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:OnSpawnedActorFailed"))
        .Find("jmp [rax+0x*]")
        .Get();

    OnSpawnedActorFailed(this);
}

void IFortAthenaLivingWorldPointProviderInterface::OnEventRequested()
{
    static auto OnEventRequested = Anchor::VirtualFunction<void (*)(IFortAthenaLivingWorldPointProviderInterface*)>(TEXT("IFortAthenaLivingWorldPointProviderInterface::OnEventRequested"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:OnEventRequested"))
        .Find("jmp [rax+0x*]")
        .Get();

    OnEventRequested(this);
}

void IFortAthenaLivingWorldPointProviderInterface::EnablePointProvider()
{
    DETOUR(IFortAthenaLivingWorldPointProviderInterface, EnablePointProvider, Anchor::Hook()
        .If(UFortAthenaLivingWorldManager::GetEventInstancesOffset() > 0)
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:EnablePointProvider"))
        .Find("jmp [rax+0x*]")
        .Optional()
        .InInterfaceVTables(AFortAthenaLivingWorldVolume::StaticClass(), StaticClass(), "ret*"));

    static auto DefaultObject = AFortAthenaLivingWorldVolume::StaticClass()->GetDefaultObject(false);
    static auto PointerOffset = (uint8*)DefaultObject->GetInterfaceAddress(StaticClass()) - (uint8*)DefaultObject;

    ((AFortAthenaLivingWorldVolume*)((uint8*)this - PointerOffset))->EnablePointProvider();
}

EPointProviderEnableResult IFortAthenaLivingWorldPointProviderInterface::RequestEnablePointProvider()
{
    DETOUR(IFortAthenaLivingWorldPointProviderInterface, RequestEnablePointProvider, Anchor::Hook()
        .If(HasRequestEnablePointProvider() && UFortAthenaLivingWorldManager::HasEventRuntimes())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:RequestEnablePointProvider"))
        .Find("call [rax+0x*]")
        .Optional()
        .InInterfaceVTables(AFortAthenaLivingWorldVolume::StaticClass(), StaticClass(), "mov al, 0x2; ret*"));

    static auto DefaultObject = AFortAthenaLivingWorldVolume::StaticClass()->GetDefaultObject(false);
    static auto PointerOffset = (uint8*)DefaultObject->GetInterfaceAddress(StaticClass()) - (uint8*)DefaultObject;

    return ((AFortAthenaLivingWorldVolume*)((uint8*)this - PointerOffset))->EnablePointProvider();
}

void IFortAthenaLivingWorldPointProviderInterface::DisablePointProvider()
{
    DETOUR(IFortAthenaLivingWorldPointProviderInterface, DisablePointProvider, Anchor::Hook()
        .If(UFortAthenaLivingWorldManager::GetEventInstancesOffset() > 0 || (HasRequestEnablePointProvider() && UFortAthenaLivingWorldManager::HasEventRuntimes()))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:DisablePointProvider"))
        .Find("jmp [rax+0x*]")
        .Optional()
        .InInterfaceVTables(AFortAthenaLivingWorldVolume::StaticClass(), StaticClass(), "ret*"));

    static auto DefaultObject = AFortAthenaLivingWorldVolume::StaticClass()->GetDefaultObject(false);
    static auto PointerOffset = (uint8*)DefaultObject->GetInterfaceAddress(StaticClass()) - (uint8*)DefaultObject;

    ((AFortAthenaLivingWorldVolume*)((uint8*)this - PointerOffset))->DisablePointProvider();
}

bool IFortAthenaLivingWorldPointProviderInterface::IsEnabled(const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter) const
{
    static auto IsEnabled = Anchor::VirtualFunction<bool (*)(const IFortAthenaLivingWorldPointProviderInterface*, const FFortAthenaLivingWorldPointProviderFilterRules&)>(TEXT("IFortAthenaLivingWorldPointProviderInterface::IsEnabled"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:IsEnabled"))
        .Find("call [rax+0x*]")
        .Get();

    return IsEnabled(this, PointFilter);
}

void IFortAthenaLivingWorldPointProviderInterface::RegisterToLivingWorldManager(AActor* PointProvider)
{
    DETOUR(IFortAthenaLivingWorldPointProviderInterface, RegisterToLivingWorldManager, Anchor::Hook()
        .If(UFortAthenaLivingWorldManager::HasEventRuntimes())
        .Optional()
        .String("IFortAthenaLivingWorldPointProviderInterface::RegisterToLivingWorldManager")
        .Start()
        .Or()
        .If(UFortAthenaLivingWorldManager::HasEventRuntimes())
        .Optional()
        .String(TEXT("[%s] %s - failed to register loaded PP because there is no LWM"))
        .Start()
        .Or()
        .If(UFortAthenaLivingWorldManager::HasEventRuntimes())
        .Optional()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaPatrolPathPointProvider:OnCurrentPlaylistLoaded"))
        .Find("and qword ptr [rcx+0x*], 0x0; mov rdx, rcx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(UFortAthenaLivingWorldManager::HasEventRuntimes())
        .Optional()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaPatrolPathPointProvider:OnCurrentPlaylistLoaded"))
        .Find("mov rcx, rsi; call 0x*; mov rdi, rax; test rax, rax")
        .Find("call 0x*", 2)
        .Target()
        .Inline());

    Original(PointProvider);

    auto World = PointProvider ? PointProvider->GetWorld() : nullptr;
    auto GameState = World ? World->GetGameState() : nullptr;
    auto LivingWorldManager = GameState ? (UFortAthenaLivingWorldManager*)GameState->FindComponentByClass(UFortAthenaLivingWorldManager::StaticClass()) : nullptr;

    if (LivingWorldManager && GameState->HasAuthority())
        LivingWorldManager->RegisterStaticPointProvider(PointProvider);
}
