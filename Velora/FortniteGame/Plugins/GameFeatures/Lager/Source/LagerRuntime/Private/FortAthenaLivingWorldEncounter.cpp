#include "pch.h"
#include "FortAthenaLivingWorldEncounter.h"
#include "FortAthenaLivingWorldManager.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "UObject/Class.h"
#include "UObject/Stack.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UScriptStruct* FFortAthenaLivingWorldEncounterStage::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounterStage"));

    return Struct;
}

int32 FFortAthenaLivingWorldEncounterStage::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

TSoftObjectPtr<UDataTable>& FFortAthenaLivingWorldEncounterStage::GetEventTable()
{
    static auto EventTable = StaticStruct()->FindPropertyByName(FName(TEXT("EventTable")));
    static auto SoftDataRegistryOrTable = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/DataRegistry.SoftDataRegistryOrTable"));

    if (SoftDataRegistryOrTable && EventTable->GetSize() == SoftDataRegistryOrTable->GetPropertiesSize())
    {
        static auto Table = SoftDataRegistryOrTable->FindPropertyByName(FName(TEXT("Table")));

        return *Table->ContainerPtrToValuePtr<TSoftObjectPtr<UDataTable>>(EventTable->ContainerPtrToValuePtr<void>(this));
    }

    return *EventTable->ContainerPtrToValuePtr<TSoftObjectPtr<UDataTable>>(this);
}

bool FFortAthenaLivingWorldEncounterStage::GetbUseDataRegistry()
{
    static auto EventTable = StaticStruct()->FindPropertyByName(FName(TEXT("EventTable")));
    static auto SoftDataRegistryOrTable = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/DataRegistry.SoftDataRegistryOrTable"));
    static auto bUseDataRegistry = SoftDataRegistryOrTable && EventTable->GetSize() == SoftDataRegistryOrTable->GetPropertiesSize() ? SoftDataRegistryOrTable->FindPropertyByName(FName(TEXT("bUseDataRegistry"))) : nullptr;

    return bUseDataRegistry && *bUseDataRegistry->ContainerPtrToValuePtr<bool>(EventTable->ContainerPtrToValuePtr<void>(this));
}

void (*FFortAthenaLivingWorldEncounterStage::GetForEachRegistryEvent())(void*, const FString&, void*)
{
    static auto ForEachRegistryEvent = Anchor::Function<void (*)(void*, const FString&, void*)>(TEXT("FSoftDataRegistryOrTable::ForEachItem"))
        .If(UE::CompactSet::IsEnabled())
        .String(TEXT("UFortAthenaLivingWorldManager::InitializeEventFromTable"))
        .Find("mov rcx, r*; mov rdx, r*; mov r8, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return ForEachRegistryEvent;
}

void FFortAthenaLivingWorldEncounterStage::AddRegistryEvent(TArray<FFortAthenaLivingWorldEvent*>* Events, const FName* EventName, FFortAthenaLivingWorldEvent* Event)
{
    Events->Add(Event);
}

void FFortAthenaLivingWorldEncounterStage::GetRegistryEvents(TArray<FFortAthenaLivingWorldEvent*>& OutEvents)
{
    static auto ForEachRegistryEvent = GetForEachRegistryEvent();
    static auto EventTable = StaticStruct()->FindPropertyByName(FName(TEXT("EventTable")));

    if (!ForEachRegistryEvent)
        return;

    struct
    {
        void (*Function)(TArray<FFortAthenaLivingWorldEvent*>*, const FName*, FFortAthenaLivingWorldEvent*);
        TArray<FFortAthenaLivingWorldEvent*>* Events;
    } EventFunction{ &AddRegistryEvent, &OutEvents };

    ForEachRegistryEvent(EventTable->ContainerPtrToValuePtr<void>(this), FString(TEXT("UFortAthenaLivingWorldManager::UpdateEncounterInstances")), &EventFunction);
}

FScalableFloat& FFortAthenaLivingWorldEncounterStage::GetMaximumConcurrentNumberOfAI()
{
    static auto MaximumConcurrentNumberOfAI = StaticStruct()->FindPropertyByName(FName(TEXT("MaximumConcurrentNumberOfAI")));

    return *MaximumConcurrentNumberOfAI->ContainerPtrToValuePtr<FScalableFloat>(this);
}

UClass* UFortAthenaLivingWorldEncounter::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounter"));

    return Class;
}

FScalableFloat& UFortAthenaLivingWorldEncounter::GetIntervalBetweenEventGeneration()
{
    static auto IntervalBetweenEventGeneration = GetClass()->FindPropertyByName(FName(TEXT("IntervalBetweenEventGeneration")));

    return *IntervalBetweenEventGeneration->ContainerPtrToValuePtr<FScalableFloat>(this);
}

TRuntimeSizedArray<FFortAthenaLivingWorldEncounterStage>& UFortAthenaLivingWorldEncounter::GetStages()
{
    static auto Stages = GetClass()->FindPropertyByName(FName(TEXT("Stages")));

    return *Stages->ContainerPtrToValuePtr<TRuntimeSizedArray<FFortAthenaLivingWorldEncounterStage>>(this);
}

UClass* UFortAthenaLivingWorldEncounterInstance::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounterInstance"));

    return Class;
}

bool UFortAthenaLivingWorldEncounterInstance::HasEventRuntimeAnchors()
{
    static auto Definition = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounterDefinition"));
    static auto StageOwner = Definition ? (UStruct*)Definition : (UStruct*)UFortAthenaLivingWorldEncounter::StaticClass();
    static auto Stage = FFortAthenaLivingWorldEncounterStage::StaticStruct();
    static auto bHasStages = StageOwner && StageOwner->FindPropertyByName(FName(TEXT("Stages"))) && StageOwner->FindPropertyByName(FName(TEXT("IntervalBetweenEventGeneration"))) && Stage && Stage->FindPropertyByName(FName(TEXT("EventTable")));
    static auto bHasProperties = StaticClass() && StaticClass()->FindPropertyByName(FName(TEXT("EncounterDefinition"))) && StaticClass()->FindPropertyByName(FName(TEXT("AllowedPointProviders"))) && StaticClass()->FindPropertyByName(FName(TEXT("RegisteredPointProviders"))) && StaticClass()->FindPropertyByName(FName(TEXT("CurrentStageIndex"))) && StaticClass()->FindPropertyByName(FName(TEXT("bIsPaused")));

    static auto bHasRegistryEvents = !UE::CompactSet::IsEnabled() || (const void*)FFortAthenaLivingWorldEncounterStage::GetForEachRegistryEvent() != (const void*)&Anchor::Private::NullFunction;

    return bHasStages && bHasProperties && bHasRegistryEvents && GetCategoryOffset() > 0 && GetLastGenerationTimeOffset() > 0;
}

int32 UFortAthenaLivingWorldEncounterInstance::GetTotalActorCount()
{
    auto World = GetWorld();
    auto GameState = World ? World->GetGameState() : nullptr;
    auto LivingWorldManager = GameState ? (UFortAthenaLivingWorldManager*)GameState->FindComponentByClass(UFortAthenaLivingWorldManager::StaticClass()) : nullptr;

    return LivingWorldManager ? LivingWorldManager->GetTotalEncounterInstanceActorCount(this) : 0;
}

void UFortAthenaLivingWorldEncounterInstance::execGetTotalActorCount(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortAthenaLivingWorldEncounterInstance, execGetTotalActorCount, Anchor::Hook()
        .If(UFortAthenaLivingWorldManager::FLivingWorldEventInstance::GetEncounterInstanceOffset() > 0)
        .StubExec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounterInstance:GetTotalActorCount"))
        .Optional()
        .InExec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounterInstance:GetTotalActorCount")));

    Stack.Code += !!Stack.Code;

    *(int32*)Z_Param__Result = GetTotalActorCount();
}

void UFortAthenaLivingWorldEncounterInstance::TryAddActivePointProvider(const FScriptInterface& PointProvider)
{
    auto& RegisteredPointProviders = GetRegisteredPointProviders();

    for (auto& OriginalPointProvider : GetOriginalPointProviders())
    {
        if (OriginalPointProvider.GetObject() != PointProvider.GetObject())
            continue;

        for (auto& RegisteredPointProvider : RegisteredPointProviders)
        {
            if (RegisteredPointProvider.GetObject() == PointProvider.GetObject())
                return;
        }

        RegisteredPointProviders.Add(PointProvider);
        return;
    }
}

void UFortAthenaLivingWorldEncounterInstance::RemoveActivePointProvider(const FScriptInterface& PointProvider)
{
    auto& RegisteredPointProviders = GetRegisteredPointProviders();

    for (int32 Index = 0; Index < RegisteredPointProviders.Num(); Index++)
    {
        if (RegisteredPointProviders[Index].GetObject() == PointProvider.GetObject())
        {
            RegisteredPointProviders.RemoveAt(Index);
            return;
        }
    }
}

TSoftObjectPtr<UFortAthenaLivingWorldEncounter>& UFortAthenaLivingWorldEncounterInstance::GetEncounterDefinition()
{
    static auto EncounterDefinition = GetClass()->FindPropertyByName(FName(TEXT("EncounterDefinition")));

    return *EncounterDefinition->ContainerPtrToValuePtr<TSoftObjectPtr<UFortAthenaLivingWorldEncounter>>(this);
}

FScalableFloat* UFortAthenaLivingWorldEncounterInstance::GetIntervalBetweenEventGeneration()
{
    static auto Definition = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounterDefinition"));

    if (Definition)
    {
        static auto EncounterDefinition = GetClass()->FindPropertyByName(FName(TEXT("EncounterDefinition")));
        static auto IntervalBetweenEventGeneration = Definition->FindPropertyByName(FName(TEXT("IntervalBetweenEventGeneration")));

        return IntervalBetweenEventGeneration->ContainerPtrToValuePtr<FScalableFloat>(EncounterDefinition->ContainerPtrToValuePtr<void>(this));
    }

    auto Encounter = GetEncounterDefinition().LoadSynchronous();

    return Encounter ? &Encounter->GetIntervalBetweenEventGeneration() : nullptr;
}

TRuntimeSizedArray<FFortAthenaLivingWorldEncounterStage>* UFortAthenaLivingWorldEncounterInstance::GetStages()
{
    static auto Definition = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounterDefinition"));

    if (Definition)
    {
        static auto EncounterDefinition = GetClass()->FindPropertyByName(FName(TEXT("EncounterDefinition")));
        static auto Stages = Definition->FindPropertyByName(FName(TEXT("Stages")));

        return Stages->ContainerPtrToValuePtr<TRuntimeSizedArray<FFortAthenaLivingWorldEncounterStage>>(EncounterDefinition->ContainerPtrToValuePtr<void>(this));
    }

    auto Encounter = GetEncounterDefinition().LoadSynchronous();

    return Encounter ? &Encounter->GetStages() : nullptr;
}

TArray<FScriptInterface>& UFortAthenaLivingWorldEncounterInstance::GetOriginalPointProviders()
{
    static auto OriginalPointProviders = GetClass()->FindPropertyByName(FName(TEXT("OriginalPointProviders")));
    static auto AllowedPointProviders = GetClass()->FindPropertyByName(FName(TEXT("AllowedPointProviders")));

    return *(OriginalPointProviders ? OriginalPointProviders : AllowedPointProviders)->ContainerPtrToValuePtr<TArray<FScriptInterface>>(this);
}

TArray<FScriptInterface>& UFortAthenaLivingWorldEncounterInstance::GetRegisteredPointProviders()
{
    static auto RegisteredPointProviders = GetClass()->FindPropertyByName(FName(TEXT("RegisteredPointProviders")));

    return *RegisteredPointProviders->ContainerPtrToValuePtr<TArray<FScriptInterface>>(this);
}

AActor* UFortAthenaLivingWorldEncounterInstance::GetActorDensityReservoir()
{
    static auto ActorDensityReservoir = GetClass()->FindPropertyByName(FName(TEXT("ActorDensityReservoir")));

    return *ActorDensityReservoir->ContainerPtrToValuePtr<AActor*>(this);
}

int32 UFortAthenaLivingWorldEncounterInstance::GetCategoryOffset()
{
    static auto Category = Anchor::Offset(TEXT("UFortAthenaLivingWorldEncounterInstance::Category"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov rdx, rax; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, *; mov [rsp+0x20], rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, *; mov [rsp+0x20], rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x20], rax; mov r8, *; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; lea rdx, [*]; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x20], rax; mov r8, *; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, *; mov [rsp+0x20], rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; lea rdx, [*]; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x20], rax; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov [rsp+0x20], *; mov r8, *; lea rdx, [*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x20], rax; mov r8, *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov [rsp+0x20], dil")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; xor r12d, r12d; cmp dword ptr [*+0x*], 0x4")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov [rsp+0x20], dil")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp dword ptr [*+0x*], 0x4")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov [rsp+0x20], dil")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; xor r13d, r13d; cmp dword ptr [*+0x*], 0x4")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov [rsp+0x20], dil")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x30], dl")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp dword ptr [*+0x*], 0x4")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("setnz [rsp+0x20]")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x30], bpl")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x30], bpl")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("setnz [rsp+0x20]")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x30], bpl")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x30], r15b")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("setnz [rsp+0x20]")
        .Find("call 0x*")
        .Target()
        .Find("mov [rsp+0x30], cl")
        .Find("call 0x*")
        .Target()
        .Find("mov [rcx+0x*], rdx")
        .Disp();

    return (int32)Category;
}

FFortAthenaLivingWorldCategory*& UFortAthenaLivingWorldEncounterInstance::GetCategory()
{
    return *(FFortAthenaLivingWorldCategory**)((uint8*)this + GetCategoryOffset());
}

int32& UFortAthenaLivingWorldEncounterInstance::GetCurrentStageIndex()
{
    static auto CurrentStageIndex = GetClass()->FindPropertyByName(FName(TEXT("CurrentStageIndex")));

    return *CurrentStageIndex->ContainerPtrToValuePtr<int32>(this);
}

int32 UFortAthenaLivingWorldEncounterInstance::GetLastGenerationTimeOffset()
{
    static auto LastGenerationTime = Anchor::Offset(TEXT("UFortAthenaLivingWorldEncounterInstance::LastGenerationTime"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounterInstance:RequestEventGeneration"))
        .Find("and dword ptr [rbx+0x*], 0x0")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldEncounterInstance:RequestEventGeneration"))
        .Find("mov dword ptr [rsi+0x*], 0x0")
        .Disp();

    return (int32)LastGenerationTime;
}

float& UFortAthenaLivingWorldEncounterInstance::GetLastGenerationTime()
{
    return *(float*)((uint8*)this + GetLastGenerationTimeOffset());
}

bool UFortAthenaLivingWorldEncounterInstance::GetbIsPaused()
{
    static auto bIsPaused = GetClass()->FindPropertyByName(FName(TEXT("bIsPaused")));

    return *bIsPaused->ContainerPtrToValuePtr<bool>(this);
}

FMulticastScriptDelegate& UFortAthenaLivingWorldEncounterInstance::GetOnActorSpawned()
{
    static auto OnActorSpawned = GetClass()->FindPropertyByName(FName(TEXT("OnActorSpawned")));

    return *OnActorSpawned->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this);
}

void* UFortAthenaLivingWorldEncounterInstance::GetEventRuntimeDataMap()
{
    static auto EventRuntimeDataMap = Anchor::Offset(TEXT("UFortAthenaLivingWorldEncounterInstance::EventRuntimeDataMap"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov rdx, rax; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rdx, [*+0x*]; mov rcx, *; call 0x*; mov r8, [rsp+0x*]; lea r9, [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rdx, [*+0x*]; mov rcx, *; call 0x*; mov r8, [rsp+0x*]; lea r9, [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rdx, [*+0x*]; mov rcx, *; call 0x*; mov r8, [rbp-0x*]; lea r9, [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; lea rdx, [*]; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rdx, [*+0x*]; mov rcx, *; call 0x*; mov r8, [rbp-0x*]; lea r9, [*+0x*]")
        .Disp();

    return (uint8*)this + EventRuntimeDataMap;
}
