#include "pch.h"
#include "NavigationSystem.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "Scanner.h"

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
