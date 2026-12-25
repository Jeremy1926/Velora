#include "pch.h"
#include "NavigationSystem.h"
#include "Engine/World.h"
#include "Math/Vector.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UNavigationSystemV1::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/NavigationSystem.NavigationSystemV1"));

    return Class;
}

UNavigationSystemV1* UNavigationSystemV1::GetCurrent(UWorld* World)
{
    static auto NavigationSystem = UWorld::StaticClass()->FindPropertyByName(FName(TEXT("NavigationSystem")));

    return World ? Cast<UNavigationSystemV1>(*NavigationSystem->ContainerPtrToValuePtr<UObject*>(World)) : nullptr;
}

bool UNavigationSystemV1::ProjectPointToNavigation(const FVector& Point, const FNavAgentProperties& AgentProperties) const
{
    static auto ProjectPointToNavigation = Anchor::Function<bool (*)(const UNavigationSystemV1*, const TGameValue<FVector>&, void*, const TGameValue<FVector>&, const FNavAgentProperties&, void*)>(TEXT("UNavigationSystemV1::ProjectPointToNavigation"))
        .Native(TEXT("/Script/FortniteAI.FortAthenaAIEvaluator_Movement:EvaluateIsolatedIslandSteering"))
        .Find("mov [rsp+0x28], r13; mov [rsp+0x20], r14")
        .Find("call 0x*")
        .Target()
        .Get();

    alignas(16) uint8 OutLocation[64] = {};
    void* QueryFilter[2] = {};

    return ProjectPointToNavigation(this, Point, OutLocation, FVector(0.0f, 0.0f, 0.0f), AgentProperties, QueryFilter);
}

void UNavigationSystemV1::ProcessRegistrationCandidates()
{
    static auto ProcessRegistrationCandidates = Anchor::VirtualFunction<void (*)(UNavigationSystemV1*)>(TEXT("UNavigationSystemV1::ProcessRegistrationCandidates"))
        .String(TEXT("Auto generating navigation bounds: %s"))
        .Find("call [rax+0x*]; cmp dword ptr [r*+0x*], 0x0; jnz 0x*; cmp dword ptr [r*+0x*], 0x0; jle 0x*; mov rax, [r*]; mov rcx, r*; call [rax+0x*]")
        .Find("jle 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("Auto generating navigation bounds: %s"))
        .Find("call [rax+0x*]; cmp dword ptr [r*+0x*], 0x0; jnz 0x*; cmp dword ptr [r*+0x*], 0x0; jle 0x*; mov rcx, r*; mov rax, [r*]; call [rax+0x*]")
        .Find("jle 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("Auto generating navigation bounds: %s"))
        .Find("call [rax+0x*]")
        .Get();

    ProcessRegistrationCandidates(this);
}

void UNavigationSystemV1::SpawnMissingNavigationData()
{
    static auto SpawnMissingNavigationData = Anchor::VirtualFunction<void (*)(UNavigationSystemV1*)>(TEXT("UNavigationSystemV1::SpawnMissingNavigationData"))
        .String(TEXT("Auto generating navigation bounds: %s"))
        .Find("call [rax+0x*]; mov rax, [r*]; mov rcx, r*; call [rax+0x*]; cmp qword ptr [r*+0x*], 0x0")
        .Or()
        .String(TEXT("Auto generating navigation bounds: %s"))
        .Find("call [rax+0x*]; mov rcx, r*; mov rax, [r*]; call [rax+0x*]; cmp qword ptr [r*+0x*], 0x0")
        .Or()
        .String(TEXT("Auto generating navigation bounds: %s"))
        .Find("mov rcx, *; call 0x*; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    SpawnMissingNavigationData(this);
}

TArray<ANavigationData*>& UNavigationSystemV1::GetNavDataSet()
{
    static auto NavDataSet = GetClass()->FindPropertyByName(FName(TEXT("NavDataSet")));

    return *NavDataSet->ContainerPtrToValuePtr<TArray<ANavigationData*>>(this);
}

TArray<ANavigationData*>& UNavigationSystemV1::GetNavDataRegistrationQueue()
{
    static auto NavDataRegistrationQueue = GetClass()->FindPropertyByName(FName(TEXT("NavDataRegistrationQueue")));

    return *NavDataRegistrationQueue->ContainerPtrToValuePtr<TArray<ANavigationData*>>(this);
}
