#include "pch.h"
#include "FortGameStateComponent_Campsite.h"
#include "Engine/DataTable.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/GameStateBase.h"
#include "Athena/FortGameModeAthena.h"
#include "Items/FortItemDefinition.h"
#include "Items/FortLootPackage.h"
#include "Templates/Casts.h"
#include "HAL/IConsoleManager.h"
#include "Math/UnrealMathUtility.h"
#include "UObject/Class.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/Stack.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

static TArray<FName> ClaimedBotNames;

UClass* UFortGameStateComponent_Campsite::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CampsiteRuntime.FortGameStateComponent_Campsite"));

    return Class;
}

UFortGameStateComponent_Campsite* UFortGameStateComponent_Campsite::Get(const UObject* WorldContextObject)
{
    auto World = WorldContextObject && StaticClass() ? WorldContextObject->GetWorld() : nullptr;
    auto GameState = World ? (AActor*)World->GetGameState() : nullptr;

    return GameState ? (UFortGameStateComponent_Campsite*)GameState->FindComponentByClass(StaticClass()) : nullptr;
}

void UFortGameStateComponent_Campsite::BeginPlay()
{
    DETOUR(UFortGameStateComponent_Campsite, BeginPlay, Anchor::Hook()
        .If(StaticClass())
        .VirtualMatch(TEXT("/Script/Engine.Default__ActorComponent"), "mov [rsp+0x8], rbx; push rdi; sub rsp, 0x20; mov rax, [rcx+0x10]; mov rdi, rcx; mov ecx, [rax+0x*]; bt ecx, 0x12")
        .LogSlot(TEXT("UActorComponent::BeginPlay"))
        .Or()
        .If(StaticClass())
        .VirtualMatch(TEXT("/Script/Engine.Default__ActorComponent"), "push rbx; sub rsp, 0x20; mov rax, [rcx+0x10]; mov rbx, rcx; mov ecx, [rax+0x*]; bt ecx, 0x12")
        .LogSlot(TEXT("UActorComponent::BeginPlay"))
        .Or()
        .If(StaticClass())
        .VirtualMatch(TEXT("/Script/Engine.Default__ActorComponent"), "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov edx, [rax+0x*]; mov rbx, rcx; ror edx, 0x*; add edx, 0x*; bt edx, 0x12", "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov edx, [rax+0x*]; mov rbx, rcx; ror edx, 0x*; sub edx, 0x*; bt edx, 0x12", "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov rbx, rcx; mov edx, [rax+0x*]; ror edx, 0x*; *; bt edx, 0x12; jb 0x*; test dl, dl; js 0x*; mov edx, [0x*]", "push rbx; sub rsp, 0x20; mov rbx, rcx; mov rax, [rcx+0x*]; mov eax, [rax+0x*]; not eax; bt eax, 0x12; jb 0x*; test al, al; js 0x*; mov edx, [0x*]")
        .LogSlot(TEXT("UActorComponent::BeginPlay"))
        .Or()
        .If(StaticClass())
        .VirtualMatch(TEXT("/Script/Engine.Default__ActorComponent"), "push rbx; sub rsp, 0x20; mov *, *; mov *, *; mov e*, [rax+0x*]; *; *; bt edx, 0x12")
        .LogSlot(TEXT("UActorComponent::BeginPlay"))
        .Or()
        .If(StaticClass())
        .VirtualMatch(TEXT("/Script/Engine.Default__ActorComponent"), "push rbx; sub rsp, 0x20; mov rax, [rcx+0x10]; mov eax, [rax+0x*]; mov rbx, rcx; bt eax, 0x12")
        .LogSlot(TEXT("UActorComponent::BeginPlay"))
        .Or()
        .If(StaticClass())
        .VirtualMatch(TEXT("/Script/Engine.Default__ActorComponent"), "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov rbx, rcx; mov eax, [rax+0x*]; bt eax, 0x12; jb 0x*; not eax")
        .LogSlot(TEXT("UActorComponent::BeginPlay"))
        .Or()
        .If(StaticClass())
        .VirtualMatch(TEXT("/Script/Engine.Default__ActorComponent"), "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov eax, [rax+0x*]; mov rbx, rcx; bt eax, 0x12; jb 0x*; test al, al; js 0x*")
        .LogSlot(TEXT("UActorComponent::BeginPlay"))
        .Or()
        .If(StaticClass())
        .VirtualMatch(TEXT("/Script/Engine.Default__ActorComponent"), "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov eax, [rax+0x*]; mov rbx, rcx; bt eax, 0x12; jb 0x*; not eax; test al, al; js 0x*; mov edx, [0x*]")
        .LogSlot(TEXT("UActorComponent::BeginPlay"))
        .InVTable(TEXT("/Script/CampsiteRuntime.Default__FortGameStateComponent_Campsite")));

    Original();

    auto World = GetWorld();
    auto GameMode = World ? Cast<AFortGameModeAthena>(World->GetAuthGameMode()) : nullptr;
    auto OnPlaylistLootTablesAppliedDelegate = GameMode ? GameMode->GetOnPlaylistLootTablesAppliedDelegate() : nullptr;

    if (OnPlaylistLootTablesAppliedDelegate)
        OnPlaylistLootTablesAppliedDelegate->AddUObject(this, &UFortGameStateComponent_Campsite::CacheAllowedItemDefinitions);

    CacheAllowedItemDefinitions();
}

void UFortGameStateComponent_Campsite::CacheAllowedItemDefinitions()
{
    auto World = GetWorld();

    if (auto GameMode = World ? Cast<AFortGameModeAthena>(World->GetAuthGameMode()) : nullptr)
    {
        TArray<UDataTable*> LootPackageTables;
        GameMode->GetLootPackageDataTables(LootPackageTables);

        for (auto LootPackageTable : LootPackageTables)
        {
            if (!LootPackageTable)
                continue;

            for (auto& PackageRow : LootPackageTable->RowMap)
            {
                auto LootPackageData = (const FFortLootPackageData*)PackageRow.Value;

                if (!LootPackageData || LootPackageData->GetWeight() <= 0.0f || LootPackageData->GetCount() <= 0)
                    continue;

                GetAllowedItemDefinitions().Add(LootPackageData->GetItemDefinition().LoadSynchronous());
            }
        }
    }

    auto BlacklistedItemPaths = GetBlacklistedItemPaths();

    if (!BlacklistedItemPaths)
        return;

    for (auto& BlacklistedItemDefinition : GetBlacklistedItemDefinitions())
        BlacklistedItemPaths->AddUnique(BlacklistedItemDefinition.ToString());
}

void UFortGameStateComponent_Campsite::execClaimUnusedBotName(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UFortGameStateComponent_Campsite, execClaimUnusedBotName, Anchor::Hook()
        .If(StaticClass())
        .Exec(TEXT("/Script/CampsiteRuntime.FortGameStateComponent_Campsite:ClaimUnusedBotName"))
        .Find("setnz *; add [*+0x20], *; test rcx, rcx; jz *; call 0x*; add rsp, *; pop *; ret")
        .Or()
        .Exec(TEXT("/Script/CampsiteRuntime.FortGameStateComponent_Campsite:ClaimUnusedBotName"))
        .Find("setnz *; add [*+0x20], *; mov *, [rsp+0x*]; test *, *; jz *")
        .Optional()
        .InExec(TEXT("/Script/CampsiteRuntime.FortGameStateComponent_Campsite:ClaimUnusedBotName")));

    FString TemporaryBotName;
    auto& OutBotName = Stack.StepCompiledInRef<FString>(&TemporaryBotName);

    Stack.Code += !!Stack.Code;

    ClaimUnusedBotName(OutBotName);
}

void UFortGameStateComponent_Campsite::ClaimUnusedBotName(FString& OutBotName)
{
    static auto UseBotNames = IConsoleManager::Get().FindConsoleVariable(TEXT("Campsite.UseBotNames"));
    static auto BotNameDataTable = StaticClass()->FindPropertyByName(FName(TEXT("BotNameDataTable")));
    static auto BotNameDataAsset = StaticClass()->FindPropertyByName(FName(TEXT("BotNameDataAsset")));

    if ((UseBotNames && !UseBotNames->GetInt()) || !BotNameDataTable || !BotNameDataAsset)
        return;

    auto& DataTable = *BotNameDataTable->ContainerPtrToValuePtr<UDataTable*>(this);

    if (!DataTable)
    {
        auto NameDataAsset = BotNameDataAsset->ContainerPtrToValuePtr<TSoftObjectPtr<UObject>>(this)->LoadSynchronous();
        auto DefaultNameDataTable = NameDataAsset ? NameDataAsset->GetClass()->FindPropertyByName(FName(TEXT("DefaultNameDataTable"))) : nullptr;

        DataTable = DefaultNameDataTable ? DefaultNameDataTable->ContainerPtrToValuePtr<TSoftObjectPtr<UDataTable>>(NameDataAsset)->LoadSynchronous() : nullptr;
        ClaimedBotNames.Empty();
    }

    auto Name = DataTable && DataTable->RowStruct ? DataTable->RowStruct->FindPropertyByName(FName(TEXT("Name"))) : nullptr;

    if (!Name)
        return;

    TArray<FName> UnclaimedRowNames;

    for (auto& RowPair : DataTable->RowMap)
    {
        if (!ClaimedBotNames.Contains(RowPair.Key))
            UnclaimedRowNames.Add(RowPair.Key);
    }

    if (!UnclaimedRowNames.Num())
        return;

    const FName RowName = UnclaimedRowNames[FMath::RandHelper(UnclaimedRowNames.Num())];
    auto RowData = DataTable->RowMap.Find(RowName);

    ClaimedBotNames.Add(RowName);

    if (RowData && *RowData)
        OutBotName = *Name->ContainerPtrToValuePtr<FString>(*RowData);
}

TArray<AAbandonedCampsitePlacedSpawner*>& UFortGameStateComponent_Campsite::GetPlacedCampsiteSpawnPoints()
{
    static auto PlacedCampsiteSpawnPoints = StaticClass()->FindPropertyByName(FName(TEXT("PlacedCampsiteSpawnPoints")));

    return *PlacedCampsiteSpawnPoints->ContainerPtrToValuePtr<TArray<AAbandonedCampsitePlacedSpawner*>>(this);
}

TSet<UFortItemDefinition*>& UFortGameStateComponent_Campsite::GetAllowedItemDefinitions()
{
    static auto AllowedItemDefinitions = StaticClass()->FindPropertyByName(FName(TEXT("AllowedItemDefinitions")));

    return *AllowedItemDefinitions->ContainerPtrToValuePtr<TSet<UFortItemDefinition*>>(this);
}

TArray<TSoftObjectPtr<UFortItemDefinition>>& UFortGameStateComponent_Campsite::GetBlacklistedItemDefinitions()
{
    static auto BlacklistedItemDefinitions = StaticClass()->FindPropertyByName(FName(TEXT("BlacklistedItemDefinitions")));

    return *BlacklistedItemDefinitions->ContainerPtrToValuePtr<TArray<TSoftObjectPtr<UFortItemDefinition>>>(this);
}

TArray<FString>* UFortGameStateComponent_Campsite::GetBlacklistedItemPaths()
{
    static auto BlacklistedItemPaths = StaticClass()->FindPropertyByName(FName(TEXT("BlacklistedItemPaths"))) ? StaticClass()->FindPropertyByName(FName(TEXT("BlacklistedItemPaths"))) : StaticClass()->FindPropertyByName(FName(TEXT("DenyListItemPaths")));

    return BlacklistedItemPaths ? BlacklistedItemPaths->ContainerPtrToValuePtr<TArray<FString>>(this) : nullptr;
}
