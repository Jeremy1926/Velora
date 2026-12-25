#include "pch.h"
#include "FortAthenaLivingWorldManager.h"
#include "FortAthenaLivingWorldCategory.h"
#include "FortAthenaLivingWorldConfigData.h"
#include "Config.h"
#include "FortAthenaLivingWorldDensityGrid.h"
#include "FortAthenaLivingWorldEncounter.h"
#include "FortAthenaLivingWorldEvent.h"
#include "FortAthenaLivingWorldEventData.h"
#include "FortAthenaLivingWorldPlayerTracker.h"
#include "FortAthenaLivingWorldPointProviderInterface.h"
#include "FortAthenaLivingWorldVolume.h"
#include "FortAthenaPatrolPathPointProvider.h"
#include "Athena/AI/AthenaAISpawner.h"
#include "Athena/AI/AthenaAISystem.h"
#include "Athena/AI/FortAthenaAISpawnerData.h"
#include "Athena/FortAthenaActorSpawnerData.h"
#include "Athena/FortGameStateAthena.h"
#include "Athena/FortSafeZoneIndicator.h"
#include "AI/FortAthenaAIBotController.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Pawns/FortPawn.h"
#include "Pawns/FortPlayerPawn.h"
#include "Components/SceneComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Pawn.h"
#include "Engine/DataTable.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Math/UnrealMathUtility.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Templates/Casts.h"
#include "Templates/Sorting.h"
#include "UObject/Class.h"
#include "UObject/SparseDelegate.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"
#include <cfloat>

TArray<UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeDataEntry> UFortAthenaLivingWorldManager::EventRuntimeData;

TArray<UFortAthenaLivingWorldManager::FLivingWorldEventRequest> UFortAthenaLivingWorldManager::PendingEventRequests;

TArray<UFortAthenaLivingWorldManager::FLivingWorldPendingEQSSpawn> UFortAthenaLivingWorldManager::PendingEQSSpawns;

TArray<UFortAthenaLivingWorldManager::FEventRuntimeEQSSpawn> UFortAthenaLivingWorldManager::PendingEventRuntimeEQSSpawns;

int32 UFortAthenaLivingWorldManager::NextEQSSpawnRequestID = INDEX_NONE;

TArray<UFortAthenaLivingWorldManager::FLivingWorldActorUpdateInfo> UFortAthenaLivingWorldManager::ActorToDespawnQueue;

int32 UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetTypeSize()
{
    return GetRespawnTimeOffset() + sizeof(float) + sizeof(int32);
}

int32 UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetRespawnTimeOffset()
{
    static auto RespawnTime = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventInstance::RespawnTime"))
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Optional()
        .Find("addss xmm*, [*+0x*]; movss [*+0x*], xmm*")
        .Find("movss [*+0x*], xmm*")
        .Disp();

    return RespawnTime;
}

int32 UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetSpawnedActorsOffset()
{
    if (GetSpawnedActorPointProvidersOffset() <= 0)
        return GetRespawnTimeOffset() - (int32)sizeof(TArray<TWeakObjectPtr<AActor>>);

    static auto SpawnedActors = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventInstance::SpawnedActors"))
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov r9b, 0x1; lea rcx, [rdi+0x*]; mov edx, ebp; call 0x*")
        .Find("lea rcx, [rdi+0x*]")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov r9b, 0x1; mov edx, r15d; call 0x*")
        .Disp();

    return SpawnedActors;
}

int32 UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetSpawnedActorPointProvidersOffset()
{
    static auto SpawnedActorPointProviders = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventInstance::SpawnedActorPointProviders"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:OnSpawnedActorDestroyed")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov r14d, ebp; lea r15, [rdi+0x*]")
        .Find("lea r15, [rdi+0x*]")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:OnSpawnedActorDestroyed")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov r14d, r15d; lea r12, [rbx+0x*]")
        .Find("lea r12, [rbx+0x*]")
        .Optional()
        .Disp();

    return SpawnedActorPointProviders;
}

int32 UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetEncounterInstanceOffset()
{
    static auto EncounterInstance = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventInstance::EncounterInstance"))
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() <= 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, [rbx+0x*]; test rcx, rcx; jz 0x*; mov rdx, [rcx+0x*]; test rdx, rdx; jz 0x*; mov rcx, r14; call 0x*")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, [rbx+0x*]; test rcx, rcx; jz 0x*; mov rdx, [rcx+0x*]; test rdx, rdx; jz 0x*; lea rcx, [rsi+0x*]; call 0x*")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, [rbx+0x*]; test rcx, rcx; jz 0x*; mov rdx, [rcx+0x*]; test rdx, rdx; jz 0x*; lea rcx, [r14+0x*]; call 0x*")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rax, [rbx+0x*]; test rax, rax; jz 0x*; mov rdx, [rax+0x*]; test rdx, rdx; jz 0x*; mov rcx, r12; call 0x*")
        .Optional()
        .Disp();

    return EncounterInstance;
}

int32 UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetPendingSpawnRequestsOffset()
{
    static auto PendingSpawnRequests = GetSpawnedActorPointProvidersOffset() > 0 ? GetSpawnedActorPointProvidersOffset() + (int32)sizeof(TArray<FScriptInterface>) : (int32)(sizeof(FFortAthenaLivingWorldCategory*) + sizeof(FFortAthenaLivingWorldEvent*) + sizeof(TWeakObjectPtr<UFortAthenaLivingWorldEventData>));

    return PendingSpawnRequests;
}

UFortAthenaLivingWorldManager::FLivingWorldEventInstance::~FLivingWorldEventInstance()
{
    GetSpawnedActors().~TArray();

    if (GetPendingActorSpawnEventRequestsOffset() <= 0)
        GetPendingSpawnRequests().~TArray();

    if (auto SpawnedActorPointProviders = GetSpawnedActorPointProviders())
        SpawnedActorPointProviders->~TArray();
}

TArray<TWeakObjectPtr<AActor>>& UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetSpawnedActors()
{
    return *(TArray<TWeakObjectPtr<AActor>>*)((uint8*)this + GetSpawnedActorsOffset());
}

TArray<FScriptInterface>* UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetSpawnedActorPointProviders()
{
    return GetSpawnedActorPointProvidersOffset() > 0 ? (TArray<FScriptInterface>*)((uint8*)this + GetSpawnedActorPointProvidersOffset()) : nullptr;
}

TArray<UFortAthenaLivingWorldManager::FLivingWorldPendingSpawnRequest>& UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetPendingSpawnRequests()
{
    return *(TArray<FLivingWorldPendingSpawnRequest>*)((uint8*)this + GetPendingSpawnRequestsOffset());
}

UFortAthenaLivingWorldEncounterInstance*& UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetEncounterInstance()
{
    return *(UFortAthenaLivingWorldEncounterInstance**)((uint8*)this + GetEncounterInstanceOffset());
}

float& UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetRespawnTime()
{
    return *(float*)((uint8*)this + GetRespawnTimeOffset());
}

int32& UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetActorCount()
{
    return *(int32*)((uint8*)this + GetRespawnTimeOffset() + sizeof(float));
}

UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::FLivingWorldEventRuntimeData()
{
    memset(Data, 0, sizeof(Data));

    GetActivationTime() = -1.0f;
}

int32 UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::GetSpawnedCountOffset()
{
    static auto SpawnedCount = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::SpawnedCount"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Optional()
        .Find("mov r9d, r14d; mov r8, r12; mov rdx, rdi; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("sub ecx, [r14+0x*]")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Optional()
        .Find("mov r9d, r14d; mov r8, r15; mov rdx, rsi; mov rcx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("sub ecx, [r14+0x*]")
        .Disp();

    return SpawnedCount > 0 ? SpawnedCount : (int32)sizeof(float);
}

int32 UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::GetTotalPointProviderWeightOffset()
{
    static auto TotalPointProviderWeight = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::TotalPointProviderWeight"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*", 3)
        .Target()
        .Find("mov [rsp+0x20], rcx; lea r9, [*+0x*]; mov rcx, *; mov r8, rax; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("addss xmm0, [rsi+0x*]; add rbx, 0x*; movss [rsi+0x*], xmm0")
        .Optional()
        .Disp();

    return TotalPointProviderWeight > 0 ? TotalPointProviderWeight : (int32)(sizeof(float) + sizeof(int32));
}

int32 UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::GetDensityComputationRangeOffset()
{
    static auto DensityComputationRange = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::DensityComputationRange"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Optional()
        .Find("movss xmm2, dword ptr [r12+0x*]; lea rdx, [rbp-0x*]; mov rcx, rbx; call 0x*")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Optional()
        .Find("movss xmm2, dword ptr [r15+0x*]; lea rdx, [rbp-0x*]; mov rcx, rdi; call 0x*")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Optional()
        .Find("movss xmm2, dword ptr [r15+0x*]; lea rcx, [rdi+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Disp();

    return DensityComputationRange > 0 ? DensityComputationRange : (int32)(sizeof(float) + sizeof(int32) + sizeof(float));
}

float& UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::GetActivationTime()
{
    return *(float*)Data;
}

int32& UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::GetSpawnedCount()
{
    return *(int32*)(Data + GetSpawnedCountOffset());
}

float& UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::GetTotalPointProviderWeight()
{
    return *(float*)(Data + GetTotalPointProviderWeightOffset());
}

float& UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::GetDensityComputationRange()
{
    return *(float*)(Data + GetDensityComputationRangeOffset());
}

UClass* UFortAthenaLivingWorldManager::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager"));

    return Class;
}

UFortAthenaLivingWorldManager::FLivingWorldPendingActorSpawnEventRequest::FRequestInfo::FRequestInfo()
{
    memset(Data, 0, sizeof(Data));
}

void UFortAthenaLivingWorldManager::FLivingWorldPendingActorSpawnEventRequest::FRequestInfo::SetLocation(const FVector& InLocation)
{
    TGameLayout<FVector>::Store(Data, InLocation);
}

FScriptInterface& UFortAthenaLivingWorldManager::FLivingWorldPendingActorSpawnEventRequest::FRequestInfo::GetPointProvider()
{
    return UE::LWC::IsEnabled() ? ((TLayout<FVector3d>*)Data)->PointProvider : ((TLayout<FVector>*)Data)->PointProvider;
}

int32& UFortAthenaLivingWorldManager::FLivingWorldPendingActorSpawnEventRequest::FRequestInfo::GetRequestID()
{
    return UE::LWC::IsEnabled() ? ((TLayout<FVector3d>*)Data)->RequestID : ((TLayout<FVector>*)Data)->RequestID;
}

int32& UFortAthenaLivingWorldManager::FLivingWorldPendingActorSpawnEventRequest::FRequestInfo::GetPreRegistrationHandle()
{
    return UE::LWC::IsEnabled() ? ((TLayout<FVector3d>*)Data)->PreRegistrationHandle : ((TLayout<FVector>*)Data)->PreRegistrationHandle;
}

int32 UFortAthenaLivingWorldManager::GetEventInstancesOffset()
{
    static auto bAnchorMissed = StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")) && (GetPendingActorSpawnEventRequestsOffset() <= 0 || FLivingWorldEventInstance::GetRespawnTimeOffset() <= 0 || FLivingWorldEventInstance::GetSpawnedActorsOffset() <= 0);

    static auto bHasEventRuntimeMap = StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("EventRuntimeMap")));

    if (bAnchorMissed || bHasEventRuntimeMap)
        return 0;

    static auto EventInstances = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::EventInstances"))
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Optional()
        .Find("movzx eax, byte ptr [rax+0x*]; xor r14d, r14d; mov [rsp+0x*], eax; cmp [*+0x*], r14d")
        .Find("lea r12, [*+0x*]")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r14d, r14d; test eax, eax; jle 0x*; lea *, [*+0x*]")
        .Find("lea *, [*+0x*]")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r13d, r13d; test eax, eax; jle 0x*; lea *, [*+0x*]")
        .Find("lea *, [*+0x*]")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("test ecx, ecx; jle 0x*; lea r14, [rsi+0x*]")
        .Find("lea r14, [rsi+0x*]")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("test ecx, ecx; jle 0x*; lea rsi, [r14+0x*]")
        .Find("lea rsi, [r14+0x*]")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() <= 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("test ecx, ecx; jle 0x*; lea rsi, [rbp+0x*]")
        .Find("lea rsi, [rbp+0x*]")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r14d, r14d; mov [rsp+0x*], eax; test ecx, ecx; jle 0x*; lea *, [*+0x*]")
        .Find("lea *, [*+0x*]")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea r14, [rsi+0x*]; mov [rsp+0x*], r12b; mov rcx, r14")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea r1*, [r*+0x*]; mov *[rbp-0x*], *; mov rcx, r1*; lea r9, [rbp-0x*]; mov r8, r*; lea rdx, [rbp-0x*]; call 0x*")
        .Disp();

    return EventInstances;
}

int32 UFortAthenaLivingWorldManager::GetPendingActorSpawnEventRequestsOffset()
{
    static auto PendingActorSpawnEventRequests = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::PendingActorSpawnEventRequests"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Optional()
        .Find("test ecx, ecx; jle 0x*; lea r12, [r13+0x*]")
        .Find("lea r12, [r13+0x*]")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("test ecx, ecx; jle 0x*; lea r12, [r14+0x*]")
        .Find("lea r12, [r14+0x*]")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("test ecx, ecx; jle 0x*; lea r12, [r15+0x*]")
        .Find("lea r12, [r15+0x*]")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("test ecx, ecx; jle 0x*; lea rdi, [r13+0x*]")
        .Find("lea rdi, [r13+0x*]")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("test ecx, ecx; jle 0x*; lea r15, [r13+0x*]")
        .Find("lea r15, [r13+0x*]")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rdi, [rcx+0x*]; movaps xmm0, *; mov rsi, rdx; mov r13, rcx")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r13, [rcx+0x*]; movaps xmm0, *; mov rdi, rdx; mov r14, rcx")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rbx, [rcx+0x*]; movaps xmm0, *; mov rdi, rdx; mov r14, rcx")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r15, [rcx+0x*]")
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r13, [rcx+0x*]; lea rax, [rsp+0x*]; mov [rsp+0x*], rax; movaps xmm0, *")
        .Or()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("DensityGridIDSelector"))))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r*, [rcx+0x*]")
        .Or()
        .At(GetSharedOnActorSpawned())
        .Find("lea r*, [rcx+0x*]; mov r*, [rcx+0x*]")
        .Or()
        .At(GetSharedOnActorSpawned())
        .Find("mov r*, [rcx+0x*]; lea r*, [rax+rax*8]; shl r*, 0x4")
        .Or()
        .At(GetSharedOnActorSpawned())
        .Find("lea r*, [r*+0x*]; mov rax, [r*+0x*]")
        .Optional()
        .Disp();

    return PendingActorSpawnEventRequests;
}

int32 UFortAthenaLivingWorldManager::GetPendingEventRequestsOffset()
{
    static auto GlobalConditionContainer = StaticClass() ? StaticClass()->FindPropertyByName(FName(TEXT("GlobalConditionContainer"))) : nullptr;
    static auto PendingEventRequests = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::PendingEventRequests"))
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("DensityGridIDSelector"))))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:CancelSpawnRequest"))
        .Optional()
        .Find("add rcx, 0x*")
        .Or()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("DensityGridIDSelector"))))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:CancelSpawnRequest"))
        .Find("sub rcx, 0x*")
        .Or()
        .At(GetFindPendingRequest())
        .Find("mov rbx, [r*+0x*]; lea r*, [r*+0x10]")
        .Or()
        .At(GetFindPendingRequest())
        .Find("mov r8, [rcx+0x*]")
        .Or()
        .At(GetFindPendingRequest())
        .Find("mov rbx, [r*+0x*]; shl rax, 0x3")
        .Optional()
        .Get();

    return PendingEventRequests > 0 ? (int32)PendingEventRequests : GlobalConditionContainer ? GlobalConditionContainer->GetOffset_ForInternal() + GlobalConditionContainer->GetSize() : 0;
}

int32 UFortAthenaLivingWorldManager::GetOnSpawnedActorFailedSlot()
{
    static auto OnSpawnedActorFailed = Anchor::Slot(TEXT("IFortAthenaLivingWorldPointProviderInterface::OnSpawnedActorFailed"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r9, [r*+0x38]")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r8, rax; lea rdx, [r*+0x20]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Or()
        .At(GetSharedOnActorSpawned())
        .Find("lea rdx, [r*+0x20]; mov rcx, r*; mov r8, rax; mov r9, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Get();

    return OnSpawnedActorFailed;
}

void UFortAthenaLivingWorldManager::LivingWorldManagerRegisterPointProvider(AActor* PointProvider)
{
    if (GetEventInstancesOffset() <= 0 && !HasEventRuntimes())
        return;

    auto World = PointProvider ? PointProvider->GetWorld() : nullptr;
    auto GameState = World ? World->GetGameState() : nullptr;
    auto LivingWorldManager = GameState ? (UFortAthenaLivingWorldManager*)GameState->FindComponentByClass(StaticClass()) : nullptr;

    if (!LivingWorldManager || !LivingWorldManager->IsLivingWorldEnabled() || !GameState->HasAuthority())
        return;

    if (HasEventRuntimes())
    {
        auto CachedLivingWorldManager = PointProvider->GetClass()->FindPropertyByName(FName(TEXT("CachedLivingWorldManager")));

        if (CachedLivingWorldManager && (*CachedLivingWorldManager->ContainerPtrToValuePtr<UFortAthenaLivingWorldManager*>(PointProvider) != LivingWorldManager || PointProvider->IsA(AFortAthenaLivingWorldVolume::StaticClass())))
        {
            *CachedLivingWorldManager->ContainerPtrToValuePtr<UFortAthenaLivingWorldManager*>(PointProvider) = LivingWorldManager;

            LivingWorldManager->AddRegisteredPointProvider();
        }

        FScriptInterface PointProviderInterface;

        PointProviderInterface.SetObject(PointProvider);
        PointProviderInterface.SetInterface(PointProvider->GetInterfaceAddress(IFortAthenaLivingWorldPointProviderInterface::StaticClass()));

        LivingWorldManager->EnablePointProvider(PointProviderInterface);
        return;
    }

    LivingWorldManager->AddPointProvider(PointProvider);
}

void UFortAthenaLivingWorldManager::LivingWorldManagerUnregisterPointProvider(AActor* PointProvider)
{
    if (GetEventInstancesOffset() <= 0 && !HasEventRuntimes())
        return;

    auto World = PointProvider ? PointProvider->GetWorld() : nullptr;
    auto GameState = World ? World->GetGameState() : nullptr;
    auto LivingWorldManager = GameState ? (UFortAthenaLivingWorldManager*)GameState->FindComponentByClass(StaticClass()) : nullptr;

    if (!LivingWorldManager || !GameState->HasAuthority())
        return;

    if (HasEventRuntimes())
    {
        FScriptInterface PointProviderInterface;

        PointProviderInterface.SetObject(PointProvider);
        PointProviderInterface.SetInterface(PointProvider->GetInterfaceAddress(IFortAthenaLivingWorldPointProviderInterface::StaticClass()));

        LivingWorldManager->DisablePointProvider(PointProviderInterface);
        return;
    }

    LivingWorldManager->RemovePointProvider(PointProvider);
}

void UFortAthenaLivingWorldManager::AddRegisteredPointProvider()
{
    static auto RegisteredPointProvidersCount = StaticClass()->FindPropertyByName(FName(TEXT("RegisteredPointProvidersCount")));

    if (!RegisteredPointProvidersCount)
        return;

    (*RegisteredPointProvidersCount->ContainerPtrToValuePtr<int32>(this))++;

    if (GetConfig())
        SetComponentTickEnabled(true);
}

bool UFortAthenaLivingWorldManager::IsLivingWorldEnabled()
{
    return GetLagerEnabled().GetValueAtLevel(0.0f) > 0.0f && !FParse::Param(FCommandLine::Get(), TEXT("NoLager"));
}

void UFortAthenaLivingWorldManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    DETOUR(UFortAthenaLivingWorldManager, TickComponent, Anchor::Hook()
        .If(StaticClass() && (GetEventInstancesOffset() > 0 || HasEventRuntimes()))
        .At(Scanner::Virtual<const void*>(&((UActorComponent*)UActorComponent::StaticClass()->GetDefaultObject(false))->GetPrimaryComponentTick(), sizeof(void*)))
        .Find("mulss xmm1, *")
        .Find("call [*+0x*]")
        .Or()
        .If(StaticClass() && (GetEventInstancesOffset() > 0 || HasEventRuntimes()))
        .At(Scanner::Virtual<const void*>(&((UActorComponent*)UActorComponent::StaticClass()->GetDefaultObject(false))->GetPrimaryComponentTick(), sizeof(void*)))
        .Call()
        .Find("mulss xmm1, *")
        .Find("call [*+0x*]")
        .Or()
        .If(StaticClass() && (GetEventInstancesOffset() > 0 || HasEventRuntimes()))
        .At(Scanner::Virtual<const void*>(&((UActorComponent*)UActorComponent::StaticClass()->GetDefaultObject(false))->GetPrimaryComponentTick(), sizeof(void*) * 3))
        .Find("mulss xmm*, *; mov r*, [r*+0x28]; mov rax, [r*]; mov rax, [rax+0x*]")
        .Find("mov rax, [rax+0x*]")
        .Or()
        .If(StaticClass() && (GetEventInstancesOffset() > 0 || HasEventRuntimes()))
        .At(Scanner::Virtual<const void*>(&((UActorComponent*)UActorComponent::StaticClass()->GetDefaultObject(false))->GetPrimaryComponentTick(), sizeof(void*) * 3))
        .Find("mulss xmm*, *; mov r*, [r*+0x28]; mov rax, [r*]; *; *; *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .If(StaticClass() && (GetEventInstancesOffset() > 0 || HasEventRuntimes()))
        .At(Scanner::Virtual<const void*>(&((UActorComponent*)UActorComponent::StaticClass()->GetDefaultObject(false))->GetPrimaryComponentTick(), sizeof(void*) * 3))
        .Find("mulss xmm1, *")
        .Find("call [*+0x*]")
        .InChildVTablesCounted(StaticClass()));

    if (ThisTickFunction)
        Original(DeltaTime, TickType, ThisTickFunction);

    if (HasEventRuntimes())
    {
        TickEventRuntimes(DeltaTime);
        return;
    }

    auto World = GetWorld();
    auto& NextEventGenerationTime = GetNextEventGenerationTime();
    auto Config = GetConfig();

    if (!World || !Config || !Config->GetCategoryTable() || NextEventGenerationTime < 0.0f)
        return;

    auto PlayerTracker = GetPlayerTracker();

    if (PlayerTracker)
        PlayerTracker->UpdateTimeSinceLastRefresh(DeltaTime);

    if (World->GetTimeSeconds() >= NextEventGenerationTime)
    {
        NextEventGenerationTime = World->GetTimeSeconds() + Config->GetMinimumEventGenerationInterval().GetValueAtLevel(0.0f);

        if (PlayerTracker && GetCachedGameState())
            PlayerTracker->RefreshTree(World, GetCachedGameState());

        GenerateEvents();
    }

    UpdateEncounterInstances();
    ProcessEventRequests();
    ProcessEQSRequests();
    UpdateActorsInfo();
    DespawnActors();

    auto ActorDensityGrid = GetActorDensityGrid();
    auto MaxActorDensityUpdatesPerTick = Config->GetMaxActorDensityUpdatesPerTick();

    if (ActorDensityGrid && MaxActorDensityUpdatesPerTick)
        ActorDensityGrid->UpdateActors((int32)MaxActorDensityUpdatesPerTick->GetValueAtLevel(0.0f));
}

void UFortAthenaLivingWorldManager::GenerateEvents()
{
    auto Config = GetConfig();
    auto CategoryTable = Config && Config->GetCategoryTable() ? Config->GetCategoryTable()->LoadSynchronous() : nullptr;

    if (!CategoryTable || !GetCachedGameState())
        return;

    auto& EventInstances = GetEventInstances();
    const float TimeSeconds = GetWorld()->GetTimeSeconds();

    for (int32 Index = EventInstances.Num() - 1; Index >= 0; Index--)
    {
        if (!EventInstances[Index].GetSpawnedActors().Num() && (GetPendingActorSpawnEventRequestsOffset() > 0 || !EventInstances[Index].GetPendingSpawnRequests().Num()) && TimeSeconds >= EventInstances[Index].GetRespawnTime())
            EventInstances.RemoveAt(Index);
    }

    TArray<FFortAthenaLivingWorldCategory*> Categories;

    for (auto& CategoryPair : CategoryTable->RowMap)
        Categories.Add((FFortAthenaLivingWorldCategory*)CategoryPair.Value);

    if (FFortAthenaLivingWorldCategory::StaticStruct()->FindPropertyByName(FName(TEXT("Priority"))))
        Sort(Categories.GetData(), Categories.Num(), [](FFortAthenaLivingWorldCategory& A, FFortAthenaLivingWorldCategory& B) { return A.GetPriority() > B.GetPriority(); });

    for (auto Category : Categories)
    {
        if (!Category->GetbExcludeFromGlobalAIBudget() && (int32)Config->GetMaxActorCount().GetValueAtLevel(0.0f) - GetActorCount(nullptr, nullptr) <= 0)
            continue;

        if (!Category->IsRequiredByPlaylist(GetPlaylistContextTags()))
            continue;

        auto CategoryRuntimeData = FindOrCreateCategoryRuntimeData(Category);
        auto EventTable = CategoryRuntimeData ? CategoryRuntimeData->CurrentEventTable : Category->GetEventTable().LoadSynchronous();

        if (!EventTable)
            continue;

        GenerateEventRequests(nullptr, Category, EventTable);
    }
}

void UFortAthenaLivingWorldManager::GenerateEventRequests(UFortAthenaLivingWorldEncounterInstance* EncounterInstance, FFortAthenaLivingWorldCategory* Category, UDataTable* EventTable)
{
    auto Config = GetConfig();
    const bool bExcludeFromGlobalAIBudget = Category->GetbExcludeFromGlobalAIBudget();
    int32 ActorBudget = (int32)Config->GetMaxActorCount().GetValueAtLevel(0.0f) - GetActorCount(nullptr, nullptr);

    if (!bExcludeFromGlobalAIBudget && ActorBudget <= 0)
        return;

    int32 CategoryBudget = ComputeCategoryRemainingBudget(Category);
    TArray<FFortAthenaLivingWorldEvent*> ActiveEvents;
    float TotalWeight = 0.0f;

    if (EncounterInstance)
    {
        auto& Stages = *EncounterInstance->GetStages();

        CategoryBudget = FMath::Min(CategoryBudget, (int32)Stages[EncounterInstance->GetCurrentStageIndex()].GetMaximumConcurrentNumberOfAI().GetValueAtLevel(0.0f) - GetTotalEncounterInstanceActorCount(EncounterInstance));
    }

    ComputeActiveEvents(EventTable, ActiveEvents, TotalWeight, EncounterInstance);

    for (int32 Attempt = CategoryBudget; Attempt > 0 && CategoryBudget > 0 && TotalWeight > 0.0f; Attempt--)
    {
        const float Pick = FMath::FRand() * TotalWeight;
        float Weight = 0.0f;
        FFortAthenaLivingWorldEvent* Event = nullptr;

        for (auto ActiveEvent : ActiveEvents)
        {
            if (ActiveEvent->GetWeight() <= 0.0f)
                continue;

            Weight += ActiveEvent->GetWeight();

            if (Pick <= Weight)
            {
                Event = ActiveEvent;
                break;
            }
        }

        if (!Event)
            break;

        auto EventData = Event->GetEventData().LoadSynchronous();
        const int32 EventBudget = FMath::Min(CategoryBudget, GetEventBudget(Event, EncounterInstance));
        const int32 NumActorDescriptions = EventData ? EventData->GetActorDescriptions().Num() : 0;
        auto MinActorCountToSpawn = EventData ? EventData->GetMinActorCountToSpawn() : nullptr;
        auto MaxActorCountToSpawn = EventData ? EventData->GetMaxActorCountToSpawn() : nullptr;
        const int32 MinActorCount = MinActorCountToSpawn ? (int32)MinActorCountToSpawn->GetValueAtLevel(0.0f) : NumActorDescriptions;
        const int32 MaxActorCount = MaxActorCountToSpawn ? (int32)MaxActorCountToSpawn->GetValueAtLevel(0.0f) : NumActorDescriptions;

        if (!NumActorDescriptions || MinActorCount > EventBudget)
        {
            ActiveEvents.RemoveSingle(Event);
            TotalWeight -= Event->GetWeight();
            continue;
        }

        const int32 ActorCount = FMath::Min(FMath::Min(FMath::RandRange(MinActorCount, MaxActorCount), NumActorDescriptions), EventBudget);

        if (ActorCount <= 0)
            continue;

        const FFortAthenaLivingWorldPointProviderFilterRules PointFilter(Event, EventData, ActorCount, FFortAthenaLivingWorldPointProviderFilterRules::HasDensityRules() ? FindOrCreateEventRuntimeData(Event, EncounterInstance).GetDensityComputationRange() : 0.0f, GetMaxActorDensity());
        auto PointProvider = GetRandomPointProvider(EventData->GetProviderFiltersTagQuery(), PointFilter, EncounterInstance, FindOrCreateEventRuntimeData(Event, EncounterInstance));

        if (!PointProvider)
        {
            ActiveEvents.RemoveSingle(Event);
            TotalWeight -= Event->GetWeight();
            continue;
        }

        auto PointProviderInterface = (IFortAthenaLivingWorldPointProviderInterface*)PointProvider->GetInterfaceAddress(IFortAthenaLivingWorldPointProviderInterface::StaticClass());

        for (int32 Index = 0; Index < ActorCount; Index++)
            PointProviderInterface->OnEventRequested();

        FLivingWorldEventRequest EventRequest;
        EventRequest.LivingWorldManager = this;
        EventRequest.Category = Category;
        EventRequest.Event = Event;
        EventRequest.EventData = EventData;
        EventRequest.PointProvider = PointProvider;
        EventRequest.EncounterInstance = EncounterInstance;
        EventRequest.ActorCountToSpawn = ActorCount;

        PendingEventRequests.Add(EventRequest);
        FindOrCreateEventRuntimeData(Event, EncounterInstance).GetSpawnedCount() += ActorCount;

        if (auto CategoryRuntimeData = FindOrCreateCategoryRuntimeData(Category))
            CategoryRuntimeData->GameSpawnedCount += ActorCount;

        CategoryBudget -= ActorCount;
    }
}

void UFortAthenaLivingWorldManager::UpdateEncounterInstances()
{
    if (FLivingWorldEventInstance::GetEncounterInstanceOffset() <= 0)
        return;

    const float TimeSeconds = GetWorld()->GetTimeSeconds();

    for (auto EncounterInstance : GetRunningEncounterInstances())
    {
        if (!EncounterInstance || EncounterInstance->GetbIsPaused())
            continue;

        auto IntervalBetweenEventGeneration = EncounterInstance->GetIntervalBetweenEventGeneration();

        if (!IntervalBetweenEventGeneration)
            continue;

        auto& LastGenerationTime = EncounterInstance->GetLastGenerationTime();

        if ((LastGenerationTime == 0.0f && !EncounterInstance->GetRegisteredPointProviders().Num()) || TimeSeconds <= LastGenerationTime + IntervalBetweenEventGeneration->GetValueAtLevel(0.0f))
            continue;

        LastGenerationTime = TimeSeconds;

        auto Category = EncounterInstance->GetCategory();
        auto& Stages = *EncounterInstance->GetStages();
        const int32 CurrentStageIndex = EncounterInstance->GetCurrentStageIndex();

        if (!Category || CurrentStageIndex < 0 || CurrentStageIndex >= Stages.Num())
            continue;

        auto& Stage = Stages[CurrentStageIndex];
        const int32 EncounterBudget = FMath::Max(0, (int32)Stage.GetMaximumConcurrentNumberOfAI().GetValueAtLevel(0.0f) - GetTotalEncounterInstanceActorCount(EncounterInstance));
        auto EventTable = Stage.GetEventTable().LoadSynchronous();

        if (FMath::Min(EncounterBudget, ComputeCategoryRemainingBudget(Category)) > 0 && EventTable)
            GenerateEventRequests(EncounterInstance, Category, EventTable);
    }
}

int32 UFortAthenaLivingWorldManager::ComputeCategoryRemainingBudget(FFortAthenaLivingWorldCategory* Category)
{
    auto Config = GetConfig();
    const int32 GlobalBudget = FMath::Max(0, (int32)Config->GetMaxActorCount().GetValueAtLevel(0.0f) - GetActorCount(nullptr, nullptr));
    auto CategoryRuntimeData = FindOrCreateCategoryRuntimeData(Category);
    int32 CategoryBudget = FMath::Max(0, Category->GetMaxCount() - GetActorCount(Category, nullptr));

    if (CategoryRuntimeData && Category->GetMaxSpawnedCount() >= 0)
        CategoryBudget = FMath::Min(CategoryBudget, FMath::Max(0, Category->GetMaxSpawnedCount() - CategoryRuntimeData->GameSpawnedCount));

    return Category->GetbExcludeFromGlobalAIBudget() ? CategoryBudget : FMath::Min(GlobalBudget, CategoryBudget);
}

void UFortAthenaLivingWorldManager::ProcessEventRequests()
{
    auto Config = GetConfig();
    int32 EventSpawnBudget = Config ? (int32)Config->GetMaxEventSpawnPerTick().GetValueAtLevel(0.0f) : 0;

    for (int32 Index = 0; Index < PendingEventRequests.Num() && EventSpawnBudget > 0;)
    {
        auto LivingWorldManager = PendingEventRequests[Index].LivingWorldManager.Get();

        if (LivingWorldManager && LivingWorldManager != this)
        {
            Index++;
            continue;
        }

        const FLivingWorldEventRequest EventRequest = PendingEventRequests[Index];
        PendingEventRequests.RemoveAt(Index);

        if (!LivingWorldManager)
            continue;

        RequestSpawnToAISpawnerSystem(EventRequest);
        EventSpawnBudget--;
    }
}

void UFortAthenaLivingWorldManager::UpdateActorsInfo()
{
    auto Config = GetConfig();
    auto World = GetWorld();
    auto ActorInfoUpdateQueue = GetActorInfoUpdateQueue();

    if (!Config || !World || !ActorInfoUpdateQueue || ActorInfoUpdateQueue->IsEmpty())
        return;

    TArray<FLivingWorldActorUpdateInfo> ProcessedActorInfos;
    const int32 MaxActorUpdatesPerTick = (int32)Config->GetMaxActorUpdatesPerTick()->GetValueAtLevel(0.0f);
    const float TimeSeconds = World->GetTimeSeconds();
    int32 ActorUpdates = 0;

    while (!ActorInfoUpdateQueue->IsEmpty() && (MaxActorUpdatesPerTick <= -1 || ActorUpdates < MaxActorUpdatesPerTick))
    {
        FLivingWorldActorUpdateInfo ActorToUpdateInfo;
        ActorInfoUpdateQueue->Dequeue(ActorToUpdateInfo);

        auto Actor = ActorToUpdateInfo.Actor.Get();

        if (!Actor || Actor->IsPendingKill())
            continue;

        ActorUpdates++;

        if (auto ActorDensityGrid = GetActorDensityGrid())
            ActorDensityGrid->UpdateActor(Actor);

        for (const auto& TagDensityToUpdate : ActorToUpdateInfo.TagDensityToUpdate)
        {
            if (auto TagDensityGrid = GetTagDensityGrid(TagDensityToUpdate))
                TagDensityGrid->UpdateActor(Actor);
        }

        if (ActorToUpdateInfo.Event)
        {
            auto DespawnCondition = ActorToUpdateInfo.Event->GetDespawnCondition();

            if (IsActorCandidateForDespawn(Actor, DespawnCondition))
            {
                if (ActorToUpdateInfo.IsDespawnCandidateSinceTimestamp == -1.0f)
                    ActorToUpdateInfo.IsDespawnCandidateSinceTimestamp = TimeSeconds;

                if (ActorToUpdateInfo.IsDespawnCandidateSinceTimestamp + DespawnCondition->GetTimeAsCandidateBeforeDespawn() <= TimeSeconds)
                {
                    ActorToDespawnQueue.Add(ActorToUpdateInfo);
                    continue;
                }
            }
            else
            {
                ActorToUpdateInfo.IsDespawnCandidateSinceTimestamp = -1.0f;
            }
        }

        ProcessedActorInfos.Add(ActorToUpdateInfo);
    }

    for (auto& ProcessedActorInfo : ProcessedActorInfos)
        ActorInfoUpdateQueue->Enqueue(ProcessedActorInfo);
}

void UFortAthenaLivingWorldManager::DespawnActors()
{
    auto Config = GetConfig();
    auto MaxActorDespawnPerTick = Config ? Config->GetMaxActorDespawnPerTick() : nullptr;
    auto ActorInfoUpdateQueue = GetActorInfoUpdateQueue();

    if (!MaxActorDespawnPerTick || !ActorInfoUpdateQueue)
        return;

    const int32 DespawnCount = FMath::Min((int32)MaxActorDespawnPerTick->GetValueAtLevel(0.0f), ActorToDespawnQueue.Num());

    if (DespawnCount <= 0)
        return;

    for (int32 Index = 0; Index < DespawnCount; Index++)
    {
        auto& ActorToDespawnInfo = ActorToDespawnQueue[Index];
        auto Actor = ActorToDespawnInfo.Actor.Get();

        if (!Actor)
            continue;

        if (ActorToDespawnInfo.Event && !IsActorCandidateForDespawn(Actor, ActorToDespawnInfo.Event->GetDespawnCondition()))
        {
            ActorInfoUpdateQueue->Enqueue(ActorToDespawnInfo);
            continue;
        }

        if (auto Pawn = Cast<AFortPawn>(Actor))
            Pawn->Suicide();
        else
            Actor->Destroy();
    }

    ActorToDespawnQueue.RemoveAt(0, DespawnCount);
}

bool UFortAthenaLivingWorldManager::IsActorCandidateForDespawn(AActor* Actor, FFortAthenaLivingWorldEventDespawnCondition* DespawnCondition)
{
    if (!Actor || !DespawnCondition->GetbCanBeDespawned())
        return false;

    auto World = GetWorld();

    if (auto GameState = World ? Cast<AFortGameStateAthena>(World->GetGameState()) : nullptr)
    {
        const FVector SafeZoneCenter = GameState->GetSafeZoneCenter();
        const float SafeZoneRadius = GameState->GetSafeZoneRadius();
        const FVector ActorLocation = Actor->GetActorLocation();
        const float DeltaX = SafeZoneCenter.X - ActorLocation.X;
        const float DeltaY = SafeZoneCenter.Y - ActorLocation.Y;
        auto bCanDespawnInTheStorm = DespawnCondition->GetbCanDespawnInTheStorm();
        auto CanStartDespawningSafeZonePhase = DespawnCondition->GetCanStartDespawningSafeZonePhase();

        if (!bCanDespawnInTheStorm || !*bCanDespawnInTheStorm || DeltaX * DeltaX + DeltaY * DeltaY <= SafeZoneRadius * SafeZoneRadius)
        {
            if (GameState->GetGamePhaseStep() < DespawnCondition->GetCanStartDespawningPhaseStep())
                return false;

            if (CanStartDespawningSafeZonePhase && GameState->GetSafeZonePhase() < *CanStartDespawningSafeZonePhase)
                return false;
        }
    }

    const float MinDistanceToPlayer = DespawnCondition->GetMinDistanceToPlayer();

    if (MinDistanceToPlayer > 0.0f)
    {
        const float SquaredMinDistanceToPlayer = MinDistanceToPlayer * MinDistanceToPlayer;
        int32 NumberOfPlayerInRange = 0;
        TArray<FSimpleBVTreeElement> ScratchPad;

        GetPlayerTracker()->GetNumberOfPlayerPawnInRange(Actor->GetActorLocation(), MinDistanceToPlayer, TArrayView<const float>(&SquaredMinDistanceToPlayer, 1), TArrayView<int32>(&NumberOfPlayerInRange, 1), ScratchPad);

        if (NumberOfPlayerInRange)
            return false;
    }

    if (DespawnCondition->GetbCanDespawnWhenInCombatWithPlayer())
        return true;

    auto Pawn = Cast<AFortPawn>(Actor);
    auto Controller = Pawn ? Cast<AAIController>(Pawn->GetController()) : nullptr;
    auto PerceptionComponent = Controller ? Controller->GetPerceptionComponent() : nullptr;

    if (!PerceptionComponent)
        return true;

    TArray<AActor*> HostileActors;
    PerceptionComponent->GetPerceivedHostileActors(HostileActors);

    for (auto HostileActor : HostileActors)
    {
        auto HostilePlayerPawn = Cast<AFortPlayerPawn>(HostileActor);

        if (!HostilePlayerPawn)
            continue;

        auto HostileBotController = Cast<AFortAthenaAIBotController>(HostilePlayerPawn->GetController());

        if (!HostileBotController || HostileBotController->IsAnAthenaGameParticipant())
            return false;
    }

    return true;
}

void UFortAthenaLivingWorldManager::ProcessEQSRequests()
{
    for (int32 Index = PendingEQSSpawns.Num() - 1; Index >= 0; Index--)
    {
        if (!PendingEQSSpawns[Index].LivingWorldManager.Get())
            PendingEQSSpawns.RemoveAt(Index);
    }

    for (int32 Index = 0; Index < PendingEQSSpawns.Num(); Index++)
    {
        auto& PendingEQSSpawn = PendingEQSSpawns[Index];

        if (PendingEQSSpawn.LivingWorldManager.Get() != this)
            continue;

        if (PendingEQSSpawn.QueryID != INDEX_NONE && GetWorld()->GetTimeSeconds() < PendingEQSSpawn.QueryStartTime + 5.0f)
            return;

        auto EQSHelper = GetEQSHelper();
        auto RootComponent = EQSHelper ? EQSHelper->GetRootComponent() : nullptr;
        auto SpawnAroundEnvironmentQuery = (UEnvQuery*)PendingEQSSpawn.SpawnAroundEnvironmentQuery.Get();

        if (PendingEQSSpawn.QueryID == INDEX_NONE && RootComponent && SpawnAroundEnvironmentQuery)
        {
            RootComponent->K2_SetWorldLocationAndRotation(PendingEQSSpawn.DefaultPosition, PendingEQSSpawn.DefaultRotation, false, true);

            FEnvQueryRequest QueryRequest(SpawnAroundEnvironmentQuery, EQSHelper);
            PendingEQSSpawn.QueryStartTime = GetWorld()->GetTimeSeconds();
            PendingEQSSpawn.QueryID = QueryRequest.Execute(EEnvQueryRunMode::AllMatching, FQueryFinishedSignature::CreateUObject(this, &UFortAthenaLivingWorldManager::OnEQSRequestFinished));

            if (PendingEQSSpawn.QueryID != INDEX_NONE)
                return;
        }

        const FLivingWorldPendingEQSSpawn FailedEQSSpawn = PendingEQSSpawn;
        PendingEQSSpawns.RemoveAt(Index);

        SpawnFromEQSRequest(FailedEQSSpawn, nullptr);
        return;
    }
}

void UFortAthenaLivingWorldManager::OnEQSRequestFinished(TSharedPtr<FEnvQueryResult> Result)
{
    for (int32 Index = 0; Index < PendingEQSSpawns.Num(); Index++)
    {
        if (!Result.IsValid() || PendingEQSSpawns[Index].LivingWorldManager.Get() != this || PendingEQSSpawns[Index].QueryID != Result->QueryID)
            continue;

        const FLivingWorldPendingEQSSpawn PendingEQSSpawn = PendingEQSSpawns[Index];
        PendingEQSSpawns.RemoveAt(Index);

        const int32 ItemCount = Result->Items.Num();
        const FVector Location = ItemCount > 0 ? Result->GetItemAsLocation(FMath::RandHelper(ItemCount)) : FVector(ForceInit);

        SpawnFromEQSRequest(PendingEQSSpawn, ItemCount > 0 ? &Location : nullptr);
        return;
    }
}

void UFortAthenaLivingWorldManager::SpawnFromEQSRequest(const FLivingWorldPendingEQSSpawn& PendingEQSSpawn, const FVector* Location)
{
    auto AISystem = Cast<UAthenaAISystem>(GetWorld()->GetAISystem());
    auto AISpawner = AISystem ? AISystem->GetAISpawner() : nullptr;
    auto SpawnerDataClass = PendingEQSSpawn.SpawnerDataClass.Get();
    auto ActorClass = PendingEQSSpawn.ActorClass.Get();
    FVector* PendingLocation = nullptr;
    FLivingWorldPendingActorSpawnEventRequest::FRequestInfo* PendingRequestInfo = nullptr;
    int32* PendingRequestID = nullptr;

    if (GetPendingActorSpawnEventRequestsOffset() > 0)
    {
        for (auto& PendingActorSpawnEventRequest : GetPendingActorSpawnEventRequests())
        {
            for (auto& RequestInfo : PendingActorSpawnEventRequest.RequestInfos)
            {
                if (RequestInfo.GetRequestID() == PendingEQSSpawn.RequestID)
                {
                    PendingRequestInfo = &RequestInfo;
                    PendingRequestID = &RequestInfo.GetRequestID();
                }
            }
        }
    }
    else
    {
        for (auto& EventInstance : GetEventInstances())
        {
            for (auto& PendingSpawnRequest : EventInstance.GetPendingSpawnRequests())
            {
                if (PendingSpawnRequest.RequestID == PendingEQSSpawn.RequestID)
                {
                    PendingLocation = &PendingSpawnRequest.Location;
                    PendingRequestID = &PendingSpawnRequest.RequestID;
                }
            }
        }
    }

    if (Location && PendingLocation)
        *PendingLocation = *Location;

    if (Location && PendingRequestInfo)
        PendingRequestInfo->SetLocation(*Location);

    if (Location && SpawnerDataClass && AISpawner)
    {
        const FTransform SpawnTransform(PendingEQSSpawn.DefaultRotation, *Location, FVector(1.0f, 1.0f, 1.0f));
        auto ComponentList = UFortAthenaAISpawnerData::CreateComponentListFromClass(SpawnerDataClass, this);
        const int32 RequestID = ComponentList ? AISpawner->RequestSpawn(ComponentList, SpawnTransform, TDelegate<void(AActor*, int32)>::CreateUObject(this, &UFortAthenaLivingWorldManager::OnActorSpawned)) : INDEX_NONE;

        if (RequestID != INDEX_NONE && PendingRequestID)
        {
            *PendingRequestID = RequestID;
            return;
        }
    }

    if (Location && !SpawnerDataClass && ActorClass)
    {
        const FTransform SpawnTransform(PendingEQSSpawn.DefaultRotation, *Location, FVector(1.0f, 1.0f, 1.0f));

        OnActorSpawned(GetWorld()->SpawnActor(ActorClass, &SpawnTransform), PendingEQSSpawn.RequestID);
        return;
    }

    OnActorSpawned(nullptr, PendingEQSSpawn.RequestID);
}

void UFortAthenaLivingWorldManager::OnActorSpawned(AActor* SpawnedActor, int32 RequestID)
{
    static auto NativeOnActorSpawned = Anchor::Optional<void (*)(UFortAthenaLivingWorldManager*, AActor*, int32)>(TEXT("UFortAthenaLivingWorldManager::OnActorSpawned"))
        .If(GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Get();

    static auto bHidden = (UBoolProperty*)AActor::StaticClass()->FindPropertyByName(FName(TEXT("bHidden")));
    static auto bOnlyRelevantToOwner = (UBoolProperty*)AActor::StaticClass()->FindPropertyByName(FName(TEXT("bOnlyRelevantToOwner")));

    if (Config::bLogLivingWorld && SpawnedActor && RequestID >= 0)
        UE_LOG(LogVelora, Log, TEXT("LivingWorld spawned %s for request %d at %.0f %.0f %.0f: replicated %d, hidden %d, owner only %d, dormancy %d, cull distance %.0f"), *SpawnedActor->GetName(), RequestID, SpawnedActor->GetActorLocation().X, SpawnedActor->GetActorLocation().Y, SpawnedActor->GetActorLocation().Z, (int32)SpawnedActor->GetIsReplicated(), bHidden ? (int32)bHidden->GetPropertyValue_InContainer(SpawnedActor) : -1, bOnlyRelevantToOwner ? (int32)bOnlyRelevantToOwner->GetPropertyValue_InContainer(SpawnedActor) : -1, (int32)SpawnedActor->GetNetDormancy(), FMath::Sqrt(SpawnedActor->GetNetCullDistanceSquared()));

    if (NativeOnActorSpawned)
        return NativeOnActorSpawned(this, SpawnedActor, RequestID);

    for (auto& EventInstance : GetEventInstances())
    {
        auto& PendingSpawnRequests = EventInstance.GetPendingSpawnRequests();

        for (int32 Index = 0; Index < PendingSpawnRequests.Num(); Index++)
        {
            if (PendingSpawnRequests[Index].RequestID != RequestID)
                continue;

            auto PointProvider = PendingSpawnRequests[Index].PointProvider.Get();
            const FVector PositionFromProvider = PendingSpawnRequests[Index].Location;
            const float DensityValue = PendingSpawnRequests[Index].DensityValue;
            const float DensityRange = PendingSpawnRequests[Index].DensityRange;
            PendingSpawnRequests.RemoveAt(Index);

            if (SpawnedActor)
            {
                OnActorSpawned(EventInstance, SpawnedActor, PointProvider, PositionFromProvider, DensityValue, DensityRange);
            }
            else if (auto PointProviderInterface = PointProvider ? (IFortAthenaLivingWorldPointProviderInterface*)PointProvider->GetInterfaceAddress(IFortAthenaLivingWorldPointProviderInterface::StaticClass()) : nullptr)
            {
                PointProviderInterface->OnSpawnedActorFailed();
            }

            return;
        }
    }
}

void UFortAthenaLivingWorldManager::OnActorSpawned(FLivingWorldEventInstance& EventInstance, AActor* SpawnedActor, AActor* PointProvider, const FVector& PositionFromProvider, float DensityValue, float DensityRange)
{
    auto PointProviderInterface = PointProvider ? (IFortAthenaLivingWorldPointProviderInterface*)PointProvider->GetInterfaceAddress(IFortAthenaLivingWorldPointProviderInterface::StaticClass()) : nullptr;

    EventInstance.GetSpawnedActors().Add(SpawnedActor);

    if (auto SpawnedActorPointProviders = EventInstance.GetSpawnedActorPointProviders())
    {
        FScriptInterface SpawnedActorPointProvider;
        SpawnedActorPointProvider.SetObject(PointProviderInterface ? PointProvider : nullptr);
        SpawnedActorPointProvider.SetInterface(PointProviderInterface);

        SpawnedActorPointProviders->Add(SpawnedActorPointProvider);
    }

    FScriptDelegate OnSpawnedActorDestroyDelegate;
    OnSpawnedActorDestroyDelegate.BindUFunction(this, FName(TEXT("OnSpawnedActorDestroy")));
    SpawnedActor->GetOnDestroyed().bIsBound |= FSparseDelegateStorage::Add(SpawnedActor, FName(TEXT("OnDestroyed")), OnSpawnedActorDestroyDelegate);

    if (auto SpawnedPawns = GetSpawnedPawns())
        SpawnedPawns->Add(SpawnedActor);

    auto EncounterInstance = FLivingWorldEventInstance::GetEncounterInstanceOffset() > 0 ? EventInstance.GetEncounterInstance() : nullptr;
    auto ActorDensityReservoir = EncounterInstance ? EncounterInstance->GetActorDensityReservoir() : nullptr;

    if (auto ActorDensityGrid = GetActorDensityGrid())
    {
        ActorDensityGrid->AddActor(SpawnedActor, DensityValue, DensityRange >= 0.0f ? DensityRange : FMath::Sqrt(SpawnedActor->GetNetCullDistanceSquared()));

        if (ActorDensityReservoir)
            ActorDensityGrid->UpdateActorDensityValue(ActorDensityReservoir, FMath::Max(0.0f, ActorDensityGrid->GetActorDensityValue(ActorDensityReservoir) - DensityValue));
    }

    if (auto ActorInfoUpdateQueue = GetActorInfoUpdateQueue())
    {
        FLivingWorldActorUpdateInfo ActorToUpdateInfo;
        ActorToUpdateInfo.Actor = SpawnedActor;
        ActorToUpdateInfo.Event = EventInstance.Event;

        ActorInfoUpdateQueue->Enqueue(ActorToUpdateInfo);
    }

    if (PointProviderInterface)
        PointProviderInterface->OnSpawnedActor(SpawnedActor, PositionFromProvider);

    if (EncounterInstance)
        EncounterInstance->GetOnActorSpawned().ProcessMulticastDelegate<UObject>(&SpawnedActor);
}

void UFortAthenaLivingWorldManager::ComputeActiveEvents(UDataTable* EventTable, TArray<FFortAthenaLivingWorldEvent*>& ActiveEvents, float& TotalWeight, UFortAthenaLivingWorldEncounterInstance* EncounterInstance)
{
    static auto IsDeactivated = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::IsDeactivated"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*", 3)
        .Target()
        .Find("mov [rsp+0x20], rcx; lea r9, [*+0x*]; mov rcx, *; mov r8, rax; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov byte ptr [*+0x*], 0x1")
        .Optional()
        .Disp();

    const float TimeSeconds = GetWorld()->GetTimeSeconds();

    for (auto& EventPair : EventTable->RowMap)
    {
        auto Event = (FFortAthenaLivingWorldEvent*)EventPair.Value;
        auto EventData = Event->GetEventData().LoadSynchronous();

        if (!EventData || !IsEventActive(Event, EventData))
            continue;

        auto& RuntimeData = FindOrCreateEventRuntimeData(Event, EncounterInstance);

        if (IsDeactivated > 0 && *(bool*)((uint8*)&RuntimeData + IsDeactivated))
            continue;

        if (RuntimeData.GetActivationTime() == -1.0f)
            RuntimeData.GetActivationTime() = FMath::FRand() * (Event->GetActivationMaxDelay() - Event->GetActivationMinDelay()) + Event->GetActivationMinDelay() + TimeSeconds;

        if (TimeSeconds < RuntimeData.GetActivationTime())
            continue;

        ActiveEvents.Add(Event);
        TotalWeight += Event->GetWeight();
    }
}

bool UFortAthenaLivingWorldManager::IsEventActive(FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEventData* EventData)
{
    static auto NativeIsEventActive = Anchor::Optional<bool (*)(UFortAthenaLivingWorldManager*, FFortAthenaLivingWorldEvent*, UFortAthenaLivingWorldEventData*, bool, EAthenaGamePhaseStep, int32)>(TEXT("UFortAthenaLivingWorldManager::IsEventActive"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov [rsp+0x20], *l")
        .Find("call 0x*")
        .Target()
        .Get();

    auto GameState = GetCachedGameState();

    if (NativeIsEventActive)
        return NativeIsEventActive(this, Event, EventData, false, GameState->GetGamePhaseStep(), GameState->GetSafeZonePhase());

    return Event->IsActive(GetPlaylistContextTags()) && GameState->GetGamePhaseStep() >= Event->GetActivationGamePhaseStep() && GameState->GetSafeZonePhase() >= Event->GetActivationSafeZoneIndex();
}

int32 UFortAthenaLivingWorldManager::GetEventBudget(FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEncounterInstance* EncounterInstance)
{
    const int32 SafeZonePhase = GetCachedGameState()->GetSafeZonePhase();
    auto& MaxCount = Event->GetMaxCount();
    const float MaxCountValue = MaxCount.Num() ? MaxCount[SafeZonePhase < MaxCount.Num() ? SafeZonePhase : MaxCount.Num() - 1] : 0.0f;
    const int32 Budget = FMath::Max(0, (int32)MaxCountValue - GetActorCount(nullptr, Event));
    auto& MaxSpawnedCount = Event->GetMaxSpawnedCount();

    if (MaxSpawnedCount.Num() && Event->GetMaxSpawnedCount(SafeZonePhase) == -1)
        return Budget;

    return FMath::Min(Budget, FMath::Max(0, Event->GetMaxSpawnedCount(SafeZonePhase) - FindOrCreateEventRuntimeData(Event, EncounterInstance).GetSpawnedCount()));
}

int32 UFortAthenaLivingWorldManager::GetTotalEncounterInstanceActorCount(UFortAthenaLivingWorldEncounterInstance* EncounterInstance)
{
    int32 ActorCount = 0;

    if (FLivingWorldEventInstance::GetEncounterInstanceOffset() <= 0)
        return ActorCount;

    for (auto& EventInstance : GetEventInstances())
    {
        if (EventInstance.GetEncounterInstance() == EncounterInstance)
            ActorCount += EventInstance.GetActorCount();
    }

    for (auto& EventRequest : PendingEventRequests)
    {
        if (EventRequest.LivingWorldManager.Get() == this && EventRequest.EncounterInstance.Get() == EncounterInstance)
            ActorCount += EventRequest.ActorCountToSpawn;
    }

    if (GetPendingActorSpawnEventRequestsOffset() > 0)
    {
        for (auto& PendingActorSpawnEventRequest : GetPendingActorSpawnEventRequests())
        {
            if (PendingActorSpawnEventRequest.RequestData.EncounterInstance == EncounterInstance)
                ActorCount += PendingActorSpawnEventRequest.RequestData.ActorCountToSpawn;
        }
    }

    return ActorCount;
}

int32 UFortAthenaLivingWorldManager::GetActorCount(const FFortAthenaLivingWorldCategory* Category, const FFortAthenaLivingWorldEvent* Event)
{
    int32 ActorCount = 0;

    for (auto& EventInstance : GetEventInstances())
    {
        if (!Category && !Event && EventInstance.Category && EventInstance.Category->GetbExcludeFromGlobalAIBudget())
            continue;

        if ((!Category || EventInstance.Category == Category) && (!Event || EventInstance.Event == Event))
            ActorCount += EventInstance.GetActorCount();
    }

    for (auto& EventRequest : PendingEventRequests)
    {
        auto EventData = EventRequest.EventData.Get();

        if (!Category && !Event && EventRequest.Category && EventRequest.Category->GetbExcludeFromGlobalAIBudget())
            continue;

        if (EventData && EventRequest.LivingWorldManager.Get() == this && (!Category || EventRequest.Category == Category) && (!Event || EventRequest.Event == Event))
            ActorCount += EventRequest.ActorCountToSpawn;
    }

    if (GetPendingActorSpawnEventRequestsOffset() > 0)
    {
        for (auto& PendingActorSpawnEventRequest : GetPendingActorSpawnEventRequests())
        {
            auto& RequestData = PendingActorSpawnEventRequest.RequestData;

            if (!Category && !Event && RequestData.Category && RequestData.Category->GetbExcludeFromGlobalAIBudget())
                continue;

            if ((!Category || RequestData.Category == Category) && (!Event || RequestData.Event == Event))
                ActorCount += RequestData.ActorCountToSpawn;
        }
    }

    return ActorCount;
}

AActor* UFortAthenaLivingWorldManager::GetRandomPointProvider(const FGameplayTagQuery& ProviderFiltersTagQuery, const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter, UFortAthenaLivingWorldEncounterInstance* EncounterInstance, FLivingWorldEventRuntimeData& RuntimeData)
{
    static auto ProviderFiltersEntries = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::ProviderFiltersEntries"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*", 3)
        .Target()
        .Find("mov [rsp+0x20], rcx; lea r9, [*+0x*]; mov rcx, *; mov r8, rax; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rsi+0x*]; call 0x*; imul rdi, rdi, 0x*")
        .Optional()
        .Disp();

    static auto MatchingPointProviders = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData::MatchingPointProviders"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*", 3)
        .Target()
        .Find("mov [rsp+0x20], rcx; lea r9, [*+0x*]; mov rcx, *; mov r8, rax; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea r9, [rsi+0x*]; mov al, [*+0x*]")
        .Optional()
        .Disp();

    TArray<AActor*> PointProviders;
    TArray<AActor*> ValidPointProviders;
    const bool bFromRuntimeData = ProviderFiltersEntries > 0 && MatchingPointProviders > 0;
    auto TagQuery = bFromRuntimeData ? nullptr : &ProviderFiltersTagQuery;

    if (bFromRuntimeData)
    {
        const float Pick = FMath::FRand() * RuntimeData.GetTotalPointProviderWeight();
        float Weight = 0.0f;

        for (auto& ProviderFiltersEntry : *(TRuntimeSizedArray<FPointProviderFilterEntry>*)((uint8*)&RuntimeData + ProviderFiltersEntries))
        {
            Weight += ProviderFiltersEntry.GetWeight().GetValueAtLevel(0.0f);

            if (Pick <= Weight)
            {
                TagQuery = &ProviderFiltersEntry.GetProviderFiltersTagQuery();
                break;
            }
        }

        for (auto& PointProvider : *(TArray<FScriptInterface>*)((uint8*)&RuntimeData + MatchingPointProviders))
            PointProviders.Add((AActor*)PointProvider.GetObject());
    }
    else if (EncounterInstance)
    {
        for (auto& PointProvider : EncounterInstance->GetRegisteredPointProviders())
            PointProviders.Add((AActor*)PointProvider.GetObject());
    }
    else if (HasPointProviderInterfaces())
    {
        for (auto& PointProvider : GetPointProviderInterfaces())
            PointProviders.Add((AActor*)PointProvider.GetObject());
    }
    else
    {
        PointProviders = GetPointProviders();
    }

    if (!EncounterInstance && !bFromRuntimeData)
    {
        for (auto RuntimePointProvider : GetRuntimePointProviderList())
            PointProviders.AddUnique(RuntimePointProvider);
    }

    for (auto PointProvider : PointProviders)
    {
        auto PointProviderInterface = PointProvider ? (IFortAthenaLivingWorldPointProviderInterface*)PointProvider->GetInterfaceAddress(IFortAthenaLivingWorldPointProviderInterface::StaticClass()) : nullptr;

        if (!PointProviderInterface)
            continue;

        FGameplayTagContainer FiltersTags;
        PointProviderInterface->GetFiltersTags(FiltersTags);

        if (TagQuery && !TagQuery->IsEmpty() && !TagQuery->Matches(FiltersTags))
            continue;

        if (PointProviderInterface->IsEnabled(PointFilter))
            ValidPointProviders.Add(PointProvider);
    }

    return ValidPointProviders.Num() ? ValidPointProviders[FMath::RandHelper(ValidPointProviders.Num())] : nullptr;
}

bool UFortAthenaLivingWorldManager::RequestSpawnToAISpawnerSystem(const FLivingWorldEventRequest& EventRequest)
{
    auto AISystem = Cast<UAthenaAISystem>(GetWorld()->GetAISystem());
    auto AISpawner = AISystem ? AISystem->GetAISpawner() : nullptr;
    auto Event = EventRequest.Event;
    auto EventData = EventRequest.EventData.Get();
    auto PointProvider = EventRequest.PointProvider.Get();
    auto PointProviderInterface = PointProvider ? (IFortAthenaLivingWorldPointProviderInterface*)PointProvider->GetInterfaceAddress(IFortAthenaLivingWorldPointProviderInterface::StaticClass()) : nullptr;
    const int32 ActorCount = EventData ? FMath::Min(EventRequest.ActorCountToSpawn, EventData->GetActorDescriptions().Num()) : 0;
    auto EncounterInstance = EventRequest.EncounterInstance.Get();
    const FFortAthenaLivingWorldPointProviderFilterRules PointFilter(Event, EventData, ActorCount, FFortAthenaLivingWorldPointProviderFilterRules::HasDensityRules() ? FindOrCreateEventRuntimeData(Event, EncounterInstance).GetDensityComputationRange() : 0.0f, GetMaxActorDensity());
    const auto SpawnedCallback = TDelegate<void(AActor*, int32)>::CreateUObject(this, &UFortAthenaLivingWorldManager::OnActorSpawned);
    auto Config = GetConfig();
    auto DensityComputationDistance = Config ? Config->GetDensityComputationDistance() : nullptr;
    const float ActorDensityComputationRadius = DensityComputationDistance ? DensityComputationDistance->GetValueAtLevel(0.0f) : 0.0f;
    TArray<FLivingWorldPendingSpawnRequest> PendingSpawnRequests;
    TArray<AActor*> SpawnedActors;
    TArray<FLivingWorldPendingSpawnRequest> SpawnedActorRequests;
    bool bHasDefaultPosition = false;
    FVector DefaultPosition(ForceInit);
    FRotator DefaultRotation{ 0.0f, 0.0f, 0.0f };

    for (int32 Index = 0; PointProviderInterface && Index < ActorCount; Index++)
    {
        auto& ActorDescription = EventData->GetActorDescriptions()[Index];
        auto SpawnerDataClass = GetSpawnerDataClass(ActorDescription);
        auto ActorSpawnerData = SpawnerDataClass ? Cast<UFortAthenaActorSpawnerData>(SpawnerDataClass->GetDefaultObject()) : nullptr;
        auto ActorClass = ActorSpawnerData ? ActorSpawnerData->GetActorClass() : SpawnerDataClass ? nullptr : ActorDescription.GetActorClass().LoadSynchronous();

        auto ActorDensityValue = ActorDescription.GetActorDensityValue();
        auto DensityComputationRangeOverride = ActorDescription.GetDensityComputationRangeOverride();
        FLivingWorldPendingSpawnRequest PendingSpawnRequest;

        PendingSpawnRequest.PointProvider = PointProvider;
        PendingSpawnRequest.DensityValue = ActorDensityValue ? ActorDensityValue->GetValueAtLevel(0.0f) : 0.0f;
        PendingSpawnRequest.DensityRange = DensityComputationRangeOverride ? DensityComputationRangeOverride->GetValueAtLevel(0.0f) : -1.0f;

        if (ActorSpawnerData)
            SpawnerDataClass = nullptr;
        FVector Location(ForceInit);
        FRotator Rotation{ 0.0f, 0.0f, 0.0f };

        if (SpawnerDataClass ? !AISpawner : !ActorClass || !ActorClass->IsChildOf(AActor::StaticClass()))
        {
            PointProviderInterface->OnSpawnedActorFailed();
            continue;
        }

        if (ActorDescription.GetbSpawnAroundDefaultPoint() && bHasDefaultPosition)
        {
            Location = DefaultPosition;
            Rotation = DefaultRotation;
        }
        else if (PointProviderInterface->GetValidLocation(PointFilter, ActorDensityComputationRadius, Location, Rotation))
        {
            if (!bHasDefaultPosition)
            {
                DefaultPosition = Location;
                DefaultRotation = Rotation;
                bHasDefaultPosition = true;
            }
        }
        else
        {
            PointProviderInterface->OnSpawnedActorFailed();
            continue;
        }

        auto SpawnAroundEnvironmentQuery = ActorDescription.GetbSpawnAroundDefaultPoint() ? ActorDescription.GetSpawnAroundEnvironmentQuery() : nullptr;

        if (SpawnAroundEnvironmentQuery && GetEQSHelper())
        {
            FLivingWorldPendingEQSSpawn PendingEQSSpawn;
            PendingEQSSpawn.LivingWorldManager = this;
            PendingEQSSpawn.PointProvider = PointProvider;
            PendingEQSSpawn.SpawnerDataClass = SpawnerDataClass;
            PendingEQSSpawn.ActorClass = ActorClass;
            PendingEQSSpawn.SpawnAroundEnvironmentQuery = (UObject*)SpawnAroundEnvironmentQuery;
            PendingEQSSpawn.DefaultPosition = DefaultPosition;
            PendingEQSSpawn.DefaultRotation = DefaultRotation;
            PendingEQSSpawn.RequestID = --NextEQSSpawnRequestID;

            PendingEQSSpawns.Add(PendingEQSSpawn);

            PendingSpawnRequest.RequestID = PendingEQSSpawn.RequestID;
            PendingSpawnRequest.Location = DefaultPosition;

            PendingSpawnRequests.Add(PendingSpawnRequest);
            continue;
        }

        const FTransform SpawnTransform(Rotation, Location, FVector(1.0f, 1.0f, 1.0f));

        if (!SpawnerDataClass)
        {
            auto SpawnedActor = GetWorld()->SpawnActor(ActorClass, &SpawnTransform);

            if (!SpawnedActor)
            {
                PointProviderInterface->OnSpawnedActorFailed();
                continue;
            }

            PendingSpawnRequest.Location = Location;

            SpawnedActors.Add(SpawnedActor);
            SpawnedActorRequests.Add(PendingSpawnRequest);
            continue;
        }

        auto ComponentList = UFortAthenaAISpawnerData::CreateComponentListFromClass(SpawnerDataClass, this);
        const int32 RequestID = ComponentList ? AISpawner->RequestSpawn(ComponentList, SpawnTransform, SpawnedCallback) : INDEX_NONE;

        if (RequestID == INDEX_NONE)
        {
            PointProviderInterface->OnSpawnedActorFailed();
            continue;
        }

        PendingSpawnRequest.RequestID = RequestID;
        PendingSpawnRequest.Location = Location;

        PendingSpawnRequests.Add(PendingSpawnRequest);
    }

    const int32 SpawnedCount = PendingSpawnRequests.Num() + SpawnedActors.Num();

    FindOrCreateEventRuntimeData(Event, EncounterInstance).GetSpawnedCount() -= ActorCount - SpawnedCount;

    if (auto CategoryRuntimeData = FindOrCreateCategoryRuntimeData(EventRequest.Category))
        CategoryRuntimeData->GameSpawnedCount -= ActorCount - SpawnedCount;

    if (!SpawnedCount)
        return false;

    if (GetPendingActorSpawnEventRequestsOffset() > 0)
    {
        auto& PendingActorSpawnEventRequest = *new(GetPendingActorSpawnEventRequests()) FLivingWorldPendingActorSpawnEventRequest();
        TArray<int32> SpawnedActorRequestIDs;

        PendingActorSpawnEventRequest.RequestData.Category = EventRequest.Category;
        PendingActorSpawnEventRequest.RequestData.Event = Event;
        PendingActorSpawnEventRequest.RequestData.EventData = EventData;
        PendingActorSpawnEventRequest.RequestData.EncounterInstance = EncounterInstance;
        PendingActorSpawnEventRequest.RequestData.ActorCountToSpawn = SpawnedCount;

        for (int32 Index = 0; Index < SpawnedCount; Index++)
        {
            auto& RequestInfo = *new(PendingActorSpawnEventRequest.RequestInfos) FLivingWorldPendingActorSpawnEventRequest::FRequestInfo();

            RequestInfo.SetLocation(Index < PendingSpawnRequests.Num() ? PendingSpawnRequests[Index].Location : SpawnedActorRequests[Index - PendingSpawnRequests.Num()].Location);
            RequestInfo.GetRequestID() = Index < PendingSpawnRequests.Num() ? PendingSpawnRequests[Index].RequestID : SpawnedActorRequestIDs[SpawnedActorRequestIDs.Add(--NextEQSSpawnRequestID)];
            RequestInfo.GetPreRegistrationHandle() = INDEX_NONE;
            RequestInfo.GetPointProvider().SetObject(PointProvider);
            RequestInfo.GetPointProvider().SetInterface(PointProviderInterface);
        }

        for (int32 Index = 0; Index < SpawnedActors.Num(); Index++)
            OnActorSpawned(SpawnedActors[Index], SpawnedActorRequestIDs[Index]);

        return true;
    }

    auto& EventInstances = GetEventInstances();
    auto& EventInstance = EventInstances[EventInstances.AddUninitialized()];

    memset(&EventInstance, 0, FLivingWorldEventInstance::GetTypeSize());

    EventInstance.Category = EventRequest.Category;
    EventInstance.Event = Event;
    EventInstance.EventData = EventData;
    EventInstance.GetPendingSpawnRequests() = PendingSpawnRequests;
    EventInstance.GetActorCount() = SpawnedCount;

    if (FLivingWorldEventInstance::GetEncounterInstanceOffset() > 0)
        EventInstance.GetEncounterInstance() = EncounterInstance;

    for (int32 Index = 0; Index < SpawnedActors.Num(); Index++)
        OnActorSpawned(EventInstance, SpawnedActors[Index], PointProvider, SpawnedActorRequests[Index].Location, SpawnedActorRequests[Index].DensityValue, SpawnedActorRequests[Index].DensityRange);

    return true;
}

UClass* UFortAthenaLivingWorldManager::GetSpawnerDataClass(FFortAthenaLivingWorldEventDataActorSpawnDescription& ActorDescription)
{
    if (auto SpawnerData = ActorDescription.GetSpawnerData().LoadSynchronous())
        return SpawnerData;

    TArray<UClass*> SpawnerDataClasses;

    for (auto LoadedSpawnerDataClass : GetLoadedSpawnerDataClass())
    {
        auto DefaultObject = LoadedSpawnerDataClass ? LoadedSpawnerDataClass->GetDefaultObject() : nullptr;
        auto AISpawnerData = Cast<UFortAthenaAISpawnerData>(DefaultObject);
        auto ActorSpawnerData = Cast<UFortAthenaActorSpawnerData>(DefaultObject);
        auto DescriptorTag = AISpawnerData ? &AISpawnerData->GetDescriptorTag() : ActorSpawnerData ? &ActorSpawnerData->GetDescriptorTag() : nullptr;

        if (DescriptorTag && ActorDescription.GetSpawnerDataTagQuery().Matches(*DescriptorTag))
            SpawnerDataClasses.Add(LoadedSpawnerDataClass);
    }

    return SpawnerDataClasses.Num() ? SpawnerDataClasses[FMath::RandHelper(SpawnerDataClasses.Num())] : nullptr;
}

UFortAthenaLivingWorldManager::FLivingWorldEventRuntimeData& UFortAthenaLivingWorldManager::FindOrCreateEventRuntimeData(const FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEncounterInstance* EncounterInstance)
{
    static auto NativeFindOrCreateEventRuntimeData = Anchor::Optional<FLivingWorldEventRuntimeData* (*)(UFortAthenaLivingWorldManager*, const FFortAthenaLivingWorldEvent*)>(TEXT("UFortAthenaLivingWorldManager::FindOrCreateEventRuntimeData"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("mov rcx, *; call 0x*; mov rbx, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, *; mov rcx, *; mov *, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("movss [*+0x*], xmm0; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rdx, *; mov [rbp+0x*], rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto NativeFindOrAddEventRuntimeData = Anchor::Optional<FLivingWorldEventRuntimeData* (*)(const FFortAthenaLivingWorldEvent*, void*)>(TEXT("TMap<const FFortAthenaLivingWorldEvent*, FLivingWorldEventRuntimeData>::FindOrAdd"))
        .If(!NativeFindOrCreateEventRuntimeData && StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("movss [*+0x*], xmm0; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("lea rdx, [*+0x*]; mov [rbp+0x*], rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(!NativeFindOrCreateEventRuntimeData && StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*", 3)
        .Target()
        .Find("lea rdx, [*+0x*]; mov [rbp+0x*], rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(!NativeFindOrCreateEventRuntimeData && StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("lea rdx, [*+0x*]; mov [rbp+0x*], rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto EventRuntimeDataMap = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::EventRuntimeDataMap"))
        .If(NativeFindOrAddEventRuntimeData != nullptr)
        .Optional()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("movss [*+0x*], xmm0; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("lea rdx, [*+0x*]; mov [rbp+0x*], rax; mov rcx, *; call 0x*")
        .Or()
        .If(NativeFindOrAddEventRuntimeData != nullptr)
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*", 3)
        .Target()
        .Find("lea rdx, [*+0x*]; mov [rbp+0x*], rax; mov rcx, *; call 0x*")
        .Or()
        .If(NativeFindOrAddEventRuntimeData != nullptr)
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("lea rdx, [*+0x*]; mov [rbp+0x*], rax; mov rcx, *; call 0x*")
        .Disp();

    if (NativeFindOrCreateEventRuntimeData)
        return *NativeFindOrCreateEventRuntimeData(this, Event);

    if (NativeFindOrAddEventRuntimeData && EncounterInstance)
        return *NativeFindOrAddEventRuntimeData(Event, EncounterInstance->GetEventRuntimeDataMap());

    if (NativeFindOrAddEventRuntimeData && EventRuntimeDataMap > 0)
        return *NativeFindOrAddEventRuntimeData(Event, (uint8*)this + EventRuntimeDataMap);

    for (int32 Index = EventRuntimeData.Num() - 1; Index >= 0; Index--)
    {
        if (EventRuntimeData[Index].LivingWorldManager.Get() != this)
            EventRuntimeData.RemoveAt(Index);
        else if (EventRuntimeData[Index].Event == Event)
            return EventRuntimeData[Index].RuntimeData;
    }

    FLivingWorldEventRuntimeDataEntry RuntimeDataEntry;
    RuntimeDataEntry.LivingWorldManager = this;
    RuntimeDataEntry.Event = Event;

    return EventRuntimeData[EventRuntimeData.Add(RuntimeDataEntry)].RuntimeData;
}

UFortAthenaLivingWorldManager::FLivingWorldCategoryRuntimeData* UFortAthenaLivingWorldManager::FindOrCreateCategoryRuntimeData(const FFortAthenaLivingWorldCategory* Category)
{
    static auto NativeFindOrCreateCategoryRuntimeData = Anchor::Optional<FLivingWorldCategoryRuntimeData* (*)(UFortAthenaLivingWorldManager*, const FFortAthenaLivingWorldCategory*)>(TEXT("UFortAthenaLivingWorldManager::FindOrCreateCategoryRuntimeData"))
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*", 3)
        .Target()
        .Find("mov rdx, *; mov rcx, *; call 0x*; mov rcx, [rax]; test rcx, rcx")
        .Find("call 0x*")
        .Target()
        .Get();

    return NativeFindOrCreateCategoryRuntimeData ? NativeFindOrCreateCategoryRuntimeData(this, Category) : nullptr;
}

UFortAthenaLivingWorldConfigData* UFortAthenaLivingWorldManager::GetConfig()
{
    static auto CachedConfig = GetClass()->FindPropertyByName(FName(TEXT("CachedConfig")));

    return CachedConfig ? *CachedConfig->ContainerPtrToValuePtr<UFortAthenaLivingWorldConfigData*>(this) : GetLagerConfig().LoadSynchronous();
}

void UFortAthenaLivingWorldManager::AddPointProvider(AActor* PointProvider)
{
    static auto AddPointProviderToEventRuntimeData = Anchor::Optional<void (*)(UFortAthenaLivingWorldManager*, const FScriptInterface*)>(TEXT("UFortAthenaLivingWorldManager::AddPointProviderToEventRuntimeData"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("lea rdx, [rbp-0x*]; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (!HasPointProviderInterfaces())
    {
        GetPointProviders().AddUnique(PointProvider);
        return;
    }

    auto& PointProviders = GetPointProviderInterfaces();
    bool bRegistered = false;

    for (auto& RegisteredPointProvider : PointProviders)
        bRegistered |= RegisteredPointProvider.GetObject() == PointProvider;

    FScriptInterface NewPointProvider;
    NewPointProvider.SetObject(PointProvider);
    NewPointProvider.SetInterface(PointProvider->GetInterfaceAddress(IFortAthenaLivingWorldPointProviderInterface::StaticClass()));

    if (!bRegistered)
    {
        PointProviders.Add(NewPointProvider);

        if (AddPointProviderToEventRuntimeData)
            AddPointProviderToEventRuntimeData(this, &NewPointProvider);
    }

    if (AddPointProviderToEventRuntimeData || FLivingWorldEventInstance::GetEncounterInstanceOffset() <= 0)
        return;

    for (auto EncounterInstance : GetRunningEncounterInstances())
    {
        if (EncounterInstance)
            EncounterInstance->TryAddActivePointProvider(NewPointProvider);
    }
}

void UFortAthenaLivingWorldManager::RemovePointProvider(AActor* PointProvider)
{
    static auto RemovePointProviderFromEventRuntimeData = Anchor::Optional<void (*)(UFortAthenaLivingWorldManager*, const FScriptInterface*)>(TEXT("UFortAthenaLivingWorldManager::RemovePointProviderFromEventRuntimeData"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("mov rcx, rbx; movdqa [rbp-0x*], xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (!HasPointProviderInterfaces())
    {
        GetPointProviders().RemoveSingle(PointProvider);
        return;
    }

    auto& PointProviders = GetPointProviderInterfaces();

    for (int32 Index = 0; Index < PointProviders.Num(); Index++)
    {
        if (PointProviders[Index].GetObject() == PointProvider)
        {
            PointProviders.RemoveAt(Index);
            break;
        }
    }

    FScriptInterface OldPointProvider;
    OldPointProvider.SetObject(PointProvider);
    OldPointProvider.SetInterface(PointProvider->GetInterfaceAddress(IFortAthenaLivingWorldPointProviderInterface::StaticClass()));

    if (RemovePointProviderFromEventRuntimeData)
    {
        RemovePointProviderFromEventRuntimeData(this, &OldPointProvider);
        return;
    }

    if (FLivingWorldEventInstance::GetEncounterInstanceOffset() <= 0)
        return;

    for (auto EncounterInstance : GetRunningEncounterInstances())
    {
        if (EncounterInstance)
            EncounterInstance->RemoveActivePointProvider(OldPointProvider);
    }
}

TSoftObjectPtr<UFortAthenaLivingWorldConfigData>& UFortAthenaLivingWorldManager::GetLagerConfig()
{
    static auto LagerConfig = GetClass()->FindPropertyByName(FName(TEXT("LagerConfig")));

    return *LagerConfig->ContainerPtrToValuePtr<TSoftObjectPtr<UFortAthenaLivingWorldConfigData>>(this);
}

FScalableFloat& UFortAthenaLivingWorldManager::GetLagerEnabled()
{
    static auto LagerEnabled = GetClass()->FindPropertyByName(FName(TEXT("LagerEnabled")));

    return *LagerEnabled->ContainerPtrToValuePtr<FScalableFloat>(this);
}

bool UFortAthenaLivingWorldManager::HasPointProviderInterfaces()
{
    static auto PointProviders = (UArrayProperty*)GetClass()->FindPropertyByName(FName(TEXT("PointProviders")));

    return PointProviders->GetInner()->GetSize() == sizeof(FScriptInterface);
}

TArray<AActor*>& UFortAthenaLivingWorldManager::GetPointProviders()
{
    static auto PointProviders = GetClass()->FindPropertyByName(FName(TEXT("PointProviders")));

    return *PointProviders->ContainerPtrToValuePtr<TArray<AActor*>>(this);
}

TArray<FScriptInterface>& UFortAthenaLivingWorldManager::GetPointProviderInterfaces()
{
    static auto PointProviders = GetClass()->FindPropertyByName(FName(TEXT("PointProviders")));

    return *PointProviders->ContainerPtrToValuePtr<TArray<FScriptInterface>>(this);
}

TArray<UClass*>& UFortAthenaLivingWorldManager::GetLoadedSpawnerDataClass()
{
    static auto LoadedSpawnerDataClass = GetClass()->FindPropertyByName(FName(TEXT("LoadedSpawnerDataClass")));

    return *LoadedSpawnerDataClass->ContainerPtrToValuePtr<TArray<UClass*>>(this);
}

AFortGameStateAthena* UFortAthenaLivingWorldManager::GetCachedGameState()
{
    static auto CachedGameState = GetClass()->FindPropertyByName(FName(TEXT("CachedGameState")));

    if (CachedGameState)
        return *CachedGameState->ContainerPtrToValuePtr<AFortGameStateAthena*>(this);

    auto CachedWorld = GetCachedWorld();

    return CachedWorld && *CachedWorld ? Cast<AFortGameStateAthena>((*CachedWorld)->GetGameState()) : nullptr;
}

void UFortAthenaLivingWorldManager::SetCachedGameState(AFortGameStateAthena* GameState)
{
    static auto CachedGameState = GetClass()->FindPropertyByName(FName(TEXT("CachedGameState")));

    if (CachedGameState)
        *CachedGameState->ContainerPtrToValuePtr<AFortGameStateAthena*>(this) = GameState;
}

FFortAthenaLivingWorldPlayerTracker* UFortAthenaLivingWorldManager::GetPlayerTracker()
{
    static auto PlayerTracker = GetClass()->FindPropertyByName(FName(TEXT("PlayerTracker")));

    return PlayerTracker ? PlayerTracker->ContainerPtrToValuePtr<FFortAthenaLivingWorldPlayerTracker>(this) : nullptr;
}

TArray<UFortAthenaLivingWorldEncounterInstance*>& UFortAthenaLivingWorldManager::GetRunningEncounterInstances()
{
    static auto RunningEncounterInstances = GetClass()->FindPropertyByName(FName(TEXT("RunningEncounterInstances")));

    return *RunningEncounterInstances->ContainerPtrToValuePtr<TArray<UFortAthenaLivingWorldEncounterInstance*>>(this);
}

TArray<AActor*>& UFortAthenaLivingWorldManager::GetRuntimePointProviderList()
{
    static auto RuntimePointProviderList = GetClass()->FindPropertyByName(FName(TEXT("RuntimePointProviderList")));

    return *RuntimePointProviderList->ContainerPtrToValuePtr<TArray<AActor*>>(this);
}

TRuntimeSizedArray<UFortAthenaLivingWorldManager::FLivingWorldEventInstance>& UFortAthenaLivingWorldManager::GetEventInstances()
{
    return *(TRuntimeSizedArray<FLivingWorldEventInstance>*)((uint8*)this + GetEventInstancesOffset());
}

TArray<UFortAthenaLivingWorldManager::FLivingWorldPendingActorSpawnEventRequest>& UFortAthenaLivingWorldManager::GetPendingActorSpawnEventRequests()
{
    return *(TArray<FLivingWorldPendingActorSpawnEventRequest>*)((uint8*)this + GetPendingActorSpawnEventRequestsOffset());
}

TQueue<UFortAthenaLivingWorldManager::FLivingWorldActorUpdateInfo>* UFortAthenaLivingWorldManager::GetActorInfoUpdateQueue()
{
    static auto ActorInfoUpdateQueue = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::ActorInfoUpdateQueue"))
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Or()
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r15+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Optional()
        .Disp();

    if (ActorInfoUpdateQueue > 0)
        return (TQueue<FLivingWorldActorUpdateInfo>*)((uint8*)this + ActorInfoUpdateQueue);

    auto Config = GetConfig();

    if (!Config || !Config->GetMaxActorUpdatesPerTick())
        return nullptr;

    static TQueue<FLivingWorldActorUpdateInfo> OwnActorInfoUpdateQueue;

    return &OwnActorInfoUpdateQueue;
}

float& UFortAthenaLivingWorldManager::GetNextEventGenerationTime()
{
    static auto NextEventGenerationTime = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::NextEventGenerationTime"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("mov rcx, *; call 0x*; mov rbx, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("movss [*+0x*], xmm0; call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("movss [*+0x*], xmm0; call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("mov rdx, *; lea rcx, [*+0x*]; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("movss [*+0x*], xmm0; call [rax+0x*]")
        .Disp();

    return *(float*)((uint8*)this + NextEventGenerationTime);
}

FGameplayTagContainer& UFortAthenaLivingWorldManager::GetPlaylistContextTags()
{
    static auto PlaylistContextTags = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::PlaylistContextTags"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("mov rdx, *; lea rcx, [*+0x*]; call 0x*; mov rcx, *; call 0x*")
        .Find("lea rcx, [*+0x*]")
        .Disp();

    return *(FGameplayTagContainer*)((uint8*)this + PlaylistContextTags);
}

UWorld** UFortAthenaLivingWorldManager::GetCachedWorld()
{
    static auto CachedWorld = GetClass()->FindPropertyByName(FName(TEXT("CachedWorld")));

    return CachedWorld ? CachedWorld->ContainerPtrToValuePtr<UWorld*>(this) : nullptr;
}

AActor* UFortAthenaLivingWorldManager::GetEQSHelper()
{
    static auto EQSHelper = GetClass()->FindPropertyByName(FName(TEXT("EQSHelper")));

    return EQSHelper ? *EQSHelper->ContainerPtrToValuePtr<AActor*>(this) : nullptr;
}

FFortAthenaLivingWorldDensityGrid* UFortAthenaLivingWorldManager::GetActorDensityGrid()
{
    static auto ActorDensityGrid = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::ActorDensityGrid"))
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, rbp; call 0x*")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, r12; call 0x*")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea r14, [rcx+0x*]; movaps [rsp+0x*], xmm6; mov rbp, rcx")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rbx, [rcx+0x*]; movaps [rax-0x*], xmm6; mov rsi, rcx")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rbx, [rcx+0x*]; movaps [rax-0x*], xmm6; mov r14, rcx")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rbx, [rsi+0x*]; mov rdx, rdi; mov rcx, rbx; call 0x*")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea r12, [r*+0x*]; mov rdx, r*; mov rcx, r12; call 0x*")
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Optional()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Optional()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rdi; lea r8, [r14+0x*]; call 0x*")
        .Optional()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov rdx, rdi; lea rcx, [r13+0x*]; lea r8, [r14+0x*]; call 0x*")
        .Find("lea rcx, [r13+0x*]")
        .Optional()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r8, [r14+0x*]; lea rcx, [r15+0x*]; mov rdx, rdi; call 0x*")
        .Find("lea rcx, [r15+0x*]")
        .Optional()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r8, [r*+0x*]; lea rcx, [r13+0x*]; mov rdx, rdi; call 0x*")
        .Find("lea rcx, [r13+0x*]")
        .Optional()
        .Or()
        .If(StaticClass())
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x8]; xorps xmm1, xmm1; xor r8d, r8d; call 0x*; movaps xmm6, xmm0; lea rbx, [r*+0x*]; mov rdx, r*; mov rcx, rbx; call 0x*")
        .Find("lea rbx, [r*+0x*]")
        .Optional()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; lea r8, [r*+0x4c]; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r8, [r*+0x4c]; lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Find("lea rcx, [r*+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r8, [r*+0x4c]; mov rdx, r*; lea rcx, [r*+0x*]; call 0x*")
        .Find("lea rcx, [r*+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r*+0x*]; lea r8, [r*+0x4c]; mov rdx, r*; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov rdx, r*; lea rcx, [r*+0x*]; lea r8, [r*+0x4c]; call 0x*")
        .Find("lea rcx, [r*+0x*]")
        .Optional()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r*, [r*+0x*]; lea r8, [r*+0x4c]; mov rcx, r*; mov rdx, r*; call 0x*")
        .Optional()
        .Disp();

    return ActorDensityGrid > 0 ? (FFortAthenaLivingWorldDensityGrid*)((uint8*)this + ActorDensityGrid) : nullptr;
}

FFortAthenaLivingWorldDensityGrid* (*UFortAthenaLivingWorldManager::GetNativeGetTagDensityGrid())(UFortAthenaLivingWorldManager*, const TGameValue<FGameplayTag>*)
{
    static auto NativeGetTagDensityGrid = Anchor::Optional<FFortAthenaLivingWorldDensityGrid* (*)(UFortAthenaLivingWorldManager*, const TGameValue<FGameplayTag>*)>(TEXT("UFortAthenaLivingWorldManager::GetTagDensityGrid"))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 18)
        .Target()
        .Find("movsxd rax, dword ptr [r9+0x8]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("call 0x*", 24)
        .Target()
        .Find("movsxd rax, dword ptr [r9+0x8]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov rdx, rsi; mov rcx, rbx; call 0x*; test rax, rax; jz 0x*; movss xmm2, dword ptr [rsi+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov rdx, rbx; mov rcx, rdi; call 0x*; test rax, rax; jz 0x*; movss xmm2, dword ptr [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov rdx, r14; mov rcx, rbx; call 0x*; test rax, rax; jz 0x*; movss xmm2, dword ptr [r14+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(StaticClass() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget")))
        .Pattern("48 83 EC 28 8B 02 4C 8D 99 ? ? ? ? 4C 8B CA C1 E8 10 0F B7 12 8B CA 44 69 C0 01 00 08 00 C1 E1 10 44 03 C2 C1 EA 04 44 03 C1 49 8B CB 41 03 D0 4D 8B C1 E8 ? ? ? ? 83 F8 FF 74 0E 48 98 48 69 D0 ? ? ? ? 49 03 13")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 17)
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Get();

    return NativeGetTagDensityGrid;
}

FFortAthenaLivingWorldDensityGrid* UFortAthenaLivingWorldManager::GetTagDensityGrid(const FGameplayTag& Tag)
{
    static auto NativeGetTagDensityGrid = GetNativeGetTagDensityGrid();

    if (NativeGetTagDensityGrid)
    {
        const TGameValue<FGameplayTag> GameTag(Tag);

        return NativeGetTagDensityGrid(this, &GameTag);
    }

    static auto FindTagDensityGrid = GetFindTagDensityGrid();
    static auto bFindsDensityGrid = Anchor::Exists()
        .At((const void*)FindTagDensityGrid)
        .Find("lea rax, [r*+0x8]; test r*, r*; cmovz rax, r*")
        .Get();

    if (FindTagDensityGrid && GetTagDensityGridsOffset() > 0)
    {
        const TGameValue<FGameplayTag> GameTag(Tag);
        auto TagDensityGrid = FindTagDensityGrid((uint8*)this + GetTagDensityGridsOffset(), &GameTag);

        return TagDensityGrid ? (FFortAthenaLivingWorldDensityGrid*)(TagDensityGrid + (bFindsDensityGrid ? 0 : sizeof(void*))) : nullptr;
    }

    static auto TagDensityGrids = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::TagDensityGrids"))
        .If(StaticClass() && GetPendingActorSpawnEventRequestsOffset() > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rbx, [r13+0x*]; mov r12, rax; xor r15d, r15d")
        .Optional()
        .Disp();

    static auto FindId = Anchor::Optional<int32* (*)(void*, int32*, const FGameplayTag*)>(TEXT("TMap<FGameplayTag, FFortAthenaLivingWorldDensityGrid>::FindId"))
        .If(TagDensityGrids > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r8, rdi; lea rdx, [rbp-0x*]; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto ElementSize = Anchor::Offset(TEXT("sizeof(TSetElement<TPair<FGameplayTag, FFortAthenaLivingWorldDensityGrid>>)"))
        .If(TagDensityGrids > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r8, rdi; lea rdx, [rbp-0x*]; mov rcx, rbx; call 0x*")
        .Find("imul rcx, rax, 0x*")
        .Optional()
        .Imm();

    static auto Grid = Anchor::Offset(TEXT("TPair<FGameplayTag, FFortAthenaLivingWorldDensityGrid>::Value"))
        .If(TagDensityGrids > 0)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r8, rdi; lea rdx, [rbp-0x*]; mov rcx, rbx; call 0x*")
        .Find("lea rax, [rcx+0x*]; neg rcx")
        .Optional()
        .Disp();

    if (TagDensityGrids <= 0 || !FindId || ElementSize <= 0 || Grid <= 0)
        return nullptr;

    auto TagDensityGridMap = (uint8*)this + TagDensityGrids;
    int32 ElementId = INDEX_NONE;

    FindId(TagDensityGridMap, &ElementId, &Tag);

    return ElementId != INDEX_NONE ? (FFortAthenaLivingWorldDensityGrid*)(*(uint8**)TagDensityGridMap + ElementId * ElementSize + Grid) : nullptr;
}

TArray<AActor*>* UFortAthenaLivingWorldManager::GetSpawnedPawns()
{
    static auto SpawnedPawns = GetClass()->FindPropertyByName(FName(TEXT("SpawnedPawns")));

    return SpawnedPawns ? SpawnedPawns->ContainerPtrToValuePtr<TArray<AActor*>>(this) : nullptr;
}

float UFortAthenaLivingWorldManager::GetActorDensity(const FVector& Location, float Radius)
{
    static auto GetActorDensity = Anchor::Optional<float (*)(UFortAthenaLivingWorldManager*, const TGameValue<FVector>&, float)>(TEXT("UFortAthenaLivingWorldManager::GetActorDensity"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("xorps xmm2, xmm2; movsd xmm0, qword ptr [rax]; lea rdx, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("movaps xmm2, xmm0; lea rdx, [rsp+0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("movss xmm2, dword ptr [r14+0x*]; lea rdx, [rsp+0x*]; mov rcx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("movss xmm2, dword ptr [r12+0x*]; lea rdx, [rbp-0x*]; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("movss xmm2, dword ptr [r15+0x*]; lea rdx, [rbp-0x*]; mov rcx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto GetGridActorDensity = Anchor::Optional<int32 (*)(FFortAthenaLivingWorldDensityGrid*, const TGameValue<FVector>&, float)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetActorDensity"))
        .If(!GetActorDensity)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("lea rcx, [rdi+0x*]; movaps xmm2, xmm0; lea rdx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto GetGridDensity = Anchor::Optional<float (*)(FFortAthenaLivingWorldDensityGrid*, const TGameValue<FVector>&, float)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetDensity"))
        .If(!GetActorDensity && !GetGridActorDensity)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("lea rcx, [rbx+0x*]; mov eax, [rax+0x8]; lea rdx, [rsp+0x*]; movsd [rsp+0x*], xmm0; mov [rsp+0x*], eax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(!GetActorDensity && !GetGridActorDensity)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("movss xmm2, dword ptr [r15+0x*]; lea rcx, [rdi+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (GetActorDensity)
        return GetActorDensity(this, Location, Radius);

    auto ActorDensityGrid = GetActorDensityGrid();

    if (GetGridDensity && ActorDensityGrid)
        return GetGridDensity(ActorDensityGrid, Location, Radius);

    return GetGridActorDensity && ActorDensityGrid ? (float)GetGridActorDensity(ActorDensityGrid, Location, Radius) : 0.0f;
}

float UFortAthenaLivingWorldManager::GetMaxActorDensity()
{
    auto Config = GetConfig();
    auto MaxActorDensity = Config ? Config->GetMaxActorDensity() : nullptr;

    return MaxActorDensity ? MaxActorDensity->GetValueAtLevel(0.0f) : 0.0f;
}

void UFortAthenaLivingWorldManager::ClusterPoints(const TArray<FVector>& Points, TArray<FVector>& ClusteredPoints)
{
    auto Config = GetConfig();

    if (!Config)
        return;

    ClusteredPoints.Empty();

    if (Points.Num() <= 0)
        return;

    auto PointClusterSize = Config->GetPointClusterSize();
    const float HalfClusterSize = (PointClusterSize ? PointClusterSize->GetValueAtLevel(0.0f) : 0.0f) * 0.5f;

    if (HalfClusterSize <= 0.0f)
    {
        ClusteredPoints.Append(Points);
        return;
    }

    for (auto& Point : Points)
    {
        bool bInCluster = false;

        for (auto& ClusteredPoint : ClusteredPoints)
        {
            if (Point.X > ClusteredPoint.X - HalfClusterSize && Point.X < ClusteredPoint.X + HalfClusterSize && Point.Y > ClusteredPoint.Y - HalfClusterSize && Point.Y < ClusteredPoint.Y + HalfClusterSize)
            {
                bInCluster = true;
                break;
            }
        }

        if (!bInCluster)
            ClusteredPoints.Add(Point);
    }
}

int32 UFortAthenaLivingWorldManager::GetActorDensityBudget(const FVector& Location, float Radius)
{
    auto Config = GetConfig();
    auto MaxActorDensity = Config ? Config->GetMaxActorDensity() : nullptr;

    return MaxActorDensity ? FMath::Max(0, (int32)(MaxActorDensity->GetValueAtLevel(0.0f) - GetActorDensity(Location, Radius))) : 0;
}

static_assert(sizeof(UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription) == 0x58);
static_assert(sizeof(UFortAthenaLivingWorldManager::FEventRuntimeSpawnData) == 0x48);
static_assert(sizeof(UFortAthenaLivingWorldManager::FEventDataRuntime) == 0x98);
static_assert(sizeof(UFortAthenaLivingWorldManager::FEventRuntime) == 0x48);
static_assert(sizeof(UFortAthenaLivingWorldManager::FCategoryRuntime) == 0x38);
static_assert(sizeof(UFortAthenaLivingWorldManager::FEventRequest) == 0x48);
static_assert(sizeof(UFortAthenaLivingWorldManager::FPendingActorSpawnEventRequest::FActorInfo) == 0x70);
static_assert(sizeof(UFortAthenaLivingWorldManager::FPendingActorSpawnEventRequest) == 0x90);

int32 UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::GetTypeSize()
{
    static auto TypeSize = Anchor::Offset(TEXT("sizeof(UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription)"))
        .At(GetQueryEventBudget())
        .Find("cvttss2si r9d, xmm1")
        .Find("call 0x*")
        .Target()
        .Find("addss xmm0, [rax]; add rax, 0x*")
        .Find("add rax, 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("addss xmm0, [r*+r8*1+0x*]; add r8, 0x*")
        .Find("add r8, 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov edx, [r*+0x34]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("imul rcx, r*, 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov r8d, [r*+0x34]; mov rcx, r*; xor edx, edx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("imul rcx, r*, 0x*")
        .Optional()
        .Imm();

    return (int32)TypeSize;
}

int32 UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::GetDensityValueOffset()
{
    static auto DensityValue = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::DensityValue"))
        .At(GetQueryEventBudget())
        .Find("cvttss2si r9d, xmm1")
        .Find("call 0x*")
        .Target()
        .Find("add rax, 0x*; addss xmm0, [rax]")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("addss xmm0, [r*+r8*1+0x*]; add r8, 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov edx, [r*+0x34]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm8, dword ptr [rax+rcx*1+0x*]")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov r8d, [r*+0x34]; mov rcx, r*; xor edx, edx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm8, dword ptr [rax+rcx*1+0x*]")
        .Optional()
        .Get();

    return (int32)DensityValue;
}

bool UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::HasSpawnSettings()
{
    return GetTypeSize() > (int32)sizeof(FSpawnSettings) && GetDensityValueOffset() == GetTypeSize() - (int32)sizeof(FSpawnSettings) + (int32)offsetof(FSpawnSettings, DensityValue);
}

UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::FSpawnSettings& UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::GetSpawnSettings()
{
    return *(FSpawnSettings*)((uint8*)this + GetTypeSize() - sizeof(FSpawnSettings));
}

uint8 UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::GetSpawnAroundEnvironmentQueryRunMode()
{
    return GetSpawnSettings().SpawnAroundEnvironmentQueryRunMode;
}

float UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::GetDensityValue()
{
    return GetSpawnSettings().DensityValue;
}

float UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::GetDensityRangeOverride()
{
    return GetSpawnSettings().DensityRangeOverride;
}

bool UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::GetbSpawnAroundDefaultPoint()
{
    return GetSpawnSettings().bSpawnAroundDefaultPoint;
}

bool UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::GetbUpdateDefaultPosition()
{
    return GetSpawnSettings().bUpdateDefaultPosition;
}

bool UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription::GetbSharePreviousActorEQSResult()
{
    return GetSpawnSettings().bSharePreviousActorEQSResult;
}

UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::FActorDescription& UFortAthenaLivingWorldManager::FEventRuntimeSpawnData::GetActorDescription(int32 Index)
{
    return *(FActorDescription*)((uint8*)ActorDescriptions.GetData() + Index * FActorDescription::GetTypeSize());
}

int32 UFortAthenaLivingWorldManager::FEventDataRuntime::GetTypeSize()
{
    static auto TypeSize = Anchor::Offset(TEXT("sizeof(UFortAthenaLivingWorldManager::FEventDataRuntime)"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 5)
        .Target()
        .Find("mov rcx, rbp; mov byte ptr [rdx+0x*], 0x0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 3)
        .Target()
        .Find("imul rax, rax, 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("mov r13d, 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("mov rdx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r13d, 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("mov rdx, rbx; mov r8, [rbx+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r13d, 0x*")
        .Imm();

    static auto EventDataRuntime = HasPairLookups() || HasValueLookups() ? (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEventDataRuntime")) : nullptr;

    if (EventDataRuntime)
        return EventDataRuntime->GetPropertiesSize();

    return (int32)TypeSize;
}

int32 UFortAthenaLivingWorldManager::FEventDataRuntime::GetbRequirePointProvidersOffset()
{
    static auto bRequirePointProviders = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FEventDataRuntime::bRequirePointProviders"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Optional()
        .Find("cmp [rbx+0x*], r12b; jz 0x*; lea rax, [rsp+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("mov rdx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("cmp [rbx+0x*], r12b; jz 0x*; lea r*, [r*+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("cmp [rbx+0x*], r12b; jz 0x*; lea r*, [r*+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("mov rdx, rbx; mov r8, [rbx+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("cmp [rbx+0x*], r12b; jz 0x*; lea r*, [r*+0x*]")
        .Or()
        .If(HasPairLookups() || HasValueLookups())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("cmp byte ptr [r*+0x*], 0x1")
        .Find("mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r*; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r*; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("cmp byte ptr [r*+r**1+0x*], 0x1")
        .Or()
        .If(HasPairLookups() || HasValueLookups())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldVolume:SetFiltersTags"))
        .Find("cmp byte ptr [r*+0x*], 0x1")
        .Find("mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rdx+0x8], rax; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r*; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("cmp byte ptr [r*+r**1+0x*], 0x1")
        .Optional()
        .Disp();

    return bRequirePointProviders;
}

float UFortAthenaLivingWorldManager::FEventDataRuntime::GetTotalFilterWeight()
{
    float TotalFilterWeight = 0.0f;

    for (int32 Index = 0; Index < FilterEntries.Num(); Index++)
        TotalFilterWeight += ((FPointProviderFilterEntry*)(FilterEntries.GetData() + Index * FPointProviderFilterEntry::GetTypeSize()))->GetWeight().GetValueAtLevel(0.0f);

    return TotalFilterWeight;
}

UObject* UFortAthenaLivingWorldManager::FEventDataRuntime::GetEventData()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEventDataRuntime"));
    static auto EventDataProperty = Struct ? Struct->FindPropertyByName(FName(TEXT("EventData"))) : nullptr;

    return EventDataProperty ? *EventDataProperty->ContainerPtrToValuePtr<UObject*>(this) : EventData.Get();
}

bool UFortAthenaLivingWorldManager::FEventDataRuntime::RequiresPointProviders()
{
    return GetbRequirePointProvidersOffset() <= 0 || *((uint8*)this + GetbRequirePointProvidersOffset());
}

void* UFortAthenaLivingWorldManager::FEventDataRuntime::GetSpawnerDataFilter()
{
    return GetTypeSize() >= (int32)sizeof(FEventDataRuntime) && SpawnerDataFilterClass ? SpawnerDataFilter : nullptr;
}

UFortAthenaLivingWorldManager::FEventDataRuntime& UFortAthenaLivingWorldManager::FEventRuntime::GetEventDataRuntime(int32 Index)
{
    return *(FEventDataRuntime*)((uint8*)EventDataRuntimes.GetData() + Index * FEventDataRuntime::GetTypeSize());
}

int32 UFortAthenaLivingWorldManager::FEventRequest::GetTypeSize()
{
    static auto TypeSize = Anchor::Offset(TEXT("sizeof(UFortAthenaLivingWorldManager::FEventRequest)"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:HasPendingSpawnRequestForEncounter"))
        .Find("cmp [r*+0x18], r*; jz 0x*; * r*, 0x*")
        .Find("* r*, 0x*")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:HasPendingSpawnRequestForEncounter"))
        .Find("cmp [r*+0x18], r*; jz 0x*; sub r*, 0x*")
        .Find("sub r*, 0x*")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:HasPendingSpawnRequestForEncounter"))
        .Find("cmp [r*+0x18], r*; jz 0x*; add r*, 0x*")
        .Find("add r*, 0x*")
        .Or()
        .At(GetFindPendingRequest())
        .Find("mov rbx, [r*+0x*]; lea r*, [r*+0x10]")
        .Find("add rbx, 0x*")
        .Or()
        .At(GetFindPendingRequest())
        .Find("cmp [r8+0x18], rdx; jz 0x*; add r8, 0x*")
        .Find("add r8, 0x*")
        .Or()
        .At(GetFindPendingRequest())
        .Find("mov rbx, [r*+0x*]; shl rax, 0x3")
        .Find("add rbx, 0x*")
        .Get();

    return (int32)TypeSize;
}

UFortAthenaLivingWorldManager::FEventRequest UFortAthenaLivingWorldManager::GetPendingEventRequest(int32 Index)
{
    FEventRequest EventRequest;

    FMemory::Memzero(&EventRequest, sizeof(FEventRequest));
    memcpy(&EventRequest, *(uint8**)&GetPendingEventRequests() + Index * FEventRequest::GetTypeSize(), FMath::Min(FEventRequest::GetTypeSize(), (int32)sizeof(FEventRequest)));

    if (FEventRequest::GetTypeSize() < (int32)sizeof(FEventRequest))
        EventRequest.bHasPointProvider = EventRequest.PointProvider.GetObject() && EventRequest.PointProvider.GetInterface();

    return EventRequest;
}

void UFortAthenaLivingWorldManager::AddPendingEventRequest(const FEventRequest& EventRequest)
{
    auto PendingEventRequests = (uint8*)&GetPendingEventRequests();
    auto& Data = *(uint8**)PendingEventRequests;
    auto& Num = *(int32*)(PendingEventRequests + 0x8);
    auto& Max = *(int32*)(PendingEventRequests + 0xC);

    if (FEventRequest::GetTypeSize() <= 0)
        return;

    if (Num >= Max)
    {
        Max = Max > 0 ? Max * 2 : 4;
        Data = (uint8*)FMemory::Realloc(Data, (SIZE_T)Max * FEventRequest::GetTypeSize());
    }

    FMemory::Memzero(Data + Num * FEventRequest::GetTypeSize(), FEventRequest::GetTypeSize());
    memcpy(Data + Num * FEventRequest::GetTypeSize(), &EventRequest, FMath::Min(FEventRequest::GetTypeSize(), (int32)sizeof(FEventRequest)));

    Num++;
}

void UFortAthenaLivingWorldManager::RemovePendingEventRequests(int32 Index, int32 Count)
{
    auto PendingEventRequests = (uint8*)&GetPendingEventRequests();
    auto Data = *(uint8**)PendingEventRequests;
    auto& Num = *(int32*)(PendingEventRequests + 0x8);

    memmove(Data + Index * FEventRequest::GetTypeSize(), Data + (Index + Count) * FEventRequest::GetTypeSize(), (SIZE_T)(Num - Index - Count) * FEventRequest::GetTypeSize());

    Num -= Count;
}

bool UFortAthenaLivingWorldManager::HasEventRuntimes()
{
    static auto Event = StaticClass() ? FFortAthenaLivingWorldEvent::StaticStruct() : nullptr;
    static auto bCheckForActorDensity = Event ? Event->FindPropertyByName(FName(TEXT("bCheckForActorDensity"))) : nullptr;
    static auto MinRespawnTime = Event ? Event->FindPropertyByName(FName(TEXT("MinRespawnTime"))) : nullptr;

    static auto bHasEventRuntimes = Anchor::Exists()
        .If(StaticClass() && bCheckForActorDensity && MinRespawnTime && bCheckForActorDensity->GetOffset_ForInternal() > MinRespawnTime->GetOffset_ForInternal() && StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:TrySpawnEventWithPreDespawn")))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .Is("push rbx; sub rsp, 0x20; add rcx, 0x*; mov [rsp+0x38], rdx; lea rbx, [r8+0x*]")
        .Or()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("OnActorSpawnedDelegate"))))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 2)
        .Target()
        .Is("push rbx; sub rsp, 0x20; add rcx, 0x*; xor r11d, r11d; mov [rsp+0x38], rdx; lea rbx, [r8+0x*]")
        .Or()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("OnActorSpawnedDelegate"))))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 2)
        .Target()
        .Is("push rbx; sub rsp, 0x20; sub rcx, 0x*; mov [rsp+0x38], rdx; lea rbx, [r8+0x*]; xor r11d, r11d")
        .Or()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("DensityGridIDSelector"))))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 2)
        .Target()
        .Find("lea rbx, [r8+0x*]")
        .Or()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("DensityGridIDSelector"))) && HasBudgetResults())
        .At(GetQueryEventBudget())
        .Get();

    static auto bHasReorderedLookup = Anchor::Exists()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("OnActorSpawnedDelegate"))))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 2)
        .Target()
        .Is("push rbx; add rsp, *; sub rcx, 0x*; mov [rsp+0x38], rdx; xor r11d, r11d; lea rbx, [r8+0x*]")
        .Or()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("OnActorSpawnedDelegate"))))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 2)
        .Target()
        .Is("push rbx; add rsp, *; sub rcx, 0x*; lea rbx, [r8+0x*]; mov [rsp+0x38], rdx; xor r11d, r11d")
        .Get();

    static auto bHasAnchors = (bHasEventRuntimes || bHasReorderedLookup) && GetPendingActorSpawnEventRequestsOffset() > 0 && FEventRuntimeSpawnData::FActorDescription::HasSpawnSettings() && ((!bHasReorderedLookup && !StaticClass()->FindPropertyByName(FName(TEXT("DensityGridIDSelector")))) || (HasEventRuntimeAnchors() && FFortAthenaLivingWorldDensityGrid::HasEventRuntimeAnchors() && UFortAthenaLivingWorldEncounterInstance::HasEventRuntimeAnchors() && FFortAthenaLivingWorldPlayerTracker::HasEventRuntimeAnchors() && AFortAthenaLivingWorldVolume::HasEventRuntimeAnchors()));

    return bHasAnchors && !UE::CompactSet::IsEnabled();
}

bool UFortAthenaLivingWorldManager::HasEventRuntimeAnchors()
{
    auto LivingWorldManager = (UFortAthenaLivingWorldManager*)StaticClass()->GetDefaultObject();
    FCategoryRuntime CategoryRuntime{};

    const void* Functions[] =
    {
        HasPairLookups() ? GetSharedQueryEventBudget() : GetQueryEventBudget(),
        HasPairLookups() || HasValueLookups() ? GetReleaseEncounterEventInstances() : GetDestroyEncounterSpawnedActors(),
        HasPairLookups() || HasValueLookups() ? (const void*)GetFindTagDensityGrid() : (const void*)GetNativeGetTagDensityGrid(),
        (const void*)GetNativeGetCategoryActorBudget(),
        (const void*)GetNativeGetCategoryEventInstanceBudget(),
        (const void*)GetNativeGetEventActorBudget(),
        (const void*)GetNativeGetEventInstanceBudget(),
        (const void*)GetNativeFindEventRuntime(),
        (const void*)GetNativeFindCategoryRuntime(),
        (const void*)GetConstructConditionContext(),
        (const void*)GetIsConditionTrue(),
        (const void*)GetDestroyActor(),
        (const void*)GetOnSpawnedActorDestroy_Internal(),
        HasPairLookups() || HasValueLookups() ? (const void*)GetConditionSchema() : (const void*)GetIsEventInstanceAllocated(),
        (const void*)GetReleaseEventInstance(),
        (const void*)GetRemoveEventInstance(),
        (const void*)GetShouldSkipPhaseValidation(),
        (const void*)GetNativeIsEventActive(),
        (const void*)GetConstructPointProviderFilterRules(),
        (const void*)GetComputeEventRuntimeSpawnData(),
        (const void*)GetNativeGetSpawnAction(),
        (const void*)GetRemovePreRegistrationFromDensityGridAndUpdateDensityReservoir(),
        (const void*)GetAddWorldPatrolPaths()
    };

    const int64 Offsets[] =
    {
        GetPendingEventRequestsOffset(),
        GetPendingActorSpawnEventRequestsOffset(),
        GetOnSpawnedActorFailedSlot(),
        GetEncounterEventRuntimesOffset(),
        GetNextEventGenerationTimeOffset(),
        GetDestroyedActorTagDensitiesOffset(),
        GetPendingReleasesOffset(),
        GetEventInstanceContainerOffset(),
        GetEventInstanceSize(),
        GetbPendingReleaseOffset(),
        GetEnablePointProviderSlot(),
        GetOnEventFinishedSlot(),
        GetFiltersTagsSlot(),
        GetSpawnActionOnActorSpawnedSlot(),
        FEventRequest::GetTypeSize(),
        FEventDataRuntime::GetTypeSize(),
        FEventDataRuntime::GetbRequirePointProvidersOffset(),
        HasPairLookups() || HasValueLookups() ? GetTagDensityGridsOffset() : 1,
        !HasPairLookups() || HasBudgetResults() ? 1 : 0,
        (uint8*)LivingWorldManager->GetActorDensityGrid() - (uint8*)LivingWorldManager,
        (uint8*)&LivingWorldManager->GetCategoryRuntimes() - (uint8*)LivingWorldManager,
        (uint8*)&LivingWorldManager->GetEventRuntimes() - (uint8*)LivingWorldManager,
        (uint8*)&CategoryRuntime.GetGameSpawnedActorCount() - (uint8*)&CategoryRuntime,
        (uint8*)&CategoryRuntime.GetCurrentSpawnedActorCount() - (uint8*)&CategoryRuntime,
        (uint8*)&CategoryRuntime.GetGameEventInstanceCount() - (uint8*)&CategoryRuntime,
        (uint8*)&CategoryRuntime.GetCurrentEventInstanceCount() - (uint8*)&CategoryRuntime,
        (uint8*)&CategoryRuntime.GetConditionHandle() - (uint8*)&CategoryRuntime
    };

    for (auto Function : Functions)
    {
        if (!Function || Function == (const void*)&Anchor::Private::NullFunction)
            return false;
    }

    for (auto Offset : Offsets)
    {
        if (Offset <= 0)
            return false;
    }

    return true;
}

const uint8* UFortAthenaLivingWorldManager::GetQueryEventBudget()
{
    static auto QueryEventBudget = Anchor::Address()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov rdx, rax; mov r8, rbx; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov rcx, *; mov rdx, rax; mov r8, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov rdx, rax; mov rcx, *; mov r8, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("call 0x*; mov r*, r*; mov r*, r*; mov r8, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, r*; mov rdx, rax; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov rdx, rax; mov r8, r*; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return QueryEventBudget;
}

const uint8* UFortAthenaLivingWorldManager::GetDestroyEncounterSpawnedActors()
{
    static auto DestroyEncounterSpawnedActors = Anchor::Address()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rdi, rdi; jz 0x*; mov rcx, rsi; mov rdx, rdi; call 0x*; mov rdx, [rdi+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test r*, r*; jz 0x*; mov rdx, r*; mov rcx, r*; call 0x*; mov rdx, [r*+0x*]")
        .Find("call 0x*")
        .Target()
        .Get();

    return DestroyEncounterSpawnedActors;
}

const uint8* UFortAthenaLivingWorldManager::GetSharedQueryEventBudget()
{
    static auto SharedQueryEventBudget = Anchor::Address()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov qword ptr [rdx+0x18], 0x0; mov rcx, r*; mov r8, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov qword ptr [rdx+0x18], 0x0; mov rcx, r*; call 0x*; mov [r*], eax")
        .Find("call 0x*")
        .Target()
        .Get();

    return SharedQueryEventBudget;
}

bool UFortAthenaLivingWorldManager::HasPairLookups()
{
    static auto bHasPairLookups = Anchor::Exists()
        .At(GetSharedQueryEventBudget())
        .Find("mov [rdx], rax; call 0x*; mov r*, rax; lea r*, [rax+0x8]")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov [r*], rax; mov rdx, r*; call 0x*; mov r*, rax; lea r*, [rax+0x8]")
        .Get();

    return bHasPairLookups;
}

bool UFortAthenaLivingWorldManager::HasValueLookups()
{
    static auto bHasValueLookups = Anchor::Exists()
        .At(GetSharedQueryEventBudget())
        .Find("mov [r*], rax; lea rdx, [rsp+0x*]; call 0x*; mov r*, rax; test r*, r*; setz al")
        .Get();

    return bHasValueLookups;
}

const uint8* UFortAthenaLivingWorldManager::GetSharedOnActorSpawned()
{
    static auto SharedOnActorSpawned = Anchor::Address()
        .If(HasPairLookups() || HasValueLookups())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r8d, [rsp+0x*]; mov rdx, [rsp+0x*]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return SharedOnActorSpawned;
}

const uint8* UFortAthenaLivingWorldManager::GetNotifyActorSpawned()
{
    static auto NotifyActorSpawned = Anchor::Address()
        .At(GetSharedOnActorSpawned())
        .Find("lea rdx, [r*+0x20]; mov [rsp+0x30], rcx; mov [rsp+0x28], r8")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetSharedOnActorSpawned())
        .Find("mov rcx, r*; mov r8, r*; mov r9, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return NotifyActorSpawned;
}

const uint8* UFortAthenaLivingWorldManager::GetSharedDestroyEncounterSpawnedActors()
{
    static auto SharedDestroyEncounterSpawnedActors = Anchor::Address()
        .If(HasPairLookups() || HasValueLookups())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("mov rdx, [rsp+0x*]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rdi, rdx; mov rsi, rcx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return SharedDestroyEncounterSpawnedActors;
}

const uint8* UFortAthenaLivingWorldManager::GetReleaseEncounterEventInstances()
{
    static auto ReleaseEncounterEventInstances = Anchor::Address()
        .At(GetSharedDestroyEncounterSpawnedActors())
        .Find("mov rcx, r*; mov rdx, r*; call 0x*; mov rcx, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Get();

    return ReleaseEncounterEventInstances;
}

const uint8* UFortAthenaLivingWorldManager::GetFindPendingRequest()
{
    static auto FindPendingRequest = Anchor::Address()
        .If(HasPairLookups() || HasValueLookups())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:HasPendingSpawnRequestForEncounter"))
        .Find("mov rdx, [rsp+0x*]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, r*; call 0x*; mov *, eax")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasPairLookups() || HasValueLookups())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:HasPendingSpawnRequestForEncounter"))
        .Find("mov rdx, [rsp+0x*]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return FindPendingRequest;
}

int32 UFortAthenaLivingWorldManager::GetTagDensityGridsOffset()
{
    static auto TagDensityGrids = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::TagDensityGrids"))
        .At(GetSharedOnActorSpawned())
        .Find("lea r*, [r*+0x*]; shl r*, 0x3")
        .Optional()
        .Or()
        .If(HasValueLookups())
        .At((const void*)GetRemovePreRegistrationFromDensityGridAndUpdateDensityReservoir())
        .Find("shl r*, 0x3; add r*, 0x*; mov rcx, r*; mov rdx, r*; call 0x*")
        .Find("add r*, 0x*")
        .Optional()
        .Get();

    return (int32)TagDensityGrids;
}

uint8* (*UFortAthenaLivingWorldManager::GetFindTagDensityGrid())(void*, const TGameValue<FGameplayTag>*)
{
    static auto FindTagDensityGrid = Anchor::Optional<uint8* (*)(void*, const TGameValue<FGameplayTag>*)>(TEXT("TMap<FGameplayTag, FFortAthenaLivingWorldDensityGrid>::Find"))
        .At((const void*)GetRemovePreRegistrationFromDensityGridAndUpdateDensityReservoir())
        .If(HasPairLookups())
        .Find("shl r*, 0x3")
        .Find("mov rcx, r*; mov rdx, r*; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Has("imul rax, rax, 0x*; add rax, [r*]")
        .Or()
        .If(HasValueLookups())
        .At((const void*)GetRemovePreRegistrationFromDensityGridAndUpdateDensityReservoir())
        .Find("shl r*, 0x3")
        .Find("mov rcx, r*; mov rdx, r*; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Has("imul r*, rax, 0x*; add r*, [r*]")
        .Get();

    return FindTagDensityGrid;
}

UObject* UFortAthenaLivingWorldManager::GetConditionSchema()
{
    static auto ConditionSchema = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldConditionSchema"));

    return ConditionSchema ? ConditionSchema->GetDefaultObject() : nullptr;
}

int32 UFortAthenaLivingWorldManager::FCategoryRuntime::GetTypeSize()
{
    static auto CategoryRuntime = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldCategoryRuntime"));

    return CategoryRuntime ? CategoryRuntime->GetPropertiesSize() : (int32)sizeof(FCategoryRuntime);
}

int32& UFortAthenaLivingWorldManager::FCategoryRuntime::GetGameSpawnedActorCount()
{
    static auto GameSpawnedActorCount = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FCategoryRuntime::GameSpawnedActorCount"))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 12)
        .Target()
        .Find("sub r9d, [r8+0x*]")
        .Or()
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("call 0x*", 12)
        .Target()
        .Find("mov rcx, r10; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov edx, [rcx+0x*]")
        .Or()
        .At((const void*)GetNativeGetCategoryActorBudget())
        .If(HasPairLookups())
        .Find("mov edx, [r14+0x*]", 2)
        .Or()
        .If(HasValueLookups())
        .At((const void*)GetNativeGetCategoryActorBudget())
        .Find("mov *, [r14+0x*]", 2)
        .Disp();

    return *(int32*)((uint8*)this + GameSpawnedActorCount);
}

int32& UFortAthenaLivingWorldManager::FCategoryRuntime::GetCurrentSpawnedActorCount()
{
    static auto CurrentSpawnedActorCount = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FCategoryRuntime::CurrentSpawnedActorCount"))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 12)
        .Target()
        .Find("sub eax, [r8+0x*]")
        .Or()
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("call 0x*", 12)
        .Target()
        .Find("mov edx, [r9+0x*]")
        .Or()
        .At((const void*)GetNativeGetCategoryActorBudget())
        .If(HasPairLookups())
        .Find("mov edx, [r14+0x*]")
        .Or()
        .If(HasValueLookups())
        .At((const void*)GetNativeGetCategoryActorBudget())
        .Find("mov *, [r14+0x*]")
        .Disp();

    return *(int32*)((uint8*)this + CurrentSpawnedActorCount);
}

int32& UFortAthenaLivingWorldManager::FCategoryRuntime::GetGameEventInstanceCount()
{
    static auto GameEventInstanceCount = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FCategoryRuntime::GameEventInstanceCount"))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 14)
        .Target()
        .Find("sub ecx, [rdx+0x*]")
        .Or()
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("call 0x*", 17)
        .Target()
        .Find("mov rcx, r11; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov edx, [rcx+0x*]")
        .Or()
        .At((const void*)GetNativeGetCategoryEventInstanceBudget())
        .If(HasPairLookups())
        .Find("mov edx, [rdi+0x*]", 2)
        .Or()
        .If(HasValueLookups())
        .At((const void*)GetNativeGetCategoryEventInstanceBudget())
        .Find("mov *, [rdi+0x*]", 2)
        .Disp();

    return *(int32*)((uint8*)this + GameEventInstanceCount);
}

int32& UFortAthenaLivingWorldManager::FCategoryRuntime::GetCurrentEventInstanceCount()
{
    static auto CurrentEventInstanceCount = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FCategoryRuntime::CurrentEventInstanceCount"))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 14)
        .Target()
        .Find("sub r9d, [rdx+0x*]")
        .Or()
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("call 0x*", 17)
        .Target()
        .Find("mov edx, [r8+0x*]")
        .Or()
        .At((const void*)GetNativeGetCategoryEventInstanceBudget())
        .If(HasPairLookups())
        .Find("mov edx, [rdi+0x*]")
        .Or()
        .If(HasValueLookups())
        .At((const void*)GetNativeGetCategoryEventInstanceBudget())
        .Find("mov *, [rdi+0x*]")
        .Disp();

    return *(int32*)((uint8*)this + CurrentEventInstanceCount);
}

int32& UFortAthenaLivingWorldManager::FCategoryRuntime::GetConditionHandle()
{
    static auto ConditionHandle = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FCategoryRuntime::ConditionHandle"))
        .At(GetQueryEventBudget())
        .Find("call 0x*", 8)
        .Find("mov edx, [r*+0x*]")
        .Or()
        .If(HasValueLookups())
        .At(GetSharedQueryEventBudget())
        .Find("mov edx, [r*+0x*]; lea r8, [rsp+0x*]; mov rcx, r*; call 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Origin("lea r9, [rax+0x*]")
        .Find("mov edx, [rbx+0x*]")
        .Or()
        .If(HasPairLookups())
        .At(GetSharedQueryEventBudget())
        .Origin("lea r8, [rax+0x*]")
        .Find("mov edx, [r*+0x*]; lea r8, [rsp+0x*]; mov r12, rcx; call 0x*")
        .Disp();

    return *(int32*)((uint8*)this + ConditionHandle);
}

bool UFortAthenaLivingWorldManager::HasBudgetResults()
{
    static auto bHasBudgetResults = Anchor::Exists()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 11)
        .Target()
        .Is("mov [rsp+0x10], rbx; push rdi; sub rsp, 0x20; mov r11d, r9d; mov rbx, r8; or r9d, 0xffffffff; mov r10, rdx")
        .Or()
        .If(HasPairLookups())
        .At((const void*)GetNativeGetEventActorBudget())
        .Is("push r15; push r14; push rsi; push rdi; push rbx; sub rsp, 0x30; mov edi, r9d; mov rbx, r8; mov r14, rdx; mov rsi, rcx")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [rsp+0x*]; mov rdx, r*; mov r8, *; mov r9d, [rsp+0x*]; call 0x*")
        .Get();

    return bHasBudgetResults;
}

bool UFortAthenaLivingWorldManager::HasCategoryRuntimeBudgets()
{
    static auto bHasCategoryRuntimeBudgets = Anchor::Exists()
        .If(HasValueLookups())
        .At(GetSharedQueryEventBudget())
        .Find("mov [rsp+0x20], eax; lea rdx, [rsp+0x*]; mov rcx, r*; mov r8, r*; mov r9d, *; call 0x*")
        .Get();

    return bHasCategoryRuntimeBudgets;
}

int32 (*UFortAthenaLivingWorldManager::GetNativeGetCategoryActorBudget())(UFortAthenaLivingWorldManager*, FFortAthenaLivingWorldCategory*, FCategoryRuntime*)
{
    static auto NativeGetCategoryActorBudget = Anchor::Function<int32 (*)(UFortAthenaLivingWorldManager*, FFortAthenaLivingWorldCategory*, FCategoryRuntime*)>(TEXT("UFortAthenaLivingWorldManager::GetCategoryActorBudget"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 12)
        .Target()
        .Has("xorps xmm1, xmm1")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 12)
        .Target()
        .Has("xorps xmm1, xmm1")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rcx, rsi; mov rdx, r*; mov r8, [rsp+0x*]; mov r9, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasValueLookups() && !HasCategoryRuntimeBudgets())
        .At(GetSharedQueryEventBudget())
        .Find("mov rcx, rsi; mov rdx, r*; mov r8, r*; mov r9, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasCategoryRuntimeBudgets())
        .At(GetSharedQueryEventBudget())
        .Find("mov [rsp+0x20], eax; lea rdx, [rsp+0x*]; mov rcx, r*; mov r8, r*; mov r9d, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return NativeGetCategoryActorBudget;
}

int32 UFortAthenaLivingWorldManager::GetCategoryActorBudget(FFortAthenaLivingWorldCategory* Category, FCategoryRuntime* CategoryRuntime)
{
    static auto NativeGetCategoryActorBudget = GetNativeGetCategoryActorBudget();

    if (!HasBudgetResults())
        return NativeGetCategoryActorBudget(this, Category, CategoryRuntime);

    int32 ActorBudget = INDEX_NONE;

    if (HasCategoryRuntimeBudgets())
    {
        ((int32* (*)(FCategoryRuntime*, int32*, FFortAthenaLivingWorldCategory*, int32, int32))NativeGetCategoryActorBudget)(CategoryRuntime, &ActorBudget, Category, GetTotalActorCount(), (int32)GetConfig()->GetMaxActorCount().GetValueAtLevel(0.0f));

        return ActorBudget < 0 ? 0x7FFFFFFF : ActorBudget;
    }

    ((int32* (*)(UFortAthenaLivingWorldManager*, int32*, FFortAthenaLivingWorldCategory*, FCategoryRuntime*))NativeGetCategoryActorBudget)(this, &ActorBudget, Category, CategoryRuntime);

    if (ActorBudget >= 0)
        return ActorBudget;

    auto Config = GetConfig();

    return Config ? FMath::Max(0, (int32)Config->GetMaxActorCount().GetValueAtLevel(0.0f) - GetTotalActorCount()) : 0;
}

int32 (*UFortAthenaLivingWorldManager::GetNativeGetCategoryEventInstanceBudget())(FFortAthenaLivingWorldCategory*, FCategoryRuntime*)
{
    static auto NativeGetCategoryEventInstanceBudget = Anchor::Function<int32 (*)(FFortAthenaLivingWorldCategory*, FCategoryRuntime*)>(TEXT("FFortAthenaLivingWorldCategory::GetEventInstanceBudget"))
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("call 0x*", 17)
        .Target()
        .Has("or *, 0xffffffff")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 14)
        .Target()
        .Has("or *, 0xffffffff")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 14)
        .Target()
        .Has("or *, 0xffffffff")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rcx, r*; mov rdx, [rsp+0x*]; mov r8, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasPairLookups())
        .At(GetSharedQueryEventBudget())
        .Find("mov rcx, r*; mov rdx, [rsp+0x*]; mov r8, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasValueLookups() && !HasCategoryRuntimeBudgets())
        .At(GetSharedQueryEventBudget())
        .Find("mov rcx, r*; mov rdx, r*; mov r8, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasCategoryRuntimeBudgets())
        .At(GetSharedQueryEventBudget())
        .Find("lea rdx, [rsp+0x*]; mov rcx, r*; mov r8, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return NativeGetCategoryEventInstanceBudget;
}

int32 UFortAthenaLivingWorldManager::GetCategoryEventInstanceBudget(FFortAthenaLivingWorldCategory* Category, FCategoryRuntime* CategoryRuntime)
{
    static auto NativeGetCategoryEventInstanceBudget = GetNativeGetCategoryEventInstanceBudget();

    if (!HasBudgetResults())
        return NativeGetCategoryEventInstanceBudget(Category, CategoryRuntime);

    int32 EventInstanceBudget = INDEX_NONE;

    if (HasCategoryRuntimeBudgets())
    {
        ((int32* (*)(FCategoryRuntime*, int32*, FFortAthenaLivingWorldCategory*))NativeGetCategoryEventInstanceBudget)(CategoryRuntime, &EventInstanceBudget, Category);

        return EventInstanceBudget;
    }

    ((int32* (*)(int32*, FFortAthenaLivingWorldCategory*, FCategoryRuntime*))NativeGetCategoryEventInstanceBudget)(&EventInstanceBudget, Category, CategoryRuntime);

    return EventInstanceBudget;
}

int32 (*UFortAthenaLivingWorldManager::GetNativeGetEventActorBudget())(FFortAthenaLivingWorldEvent*, FEventRuntime*, int32)
{
    static auto NativeGetEventActorBudget = Anchor::Function<int32 (*)(FFortAthenaLivingWorldEvent*, FEventRuntime*, int32)>(TEXT("FFortAthenaLivingWorldEvent::GetEventActorBudget"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 11)
        .Target()
        .Has("cvttss2si eax, xmm0")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 11)
        .Target()
        .Has("cvttss2si eax, xmm0")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rdx, rdi; mov r8, *; mov r9d, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rdx, rdi; mov r8, *; mov r9d, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return NativeGetEventActorBudget;
}

int32 UFortAthenaLivingWorldManager::GetEventActorBudget(FFortAthenaLivingWorldEvent* Event, FEventRuntime* EventRuntime, int32 SafeZonePhase)
{
    static auto NativeGetEventActorBudget = GetNativeGetEventActorBudget();

    if (!HasBudgetResults())
        return NativeGetEventActorBudget(Event, EventRuntime, SafeZonePhase);

    int32 ActorBudget = INDEX_NONE;

    ((int32* (*)(int32*, FFortAthenaLivingWorldEvent*, FEventRuntime*, int32))NativeGetEventActorBudget)(&ActorBudget, Event, EventRuntime, SafeZonePhase);

    return ActorBudget < 0 ? 0x7FFFFFFF : ActorBudget;
}

int32 (*UFortAthenaLivingWorldManager::GetNativeGetEventInstanceBudget())(FFortAthenaLivingWorldEvent*, FEventRuntime*, int32)
{
    static auto NativeGetEventInstanceBudget = Anchor::Function<int32 (*)(FFortAthenaLivingWorldEvent*, FEventRuntime*, int32)>(TEXT("FFortAthenaLivingWorldEvent::GetEventInstanceBudget"))
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("call 0x*", 16)
        .Target()
        .Has("cvttss2si eax, xmm0")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 13)
        .Target()
        .Has("cvttss2si eax, xmm0")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 13)
        .Target()
        .Has("cvttss2si eax, xmm0")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rdx, rdi; mov r8, *; mov r9d, r*; call 0x*", 2)
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rdx, rdi; mov r8, *; mov r9d, [rsp+0x*]; call 0x*", 2)
        .Find("call 0x*")
        .Target()
        .Get();

    return NativeGetEventInstanceBudget;
}

int32 UFortAthenaLivingWorldManager::GetEventInstanceBudget(FFortAthenaLivingWorldEvent* Event, FEventRuntime* EventRuntime, int32 SafeZonePhase)
{
    static auto NativeGetEventInstanceBudget = GetNativeGetEventInstanceBudget();

    if (!HasBudgetResults())
        return NativeGetEventInstanceBudget(Event, EventRuntime, SafeZonePhase);

    int32 EventInstanceBudget = INDEX_NONE;

    ((int32* (*)(int32*, FFortAthenaLivingWorldEvent*, FEventRuntime*, int32))NativeGetEventInstanceBudget)(&EventInstanceBudget, Event, EventRuntime, SafeZonePhase);

    return EventInstanceBudget;
}

int32 UFortAthenaLivingWorldManager::GetEncounterEventRuntimesOffset()
{
    static auto EncounterEventRuntimes = Anchor::Offset(TEXT("UFortAthenaLivingWorldEncounterInstance::EventRuntimes"))
        .If(HasBudgetResults())
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("mov byte ptr [rdx+0x*], 0x0")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rdx+0x*]; cmovz rcx, rax")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .Find("lea rbx, [r8+0x*]")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 2)
        .Target()
        .Find("lea rbx, [r8+0x*]")
        .Or()
        .At((const void*)GetReleaseEventInstance())
        .If(HasPairLookups() || HasValueLookups())
        .Find("lea rcx, [rdx+0x*]")
        .Disp();

    return EncounterEventRuntimes;
}

UFortAthenaLivingWorldManager::FEventRuntime* (*UFortAthenaLivingWorldManager::GetNativeFindEventRuntime())(UFortAthenaLivingWorldManager*, const FFortAthenaLivingWorldEvent*, UFortAthenaLivingWorldEncounterInstance*)
{
    static auto FindEventRuntime = Anchor::Function<FEventRuntime* (*)(UFortAthenaLivingWorldManager*, const FFortAthenaLivingWorldEvent*, UFortAthenaLivingWorldEncounterInstance*)>(TEXT("UFortAthenaLivingWorldManager::FindEventRuntime"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; lea rdx, [rsp+0x*]; mov [rdx], rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; lea r*, [rsp+0x*]; mov [r*], rax; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return FindEventRuntime;
}

UFortAthenaLivingWorldManager::FEventRuntime* UFortAthenaLivingWorldManager::FindEventRuntime(const FFortAthenaLivingWorldEvent* Event, UFortAthenaLivingWorldEncounterInstance* EncounterInstance)
{
    static auto FindEventRuntime = GetNativeFindEventRuntime();

    if (HasPairLookups())
    {
        auto EventRuntimePair = ((uint8* (*)(void*, const FFortAthenaLivingWorldEvent**))FindEventRuntime)(EncounterInstance ? (void*)((uint8*)EncounterInstance + GetEncounterEventRuntimesOffset()) : (void*)&GetEventRuntimes(), &Event);

        return EventRuntimePair ? (FEventRuntime*)(EventRuntimePair + sizeof(void*)) : nullptr;
    }

    if (HasValueLookups() || HasBudgetResults())
        return ((FEventRuntime* (*)(void*, const FFortAthenaLivingWorldEvent**))FindEventRuntime)(EncounterInstance ? (void*)((uint8*)EncounterInstance + GetEncounterEventRuntimesOffset()) : (void*)&GetEventRuntimes(), &Event);

    return FindEventRuntime(this, Event, EncounterInstance);
}

UFortAthenaLivingWorldManager::FCategoryRuntime* (*UFortAthenaLivingWorldManager::GetNativeFindCategoryRuntime())(UFortAthenaLivingWorldManager*, const FFortAthenaLivingWorldCategory*)
{
    static auto FindCategoryRuntime = Anchor::Function<FCategoryRuntime* (*)(UFortAthenaLivingWorldManager*, const FFortAthenaLivingWorldCategory*)>(TEXT("UFortAthenaLivingWorldManager::FindCategoryRuntime"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 4)
        .Target()
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 4)
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; mov rdx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; mov [r*], rax; lea rdx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return FindCategoryRuntime;
}

UFortAthenaLivingWorldManager::FCategoryRuntime* UFortAthenaLivingWorldManager::FindCategoryRuntime(const FFortAthenaLivingWorldCategory* Category)
{
    static auto FindCategoryRuntime = GetNativeFindCategoryRuntime();
    static auto bFindByReference = Anchor::Exists()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; mov [r*], rax; lea rdx, [rsp+0x*]; call 0x*")
        .Get();

    if (HasPairLookups())
    {
        auto CategoryRuntimePair = ((uint8* (*)(void*, const void*))FindCategoryRuntime)(&GetCategoryRuntimes(), bFindByReference ? (const void*)&Category : (const void*)Category);

        return CategoryRuntimePair ? (FCategoryRuntime*)(CategoryRuntimePair + sizeof(void*)) : nullptr;
    }

    if (HasValueLookups())
        return ((FCategoryRuntime* (*)(void*, const FFortAthenaLivingWorldCategory**))FindCategoryRuntime)(&GetCategoryRuntimes(), &Category);

    if (HasBudgetResults())
        return ((FCategoryRuntime* (*)(void*, const FFortAthenaLivingWorldCategory*))FindCategoryRuntime)(&GetCategoryRuntimes(), Category);

    return FindCategoryRuntime(this, Category);
}

TMap<const FFortAthenaLivingWorldCategory*, UFortAthenaLivingWorldManager::FCategoryRuntime>& UFortAthenaLivingWorldManager::GetCategoryRuntimes()
{
    static auto CategoryRuntimes = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::CategoryRuntimes"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 4)
        .Target()
        .Find("lea r11, [rcx+0x*]")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 4)
        .Target()
        .Find("lea r11, [rcx+0x*]")
        .Or()
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; mov rdx, rax; mov r1*, rax; call 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; mov rdx, rax; call 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; mov [r*], rax; lea rdx, [rsp+0x*]; call 0x*")
        .Disp();

    return *(TMap<const FFortAthenaLivingWorldCategory*, FCategoryRuntime>*)((uint8*)this + CategoryRuntimes);
}

TMap<const FFortAthenaLivingWorldEvent*, UFortAthenaLivingWorldManager::FEventRuntime>& UFortAthenaLivingWorldManager::GetEventRuntimes()
{
    static auto EventRuntimes = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::EventRuntimes"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .Find("add rcx, 0x*")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 2)
        .Target()
        .Find("add rcx, 0x*")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 2)
        .Target()
        .Find("sub rcx, 0x*")
        .Or()
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; mov [rbp+0x*], rax; lea rdx, [rbp+0x*]; call 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; lea rdx, [rsp+0x*]; mov [rdx], rax; call 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea rcx, [r*+0x*]; lea r*, [rsp+0x*]; mov [r*], rax; mov rdx, r*; call 0x*")
        .Get();

    return *(TMap<const FFortAthenaLivingWorldEvent*, FEventRuntime>*)((uint8*)this + EventRuntimes);
}

TArray<UFortAthenaLivingWorldManager::FEventRequest>& UFortAthenaLivingWorldManager::GetPendingEventRequests()
{
    return *(TArray<FEventRequest>*)((uint8*)this + GetPendingEventRequestsOffset());
}

TArray<UFortAthenaLivingWorldManager::FPendingActorSpawnEventRequest>& UFortAthenaLivingWorldManager::GetPendingActorSpawnRequests()
{
    return *(TArray<FPendingActorSpawnEventRequest>*)((uint8*)this + GetPendingActorSpawnEventRequestsOffset());
}

int32 UFortAthenaLivingWorldManager::GetTotalActorCount()
{
    static auto Layout = FScriptSet::GetScriptLayout((int32)sizeof(void*) + FCategoryRuntime::GetTypeSize(), (int32)alignof(void*));

    auto& Elements = (FScriptSet&)GetCategoryRuntimes();
    int32 TotalActorCount = 0;

    for (int32 Index = 0; Index < Elements.GetMaxIndex(); Index++)
    {
        if (!Elements.IsValidIndex(Index))
            continue;

        auto Pair = Elements.GetData(Index, Layout);
        auto Category = *(FFortAthenaLivingWorldCategory**)Pair;

        if (Category && !Category->GetbExcludeFromGlobalAIBudget())
            TotalActorCount += ((FCategoryRuntime*)(Pair + sizeof(void*)))->GetCurrentSpawnedActorCount();
    }

    return TotalActorCount;
}

int32 UFortAthenaLivingWorldManager::GetNextEventGenerationTimeOffset()
{
    static auto NextEventGenerationTimeOffset = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::NextEventGenerationTime"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:RequestEventGeneration"))
        .Find("movss [rcx+0x*], xmm0")
        .Disp();

    return NextEventGenerationTimeOffset;
}

void UFortAthenaLivingWorldManager::TickEventRuntimes(float DeltaTime)
{
    static auto NextEventGenerationTimeOffset = GetNextEventGenerationTimeOffset();

    auto World = GetWorld();
    auto Config = GetConfig();

    if (!World || !Config || NextEventGenerationTimeOffset <= 0)
        return;

    auto& NextEventGenerationTime = *(float*)((uint8*)this + NextEventGenerationTimeOffset);

    if (NextEventGenerationTime < 0.0f)
        return;

    static bool bLoggedStart = false;

    if (Config::bLogLivingWorld && !bLoggedStart)
    {
        bLoggedStart = true;

        UE_LOG(LogVelora, Log, TEXT("LivingWorld started: %d categories, %d events, %d point providers, first generation at %.1f"), GetCategoryRuntimes().Num(), GetEventRuntimes().Num(), GetPointProviders().Num(), NextEventGenerationTime);
    }

    auto PlayerTracker = GetPlayerTracker();

    if (PlayerTracker)
        PlayerTracker->UpdateTimeSinceLastRefresh(DeltaTime);

    TickGridReadinessGate();
    ReleasePendingEventInstances();

    if (World->GetTimeSeconds() >= NextEventGenerationTime)
    {
        NextEventGenerationTime = World->GetTimeSeconds() + Config->GetMinimumEventGenerationInterval().GetValueAtLevel(0.0f);

        if (PlayerTracker && GetCachedGameState())
            PlayerTracker->RefreshTree(World, GetCachedGameState());

        RegisterStaticPointProviders();
        GenerateEventsFromRuntimes();
    }

    UpdateEncounterInstancesFromRuntimes();
    ProcessPendingEventRequests();
    ProcessEventRuntimeEQSSpawns();
    UpdateSpawnedActors();
    TickDestroyedActorDensities();

    static auto ActorUpdateHandler = StaticClass()->FindPropertyByName(FName(TEXT("ActorUpdateHandler")));
    static float NextStatusTime = 0.0f;

    if (Config::bLogLivingWorld && (World->GetTimeSeconds() >= NextStatusTime || NextStatusTime - World->GetTimeSeconds() > 30.0f))
    {
        auto Handler = ActorUpdateHandler ? ActorUpdateHandler->ContainerPtrToValuePtr<FActorUpdateHandler>(this) : nullptr;

        NextStatusTime = World->GetTimeSeconds() + 30.0f;

        UE_LOG(LogVelora, Log, TEXT("LivingWorld status: %d categories, %d events, %d point providers, %d tracked players, %d spawned actors, %d pending requests, %d pending spawns"), GetCategoryRuntimes().Num(), GetEventRuntimes().Num(), GetPointProviders().Num(), PlayerTracker ? PlayerTracker->GetTrackedPlayerPawns().Num() : 0, Handler ? Handler->ActorInfos.Num() : 0, GetPendingEventRequests().Num(), GetPendingActorSpawnRequests().Num());
    }
}

int32 UFortAthenaLivingWorldManager::GetDestroyedActorTagDensitiesOffset()
{
    static auto DestroyedActorTagDensities = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::DestroyedActorTagDensities"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [r15+0x*]; movss [rbp+0x*], xmm6; mov [rbp+0x*], eax; call 0x*")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [r15+0x*]; or dword ptr [rsp+0x*], 0xffffffff")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [r15+0x*]; mov ebx, [rbx]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("or dword ptr [rsp+0x*], 0xffffffff; lea rcx, [r15+0x*]")
        .Find("lea rcx, [r15+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jz 0x*; *; *; *; or dword ptr [rsp+0x*], 0xffffffff; call 0x*")
        .Find("lea rcx, [r1*+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jz 0x*; mov ebx, [rbx]; *; or dword ptr [*], 0xffffffff; *; call 0x*")
        .Find("lea rcx, [r1*+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jz 0x*; mov ebx, [rbx]; or dword ptr [rsp+0x*], 0xffffffff; *; *; call 0x*")
        .Find("lea rcx, [r1*+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jz 0x*; mov ecx, [rbx]; lea rdx, [rbp-0x*]; or dword ptr [rsp+0x*], 0xffffffff; mov [rbp-0x*], ecx; lea rcx, [r1*+0x*]")
        .Find("lea rcx, [r1*+0x*]")
        .Or()
        .At((const void*)GetOnSpawnedActorDestroy_Internal())
        .If(HasPairLookups())
        .Find("cvtsd2ss xmm7, xmm0; lea rcx, [r*+0x*]")
        .Find("lea rcx, [r*+0x*]")
        .Or()
        .At((const void*)GetOnSpawnedActorDestroy_Internal())
        .If(HasPairLookups())
        .Find("cvtsd2ss xmm7, xmm0; mov rcx, [rsp+0x*]; add rcx, 0x*")
        .Find("add rcx, 0x*")
        .Or()
        .At((const void*)GetOnSpawnedActorDestroy_Internal())
        .Find("cvtsd2ss xmm7, xmm0; mov rbx, [r*+0x*]; lea r*, [r*+0x*]")
        .Find("lea r*, [r*+0x*]")
        .Or()
        .At((const void*)GetOnSpawnedActorDestroy_Internal())
        .Find("cvtsd2ss xmm7, xmm0; mov rbx, [r*+0x*]; imul r*, r*, 0x*; lea rax, [r*+0x*]; mov [rsp+0x*], rax")
        .Find("lea rax, [r*+0x*]")
        .Or()
        .At((const void*)GetOnSpawnedActorDestroy_Internal())
        .Find("mov r*, [rbx-0x8]; lea rcx, [r*+0x*]; lea rdx, [rsp+0x*]; call 0x*; mov rax, [rsp+0x*]; mov [rax], r*")
        .Find("lea rcx, [r*+0x*]")
        .Get();

    return (int32)DestroyedActorTagDensities;
}

void UFortAthenaLivingWorldManager::TickDestroyedActorDensities()
{
    static auto DestroyedActorTagDensities = GetDestroyedActorTagDensitiesOffset();

    auto World = GetWorld();

    if (!World || DestroyedActorTagDensities <= 0)
        return;

    auto TagDensities = (uint8*)this + DestroyedActorTagDensities;
    const float Now = World->GetTimeSeconds();

    for (int32 Index = 0; Index < *(int32*)(TagDensities + 0x8); Index++)
    {
        auto AllocationFlags = *(uint32**)(TagDensities + 0x20) ? *(uint32**)(TagDensities + 0x20) : (uint32*)(TagDensities + 0x10);
        auto TagDensity = *(uint8**)TagDensities + Index * 0xC;

        if (Index >= *(int32*)(TagDensities + 0x28) || !(AllocationFlags[Index / 32] & (1u << (Index % 32))) || !(Now > *(float*)(TagDensity + 0x4)))
            continue;

        if (auto TagDensityGrid = GetTagDensityGrid(((const TGameValue<FGameplayTag>*)TagDensity)->Get()))
            TagDensityGrid->RemoveRegistration(*(int32*)(TagDensity + 0x8));

        if (*(int32*)(TagDensities + 0x34) > 0)
            *(int32*)(*(uint8**)TagDensities + *(int32*)(TagDensities + 0x30) * 0xC) = Index;

        *(int32*)TagDensity = INDEX_NONE;
        *(int32*)(TagDensity + 0x4) = *(int32*)(TagDensities + 0x34) > 0 ? *(int32*)(TagDensities + 0x30) : INDEX_NONE;
        *(int32*)(TagDensities + 0x30) = Index;
        (*(int32*)(TagDensities + 0x34))++;
        AllocationFlags[Index / 32] &= ~(1u << (Index % 32));
    }
}

void UFortAthenaLivingWorldManager::ProcessEventRuntimeEQSSpawns()
{
    for (int32 Index = PendingEventRuntimeEQSSpawns.Num() - 1; Index >= 0; Index--)
    {
        if (!PendingEventRuntimeEQSSpawns[Index].LivingWorldManager.Get())
            PendingEventRuntimeEQSSpawns.RemoveAt(Index);
    }

    for (int32 Index = 0; Index < PendingEventRuntimeEQSSpawns.Num(); Index++)
    {
        auto& EQSSpawn = PendingEventRuntimeEQSSpawns[Index];

        if (EQSSpawn.LivingWorldManager.Get() != this)
            continue;

        if (EQSSpawn.QueryID != INDEX_NONE && GetWorld()->GetTimeSeconds() < EQSSpawn.QueryStartTime + 5.0f)
            return;

        auto EQSHelper = GetEQSHelper();
        auto RootComponent = EQSHelper ? EQSHelper->GetRootComponent() : nullptr;
        auto EnvironmentQuery = (UEnvQuery*)EQSSpawn.EnvironmentQuery.Get();

        if (EQSSpawn.QueryID == INDEX_NONE && RootComponent && EnvironmentQuery)
        {
            RootComponent->K2_SetWorldLocationAndRotation(EQSSpawn.DefaultPosition, EQSSpawn.DefaultRotation, false, true);

            FEnvQueryRequest QueryRequest(EnvironmentQuery, EQSHelper);
            EQSSpawn.QueryStartTime = GetWorld()->GetTimeSeconds();
            EQSSpawn.QueryID = QueryRequest.Execute((EEnvQueryRunMode::Type)EQSSpawn.RunMode, FQueryFinishedSignature::CreateUObject(this, &UFortAthenaLivingWorldManager::OnEventRuntimeEQSFinished));

            if (EQSSpawn.QueryID != INDEX_NONE)
                return;
        }

        const FEventRuntimeEQSSpawn FailedEQSSpawn = EQSSpawn;
        PendingEventRuntimeEQSSpawns.RemoveAt(Index);

        FinishEventRuntimeEQSSpawn(FailedEQSSpawn, nullptr);
        return;
    }
}

void UFortAthenaLivingWorldManager::OnEventRuntimeEQSFinished(TSharedPtr<FEnvQueryResult> Result)
{
    if (!Result.IsValid())
        return;

    int32 Index = INDEX_NONE;

    for (int32 SpawnIndex = 0; SpawnIndex < PendingEventRuntimeEQSSpawns.Num(); SpawnIndex++)
    {
        if (PendingEventRuntimeEQSSpawns[SpawnIndex].LivingWorldManager.Get() == this && PendingEventRuntimeEQSSpawns[SpawnIndex].QueryID == Result->QueryID)
        {
            Index = SpawnIndex;
            break;
        }
    }

    if (Index == INDEX_NONE)
        return;

    const int32 ItemCount = Result->Items.Num();
    const int32 EventRequestID = PendingEventRuntimeEQSSpawns[Index].EventRequestID;

    if (Config::bLogLivingWorld)
        UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d: spawn around query returned %d points"), EventRequestID, ItemCount);
    TArray<int32> UsedItems;

    for (bool bFirst = true; Index < PendingEventRuntimeEQSSpawns.Num(); bFirst = false)
    {
        if (!bFirst && (PendingEventRuntimeEQSSpawns[Index].LivingWorldManager.Get() != this || PendingEventRuntimeEQSSpawns[Index].EventRequestID != EventRequestID || !PendingEventRuntimeEQSSpawns[Index].bSharePreviousActorEQSResult || PendingEventRuntimeEQSSpawns[Index].QueryID != INDEX_NONE))
            break;

        const FEventRuntimeEQSSpawn EQSSpawn = PendingEventRuntimeEQSSpawns[Index];
        PendingEventRuntimeEQSSpawns.RemoveAt(Index);

        if (ItemCount <= 0 || ItemCount <= UsedItems.Num())
        {
            FinishEventRuntimeEQSSpawn(EQSSpawn, nullptr);
            continue;
        }

        int32 Item = 0;

        if (EQSSpawn.RunMode != EEnvQueryRunMode::AllMatching)
        {
            while (UsedItems.Contains(Item))
                Item++;
        }
        else
        {
            const int32 FreeItemCount = ItemCount - UsedItems.Num();

            Item = FMath::Min(FMath::TruncToInt(FMath::FRand() * FreeItemCount), FreeItemCount - 1);

            for (int32 Candidate = 0; Candidate <= Item; Candidate++)
            {
                if (UsedItems.Contains(Candidate))
                    Item++;
            }
        }

        const FVector Location = Result->GetItemAsLocation(Item);

        UsedItems.Add(Item);
        FinishEventRuntimeEQSSpawn(EQSSpawn, &Location);
    }
}

void UFortAthenaLivingWorldManager::FinishEventRuntimeEQSSpawn(const FEventRuntimeEQSSpawn& EQSSpawn, const FVector* Location)
{
    FPendingActorSpawnEventRequest* PendingRequest = nullptr;
    FPendingActorSpawnEventRequest::FActorInfo* ActorInfo = nullptr;

    for (auto& PendingActorSpawnRequest : GetPendingActorSpawnRequests())
    {
        for (auto& PendingActorInfo : PendingActorSpawnRequest.ActorInfos)
        {
            if (PendingActorInfo.RequestID == EQSSpawn.RequestID)
            {
                PendingRequest = &PendingActorSpawnRequest;
                ActorInfo = &PendingActorInfo;
            }
        }
    }

    if (!Location || !ActorInfo)
    {
        OnActorSpawned(nullptr, EQSSpawn.RequestID);
        return;
    }

    ActorInfo->Location[0] = Location->X;
    ActorInfo->Location[1] = Location->Y;
    ActorInfo->Location[2] = Location->Z;

    if (auto ActorDensityGrid = GetActorDensityGrid())
        ActorInfo->PreRegistrationHandle = ActorDensityGrid->MovePreRegistration(ActorInfo->PreRegistrationHandle, *Location);

    if (EQSSpawn.bUpdateDefaultPosition)
    {
        PendingRequest->Location[0] = Location->X;
        PendingRequest->Location[1] = Location->Y;
        PendingRequest->Location[2] = Location->Z;

        for (auto& PendingEQSSpawn : PendingEventRuntimeEQSSpawns)
        {
            if (PendingEQSSpawn.LivingWorldManager.Get() == this && PendingEQSSpawn.EventRequestID == EQSSpawn.EventRequestID)
                PendingEQSSpawn.DefaultPosition = *Location;
        }
    }

    auto AISystem = Cast<UAthenaAISystem>(GetWorld()->GetAISystem());
    auto AISpawner = AISystem ? AISystem->GetAISpawner() : nullptr;
    AActor* SpawnedActor = nullptr;
    bool bCompleted = false;
    const int32 RequestID = RequestSpawnToAISpawnerSystem(AISpawner, *Location, EQSSpawn.DefaultRotation, EQSSpawn.SpawnerDataClass.Get(), EQSSpawn.ActorClass.Get(), EQSSpawn.EventData.Get(), SpawnedActor, bCompleted);

    ActorInfo->RequestID = RequestID;

    if (bCompleted)
        OnActorSpawned(SpawnedActor, RequestID);
}

void* (*UFortAthenaLivingWorldManager::GetConstructConditionContext())(void*, UObject*)
{
    static auto ConstructConditionContext = Anchor::Function<void* (*)(void*, UObject*)>(TEXT("FWorldConditionContextData::FWorldConditionContextData"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 8)
        .Target()
        .Has("test rax, rax; jz 0x*")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 8)
        .Target()
        .Has("test rax, rax; jz 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov qword ptr [r*+0x10], 0x0; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rdx, [0x*]; test rdx, rdx; jz 0x*; lea rcx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rdx, [0x*]; test rdx, rdx; jnz 0x*; lea r*, [r*+0x*]")
        .Find("jnz 0x*")
        .Target()
        .Is("lea rcx, [rsp+0x*]; call 0x*; jmp 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return ConstructConditionContext;
}

bool (*UFortAthenaLivingWorldManager::GetIsConditionTrue())(void*, int32, void*)
{
    static auto IsConditionTrue = Anchor::Function<bool (*)(void*, int32, void*)>(TEXT("FFortAthenaLivingWorldConditionContainer::IsTrue"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 9)
        .Target()
        .Has("lea r*, [r*+0x*]; call 0x*; jmp 0x*")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 9)
        .Target()
        .Has("lea r*, [r*+0x*]; call 0x*; jmp 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov edx, [rbx+0x3c]")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov edx, [r*+0x*]; lea r8, [rsp+0x*]; mov r12, rcx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return IsConditionTrue;
}

void UFortAthenaLivingWorldManager::UpdateEncounterInstancesFromRuntimes()
{
    static auto ConstructConditionContext = GetConstructConditionContext();
    static auto IsConditionTrue = GetIsConditionTrue();
    static auto GlobalConditionContainer = StaticClass()->FindPropertyByName(FName(TEXT("GlobalConditionContainer")));
    static auto CurrentStageMaxActorCount = UFortAthenaLivingWorldEncounterInstance::StaticClass()->FindPropertyByName(FName(TEXT("CurrentStageMaxActorCount"))) ? UFortAthenaLivingWorldEncounterInstance::StaticClass()->FindPropertyByName(FName(TEXT("CurrentStageMaxActorCount"))) : UFortAthenaLivingWorldEncounterInstance::StaticClass()->FindPropertyByName(FName(TEXT("CurrentStageActorMaxCount")));
    static auto MaxSpawnCountPerEventGeneration = FFortAthenaLivingWorldEncounterStage::StaticStruct()->FindPropertyByName(FName(TEXT("MaxSpawnCountPerEventGeneration")));
    static auto MaximumSpawnedNumberOfAI = FFortAthenaLivingWorldEncounterStage::StaticStruct()->FindPropertyByName(FName(TEXT("MaximumSpawnedNumberOfAI")));

    auto World = GetWorld();

    if (!World || !CurrentStageMaxActorCount)
        return;

    const float Now = World->GetTimeSeconds();

    for (auto EncounterInstance : GetRunningEncounterInstances())
    {
        if (!EncounterInstance || EncounterInstance->GetbIsPaused())
            continue;

        auto IntervalBetweenEventGeneration = EncounterInstance->GetIntervalBetweenEventGeneration();

        if (!IntervalBetweenEventGeneration)
            continue;

        auto& LastGenerationTime = EncounterInstance->GetLastGenerationTime();

        if ((LastGenerationTime == 0.0f && !EncounterInstance->GetRegisteredPointProviders().Num()) || !(Now > LastGenerationTime + IntervalBetweenEventGeneration->GetValueAtLevel(0.0f)))
            continue;

        LastGenerationTime = Now;

        auto Category = EncounterInstance->GetCategory();
        auto CategoryRuntime = Category ? FindCategoryRuntime(Category) : nullptr;

        if (!CategoryRuntime)
            continue;

        struct
        {
            void* Schema;
            TArray<uint8> Views;
        } ConditionContext{};

        ConstructConditionContext(&ConditionContext, GetConditionSchema());

        if (!IsConditionTrue(GlobalConditionContainer->ContainerPtrToValuePtr<void>(this), CategoryRuntime->GetConditionHandle(), &ConditionContext))
            continue;

        auto& Stages = *EncounterInstance->GetStages();
        const int32 CurrentStageIndex = EncounterInstance->GetCurrentStageIndex();

        if (CurrentStageIndex < 0 || CurrentStageIndex >= Stages.Num())
            continue;

        auto& Stage = Stages[CurrentStageIndex];
        int32 TotalActorCount = 0;
        int32 GameSpawnedActorCount = 0;

        for (auto& EventRuntime : *(TMap<const FFortAthenaLivingWorldEvent*, FEventRuntime>*)((uint8*)EncounterInstance + GetEncounterEventRuntimesOffset()))
        {
            TotalActorCount += EventRuntime.Value.CurrentSpawnedActorCount;
            GameSpawnedActorCount += EventRuntime.Value.GameSpawnedActorCount;
        }

        auto CurrentStageActorCounts = CurrentStageMaxActorCount->ContainerPtrToValuePtr<int32>(EncounterInstance);
        int32 ActorBudget = HasBudgetResults() && CurrentStageActorCounts[0] < 0 ? 0x7FFFFFFF : FMath::Max(0, CurrentStageActorCounts[0] - TotalActorCount);

        if (MaximumSpawnedNumberOfAI && CurrentStageActorCounts[1] >= 0)
            ActorBudget = FMath::Min(ActorBudget, FMath::Max(0, CurrentStageActorCounts[1] - (GameSpawnedActorCount - CurrentStageActorCounts[2])));

        ActorBudget = FMath::Min(ActorBudget, GetCategoryActorBudget(Category, CategoryRuntime));

        const int32 MaxSpawnCount = MaxSpawnCountPerEventGeneration ? (int32)MaxSpawnCountPerEventGeneration->ContainerPtrToValuePtr<FScalableFloat>(&Stage)->GetValueAtLevel(0.0f) : 0;

        if (MaxSpawnCount > 0 && ActorBudget > MaxSpawnCount)
            ActorBudget = MaxSpawnCount;
        else if (ActorBudget <= 0)
            continue;

        TArray<FFortAthenaLivingWorldEvent*> Events;

        if (Stage.GetbUseDataRegistry())
        {
            Stage.GetRegistryEvents(Events);
        }
        else if (auto EventTable = Stage.GetEventTable().LoadSynchronous())
        {
            for (auto& EventPair : EventTable->RowMap)
                Events.Add((FFortAthenaLivingWorldEvent*)EventPair.Value);
        }

        if (Events.Num() == 0)
            continue;

        GenerateEventRequests(EncounterInstance, Category, Events, ActorBudget, GetCategoryEventInstanceBudget(Category, CategoryRuntime), &ConditionContext);
    }
}

void (*UFortAthenaLivingWorldManager::GetDestroyActor())(UFortAthenaLivingWorldManager*, AActor*)
{
    static auto DestroyActor = Anchor::Function<void (*)(UFortAthenaLivingWorldManager*, AActor*)>(TEXT("UFortAthenaLivingWorldManager::DestroyActor"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 3)
        .Target()
        .Or()
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 3)
        .Target()
        .Or()
        .At(GetSharedDestroyEncounterSpawnedActors())
        .Find("call 0x*; mov rcx, r*; mov rdx, r*; mov r8b, 0x1; call 0x*")
        .Target()
        .Get();

    return DestroyActor;
}

void (*UFortAthenaLivingWorldManager::GetOnSpawnedActorDestroy_Internal())(UFortAthenaLivingWorldManager*, AActor*, bool)
{
    static auto OnSpawnedActorDestroy_Internal = Anchor::Function<void (*)(UFortAthenaLivingWorldManager*, AActor*, bool)>(TEXT("UFortAthenaLivingWorldManager::OnSpawnedActorDestroy_Internal"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasPairLookups())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasValueLookups())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("xor r8d, r8d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return OnSpawnedActorDestroy_Internal;
}

void UFortAthenaLivingWorldManager::FActorUpdateHandler::BuildWorldConditionContextData(FConditionContextData& OutContextData, AActor* Actor)
{
    static auto ConditionSchema = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldDespawnConditionSchema"));
    static auto ContextDataDescs = (UArrayProperty*)((UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/WorldConditions.WorldConditionSchema")))->FindPropertyByName(FName(TEXT("ContextDataDescs")));
    static auto ContextDataDesc = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/WorldConditions.WorldConditionContextDataDesc"));
    static auto Struct = ContextDataDesc->FindPropertyByName(FName(TEXT("Struct")));
    static auto Type = ContextDataDesc->FindPropertyByName(FName(TEXT("Type")));
    static auto ContextDataDescSize = ContextDataDescs->GetInner()->GetSize();

    OutContextData.Schema = ConditionSchema->GetDefaultObject();

    auto& Descs = *ContextDataDescs->ContainerPtrToValuePtr<TArray<uint8>>(OutContextData.Schema);

    for (int32 Index = 0; Index < Descs.Num(); Index++)
    {
        auto Desc = Descs.GetData() + Index * ContextDataDescSize;
        const bool bIsContextActor = Actor->IsA(*Struct->ContainerPtrToValuePtr<UClass*>(Desc));

        OutContextData.Views.Add({ bIsContextActor ? Actor->GetClass() : nullptr, bIsContextActor ? Actor : nullptr, *Type->ContainerPtrToValuePtr<uint8>(Desc) });
    }
}

bool UFortAthenaLivingWorldManager::FActorUpdateHandler::IsDespawnStateTrue(FDespawnState& DespawnState, FConditionContextData& ContextData)
{
    static auto IsConditionTrue = GetIsConditionTrue();

    struct
    {
        void* Owner;
        FDespawnState* Conditions;
        int32 ConditionCount;
    } ConditionContainer{ nullptr, &DespawnState, 1 };

    return IsConditionTrue(&ConditionContainer, 0, &ContextData);
}

bool UFortAthenaLivingWorldManager::FActorUpdateHandler::ConfirmDespawnStatus(FActorInfo& ActorInfo, AActor* Actor, float Now, FFortAthenaLivingWorldDespawnCondition*& OutDespawnCondition)
{
    if (ActorInfo.Event && ActorInfo.DespawnCandidateTimestamp > 0.0f && Now >= ActorInfo.DespawnCandidateTimestamp)
    {
        if (LivingWorldManager->IsActorCandidateForDespawn(Actor, ActorInfo.Event->GetDespawnCondition()))
            return true;

        ActorInfo.DespawnCandidateTimestamp = -1.0f;
    }

    if (ActorInfo.DespawnStates.Num() <= 0)
        return false;

    FConditionContextData ContextData{};
    BuildWorldConditionContextData(ContextData, Actor);

    for (auto& DespawnState : ActorInfo.DespawnStates)
    {
        if (!(DespawnState.CandidateTimestamp > 0.0f) || Now < DespawnState.CandidateTimestamp)
            continue;

        if (IsDespawnStateTrue(DespawnState, ContextData))
        {
            OutDespawnCondition = DespawnState.Condition;
            return true;
        }

        DespawnState.CandidateTimestamp = -1.0f;
    }

    return false;
}

void UFortAthenaLivingWorldManager::UpdateSpawnedActors()
{
    static auto DestroyActor = GetDestroyActor();
    static auto OnSpawnedActorDestroy_Internal = GetOnSpawnedActorDestroy_Internal();
    static auto ActorUpdateHandler = StaticClass()->FindPropertyByName(FName(TEXT("ActorUpdateHandler")));
    static auto bIsDying = (UBoolProperty*)AFortPawn::StaticClass()->FindPropertyByName(FName(TEXT("bIsDying")));
    static auto bHasForceKillWithTags = AFortPawn::StaticClass()->FindFunctionByName(FName(TEXT("ForceKillWithTags"))) != nullptr;

    auto World = GetWorld();

    if (!World || !ActorUpdateHandler)
        return;

    auto Handler = ActorUpdateHandler->ContainerPtrToValuePtr<FActorUpdateHandler>(this);
    auto& ActorInfos = Handler->ActorInfos;
    auto& UpdateState = Handler->GetUpdateState();
    auto& DespawnCandidates = UpdateState.DespawnCandidates;
    auto& LastUpdateIndex = UpdateState.LastUpdateIndex;
    const float Now = World->GetTimeSeconds();
    const int32 UpdateCount = FMath::Min(ActorInfos.Num(), UpdateState.MaxUpdateCount);

    for (int32 UpdateIndex = 0; UpdateIndex < UpdateCount; UpdateIndex++)
    {
        const int32 ActorInfoNum = ActorInfos.GetMaxIndex();

        if (ActorInfoNum <= 0 || ActorInfos.Num() <= 0)
            break;

        int32 Index = LastUpdateIndex;

        for (int32 Step = 0; Step < ActorInfoNum; Step++)
        {
            Index = Index + 1 < ActorInfoNum ? Index + 1 : 0;

            if (Index >= 0 && Index < ActorInfoNum && ActorInfos.IsAllocated(Index))
                break;
        }

        if (Index < 0 || Index >= ActorInfoNum || !ActorInfos.IsAllocated(Index))
            break;

        LastUpdateIndex = Index;

        auto& ActorInfo = ActorInfos[Index];
        auto Actor = (AActor*)ActorInfo.Actor.Get();
        auto Event = ActorInfo.Event;
        auto& DespawnCandidateTimestamp = ActorInfo.DespawnCandidateTimestamp;

        if (!Actor)
            continue;

        if (auto ActorDensityGrid = GetActorDensityGrid())
            ActorDensityGrid->UpdateActor(Actor);

        for (int32 TagIndex = 0; TagIndex < ActorInfo.DensityTags.Num(); TagIndex++)
        {
            if (auto TagDensityGrid = GetTagDensityGrid(((const TGameValue<FGameplayTag>*)&ActorInfo.DensityTags[TagIndex])->Get()))
                TagDensityGrid->UpdateActor(Actor);
        }

        if (ActorInfo.bIsPawn && bIsDying && Cast<AFortPawn>(Actor) && bIsDying->GetPropertyValue_InContainer(Actor))
            continue;

        bool bIsDespawnCandidate = false;
        bool bWasDespawnCandidate = false;

        if (Event)
        {
            if (IsActorCandidateForDespawn(Actor, Event->GetDespawnCondition()))
            {
                if (DespawnCandidateTimestamp < 0.0f)
                    DespawnCandidateTimestamp = Now + Event->GetDespawnCondition()->GetTimeAsCandidateBeforeDespawn();

                bIsDespawnCandidate = Now >= DespawnCandidateTimestamp;
            }
            else
            {
                bWasDespawnCandidate = DespawnCandidateTimestamp > 0.0f;
                DespawnCandidateTimestamp = -1.0f;
            }
        }

        if (ActorInfo.DespawnStates.Num() > 0)
        {
            FActorUpdateHandler::FConditionContextData ContextData{};
            FActorUpdateHandler::BuildWorldConditionContextData(ContextData, Actor);

            for (auto& DespawnState : ActorInfo.DespawnStates)
            {
                if (!FActorUpdateHandler::IsDespawnStateTrue(DespawnState, ContextData))
                {
                    if (DespawnCandidateTimestamp > 0.0f)
                        bWasDespawnCandidate = true;

                    DespawnState.CandidateTimestamp = -1.0f;
                    continue;
                }

                if (DespawnState.CandidateTimestamp < 0.0f)
                {
                    const float TimeAsCandidate = DespawnState.Condition->GetTimeAsCandidateBeforeDespawn();
                    const float Deviation = DespawnState.Condition->GetTimeAsCandidateBeforeDespawnDeviation();

                    DespawnState.CandidateTimestamp = FMath::Max(FMath::FRandRange(TimeAsCandidate - Deviation, TimeAsCandidate + Deviation), 0.0f) + Now;
                }

                if (Now >= DespawnState.CandidateTimestamp)
                    bIsDespawnCandidate = true;
            }
        }

        if (bIsDespawnCandidate)
        {
            DespawnCandidates.AddUnique(Index);
        }
        else if (bWasDespawnCandidate)
        {
            while (DespawnCandidates.RemoveSingle(Index) > 0)
            {
            }
        }
    }

    const int32 DespawnCount = FMath::Min(DespawnCandidates.Num(), UpdateState.MaxDespawnCount);

    for (int32 DespawnIndex = 0; DespawnIndex < DespawnCount && DespawnCandidates.Num() > 0; DespawnIndex++)
    {
        const int32 Index = DespawnCandidates[0];

        DespawnCandidates.RemoveAt(0);

        if (Index < 0 || Index >= ActorInfos.GetMaxIndex() || !ActorInfos.IsAllocated(Index))
            continue;

        auto& ActorInfo = ActorInfos[Index];
        auto Actor = (AActor*)ActorInfo.Actor.Get();
        FFortAthenaLivingWorldDespawnCondition* DespawnCondition = nullptr;

        if (!Actor || !Handler->ConfirmDespawnStatus(ActorInfo, Actor, Now, DespawnCondition))
            continue;

        if (Config::bLogLivingWorld)
            UE_LOG(LogVelora, Log, TEXT("LivingWorld despawn %s"), *Actor->GetName());

        auto Pawn = Cast<AFortPawn>(Actor);

        if (Pawn && bHasForceKillWithTags && DespawnCondition && DespawnCondition->GetbUseCustomDeathTag())
        {
            const FGameplayTagContainer DeathTags = DespawnCondition->GetDeathTagContainer();

            Pawn->ForceKillWithTags(DeathTags, nullptr, nullptr);
            continue;
        }

        DestroyActor(this, Actor);
        OnSpawnedActorDestroy_Internal(this, Actor, false);
    }
}

bool (*UFortAthenaLivingWorldManager::GetIsEventInstanceAllocated())(void*, int32)
{
    static auto IsAllocated = Anchor::Function<bool (*)(void*, int32)>(TEXT("TSparseArray<UFortAthenaLivingWorldManager::FEventInstance>::IsValidIndex"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 5)
        .Target()
        .Find("mov edx, r15d; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("mov edx, r15d; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Get();

    return IsAllocated;
}

void (*UFortAthenaLivingWorldManager::GetReleaseEventInstance())(UFortAthenaLivingWorldManager*, void*)
{
    static auto ReleaseEventInstance = Anchor::Function<void (*)(UFortAthenaLivingWorldManager*, void*)>(TEXT("UFortAthenaLivingWorldManager::ReleaseEventInstance"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 5)
        .Target()
        .Find("mov rcx, rbp; mov byte ptr [rdx+0x*], 0x0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("mov byte ptr [rdx+0x*], 0x0")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetReleaseEncounterEventInstances())
        .Find("mov byte ptr [rdx+0x*], 0x0")
        .Find("call 0x*")
        .Target()
        .Get();

    return ReleaseEventInstance;
}

void (*UFortAthenaLivingWorldManager::GetRemoveEventInstance())(void*, int32)
{
    static auto RemoveEventInstance = Anchor::Function<void (*)(void*, int32)>(TEXT("UFortAthenaLivingWorldManager::FEventInstanceContainer::RemoveEventInstance"))
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("mov byte ptr [rdx+0x*], 0x0")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 5)
        .Target()
        .Find("mov edx, r15d; mov rcx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("mov rcx, r12; mov edx, r15d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("mov edx, r15d; mov rcx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetReleaseEncounterEventInstances())
        .Find("mov byte ptr [rdx+0x*], 0x0")
        .Find("call 0x*", 2)
        .Target()
        .Get();

    return RemoveEventInstance;
}

int32 UFortAthenaLivingWorldManager::GetPendingReleasesOffset()
{
    static auto PendingReleasesOffset = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FEventInstanceContainer::PendingReleases"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 5)
        .Target()
        .Find("lea rdi, [rcx+0x*]")
        .Or()
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("lea rdi, [rcx+0x*]")
        .Or()
        .At(GetReleaseEncounterEventInstances())
        .Find("lea r*, [rcx+0x*]; lea r*, [rcx+0x*]")
        .Find("lea r*, [rcx+0x*]")
        .Disp();

    return PendingReleasesOffset;
}

int32 UFortAthenaLivingWorldManager::GetEventInstanceContainerOffset()
{
    static auto EventInstanceContainer = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::EventInstanceContainer"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 5)
        .Target()
        .Find("lea r12, [rcx+0x*]")
        .Or()
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("lea r12, [rcx+0x*]")
        .Or()
        .At(GetReleaseEncounterEventInstances())
        .Find("lea r*, [rcx+0x*]; lea r*, [rcx+0x*]")
        .Disp();

    return EventInstanceContainer;
}

int32 UFortAthenaLivingWorldManager::GetEventInstanceSize()
{
    static auto EventInstanceSize = Anchor::Offset(TEXT("sizeof(UFortAthenaLivingWorldManager::FEventInstance)"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 5)
        .Target()
        .Find("imul rdx, r15, 0x*")
        .Or()
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("imul rdx, r15, 0x*")
        .Or()
        .At(GetReleaseEncounterEventInstances())
        .Find("imul rax, r*, 0x*")
        .Imm();

    return EventInstanceSize;
}

int32 UFortAthenaLivingWorldManager::GetbPendingReleaseOffset()
{
    static auto bPendingRelease = Anchor::Offset(TEXT("UFortAthenaLivingWorldManager::FEventInstance::bPendingRelease"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:EndEncounter"))
        .Find("test rbx, rbx; jz 0x*; mov rdx, rbx; mov rcx, rdi; call 0x*; mov rdx, [rbx+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 5)
        .Target()
        .Find("mov byte ptr [rdx+0x*], 0x0")
        .Or()
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("mov byte ptr [rdx+0x*], 0x0")
        .Or()
        .At(GetReleaseEncounterEventInstances())
        .Find("mov byte ptr [rdx+0x*], 0x0")
        .Disp();

    return bPendingRelease;
}

void UFortAthenaLivingWorldManager::ReleasePendingEventInstances()
{
    static auto IsAllocated = GetIsEventInstanceAllocated();
    static auto ReleaseEventInstance = GetReleaseEventInstance();
    static auto RemoveEventInstance = GetRemoveEventInstance();
    static auto PendingReleasesOffset = GetPendingReleasesOffset();
    static auto EventInstanceContainer = GetEventInstanceContainerOffset();
    static auto EventInstanceSize = GetEventInstanceSize();
    static auto bPendingRelease = GetbPendingReleaseOffset();

    struct FPendingRelease
    {
        int32 InstanceIndex;
        float ReleaseTime;
    };

    auto World = GetWorld();

    if (!World)
        return;

    auto& PendingReleases = *(TArray<FPendingRelease>*)((uint8*)this + PendingReleasesOffset);
    auto EventInstances = (uint8*)this + EventInstanceContainer;
    const float Now = World->GetTimeSeconds();

    for (int32 Index = PendingReleases.Num() - 1; Index >= 0; Index--)
    {
        if (!(Now > PendingReleases[Index].ReleaseTime))
            continue;

        const int32 InstanceIndex = PendingReleases[Index].InstanceIndex;

        auto& Instances = *(TSparseArray<uint8>*)EventInstances;
        const bool bAllocated = HasPairLookups() || HasValueLookups() ? InstanceIndex >= 0 && InstanceIndex < Instances.GetMaxIndex() && Instances.IsAllocated(InstanceIndex) : IsAllocated(EventInstances, InstanceIndex);

        if (bAllocated)
        {
            auto EventInstance = *(uint8**)EventInstances + InstanceIndex * EventInstanceSize;

            EventInstance[bPendingRelease] = 0;

            ReleaseEventInstance(this, EventInstance);
            RemoveEventInstance(EventInstances, InstanceIndex);
        }

        PendingReleases[Index] = PendingReleases[PendingReleases.Num() - 1];
        PendingReleases.RemoveAt(PendingReleases.Num() - 1);
    }
}

void UFortAthenaLivingWorldManager::GenerateEventsFromRuntimes()
{
    static auto ConstructConditionContext = GetConstructConditionContext();

    auto Config = GetConfig();

    if (!Config)
        return;

    const int32 MaxActorCount = (int32)Config->GetMaxActorCount().GetValueAtLevel(0.0f);

    if ((MaxActorCount >= 0 || !HasBudgetResults()) && MaxActorCount - GetTotalActorCount() <= 0)
        return;

    static auto Layout = FScriptSet::GetScriptLayout((int32)sizeof(void*) + FCategoryRuntime::GetTypeSize(), (int32)alignof(void*));

    auto& Elements = (FScriptSet&)GetCategoryRuntimes();
    TArray<FFortAthenaLivingWorldCategory*> Categories;

    for (int32 Index = 0; Index < Elements.GetMaxIndex(); Index++)
    {
        if (Elements.IsValidIndex(Index))
            Categories.Add(*(FFortAthenaLivingWorldCategory**)Elements.GetData(Index, Layout));
    }

    Sort(Categories.GetData(), Categories.Num(), [](FFortAthenaLivingWorldCategory& A, FFortAthenaLivingWorldCategory& B) { return A.GetPriority() > B.GetPriority(); });

    struct
    {
        void* Schema;
        TArray<uint8> Views;
    } ConditionContext{};

    ConstructConditionContext(&ConditionContext, GetConditionSchema());

    for (auto Category : Categories)
        ProcessCategory(Category, &ConditionContext);
}

void UFortAthenaLivingWorldManager::ProcessCategory(FFortAthenaLivingWorldCategory* Category, void* ConditionContext)
{
    static auto IsConditionTrue = GetIsConditionTrue();
    static auto GlobalConditionContainer = StaticClass()->FindPropertyByName(FName(TEXT("GlobalConditionContainer")));

    if (!Category || !GetConfig())
        return;

    auto CategoryRuntime = FindCategoryRuntime(Category);

    if (!CategoryRuntime || CategoryRuntime->Events.Num() == 0)
        return;

    if (!IsConditionTrue(GlobalConditionContainer->ContainerPtrToValuePtr<void>(this), CategoryRuntime->GetConditionHandle(), ConditionContext))
        return;

    const int32 ActorBudget = GetCategoryActorBudget(Category, CategoryRuntime);
    const int32 EventInstanceBudget = GetCategoryEventInstanceBudget(Category, CategoryRuntime);

    GenerateEventRequests(nullptr, Category, CategoryRuntime->Events, ActorBudget, EventInstanceBudget, ConditionContext);
}

bool (*UFortAthenaLivingWorldManager::GetShouldSkipPhaseValidation())(UFortAthenaLivingWorldManager*)
{
    static auto ShouldSkipPhaseValidation = Anchor::Optional<bool (*)(UFortAthenaLivingWorldManager*)>(TEXT("UFortAthenaLivingWorldManager::ShouldSkipPhaseValidation"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 6)
        .Target()
        .Is("sub rsp, 0x28; mov rcx, [rcx+0x*]; call 0x*; mov rcx, rax; xor eax, eax; test rcx, rcx; jz 0x*; call 0x*")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 6)
        .Target()
        .Is("sub rsp, 0x28; mov rcx, [rcx+0x*]; call 0x*; mov rcx, rax; xor eax, eax; test rcx, rcx; jz 0x*; call 0x*")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rcx, r*; call 0x*; mov [rsp+0x*], al")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rcx, r*; call 0x*; mov *, eax; mov rax, [r*+0x*]; cvtsd2ss xmm*, qword ptr [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Get();

    return ShouldSkipPhaseValidation;
}

bool (*UFortAthenaLivingWorldManager::GetNativeIsEventActive())(FFortAthenaLivingWorldEvent*, UFortAthenaLivingWorldManager*, FGameplayTagContainer*)
{
    static auto IsEventActive = Anchor::Function<bool (*)(FFortAthenaLivingWorldEvent*, UFortAthenaLivingWorldManager*, FGameplayTagContainer*)>(TEXT("FFortAthenaLivingWorldEvent::IsActive"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 7)
        .Target()
        .Find("call 0x*")
        .Target()
        .Has("test *, *; jz 0x*; mov *, 0x1")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 7)
        .Target()
        .Find("call 0x*")
        .Target()
        .Has("test *, *; jz 0x*; mov *, 0x1")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("lea r8, [r*+0x*]; mov rcx, r*; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return IsEventActive;
}

void UFortAthenaLivingWorldManager::ComputeActiveEvents(const TArray<FFortAthenaLivingWorldEvent*>& Events, UFortAthenaLivingWorldEncounterInstance* EncounterInstance, void* ConditionContext, TArray<FFortAthenaLivingWorldEvent*>& OutActiveEvents, float& OutTotalWeight)
{
    static auto ShouldSkipPhaseValidation = GetShouldSkipPhaseValidation();
    static auto IsEventActive = GetNativeIsEventActive();
    static auto IsConditionTrue = GetIsConditionTrue();
    static auto NextEventGenerationTimeOffset = GetNextEventGenerationTimeOffset();
    static auto GlobalConditionContainer = StaticClass()->FindPropertyByName(FName(TEXT("GlobalConditionContainer")));
    static auto EncounterConditionContainer = UFortAthenaLivingWorldEncounterInstance::StaticClass()->FindPropertyByName(FName(TEXT("ConditionContainer")));
    static auto ActivationMinDelay = FFortAthenaLivingWorldEvent::StaticStruct()->FindPropertyByName(FName(TEXT("ActivationMinDelay")));
    static auto ActivationMaxDelay = FFortAthenaLivingWorldEvent::StaticStruct()->FindPropertyByName(FName(TEXT("ActivationMaxDelay")));
    static auto DeactivationMinDelay = FFortAthenaLivingWorldEvent::StaticStruct()->FindPropertyByName(FName(TEXT("DeactivationMinDelay")));
    static auto DeactivationMaxDelay = FFortAthenaLivingWorldEvent::StaticStruct()->FindPropertyByName(FName(TEXT("DeactivationMaxDelay")));
    static auto ActivationSafezoneIndex = FFortAthenaLivingWorldEvent::StaticStruct()->FindPropertyByName(FName(TEXT("ActivationSafezoneIndex")));

    auto GameState = GetCachedGameState();
    auto SafeZoneIndicator = GameState ? GameState->GetSafeZoneIndicator() : nullptr;
    const float Now = GetWorld()->GetTimeSeconds();
    const bool bSkipPhaseValidation = ShouldSkipPhaseValidation && ShouldSkipPhaseValidation(this);
    const uint8 GamePhaseStep = GameState ? (uint8)GameState->GetGamePhaseStep() : 0;
    const int32 SafeZonePhase = SafeZoneIndicator ? SafeZoneIndicator->GetCurrentPhase() : 0;

    for (auto Event : Events)
    {
        if (!Event || !IsEventActive(Event, this, (FGameplayTagContainer*)((uint8*)this + NextEventGenerationTimeOffset + 0x8)))
            continue;

        if (!bSkipPhaseValidation && (GamePhaseStep < (uint8)Event->GetActivationGamePhaseStep() || SafeZonePhase < *ActivationSafezoneIndex->ContainerPtrToValuePtr<int32>(Event)))
            continue;

        auto EventRuntime = FindEventRuntime(Event, EncounterInstance);

        if (!EventRuntime || EventRuntime->DeactivationReason != 0)
            continue;

        if (!IsConditionTrue(EncounterInstance && EncounterConditionContainer ? EncounterConditionContainer->ContainerPtrToValuePtr<void>(EncounterInstance) : GlobalConditionContainer->ContainerPtrToValuePtr<void>(this), EventRuntime->ConditionHandle, ConditionContext))
            continue;

        if (EventRuntime->ActivationTime == -1.0f)
        {
            const float MinDelay = *ActivationMinDelay->ContainerPtrToValuePtr<float>(Event);
            const float MaxDelay = *ActivationMaxDelay->ContainerPtrToValuePtr<float>(Event);

            EventRuntime->ActivationTime = Now + MinDelay + FMath::FRand() * (MaxDelay - MinDelay);
        }

        if (Now < EventRuntime->ActivationTime)
            continue;

        if (EventRuntime->DeactivationTime == -1.0f)
        {
            const float MinDelay = *DeactivationMinDelay->ContainerPtrToValuePtr<float>(Event);
            const float MaxDelay = *DeactivationMaxDelay->ContainerPtrToValuePtr<float>(Event);

            EventRuntime->DeactivationTime = MinDelay >= 0.0f ? Now + MinDelay + FMath::FRand() * (MaxDelay - MinDelay) : FLT_MAX;
        }

        if (Now > EventRuntime->DeactivationTime)
            continue;

        if (GetEventInstanceBudget(Event, EventRuntime, SafeZonePhase) == 0)
            continue;

        OutActiveEvents.Add(Event);
        OutTotalWeight += Event->GetWeight();
    }
}

int32 UFortAthenaLivingWorldManager::GetEnablePointProviderSlot()
{
    static auto EnablePointProviderSlot = Anchor::Slot(TEXT("IFortAthenaLivingWorldPointProviderInterface::EnablePointProvider"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:EnablePointProvider"))
        .Find("jmp [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:RequestEnablePointProvider"))
        .Find("call [rax+0x*]")
        .Get();

    return EnablePointProviderSlot;
}

bool UFortAthenaLivingWorldManager::IsActivePointProvider(const FScriptInterface& PointProvider, const FGameplayTagQuery& TagQuery, const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter)
{
    static auto EnablePointProviderSlot = GetEnablePointProviderSlot();

    auto PointProviderInterface = (IFortAthenaLivingWorldPointProviderInterface*)PointProvider.GetInterface();

    if (!PointProvider.GetObject() || !PointProviderInterface || EnablePointProviderSlot <= 0)
        return false;

    if (!TagQuery.IsEmpty())
    {
        FGameplayTagContainer FiltersTags;

        PointProviderInterface->GetFiltersTags(FiltersTags);

        if (!TagQuery.Matches(FiltersTags))
            return false;
    }

    return (*(bool (***)(IFortAthenaLivingWorldPointProviderInterface*, const FFortAthenaLivingWorldPointProviderFilterRules*, void*))PointProviderInterface)[(EnablePointProviderSlot - sizeof(void*)) / sizeof(void*)](PointProviderInterface, &PointFilter, nullptr);
}

FScriptInterface UFortAthenaLivingWorldManager::GetRandomPointProviderFromTagQuery(const TArray<FScriptInterface>& PointProviders, const FGameplayTagQuery& TagQuery, const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter, int32 StartIndex)
{
    const int32 FirstIndex = FMath::Max(StartIndex, 0);
    const int32 Count = PointProviders.Num() - FirstIndex;
    TArray<int32> Shuffle;

    if (Count > 0)
    {
        Shuffle.AddUninitialized(Count);

        for (int32 Index = 0; Index < Count; Index++)
        {
            const int32 SwapIndex = FMath::Min(FMath::TruncToInt(FMath::FRand() * (Index + 1)), Index);

            if (SwapIndex != Index)
                Shuffle[Index] = Shuffle[SwapIndex];

            Shuffle[SwapIndex] = Index + FirstIndex;
        }
    }

    for (int32 Index : Shuffle)
    {
        if (IsActivePointProvider(PointProviders[Index], TagQuery, PointFilter))
            return PointProviders[Index];
    }

    return FScriptInterface();
}

FScriptInterface UFortAthenaLivingWorldManager::GetRandomPointProviderFromEventDataRuntime(FEventDataRuntime* EventDataRuntime, const FFortAthenaLivingWorldPointProviderFilterRules& PointFilter, int32 StartIndex)
{
    static FGameplayTagQuery EmptyTagQuery;

    const FGameplayTagQuery* TagQuery = &EmptyTagQuery;
    const float Roll = FMath::FRand() * EventDataRuntime->GetTotalFilterWeight();
    float Weight = 0.0f;

    for (int32 Index = 0; Index < EventDataRuntime->FilterEntries.Num(); Index++)
    {
        auto FilterEntry = (FPointProviderFilterEntry*)(EventDataRuntime->FilterEntries.GetData() + Index * FPointProviderFilterEntry::GetTypeSize());

        Weight += FilterEntry->GetWeight().GetValueAtLevel(0.0f);

        if (Roll <= Weight)
        {
            TagQuery = &FilterEntry->GetProviderFiltersTagQuery();
            break;
        }
    }

    return GetRandomPointProviderFromTagQuery(EventDataRuntime->PointProviders, *TagQuery, PointFilter, StartIndex);
}

void* (*UFortAthenaLivingWorldManager::GetConstructPointProviderFilterRules())(FFortAthenaLivingWorldPointProviderFilterRules*, UFortAthenaLivingWorldManager*, FFortAthenaLivingWorldEvent*, UObject*, int32, float, float)
{
    static auto ConstructPointProviderFilterRules = Anchor::Function<void* (*)(FFortAthenaLivingWorldPointProviderFilterRules*, UFortAthenaLivingWorldManager*, FFortAthenaLivingWorldEvent*, UObject*, int32, float, float)>(TEXT("FFortAthenaLivingWorldPointProviderFilterRules::FFortAthenaLivingWorldPointProviderFilterRules"))
        .If(HasBudgetResults())
        .At(GetQueryEventBudget())
        .Find("call 0x*", 21)
        .Target()
        .Has("movss [r*+0x*], xmm*; movss [r*+0x*], xmm*; mov [r*+0x*], *")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 15)
        .Target()
        .Has("movss [r*+0x*], xmm*; movss [r*+0x*], xmm*; mov [r*+0x*], *")
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*", 15)
        .Target()
        .Has("movss [r*+0x*], xmm*; movss [r*+0x*], xmm*; mov [r*+0x*], *")
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("mov rcx, r*; mov rdx, rsi; mov r8, rdi; xor r9d, r9d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return ConstructPointProviderFilterRules;
}

void (*UFortAthenaLivingWorldManager::GetComputeEventRuntimeSpawnData())(UFortAthenaLivingWorldManager*, void*, FEventRuntime*, void*, int32, bool, void*, TArray<FEventRuntimeSpawnData*>*, TArray<int32>*, float*)
{
    static auto ComputeEventRuntimeSpawnData = Anchor::Function<void (*)(UFortAthenaLivingWorldManager*, void*, FEventRuntime*, void*, int32, bool, void*, TArray<FEventRuntimeSpawnData*>*, TArray<int32>*, float*)>(TEXT("UFortAthenaLivingWorldManager::ComputeEventRuntimeSpawnData"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("mov r8, rbx; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 19)
        .Target()
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*; comiss xmm7, *")
        .Target()
        .Or()
        .At(GetQueryEventBudget())
        .Find("call 0x*; mov rcx, r*; comiss xmm7, *")
        .Target()
        .Or()
        .At(GetSharedQueryEventBudget())
        .Find("call 0x*; movss xmm6, dword ptr [rdi+0x*]")
        .Target()
        .Get();

    return ComputeEventRuntimeSpawnData;
}

void UFortAthenaLivingWorldManager::GenerateEventRequests(UFortAthenaLivingWorldEncounterInstance* EncounterInstance, FFortAthenaLivingWorldCategory* Category, const TArray<FFortAthenaLivingWorldEvent*>& Events, int32 ActorBudget, int32 EventInstanceBudget, void* ConditionContext)
{
    static auto ConstructPointProviderFilterRules = GetConstructPointProviderFilterRules();
    static auto ComputeEventRuntimeSpawnData = GetComputeEventRuntimeSpawnData();
    static auto NextEventRequestID = 0;
    static TSet<const UObject*> NoProviderEventDatas;

    if (HasBudgetResults() && ActorBudget == 0x7FFFFFFF)
        ActorBudget = FMath::Max(0, (int32)GetConfig()->GetMaxActorCount().GetValueAtLevel(0.0f) - GetTotalActorCount());

    if (ActorBudget == 0 || EventInstanceBudget == 0 || !Category)
        return;

    auto CategoryRuntime = FindCategoryRuntime(Category);
    TArray<FFortAthenaLivingWorldEvent*> ActiveEvents;
    float TotalWeight = 0.0f;

    ComputeActiveEvents(Events, EncounterInstance, ConditionContext, ActiveEvents, TotalWeight);

    if (!CategoryRuntime || TotalWeight <= 0.0f || ActiveEvents.Num() == 0)
        return;

    auto GameState = GetCachedGameState();
    auto SafeZoneIndicator = GameState ? GameState->GetSafeZoneIndicator() : nullptr;
    const int32 SafeZonePhase = SafeZoneIndicator ? SafeZoneIndicator->GetCurrentPhase() : 0;
    int32 SpawnedActorCount = 0;

    for (int32 Attempt = 0; Attempt < ActorBudget && SpawnedActorCount < ActorBudget && ActiveEvents.Num() != 0 && EventInstanceBudget != 0 && TotalWeight > 0.0f; Attempt++)
    {
        const float EventRoll = FMath::FRand() * TotalWeight;
        FFortAthenaLivingWorldEvent* Event = nullptr;
        float EventWeight = 0.0f;

        for (auto ActiveEvent : ActiveEvents)
        {
            if (!ActiveEvent || ActiveEvent->GetWeight() <= 0.0f)
                continue;

            EventWeight += ActiveEvent->GetWeight();

            if (EventRoll <= EventWeight)
            {
                Event = ActiveEvent;
                break;
            }
        }

        if (!Event)
            continue;

        auto EventRuntime = FindEventRuntime(Event, EncounterInstance);
        int32 RemainingActorBudget = ActorBudget - SpawnedActorCount;
        const int32 EventActorBudget = GetEventActorBudget(Event, EventRuntime, SafeZonePhase);

        if (EventActorBudget < RemainingActorBudget)
            RemainingActorBudget = EventActorBudget;

        TArray<FEventRuntimeSpawnData*> SpawnDatas;
        TArray<int32> StartIndices;
        float TotalSpawnDataWeight = 0.0f;

        if (HasPairLookups())
            ((void (*)(UFortAthenaLivingWorldManager*, FEventRuntime*, int32, void*, TArray<FEventRuntimeSpawnData*>*, TArray<int32>*, float*))ComputeEventRuntimeSpawnData)(this, EventRuntime, RemainingActorBudget, ConditionContext, &SpawnDatas, &StartIndices, &TotalSpawnDataWeight);
        else
            ComputeEventRuntimeSpawnData(this, nullptr, EventRuntime, nullptr, RemainingActorBudget, false, ConditionContext, &SpawnDatas, &StartIndices, &TotalSpawnDataWeight);

        for (int32 Index = SpawnDatas.Num() - 1; HasBudgetResults() && Index >= 0; Index--)
        {
            bool bHasDataToSpawn = true;

            for (int32 ActorIndex = 0; ActorIndex < SpawnDatas[Index]->ActorDescriptions.Num(); ActorIndex++)
            {
                auto& ActorDescription = SpawnDatas[Index]->GetActorDescription(ActorIndex);

                if (!ActorDescription.ActorClass && ActorDescription.SpawnerDataClasses.Num() == 0)
                    bHasDataToSpawn = false;
            }

            if (bHasDataToSpawn)
                continue;

            TotalSpawnDataWeight -= SpawnDatas[Index]->Weight;
            SpawnDatas.RemoveAt(Index);

            if (StartIndices.IsValidIndex(Index))
                StartIndices.RemoveAt(Index);
        }

        FEventRuntimeSpawnData* SpawnData = nullptr;
        int32 SpawnDataIndex = INDEX_NONE;

        if (SpawnDatas.Num() != 0 && TotalSpawnDataWeight > 0.0f)
        {
            const float SpawnDataRoll = FMath::FRand() * TotalSpawnDataWeight;
            float SpawnDataWeight = 0.0f;

            for (int32 Index = 0; Index < SpawnDatas.Num(); Index++)
            {
                SpawnDataWeight += SpawnDatas[Index]->Weight;

                if (SpawnDataWeight >= SpawnDataRoll)
                {
                    SpawnData = SpawnDatas[Index];
                    SpawnDataIndex = Index;
                    break;
                }
            }
        }

        FScriptInterface PointProvider;
        int32 ActorCount = 0;

        if (SpawnData)
        {
            const int32 ActorCountRange = SpawnData->MaxActorCount - SpawnData->MinActorCount;

            ActorCount = SpawnData->MinActorCount + (ActorCountRange + 1 > 0 ? FMath::Min(FMath::TruncToInt(FMath::FRand() * (ActorCountRange + 1)), ActorCountRange) : 0);
            ActorCount = FMath::Min(FMath::Min(ActorCount, SpawnData->ActorDescriptions.Num()), RemainingActorBudget);

            auto EventDataRuntime = &EventRuntime->GetEventDataRuntime(SpawnData->EventDataRuntimeIndex);
            float DensityForActors = 0.0f;

            for (int32 Index = 0; Index < ActorCount; Index++)
                DensityForActors += SpawnData->GetActorDescription(Index).GetDensityValue();

            alignas(8) uint8 PointFilter[0x40] = {};

            ConstructPointProviderFilterRules((FFortAthenaLivingWorldPointProviderFilterRules*)PointFilter, this, Event, EventDataRuntime->GetEventData(), ActorCount, DensityForActors, SpawnData->DensityRange);

            PointProvider = GetRandomPointProviderFromEventDataRuntime(EventDataRuntime, *(FFortAthenaLivingWorldPointProviderFilterRules*)PointFilter, StartIndices.IsValidIndex(SpawnDataIndex) ? StartIndices[SpawnDataIndex] : INDEX_NONE);

            if (Config::bLogLivingWorld && !PointProvider.GetObject() && !NoProviderEventDatas.Contains(EventDataRuntime->GetEventData()))
            {
                static FGameplayTagQuery EmptyTagQuery;

                int32 EnabledCount = 0;

                for (auto& RuntimePointProvider : EventDataRuntime->PointProviders)
                    EnabledCount += IsActivePointProvider(RuntimePointProvider, EmptyTagQuery, *(FFortAthenaLivingWorldPointProviderFilterRules*)PointFilter) ? 1 : 0;

                UE_LOG(LogVelora, Log, TEXT("LivingWorld no provider for %s: %d providers in the event, %d of them enabled, %d filter entries, %d actors, density range %.0f"), EventDataRuntime->GetEventData() ? *EventDataRuntime->GetEventData()->GetName() : TEXT("None"), EventDataRuntime->PointProviders.Num(), EnabledCount, EventDataRuntime->FilterEntries.Num(), ActorCount, SpawnData->DensityRange);
            }
        }

        if (!SpawnData)
        {
            ActiveEvents.RemoveSingle(Event);
            TotalWeight -= Event->GetWeight();
            continue;
        }

        const bool bHasPointProvider = PointProvider.GetObject() && PointProvider.GetInterface();

        EventRuntime->GameSpawnedActorCount += ActorCount;
        EventRuntime->CurrentSpawnedActorCount += ActorCount;
        EventRuntime->GameEventInstanceCount++;
        EventRuntime->CurrentEventInstanceCount++;
        CategoryRuntime->GetGameSpawnedActorCount() += ActorCount;
        CategoryRuntime->GetCurrentSpawnedActorCount() += ActorCount;
        CategoryRuntime->GetGameEventInstanceCount()++;
        CategoryRuntime->GetCurrentEventInstanceCount()++;

        struct
        {
            UObject* EventData;
            int32 ActorCount;
        } RequestedEvent{ EventRuntime->GetEventDataRuntime(SpawnData->EventDataRuntimeIndex).GetEventData(), ActorCount };

        if (bHasPointProvider && GetOnSpawnedActorFailedSlot() > 0)
            (*(void (***)(void*, void*))PointProvider.GetInterface())[GetOnSpawnedActorFailedSlot() / sizeof(void*) + 2](PointProvider.GetInterface(), &RequestedEvent);

        FEventRequest EventRequest;

        FMemory::Memzero(&EventRequest, sizeof(FEventRequest));

        EventRequest.Category = Category;
        EventRequest.Event = Event;
        EventRequest.SpawnData = SpawnData;
        EventRequest.EncounterInstance = EncounterInstance;
        EventRequest.PointProvider = PointProvider;
        EventRequest.ActorCount = ActorCount;
        EventRequest.RequestID = NextEventRequestID++;
        EventRequest.bHasPointProvider = bHasPointProvider;

        AddPendingEventRequest(EventRequest);

        if (Config::bLogLivingWorld && (bHasPointProvider || !NoProviderEventDatas.Contains(RequestedEvent.EventData)))
        {
            UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d: %s, %d actors, provider %s"), EventRequest.RequestID, RequestedEvent.EventData ? *RequestedEvent.EventData->GetName() : TEXT("None"), ActorCount, bHasPointProvider ? *PointProvider.GetObject()->GetName() : TEXT("None"));

            if (!bHasPointProvider)
                NoProviderEventDatas.Add(RequestedEvent.EventData);
        }

        SpawnedActorCount += ActorCount;
        EventInstanceBudget--;

        if (GetEventInstanceBudget(Event, EventRuntime, SafeZonePhase) == 0)
        {
            ActiveEvents.RemoveSingle(Event);
            TotalWeight -= Event->GetWeight();
        }
    }
}

void UFortAthenaLivingWorldManager::ReturnSpawnedCountToRuntime(const FEventRequest& EventRequest)
{
    if (auto EventRuntime = FindEventRuntime(EventRequest.Event, EventRequest.EncounterInstance))
    {
        EventRuntime->GameSpawnedActorCount -= EventRequest.ActorCount;
        EventRuntime->CurrentSpawnedActorCount -= EventRequest.ActorCount;
        EventRuntime->GameEventInstanceCount--;
        EventRuntime->CurrentEventInstanceCount--;
    }

    if (auto CategoryRuntime = FindCategoryRuntime(EventRequest.Category))
    {
        CategoryRuntime->GetGameSpawnedActorCount() -= EventRequest.ActorCount;
        CategoryRuntime->GetCurrentSpawnedActorCount() -= EventRequest.ActorCount;
        CategoryRuntime->GetGameEventInstanceCount()--;
        CategoryRuntime->GetCurrentEventInstanceCount()--;
    }
}

int32 UFortAthenaLivingWorldManager::GetOnEventFinishedSlot()
{
    static auto OnEventFinishedSlot = Anchor::Slot(TEXT("IFortAthenaLivingWorldPointProviderInterface::OnEventFinished"))
        .At(GetDestroyEncounterSpawnedActors())
        .Find("call 0x*", 5)
        .Target()
        .Find("mov byte ptr [rdx+0x*], 0x0")
        .Find("call 0x*")
        .Target()
        .Find("cmp [rdi+0x20], rbx; jz 0x*; mov rbx, [rdi+0x28]")
        .Find("call [rax+0x*]")
        .Or()
        .At((const void*)GetReleaseEventInstance())
        .If(HasPairLookups() || HasValueLookups())
        .Find("call [rax+0x*]")
        .Get();

    return OnEventFinishedSlot;
}

void UFortAthenaLivingWorldManager::CancelEventRequest(const FEventRequest& EventRequest)
{
    static auto OnEventFinishedSlot = GetOnEventFinishedSlot();

    auto PointProviderInterface = EventRequest.PointProvider.GetObject() ? EventRequest.PointProvider.GetInterface() : nullptr;

    if (PointProviderInterface && GetOnSpawnedActorFailedSlot() > 0 && OnEventFinishedSlot > 0)
    {
        auto EventRuntime = FindEventRuntime(EventRequest.Event, EventRequest.EncounterInstance);
        auto EventData = EventRuntime && EventRequest.SpawnData ? EventRuntime->GetEventDataRuntime(EventRequest.SpawnData->EventDataRuntimeIndex).GetEventData() : nullptr;

        for (int32 Index = 0; Index < EventRequest.ActorCount; Index++)
            (*(void (***)(void*, UObject**))PointProviderInterface)[GetOnSpawnedActorFailedSlot() / sizeof(void*)](PointProviderInterface, &EventData);

        struct
        {
            UObject* EventData;
            bool bCancelled;
        } FinishedEvent{ EventData, true };

        (*(void (***)(void*, void*))PointProviderInterface)[OnEventFinishedSlot / sizeof(void*)](PointProviderInterface, &FinishedEvent);
    }

    ReturnSpawnedCountToRuntime(EventRequest);
}

bool UFortAthenaLivingWorldManager::SelectDataToSpawn(FEventRuntimeSpawnData::FActorDescription& ActorDescription, FEventDataRuntime* EventDataRuntime, UClass*& OutSpawnerDataClass, UClass*& OutActorClass)
{
    static auto SpawnerDataLimiter = StaticClass()->FindPropertyByName(FName(TEXT("SpawnerDataLimiter")));
    static auto LimiterStruct = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldSpawnerDataLimiter"));
    static auto SpawnedSingleUseSpawnerData = SpawnerDataLimiter ? LimiterStruct->FindPropertyByName(FName(TEXT("SpawnedSingleUseSpawnerData"))) : StaticClass()->FindPropertyByName(FName(TEXT("SpawnedSingleUseSpawnerData")));
    static auto SpawnedConcurrentSingleUseSpawnerData = SpawnerDataLimiter ? LimiterStruct->FindPropertyByName(FName(TEXT("SpawnedConcurrentSingleUseSpawnerData"))) : nullptr;

    if (ActorDescription.ActorClass && ActorDescription.ActorClass->IsChildOf(AActor::StaticClass()))
    {
        OutActorClass = ActorDescription.ActorClass;
        return true;
    }

    auto Limiter = SpawnerDataLimiter ? SpawnerDataLimiter->ContainerPtrToValuePtr<uint8>(this) : (uint8*)this;
    auto& SingleUse = *SpawnedSingleUseSpawnerData->ContainerPtrToValuePtr<TArray<UClass*>>(Limiter);
    auto ConcurrentSingleUse = SpawnedConcurrentSingleUseSpawnerData ? SpawnedConcurrentSingleUseSpawnerData->ContainerPtrToValuePtr<TArray<UClass*>>(Limiter) : nullptr;
    auto SpawnerDataFilter = EventDataRuntime->GetSpawnerDataFilter();
    TArray<UClass*> Candidates;

    for (auto SpawnerDataClass : ActorDescription.SpawnerDataClasses)
    {
        if (SingleUse.Contains(SpawnerDataClass) || (ConcurrentSingleUse && ConcurrentSingleUse->Contains(SpawnerDataClass)))
            continue;

        if (SpawnerDataFilter && !(*(bool (***)(void*, UClass**))SpawnerDataFilter)[0x10 / sizeof(void*)](SpawnerDataFilter, &SpawnerDataClass))
            continue;

        Candidates.Add(SpawnerDataClass);
    }

    if (Candidates.Num() == 0)
        return false;

    OutSpawnerDataClass = Candidates[FMath::Min(FMath::TruncToInt(FMath::FRand() * Candidates.Num()), Candidates.Num() - 1)];

    return true;
}

UObject* (*UFortAthenaLivingWorldManager::GetNativeGetSpawnAction())(UFortAthenaLivingWorldManager*, void*)
{
    static auto GetSpawnAction = Anchor::Function<UObject* (*)(UFortAthenaLivingWorldManager*, void*)>(TEXT("UFortAthenaLivingWorldManager::GetSpawnAction"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rdx, [rsi+0x*]; mov [rsp+0x20], r15; mov r9, rdi; mov rcx, r14; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rbx; mov rcx, r14; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [rsi+0x40]; mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rbx; mov rcx, r14; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r14; mov rdx, rbx; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov [rsp+0x28], rcx; mov r9, rbx")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rbx; mov rcx, r14; call 0x*; test rax, rax; jz 0x*; mov rcx, rax; mov r9, [rax]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r9, rbx; lea rcx, [rdi+0x40]; lea rdx, [rdi+0x20]; mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rbx; mov rcx, r14; call 0x*; test rax, rax; jz 0x*; mov r9, [rax]; mov rcx, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r*+0x40]; mov r*, r*; mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test rax, rax; jz 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r*+0x40]; mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test rax, rax; jz 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov [rsp+0x28], rcx; mov [rsp+0x20], r1*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test rax, rax; jz 0x*")
        .Target()
        .Or()
        .At(GetNotifyActorSpawned())
        .Find("mov rcx, r*; mov rdx, r*; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetSpawnAction;
}

int32 UFortAthenaLivingWorldManager::GetSpawnActionOnActorSpawnedSlot()
{
    static auto OnActorSpawnedSlot = Anchor::Offset(TEXT("UFortAthenaLivingWorldSpawnAction::OnActorSpawned"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rdx, [rsi+0x*]; mov [rsp+0x20], r15; mov r9, rdi; mov rcx, r14; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [r9+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [rsi+0x40]; mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("call [r9+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [rsi+0x40]; mov r9, rdi; mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("call [r9+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r14; mov rdx, rbx; call 0x*; test rax, rax")
        .Find("call [r9+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov [rsp+0x28], rcx; mov r9, rbx")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rbx; mov rcx, r14; call 0x*; test rax, rax; jz 0x*; mov rcx, rax; mov r9, [rax]")
        .Find("call [r9+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r9, rbx; lea rcx, [rdi+0x40]; lea rdx, [rdi+0x20]; mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, rbx; mov rcx, r14; call 0x*; test rax, rax; jz 0x*; mov r9, [rax]; mov rcx, rax")
        .Find("call [r9+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r*+0x40]; mov r*, r*; mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test rax, rax; jz 0x*")
        .Find("call [r9+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r*+0x40]; mov [rsp+0x28], rcx")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test rax, rax; jz 0x*")
        .Find("call [r9+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov [rsp+0x28], rcx; mov [rsp+0x20], r1*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; test rax, rax; jz 0x*")
        .Find("call [r9+0x*]")
        .Or()
        .At(GetNotifyActorSpawned())
        .Find("mov r*, [rax]; mov rcx, rax; mov rdx, r*; mov r8, r*")
        .Find("call [r*+0x*]")
        .Disp();

    return OnActorSpawnedSlot;
}

int32 UFortAthenaLivingWorldManager::RequestSpawnToAISpawnerSystem(UAthenaAISpawner* AISpawner, const FVector& Location, const FRotator& Rotation, UClass* SpawnerDataClass, UClass* ActorClass, UObject* EventData, AActor*& OutSpawnedActor, bool& bOutCompleted)
{
    static auto GetSpawnAction = GetNativeGetSpawnAction();
    static auto OnActorSpawnedSlot = GetSpawnActionOnActorSpawnedSlot();
    static auto SpawnActions = (UArrayProperty*)UFortAthenaLivingWorldEventData::StaticClass()->FindPropertyByName(FName(TEXT("SpawnActions")));
    static auto TaggedSpawnActionSize = SpawnActions ? SpawnActions->GetInner()->GetSize() : 0;
    static auto ObjectVTable = *(void***)StaticFindObject(nullptr, nullptr, TEXT("/Script/CoreUObject.Default__Object"));
    static auto NextActorRequestID = -2;

    auto SpawnerData = SpawnerDataClass ? SpawnerDataClass->GetDefaultObject() : nullptr;

    if (Cast<UFortAthenaAISpawnerData>(SpawnerData))
    {
        auto ComponentList = AISpawner ? UFortAthenaAISpawnerData::CreateComponentListFromClass(SpawnerDataClass, this) : nullptr;

        if (!ComponentList)
        {
            bOutCompleted = true;
            return NextActorRequestID--;
        }

        if (EventData && SpawnActions)
        {
            auto& TaggedSpawnActions = *SpawnActions->ContainerPtrToValuePtr<TArray<uint8>>(EventData);

            for (int32 Index = 0; Index < TaggedSpawnActions.Num(); Index++)
            {
                auto SpawnAction = GetSpawnAction(this, TaggedSpawnActions.GetData() + Index * TaggedSpawnActionSize);

                if (SpawnAction && (*(void***)SpawnAction)[(OnActorSpawnedSlot - sizeof(void*)) / sizeof(void*)] != ObjectVTable[(OnActorSpawnedSlot - sizeof(void*)) / sizeof(void*)])
                    (*(void (***)(UObject*, UFortAthenaAISpawnerDataComponentList*, UFortAthenaLivingWorldManager*))SpawnAction)[(OnActorSpawnedSlot - sizeof(void*)) / sizeof(void*)](SpawnAction, ComponentList, this);
            }
        }

        const int32 RequestID = AISpawner->RequestSpawn(ComponentList, FTransform(FRotator{ 0.0f, Rotation.Yaw, 0.0f }, Location, FVector(1.0f, 1.0f, 1.0f)), TDelegate<void(AActor*, int32)>::CreateUObject(this, &UFortAthenaLivingWorldManager::OnActorSpawned));

        if (Config::bLogLivingWorld)
            UE_LOG(LogVelora, Log, TEXT("LivingWorld AI spawn %s at %.0f %.0f %.0f: spawner request %d"), *SpawnerDataClass->GetName(), Location.X, Location.Y, Location.Z, RequestID);

        if (RequestID != INDEX_NONE)
            return RequestID;

        bOutCompleted = true;
        return NextActorRequestID--;
    }

    if (auto ActorSpawnerData = Cast<UFortAthenaActorSpawnerData>(SpawnerData))
        ActorClass = ActorSpawnerData->GetActorClass();

    bOutCompleted = true;

    if (!ActorClass || !ActorClass->IsChildOf(AActor::StaticClass()))
        return NextActorRequestID--;

    const FTransform SpawnTransform(Rotation, Location, FVector(1.0f, 1.0f, 1.0f));

    static auto bActorSpawnRequests = Anchor::Exists()
        .String(TEXT("Added async actor(class=%s) spawn request(ID=%d) at %s."))
        .Get();

    if (bActorSpawnRequests)
    {
        const int32 RequestID = AISpawner ? AISpawner->RequestSpawn(ActorClass, SpawnTransform, TDelegate<void(AActor*, int32)>::CreateUObject(this, &UFortAthenaLivingWorldManager::OnActorSpawned)) : INDEX_NONE;

        if (Config::bLogLivingWorld)
            UE_LOG(LogVelora, Log, TEXT("LivingWorld actor spawn %s at %.0f %.0f %.0f: spawner request %d"), *ActorClass->GetName(), Location.X, Location.Y, Location.Z, RequestID);

        if (RequestID == INDEX_NONE)
            return NextActorRequestID--;

        bOutCompleted = false;

        return RequestID;
    }

    FActorSpawnParameters SpawnParameters;

    SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    SpawnParameters.bNoFail = true;

    OutSpawnedActor = GetWorld()->SpawnActor(ActorClass, &SpawnTransform, SpawnParameters);

    if (Config::bLogLivingWorld)
        UE_LOG(LogVelora, Log, TEXT("LivingWorld actor spawn %s at %.0f %.0f %.0f: %s"), *ActorClass->GetName(), Location.X, Location.Y, Location.Z, OutSpawnedActor ? *OutSpawnedActor->GetName() : TEXT("failed"));

    return NextActorRequestID--;
}

void UFortAthenaLivingWorldManager::ProcessPendingEventRequests()
{
    auto Config = GetConfig();

    if (!Config)
        return;

    const int32 Count = FMath::Min(GetPendingEventRequests().Num(), (int32)Config->GetMaxEventSpawnPerTick().GetValueAtLevel(0.0f));

    if (Count <= 0 || FEventRequest::GetTypeSize() <= 0)
        return;

    TArray<FEventRequest> EventRequests;

    for (int32 Index = 0; Index < Count; Index++)
        EventRequests.Add(GetPendingEventRequest(Index));

    RemovePendingEventRequests(0, Count);

    for (auto& EventRequest : EventRequests)
        ProcessEventRequest(EventRequest);
}

bool UFortAthenaLivingWorldManager::GetAISpawnerDataCullDistance(UClass* AISpawnerDataClass, float& OutCullDistance)
{
    static auto GameplayComponent = UFortAthenaAISpawnerData::StaticClass()->FindPropertyByName(FName(TEXT("GameplayComponent")));
    static auto SpawnParamsComponent = UFortAthenaAISpawnerData::StaticClass()->FindPropertyByName(FName(TEXT("SpawnParamsComponent")));

    auto AISpawnerData = AISpawnerDataClass ? Cast<UFortAthenaAISpawnerData>(AISpawnerDataClass->GetDefaultObject()) : nullptr;

    if (!AISpawnerData)
        return false;

    auto GameplayComponentClass = GameplayComponent ? *GameplayComponent->ContainerPtrToValuePtr<UClass*>(AISpawnerData) : nullptr;
    auto Gameplay = GameplayComponentClass ? GameplayComponentClass->GetDefaultObject() : nullptr;
    auto PawnCullDistance = Gameplay ? Gameplay->GetClass()->FindPropertyByName(FName(TEXT("PawnCullDistance"))) : nullptr;

    if (PawnCullDistance && PawnCullDistance->ContainerPtrToValuePtr<FScalableFloat>(Gameplay)->GetValueAtLevel(0.0f) > 0.0f)
    {
        OutCullDistance = PawnCullDistance->ContainerPtrToValuePtr<FScalableFloat>(Gameplay)->GetValueAtLevel(0.0f);
        return true;
    }

    auto SpawnParamsComponentClass = SpawnParamsComponent ? *SpawnParamsComponent->ContainerPtrToValuePtr<UClass*>(AISpawnerData) : nullptr;
    auto SpawnParams = SpawnParamsComponentClass ? SpawnParamsComponentClass->GetDefaultObject() : nullptr;
    auto PawnClassProperty = SpawnParams ? SpawnParams->GetClass()->FindPropertyByName(FName(TEXT("PawnClass"))) : nullptr;
    auto PawnClass = PawnClassProperty ? *PawnClassProperty->ContainerPtrToValuePtr<UClass*>(SpawnParams) : nullptr;
    auto Pawn = PawnClass ? Cast<APawn>(PawnClass->GetDefaultObject()) : nullptr;

    if (!Pawn)
        return false;

    OutCullDistance = FMath::Sqrt(Pawn->GetNetCullDistanceSquared());

    return true;
}

int32 UFortAthenaLivingWorldManager::PreRegisterInDensityGrids(const FVector& Location, float DensityRange, float DensityValue, FEventRuntimeSpawnData::FActorDescription& ActorDescription, UFortAthenaLivingWorldEncounterInstance* EncounterInstance, TArray<uint64, TInlineAllocator<1>>& OutTagPreRegistrationHandles)
{
    for (int32 Index = 0; Index < ActorDescription.TagDensityRegistrations.Num(); Index++)
    {
        auto TagDensityRegistration = ActorDescription.TagDensityRegistrations.GetData() + Index * 0x58;
        auto TagDensityGrid = GetTagDensityGrid(((const TGameValue<FGameplayTag>*)TagDensityRegistration)->Get());

        if (!TagDensityGrid)
            continue;

        const float TagDensityRange = ((FScalableFloat*)(TagDensityRegistration + 0x8))->GetValueAtLevel(0.0f);
        const float TagDensityValue = ((FScalableFloat*)(TagDensityRegistration + 0x30))->GetValueAtLevel(0.0f);
        const int32 Handle = TagDensityGrid->PreRegisterActor(Location, TagDensityRange >= 0.0f ? TagDensityRange : DensityRange, TagDensityValue);

        OutTagPreRegistrationHandles.Add((uint64)*(uint32*)TagDensityRegistration | ((uint64)(uint32)Handle << 32));
    }

    auto ActorDensityGrid = GetActorDensityGrid();
    auto ActorDensityReservoir = EncounterInstance && (HasPairLookups() || HasValueLookups()) ? EncounterInstance->GetActorDensityReservoir() : nullptr;

    if (ActorDensityGrid && ActorDensityReservoir)
        ActorDensityGrid->UpdateActorDensityValue(ActorDensityReservoir, FMath::Max(0.0f, ActorDensityGrid->GetActorDensityValue(ActorDensityReservoir) - DensityValue));

    return ActorDensityGrid ? ActorDensityGrid->PreRegisterActor(Location, DensityRange, DensityValue) : INDEX_NONE;
}

void (*UFortAthenaLivingWorldManager::GetRemovePreRegistrationFromDensityGridAndUpdateDensityReservoir())(UFortAthenaLivingWorldManager*, int32*, UFortAthenaLivingWorldEncounterInstance*, void*)
{
    static auto RemovePreRegistrationFromDensityGridAndUpdateDensityReservoir = Anchor::Function<void (*)(UFortAthenaLivingWorldManager*, int32*, UFortAthenaLivingWorldEncounterInstance*, void*)>(TEXT("UFortAthenaLivingWorldManager::RemovePreRegistrationFromDensityGridAndUpdateDensityReservoir"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r8, [rsi+0x18]; lea r9, [r15+0x*]; lea rdx, [r15+0x*]; mov rcx, r14; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r8, [rbx+0x18]; lea r9, [r14+0x*]; lea rdx, [r14+0x*]; mov rcx, r13; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov rcx, r13; lea rdx, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r8, [r*+0x18]; lea r9, [r*+0x50]; lea rdx, [r*+0x4c]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r9, [r*+0x50]; mov r8, [r*+0x18]; lea rdx, [r*+0x4c]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rdx, [r*+0x4c]; mov r8, [r*+0x18]; lea r9, [r*+0x50]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov r8, [r*+0x18]")
        .Find("lea rdx, [r*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return RemovePreRegistrationFromDensityGridAndUpdateDensityReservoir;
}

void UFortAthenaLivingWorldManager::RemovePreRegistrationFromDensityGrids(FPendingActorSpawnEventRequest::FActorInfo& ActorInfo, UFortAthenaLivingWorldEncounterInstance* EncounterInstance)
{
    static auto RemovePreRegistrationFromDensityGridAndUpdateDensityReservoir = GetRemovePreRegistrationFromDensityGridAndUpdateDensityReservoir();

    RemovePreRegistrationFromDensityGridAndUpdateDensityReservoir(this, &ActorInfo.PreRegistrationHandle, EncounterInstance, &ActorInfo.TagPreRegistrationHandles);
}

int32 UFortAthenaLivingWorldManager::GetFiltersTagsSlot()
{
    static auto GetFiltersTagsSlot = Anchor::Slot(TEXT("IFortAthenaLivingWorldPointProviderInterface::GetFiltersTags"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetFiltersTags"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:GetFiltersTags"))
        .Find("call [rax+0x*]")
        .Get();

    return GetFiltersTagsSlot;
}

void UFortAthenaLivingWorldManager::ProcessEventRequest(FEventRequest& EventRequest)
{
    static auto ConstructPointProviderFilterRules = GetConstructPointProviderFilterRules();
    static auto GetFiltersTagsSlot = UFortAthenaLivingWorldManager::GetFiltersTagsSlot();

    auto SpawnData = EventRequest.SpawnData;
    auto Event = EventRequest.Event;
    auto World = GetWorld();

    if (!SpawnData || !Event || !World || GetFiltersTagsSlot <= 0)
        return;

    auto PointProviderInterface = EventRequest.PointProvider.GetObject() ? EventRequest.PointProvider.GetInterface() : nullptr;

    if (!PointProviderInterface)
    {
        static TSet<const FFortAthenaLivingWorldEvent*> NoProviderEvents;

        if (Config::bLogLivingWorld && !NoProviderEvents.Contains(Event))
        {
            NoProviderEvents.Add(Event);

            UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d cancelled: no point provider, further cancels for this event are not logged"), EventRequest.RequestID);
        }

        CancelEventRequest(EventRequest);
        return;
    }

    auto EventRuntime = FindEventRuntime(Event, EventRequest.EncounterInstance);
    auto EventDataRuntime = EventRuntime ? &EventRuntime->GetEventDataRuntime(SpawnData->EventDataRuntimeIndex) : nullptr;
    auto AISystem = Cast<UAthenaAISystem>(World->GetAISystem());
    auto AISpawner = AISystem ? AISystem->GetAISpawner() : nullptr;

    if (!EventDataRuntime)
    {
        CancelEventRequest(EventRequest);
        return;
    }

    alignas(8) uint8 PendingRequestStorage[sizeof(FPendingActorSpawnEventRequest)] = {};
    auto& PendingRequest = *(FPendingActorSpawnEventRequest*)PendingRequestStorage;
    TArray<FVector> Locations;
    TArray<FRotator> Rotations;
    TArray<UObject*> EnvironmentQueries;
    bool bHasDefaultLocation = false;
    FVector DefaultLocation(ForceInit);
    FRotator DefaultRotation{ 0.0f, 0.0f, 0.0f };

    for (int32 Index = 0; Index < EventRequest.ActorCount && Index < SpawnData->ActorDescriptions.Num(); Index++)
    {
        auto& ActorDescription = SpawnData->GetActorDescription(Index);
        UClass* SpawnerDataClass = nullptr;
        UClass* ActorClass = nullptr;

        if (!SelectDataToSpawn(ActorDescription, EventDataRuntime, SpawnerDataClass, ActorClass))
        {
            if (Config::bLogLivingWorld)
                UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d actor %d: no data to spawn, %d spawner data classes, actor class %s"), EventRequest.RequestID, Index, ActorDescription.SpawnerDataClasses.Num(), ActorDescription.ActorClass ? *ActorDescription.ActorClass->GetName() : TEXT("None"));

            continue;
        }

        auto SpawnerData = SpawnerDataClass ? SpawnerDataClass->GetDefaultObject() : nullptr;
        float DensityRange = 0.0f;

        if (ActorClass)
        {
            DensityRange = FMath::Sqrt(((AActor*)ActorClass->GetDefaultObject())->GetNetCullDistanceSquared());
        }
        else if (Cast<UFortAthenaAISpawnerData>(SpawnerData))
        {
            if (!GetAISpawnerDataCullDistance(SpawnerDataClass, DensityRange))
            {
                if (Config::bLogLivingWorld)
                    UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d actor %d: no cull distance for %s"), EventRequest.RequestID, Index, *SpawnerDataClass->GetName());

                continue;
            }
        }
        else if (auto ActorSpawnerData = Cast<UFortAthenaActorSpawnerData>(SpawnerData))
        {
            auto SpawnedActorClass = ActorSpawnerData->GetActorClass();

            if (!SpawnedActorClass || !SpawnedActorClass->IsChildOf(AActor::StaticClass()))
            {
                if (Config::bLogLivingWorld)
                    UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d actor %d: actor spawner data %s has no actor class"), EventRequest.RequestID, Index, *SpawnerDataClass->GetName());

                continue;
            }

            DensityRange = FMath::Sqrt(((AActor*)SpawnedActorClass->GetDefaultObject())->GetNetCullDistanceSquared());
        }
        else
        {
            if (Config::bLogLivingWorld)
                UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d actor %d: %s is no AI or actor spawner data"), EventRequest.RequestID, Index, SpawnerDataClass ? *SpawnerDataClass->GetName() : TEXT("None"));

            continue;
        }

        if (ActorDescription.GetDensityRangeOverride() >= 0.0f)
            DensityRange = ActorDescription.GetDensityRangeOverride();

        if (ActorDescription.PrefabGuid[0] || ActorDescription.PrefabGuid[1] || ActorDescription.PrefabGuid[2] || ActorDescription.PrefabGuid[3])
        {
            if (Config::bLogLivingWorld)
                UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d actor %d: prefab spawn"), EventRequest.RequestID, Index);

            continue;
        }

        FVector Location(ForceInit);
        FRotator Rotation{ 0.0f, 0.0f, 0.0f };

        if (ActorDescription.GetbSpawnAroundDefaultPoint() && bHasDefaultLocation)
        {
            Location = DefaultLocation;
            Rotation = DefaultRotation;
        }
        else
        {
            const int32 RemainingActorCount = EventRequest.ActorCount - Index;
            float DensityForActors = 0.0f;

            for (int32 ActorIndex = Index; ActorIndex < Index + RemainingActorCount && ActorIndex < SpawnData->ActorDescriptions.Num(); ActorIndex++)
                DensityForActors += SpawnData->GetActorDescription(ActorIndex).GetDensityValue();

            alignas(8) uint8 PointFilter[0x40] = {};
            TGameValue<FVector> GameLocation(Location);
            TGameValue<FRotator> GameRotation(Rotation);

            ConstructPointProviderFilterRules((FFortAthenaLivingWorldPointProviderFilterRules*)PointFilter, this, Event, EventDataRuntime->GetEventData(), RemainingActorCount, DensityForActors, DensityRange);

            if (!(*(bool (***)(void*, void*, TGameValue<FVector>*, TGameValue<FRotator>*, void*))PointProviderInterface)[(GetFiltersTagsSlot - sizeof(void*)) / sizeof(void*)](PointProviderInterface, PointFilter, &GameLocation, &GameRotation, nullptr))
            {
                if (Config::bLogLivingWorld)
                    UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d actor %d: provider %s gave no location for %s, density range %.0f"), EventRequest.RequestID, Index, *EventRequest.PointProvider.GetObject()->GetName(), SpawnerDataClass ? *SpawnerDataClass->GetName() : *ActorClass->GetName(), DensityRange);

                continue;
            }

            Location = GameLocation.Get();
            Rotation = GameRotation.Get();

            if (!bHasDefaultLocation)
            {
                DefaultLocation = Location;
                DefaultRotation = Rotation;
                bHasDefaultLocation = true;
            }
        }

        auto& ActorInfo = PendingRequest.ActorInfos[PendingRequest.ActorInfos.AddUninitialized()];

        FMemory::Memzero(&ActorInfo, sizeof(FPendingActorSpawnEventRequest::FActorInfo));

        ActorInfo.Location[0] = Location.X;
        ActorInfo.Location[1] = Location.Y;
        ActorInfo.Location[2] = Location.Z;
        ActorInfo.SpawnerDataClass = SpawnerDataClass;
        ActorInfo.ActorClass = ActorClass;
        ActorInfo.RequestID = INDEX_NONE;
        ActorInfo.Index = Index;
        ActorInfo.PreRegistrationHandle = PreRegisterInDensityGrids(Location, DensityRange, ActorDescription.GetDensityValue(), ActorDescription, EventRequest.EncounterInstance, ActorInfo.TagPreRegistrationHandles);

        if (Config::bLogLivingWorld && ActorInfo.PreRegistrationHandle == INDEX_NONE)
            UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d actor %d: no density slot at %.0f %.0f %.0f, range %.0f, value %.2f"), EventRequest.RequestID, Index, Location.X, Location.Y, Location.Z, DensityRange, ActorDescription.GetDensityValue());

        Locations.Add(Location);
        Rotations.Add(Rotation);
        EnvironmentQueries.Add(ActorDescription.GetbSpawnAroundDefaultPoint() && GetEQSHelper() ? ActorDescription.SpawnAroundEnvironmentQuery.Get() : nullptr);
    }

    bool bValidRequest = PendingRequest.ActorInfos.Num() == EventRequest.ActorCount && PendingRequest.ActorInfos.Num() > 0;

    for (auto& ActorInfo : PendingRequest.ActorInfos)
    {
        if (ActorInfo.PreRegistrationHandle == INDEX_NONE)
            bValidRequest = false;
    }

    if (!bValidRequest)
    {
        if (Config::bLogLivingWorld)
            UE_LOG(LogVelora, Log, TEXT("LivingWorld request %d cancelled: %d of %d actors got a class, a location and a density slot"), EventRequest.RequestID, PendingRequest.ActorInfos.Num(), EventRequest.ActorCount);

        for (auto& ActorInfo : PendingRequest.ActorInfos)
            RemovePreRegistrationFromDensityGrids(ActorInfo, EventRequest.EncounterInstance);

        PendingRequest.ActorInfos.Empty();
        CancelEventRequest(EventRequest);
        return;
    }

    PendingRequest.Category = EventRequest.Category;
    PendingRequest.Event = Event;
    PendingRequest.SpawnData = SpawnData;
    PendingRequest.EncounterInstance = EventRequest.EncounterInstance;
    PendingRequest.PointProvider = EventRequest.PointProvider;
    PendingRequest.ActorCount = EventRequest.ActorCount;
    PendingRequest.RequestID = EventRequest.RequestID;
    PendingRequest.Location[0] = DefaultLocation.X;
    PendingRequest.Location[1] = DefaultLocation.Y;
    PendingRequest.Location[2] = DefaultLocation.Z;
    PendingRequest.Rotation[0] = DefaultRotation.Pitch;
    PendingRequest.Rotation[1] = DefaultRotation.Yaw;
    PendingRequest.Rotation[2] = DefaultRotation.Roll;

    auto& PendingActorSpawnRequests = GetPendingActorSpawnRequests();
    const int32 PendingRequestIndex = PendingActorSpawnRequests.AddUninitialized();

    memcpy(&PendingActorSpawnRequests[PendingRequestIndex], PendingRequestStorage, sizeof(FPendingActorSpawnEventRequest));

    TArray<AActor*> SpawnedActors;
    TArray<int32> RequestIDs;
    TArray<bool> CompletedRequests;

    for (int32 Index = 0; Index < Locations.Num(); Index++)
    {
        auto SpawnerDataClass = PendingActorSpawnRequests[PendingRequestIndex].ActorInfos[Index].SpawnerDataClass;
        auto ActorClass = PendingActorSpawnRequests[PendingRequestIndex].ActorInfos[Index].ActorClass;
        AActor* SpawnedActor = nullptr;
        bool bCompleted = false;

        if (EnvironmentQueries[Index])
        {
            static auto NextEQSRequestID = -0x40000000;

            auto& ActorDescription = SpawnData->GetActorDescription(PendingActorSpawnRequests[PendingRequestIndex].ActorInfos[Index].Index);
            FEventRuntimeEQSSpawn EQSSpawn;

            EQSSpawn.LivingWorldManager = this;
            EQSSpawn.SpawnerDataClass = SpawnerDataClass;
            EQSSpawn.ActorClass = ActorClass;
            EQSSpawn.EnvironmentQuery = EnvironmentQueries[Index];
            EQSSpawn.EventData = EventDataRuntime->GetEventData();
            EQSSpawn.DefaultPosition = DefaultLocation;
            EQSSpawn.DefaultRotation = DefaultRotation;
            EQSSpawn.EventRequestID = EventRequest.RequestID;
            EQSSpawn.RequestID = NextEQSRequestID--;
            EQSSpawn.RunMode = ActorDescription.GetSpawnAroundEnvironmentQueryRunMode();
            EQSSpawn.bUpdateDefaultPosition = ActorDescription.GetbUpdateDefaultPosition();
            EQSSpawn.bSharePreviousActorEQSResult = ActorDescription.GetbSharePreviousActorEQSResult();

            PendingActorSpawnRequests[PendingRequestIndex].ActorInfos[Index].RequestID = EQSSpawn.RequestID;
            PendingEventRuntimeEQSSpawns.Add(EQSSpawn);
        }
        else
        {
            const int32 RequestID = RequestSpawnToAISpawnerSystem(AISpawner, Locations[Index], Rotations[Index], SpawnerDataClass, ActorClass, EventDataRuntime->GetEventData(), SpawnedActor, bCompleted);

            PendingActorSpawnRequests[PendingRequestIndex].ActorInfos[Index].RequestID = RequestID;

            SpawnedActors.Add(SpawnedActor);
            RequestIDs.Add(RequestID);
            CompletedRequests.Add(bCompleted);
        }

        if (SpawnerDataClass)
        {
            static auto SpawnerDataLimiter = StaticClass()->FindPropertyByName(FName(TEXT("SpawnerDataLimiter")));
            static auto LimiterStruct = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldSpawnerDataLimiter"));
            static auto SingleUseSpawnerDataQuery = SpawnerDataLimiter ? LimiterStruct->FindPropertyByName(FName(TEXT("SingleUseSpawnerDataQuery"))) : UFortAthenaLivingWorldConfigData::StaticClass()->FindPropertyByName(FName(TEXT("SingleUseSpawnerDataQuery")));
            static auto ConcurrentSingleUseSpawnerDataQuery = SpawnerDataLimiter ? LimiterStruct->FindPropertyByName(FName(TEXT("ConcurrentSingleUseSpawnerDataQuery"))) : nullptr;
            static auto SpawnedSingleUseSpawnerData = SpawnerDataLimiter ? LimiterStruct->FindPropertyByName(FName(TEXT("SpawnedSingleUseSpawnerData"))) : StaticClass()->FindPropertyByName(FName(TEXT("SpawnedSingleUseSpawnerData")));
            static auto SpawnedConcurrentSingleUseSpawnerData = SpawnerDataLimiter ? LimiterStruct->FindPropertyByName(FName(TEXT("SpawnedConcurrentSingleUseSpawnerData"))) : nullptr;

            auto Limiter = SpawnerDataLimiter ? SpawnerDataLimiter->ContainerPtrToValuePtr<uint8>(this) : (uint8*)this;
            auto SingleUseQuery = SingleUseSpawnerDataQuery->ContainerPtrToValuePtr<FGameplayTagQuery>(SpawnerDataLimiter ? (void*)Limiter : (void*)GetConfig());
            auto AISpawnerData = Cast<UFortAthenaAISpawnerData>(SpawnerDataClass->GetDefaultObject());
            auto ActorSpawnerData = Cast<UFortAthenaActorSpawnerData>(SpawnerDataClass->GetDefaultObject());
            auto DescriptorTag = AISpawnerData ? &AISpawnerData->GetDescriptorTag() : ActorSpawnerData ? &ActorSpawnerData->GetDescriptorTag() : nullptr;

            if (DescriptorTag && !SingleUseQuery->IsEmpty() && SingleUseQuery->Matches(*DescriptorTag))
                SpawnedSingleUseSpawnerData->ContainerPtrToValuePtr<TArray<UClass*>>(Limiter)->AddUnique(SpawnerDataClass);

            if (ConcurrentSingleUseSpawnerDataQuery && DescriptorTag && !ConcurrentSingleUseSpawnerDataQuery->ContainerPtrToValuePtr<FGameplayTagQuery>(Limiter)->IsEmpty() && ConcurrentSingleUseSpawnerDataQuery->ContainerPtrToValuePtr<FGameplayTagQuery>(Limiter)->Matches(*DescriptorTag))
                SpawnedConcurrentSingleUseSpawnerData->ContainerPtrToValuePtr<TArray<UClass*>>(Limiter)->AddUnique(SpawnerDataClass);
        }
    }

    for (int32 Index = 0; Index < RequestIDs.Num(); Index++)
    {
        if (CompletedRequests[Index])
            OnActorSpawned(SpawnedActors[Index], RequestIDs[Index]);
    }
}

void UFortAthenaLivingWorldManager::AddPointProviderToEventRuntime(const FScriptInterface& PointProvider)
{
    auto PointProviderInterface = (IFortAthenaLivingWorldPointProviderInterface*)PointProvider.GetInterface();

    if (!PointProvider.GetObject() || !PointProviderInterface)
        return;

    FGameplayTagContainer FiltersTags;

    PointProviderInterface->GetFiltersTags(FiltersTags);

    for (auto& EventRuntime : GetEventRuntimes())
    {
        for (int32 EventDataRuntimeIndex = 0; EventDataRuntimeIndex < EventRuntime.Value.EventDataRuntimes.Num(); EventDataRuntimeIndex++)
        {
            auto& EventDataRuntime = ((FEventRuntime&)EventRuntime.Value).GetEventDataRuntime(EventDataRuntimeIndex);

            if (EventDataRuntime.RequiresPointProviders() && (EventDataRuntime.ProviderFilters.IsEmpty() || EventDataRuntime.ProviderFilters.Matches(FiltersTags)))
                EventDataRuntime.PointProviders.Add(PointProvider);
        }
    }

    for (auto EncounterInstance : GetRunningEncounterInstances())
    {
        if (!EncounterInstance)
            continue;

        bool bAllowed = false;

        for (auto& AllowedPointProvider : EncounterInstance->GetOriginalPointProviders())
        {
            if (AllowedPointProvider.GetObject() == PointProvider.GetObject())
                bAllowed = true;
        }

        if (!bAllowed)
            continue;

        bool bRegistered = false;

        for (auto& RegisteredPointProvider : EncounterInstance->GetRegisteredPointProviders())
        {
            if (RegisteredPointProvider.GetObject() == PointProvider.GetObject())
                bRegistered = true;
        }

        if (bRegistered)
            continue;

        EncounterInstance->GetRegisteredPointProviders().Add(PointProvider);

        for (auto& EventRuntime : *(TMap<const FFortAthenaLivingWorldEvent*, FEventRuntime>*)((uint8*)EncounterInstance + GetEncounterEventRuntimesOffset()))
        {
            for (int32 EventDataRuntimeIndex = 0; EventDataRuntimeIndex < EventRuntime.Value.EventDataRuntimes.Num(); EventDataRuntimeIndex++)
            {
                auto& EventDataRuntime = ((FEventRuntime&)EventRuntime.Value).GetEventDataRuntime(EventDataRuntimeIndex);

                if (EventDataRuntime.RequiresPointProviders() && (EventDataRuntime.ProviderFilters.IsEmpty() || EventDataRuntime.ProviderFilters.Matches(FiltersTags)))
                    EventDataRuntime.PointProviders.Add(PointProvider);
            }
        }
    }
}

void UFortAthenaLivingWorldManager::RemovePointProviderFromEventRuntime(const FScriptInterface& PointProvider)
{
    for (auto& EventRuntime : GetEventRuntimes())
    {
        for (int32 EventDataRuntimeIndex = 0; EventDataRuntimeIndex < EventRuntime.Value.EventDataRuntimes.Num(); EventDataRuntimeIndex++)
        {
            auto& EventDataRuntime = ((FEventRuntime&)EventRuntime.Value).GetEventDataRuntime(EventDataRuntimeIndex);

            for (int32 Index = EventDataRuntime.PointProviders.Num() - 1; Index >= 0; Index--)
            {
                if (EventDataRuntime.PointProviders[Index].GetObject() == PointProvider.GetObject())
                    EventDataRuntime.PointProviders.RemoveAt(Index);
            }
        }
    }

    for (auto EncounterInstance : GetRunningEncounterInstances())
    {
        if (!EncounterInstance)
            continue;

        EncounterInstance->RemoveActivePointProvider(PointProvider);

        for (auto& EventRuntime : *(TMap<const FFortAthenaLivingWorldEvent*, FEventRuntime>*)((uint8*)EncounterInstance + GetEncounterEventRuntimesOffset()))
        {
            for (int32 EventDataRuntimeIndex = 0; EventDataRuntimeIndex < EventRuntime.Value.EventDataRuntimes.Num(); EventDataRuntimeIndex++)
            {
                auto& EventDataRuntime = ((FEventRuntime&)EventRuntime.Value).GetEventDataRuntime(EventDataRuntimeIndex);

                for (int32 Index = EventDataRuntime.PointProviders.Num() - 1; Index >= 0; Index--)
                {
                    if (EventDataRuntime.PointProviders[Index].GetObject() == PointProvider.GetObject())
                        EventDataRuntime.PointProviders.RemoveAt(Index);
                }
            }
        }
    }
}

EPointProviderEnableResult (*UFortAthenaLivingWorldManager::GetNativeRequestEnablePointProvider())(UFortAthenaLivingWorldManager*, const FScriptInterface*)
{
    static auto RequestEnablePointProvider = Anchor::Optional<EPointProviderEnableResult (*)(UFortAthenaLivingWorldManager*, const FScriptInterface*)>(TEXT("UFortAthenaLivingWorldManager::RequestEnablePointProvider"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:RequestEnablePointProvider"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/LagerRuntime.Default__FortAthenaLivingWorldLightStaticPointProvider"), TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface"))
        .Find("mov [rdx+0x*], rax")
        .Find("call 0x*")
        .Target()
        .Get();

    return RequestEnablePointProvider;
}

void (*UFortAthenaLivingWorldManager::GetNativeDisablePointProvider())(UFortAthenaLivingWorldManager*, const FScriptInterface*)
{
    static auto DisablePointProvider = Anchor::Optional<void (*)(UFortAthenaLivingWorldManager*, const FScriptInterface*)>(TEXT("UFortAthenaLivingWorldManager::DisablePointProvider"))
        .If(GetNativeRequestEnablePointProvider() != nullptr)
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface:DisablePointProvider"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/LagerRuntime.Default__FortAthenaLivingWorldLightStaticPointProvider"), TEXT("/Script/LagerRuntime.FortAthenaLivingWorldPointProviderInterface"))
        .Find("mov [rdx+0x*], rax")
        .Find("call 0x*")
        .Target()
        .Get();

    return DisablePointProvider;
}

void UFortAthenaLivingWorldManager::TickGridReadinessGate()
{
    static auto GridReadinessGate = StaticClass()->FindPropertyByName(FName(TEXT("GridReadinessGate")));
    static auto GateStruct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldGridReadinessGate"));
    static auto CellStruct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortSpatialCellIndex"));
    static auto CellStateStruct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.LivingWorldGridCellReadinessState"));
    static auto PendingGridCells = GateStruct ? GateStruct->FindPropertyByName(FName(TEXT("PendingGridCells"))) : nullptr;
    static auto ActiveChecks = CellStateStruct ? CellStateStruct->FindPropertyByName(FName(TEXT("ActiveChecks"))) : nullptr;

    if (!GridReadinessGate || !CellStruct || !PendingGridCells || !ActiveChecks || !GetNativeDisablePointProvider())
        return;

    static auto CancelCheckSlot = Anchor::Slot(TEXT("UFortAthenaLivingWorldGridReadinessCheck::CancelCheck"))
        .At((const void*)GetNativeDisablePointProvider())
        .Find("lea rcx, [r*+0x*]; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call [rax+0x*]", 2)
        .Get();
    static auto ValueAlignment = CellStateStruct->GetMinAlignment();
    static auto ValueOffset = (CellStruct->GetPropertiesSize() + ValueAlignment - 1) & ~(ValueAlignment - 1);
    static auto Layout = FScriptSet::GetScriptLayout(ValueOffset + CellStateStruct->GetPropertiesSize(), ValueAlignment);

    if (CancelCheckSlot <= 0)
        return;

    auto& Elements = *PendingGridCells->ContainerPtrToValuePtr<FScriptSet>(GridReadinessGate->ContainerPtrToValuePtr<void>(this));
    TArray<UObject*> Checks;

    for (int32 Index = 0; Index < Elements.GetMaxIndex(); Index++)
    {
        if (Elements.IsValidIndex(Index))
            Checks.Append(*ActiveChecks->ContainerPtrToValuePtr<TArray<UObject*>>(Elements.GetData(Index, Layout) + ValueOffset));
    }

    for (auto Check : Checks)
    {
        if (Check)
            (*(void (***)(UObject*))Check)[CancelCheckSlot / sizeof(void*) + 1](Check);
    }
}

void UFortAthenaLivingWorldManager::EnablePointProvider(const FScriptInterface& PointProvider)
{
    static auto PointProvidersProperty = StaticClass()->FindPropertyByName(FName(TEXT("PointProviders")));
    static auto NativeRequestEnablePointProvider = GetNativeRequestEnablePointProvider();

    if (!PointProvider.GetObject() || !PointProvider.GetInterface() || !IsLivingWorldEnabled() || !GetOwner()->HasAuthority())
        return;

    if (NativeRequestEnablePointProvider)
    {
        NativeRequestEnablePointProvider(this, &PointProvider);
        return;
    }

    auto& PointProviders = *PointProvidersProperty->ContainerPtrToValuePtr<TArray<FScriptInterface>>(this);

    for (auto& RegisteredPointProvider : PointProviders)
    {
        if (RegisteredPointProvider.GetObject() == PointProvider.GetObject())
            return;
    }

    PointProviders.Add(PointProvider);

    AddPointProviderToEventRuntime(PointProvider);
}

void UFortAthenaLivingWorldManager::DisablePointProvider(const FScriptInterface& PointProvider)
{
    static auto PointProvidersProperty = StaticClass()->FindPropertyByName(FName(TEXT("PointProviders")));
    static auto NativeDisablePointProvider = GetNativeDisablePointProvider();

    if (!PointProvider.GetObject() || !PointProvider.GetInterface() || !GetOwner()->HasAuthority())
        return;

    if (NativeDisablePointProvider)
    {
        NativeDisablePointProvider(this, &PointProvider);
        return;
    }

    auto& PointProviders = *PointProvidersProperty->ContainerPtrToValuePtr<TArray<FScriptInterface>>(this);

    for (int32 Index = PointProviders.Num() - 1; Index >= 0; Index--)
    {
        if (PointProviders[Index].GetObject() == PointProvider.GetObject())
            PointProviders.RemoveAt(Index);
    }

    RemovePointProviderFromEventRuntime(PointProvider);

    for (int32 Index = GetPendingEventRequests().Num() - 1; Index >= 0 && FEventRequest::GetTypeSize() > 0; Index--)
    {
        if (GetPendingEventRequest(Index).PointProvider.GetObject() == PointProvider.GetObject())
            RemovePendingEventRequests(Index, 1);
    }
}

void UFortAthenaLivingWorldManager::RegisterStaticPointProviders()
{
    static auto StaticPointProviderClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldStaticPointProvider"));
    static auto StaticCachedLivingWorldManager = StaticPointProviderClass ? StaticPointProviderClass->FindPropertyByName(FName(TEXT("CachedLivingWorldManager"))) : nullptr;
    static auto PatrolCachedLivingWorldManager = AFortAthenaPatrolPathPointProvider::StaticClass() ? AFortAthenaPatrolPathPointProvider::StaticClass()->FindPropertyByName(FName(TEXT("CachedLivingWorldManager"))) : nullptr;
    static auto AddWorldPatrolPaths = GetAddWorldPatrolPaths();
    static FWeakObjectPtr RegisteredLivingWorldManager;

    if (!GetOwner()->HasAuthority())
        return;

    if (RegisteredLivingWorldManager.Get() == this && DETOUR_ORIGINAL(IFortAthenaLivingWorldPointProviderInterface, RegisterToLivingWorldManager) && !AddWorldPatrolPaths)
        return;

    RegisteredLivingWorldManager = this;

    TArray<AActor*> PointProviders;

    if (StaticCachedLivingWorldManager)
        UGameplayStatics::GetAllActorsOfClass(GetOwner(), StaticPointProviderClass, PointProviders);

    for (auto PointProvider : PointProviders)
        RegisterStaticPointProvider(PointProvider);

    TArray<AActor*> Volumes;

    if (AFortAthenaLivingWorldVolume::StaticClass())
        UGameplayStatics::GetAllActorsOfClass(GetOwner(), AFortAthenaLivingWorldVolume::StaticClass(), Volumes);

    for (auto Volume : Volumes)
        RegisterStaticPointProvider(Volume);

    if (AddWorldPatrolPaths)
        AddWorldPatrolPaths(this);

    TArray<AActor*> PatrolPathPointProviders;

    if (PatrolCachedLivingWorldManager)
        UGameplayStatics::GetAllActorsOfClass(GetOwner(), AFortAthenaPatrolPathPointProvider::StaticClass(), PatrolPathPointProviders);

    int32 RuntimePatrolPathPointProviders = 0;
    int32 WaitingPatrolPathPointProviders = 0;

    for (auto Actor : PatrolPathPointProviders)
    {
        auto PatrolPathPointProvider = (AFortAthenaPatrolPathPointProvider*)Actor;
        auto RuntimePatrolPath = AddWorldPatrolPaths && !PatrolPathPointProvider->GetAssociatedPatrolPath() ? PatrolPathPointProvider->GetRuntimePatrolPath() : nullptr;

        if (RuntimePatrolPath)
        {
            static auto bIsPatrolPathEnabled = (UBoolProperty*)RuntimePatrolPath->GetClass()->FindPropertyByName(FName(TEXT("bIsPatrolPathEnabled")));

            RuntimePatrolPathPointProviders++;

            if (*PatrolCachedLivingWorldManager->ContainerPtrToValuePtr<UFortAthenaLivingWorldManager*>(PatrolPathPointProvider) != this && bIsPatrolPathEnabled && !bIsPatrolPathEnabled->GetPropertyValue_InContainer(RuntimePatrolPath))
                WaitingPatrolPathPointProviders++;
        }

        RegisterStaticPointProvider(PatrolPathPointProvider);
    }

    static int32 LoggedRuntimePatrolPathPointProviders = 0;
    static int32 LoggedWaitingPatrolPathPointProviders = 0;

    if (Config::bLogLivingWorld && AddWorldPatrolPaths && (RuntimePatrolPathPointProviders != LoggedRuntimePatrolPathPointProviders || WaitingPatrolPathPointProviders != LoggedWaitingPatrolPathPointProviders))
    {
        LoggedRuntimePatrolPathPointProviders = RuntimePatrolPathPointProviders;
        LoggedWaitingPatrolPathPointProviders = WaitingPatrolPathPointProviders;

        UE_LOG(LogVelora, Log, TEXT("LivingWorld patrol paths: %d runtime point providers, %d wait for their path to be enabled, %d point providers registered"), RuntimePatrolPathPointProviders, WaitingPatrolPathPointProviders, GetPointProviders().Num());
    }
}

void UFortAthenaLivingWorldManager::RegisterStaticPointProvider(AActor* PointProvider)
{
    static auto StaticPointProviderClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldStaticPointProvider"));
    static auto StaticCachedLivingWorldManager = StaticPointProviderClass ? StaticPointProviderClass->FindPropertyByName(FName(TEXT("CachedLivingWorldManager"))) : nullptr;
    static auto bStaticStartEnabled = StaticPointProviderClass ? (UBoolProperty*)StaticPointProviderClass->FindPropertyByName(FName(TEXT("bStartEnabled"))) : nullptr;
    static auto bVolumeStartEnabled = AFortAthenaLivingWorldVolume::StaticClass() ? (UBoolProperty*)AFortAthenaLivingWorldVolume::StaticClass()->FindPropertyByName(FName(TEXT("bStartEnabled"))) : nullptr;
    static auto PatrolCachedLivingWorldManager = AFortAthenaPatrolPathPointProvider::StaticClass() ? AFortAthenaPatrolPathPointProvider::StaticClass()->FindPropertyByName(FName(TEXT("CachedLivingWorldManager"))) : nullptr;
    static auto AddWorldPatrolPaths = GetAddWorldPatrolPaths();

    if (!PointProvider || !GetOwner()->HasAuthority())
        return;

    if (StaticCachedLivingWorldManager && PointProvider->IsA(StaticPointProviderClass))
    {
        if (*StaticCachedLivingWorldManager->ContainerPtrToValuePtr<UFortAthenaLivingWorldManager*>(PointProvider) == this)
            return;

        if (bStaticStartEnabled && !bStaticStartEnabled->GetPropertyValue_InContainer(PointProvider))
        {
            *StaticCachedLivingWorldManager->ContainerPtrToValuePtr<UFortAthenaLivingWorldManager*>(PointProvider) = this;
            AddRegisteredPointProvider();
            return;
        }

        LivingWorldManagerRegisterPointProvider(PointProvider);
        return;
    }

    if (AFortAthenaLivingWorldVolume::StaticClass() && PointProvider->IsA(AFortAthenaLivingWorldVolume::StaticClass()))
    {
        auto Volume = (AFortAthenaLivingWorldVolume*)PointProvider;
        auto CachedLivingWorldManager = Volume->GetCachedLivingWorldManager();

        if (!CachedLivingWorldManager || *CachedLivingWorldManager == this)
            return;

        if (bVolumeStartEnabled && !bVolumeStartEnabled->GetPropertyValue_InContainer(Volume))
        {
            *CachedLivingWorldManager = this;
            return;
        }

        Volume->OnWorldFinishedInitialization(GetPlaylistContextTags());

        if (Volume->IsWaitingForNavigation())
            *CachedLivingWorldManager = this;

        return;
    }

    if (!PatrolCachedLivingWorldManager || !PointProvider->IsA(AFortAthenaPatrolPathPointProvider::StaticClass()))
        return;

    auto PatrolPathPointProvider = (AFortAthenaPatrolPathPointProvider*)PointProvider;
    auto& CachedLivingWorldManager = *PatrolCachedLivingWorldManager->ContainerPtrToValuePtr<UFortAthenaLivingWorldManager*>(PatrolPathPointProvider);
    auto RuntimePatrolPath = AddWorldPatrolPaths && !PatrolPathPointProvider->GetAssociatedPatrolPath() ? PatrolPathPointProvider->GetRuntimePatrolPath() : nullptr;

    if (CachedLivingWorldManager == this)
        return;

    if (RuntimePatrolPath)
    {
        static auto bIsPatrolPathEnabled = (UBoolProperty*)RuntimePatrolPath->GetClass()->FindPropertyByName(FName(TEXT("bIsPatrolPathEnabled")));

        if (!bIsPatrolPathEnabled || bIsPatrolPathEnabled->GetPropertyValue_InContainer(RuntimePatrolPath))
            LivingWorldManagerRegisterPointProvider(PatrolPathPointProvider);

        return;
    }

    auto AssociatedPatrolPath = PatrolPathPointProvider->GetAssociatedPatrolPath();

    if (DETOUR_ORIGINAL(IFortAthenaLivingWorldPointProviderInterface, RequestEnablePointProvider) && AssociatedPatrolPath && !PatrolPathPointProvider->GetbStartEnabled())
    {
        static auto bIsPatrolPathEnabled = (UBoolProperty*)AssociatedPatrolPath->GetClass()->FindPropertyByName(FName(TEXT("bIsPatrolPathEnabled")));

        if (PatrolPathPointProvider->GetbSyncStatusWithPatrolPath() && bIsPatrolPathEnabled && bIsPatrolPathEnabled->GetPropertyValue_InContainer(AssociatedPatrolPath))
            LivingWorldManagerRegisterPointProvider(PatrolPathPointProvider);
        else
            CachedLivingWorldManager = this;

        return;
    }

    if (PatrolPathPointProvider->GetbStartEnabled() && AssociatedPatrolPath)
        LivingWorldManagerRegisterPointProvider(PatrolPathPointProvider);
}

void (*UFortAthenaLivingWorldManager::GetAddWorldPatrolPaths())(UFortAthenaLivingWorldManager*)
{
    static auto AddWorldPatrolPaths = Anchor::Optional<void (*)(UFortAthenaLivingWorldManager*)>(TEXT("UFortAthenaLivingWorldManager::AddWorldPatrolPaths"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("mov rdx, *; lea rcx, [*+0x*]; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov rcx, rsi; call 0x*; mov rcx, rsi; call 0x*; mov rcx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("mov rdx, *; lea rcx, [*+0x*]; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov byte ptr [r*+0x*], *; mov rcx, r*; call 0x*; mov rcx, r*; call 0x*; mov rcx, [r*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov [rsi+0x*], r13b; mov rcx, rsi; call 0x*; mov rcx, rsi; call 0x*; mov rcx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov *[rdi+0x*], *; mov rcx, rdi; call 0x*; mov rcx, rdi; call 0x*; mov rcx, [rdi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("SpawnerDataLimiter"))))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [*+0x*]; mov rdx, *; call 0x*; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov [rsi+0x*], r12b; mov rcx, rsi; call 0x*; mov rcx, rsi; call 0x*; mov rcx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasPairLookups())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnCurrentPlaylistLoaded"))
        .Find("lea rcx, [r*+0x*]; call 0x*; mov rcx, r*; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Find("mov [r*+0x*], al; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return AddWorldPatrolPaths;
}
