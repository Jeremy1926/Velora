#include "pch.h"
#include "Components/FortControllerComponent_InventoryService.h"
#include "FortKismetLibrary.h"
#include "GameDataBR.h"
#include "FortAssetManager.h"
#include "GameplayEffectTypes.h"
#include "Items/FortResourceItemDefinition.h"
#include "Pawns/FortPawn.h"
#include "Player/FortPlayerController.h"
#include "Containers/UnrealString.h"
#include "Engine/CurveTable.h"
#include "GameFramework/Controller.h"
#include "HAL/IConsoleManager.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/SoftObjectPtr.h"
#include "Scanner.h"

UClass* UFortControllerComponent_InventoryService::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService"));
    static auto GlobalCurrencyClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortControllerComponent_GlobalCurrency"));

    return Class ? Class : GlobalCurrencyClass;
}

UCurveTable* UFortControllerComponent_InventoryService::GetDefaultCurrencyPayoutTable()
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetDefaultCurrencyPayoutTable")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetDefaultCurrencyPayoutTable"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetDefaultCurrencyPayoutTable")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetDefaultCurrencyPayoutTable"))
        .Find("setnz *; add r*, r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetDefaultCurrencyPayoutTable"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *; call 0x*; mov rcx, rax; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_GlobalCurrency:GetDefaultCurrencyPayoutTable"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *; call 0x*; mov rcx, rax; call 0x*")
        .Get();

    if (bInlined)
    {
        auto GameDataBR = UFortAssetManager::Get().GetGameDataBR();
        static auto DefaultCurrencyPayoutTable = GameDataBR ? GameDataBR->GetClass()->FindPropertyByName(FName(TEXT("DefaultCurrencyPayoutTable"))) : nullptr;

        return GameDataBR && DefaultCurrencyPayoutTable ? DefaultCurrencyPayoutTable->ContainerPtrToValuePtr<TSoftObjectPtr<UCurveTable>>(GameDataBR)->LoadSynchronous() : nullptr;
    }

    static auto GetDefaultCurrencyPayoutTable = Anchor::Optional<UCurveTable* (*)()>(TEXT("UFortControllerComponent_InventoryService::GetDefaultCurrencyPayoutTable"))
        .Native(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetDefaultCurrencyPayoutTable"))
        .Get();

    return GetDefaultCurrencyPayoutTable ? GetDefaultCurrencyPayoutTable() : nullptr;
}

UFortResourceItemDefinition* UFortControllerComponent_InventoryService::GetDefaultGlobalCurrencyItemDefinition()
{
    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetDefaultGlobalCurrencyItemDefinition"))
        .Find("setnz *; add r*, r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetDefaultGlobalCurrencyItemDefinition"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *; call 0x*; lea rcx, [rax+0x*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_GlobalCurrency:GetDefaultGlobalCurrencyItemDefinition"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *; call 0x*; lea rcx, [rax+0x*]; call 0x*")
        .Get();

    if (bInlined)
    {
        auto GameDataBR = UFortAssetManager::Get().GetGameDataBR();
        static auto DefaultGlobalCurrencyItemDefinition = GameDataBR ? GameDataBR->GetClass()->FindPropertyByName(FName(TEXT("DefaultGlobalCurrencyItemDefinition"))) : nullptr;

        return GameDataBR && DefaultGlobalCurrencyItemDefinition ? DefaultGlobalCurrencyItemDefinition->ContainerPtrToValuePtr<TSoftObjectPtr<UFortResourceItemDefinition>>(GameDataBR)->LoadSynchronous() : nullptr;
    }

    static auto GetDefaultGlobalCurrencyItemDefinition = Anchor::Optional<UFortResourceItemDefinition* (*)()>(TEXT("UFortControllerComponent_InventoryService::GetDefaultGlobalCurrencyItemDefinition"))
        .Native(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetDefaultGlobalCurrencyItemDefinition"))
        .Get();

    return GetDefaultGlobalCurrencyItemDefinition ? GetDefaultGlobalCurrencyItemDefinition() : nullptr;
}

UFortControllerComponent_InventoryService* UFortControllerComponent_InventoryService::GetInventoryServiceComponent(AFortPlayerController* FortPC)
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetInventoryServiceComponent")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetInventoryServiceComponent"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetInventoryServiceComponent"))
        .Find("setnz *; add r*, r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetInventoryServiceComponent"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [*+0x*]; jmp 0x*; xor eax, eax")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_GlobalCurrency:GetGlobalCurrencyComponent"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [*+0x*]; jmp 0x*; xor eax, eax")
        .Get();

    if (bInlined)
        return FortPC ? (UFortControllerComponent_InventoryService*)FortPC->FindComponentByClass(StaticClass()) : nullptr;

    static auto GetInventoryServiceComponent = Anchor::Optional<UFortControllerComponent_InventoryService* (*)(AFortPlayerController*)>(TEXT("UFortControllerComponent_InventoryService::GetInventoryServiceComponent"))
        .Native(TEXT("/Script/FortniteGame.FortControllerComponent_InventoryService:GetInventoryServiceComponent"))
        .Get();

    return GetInventoryServiceComponent && FortPC ? GetInventoryServiceComponent(FortPC) : nullptr;
}

int32 UFortControllerComponent_InventoryService::GetCurrencyPayoutsValueForRow(const FName& RowName, float EvalInput)
{
    auto CurrencyPayoutTable = GetDefaultCurrencyPayoutTable();

    if (!CurrencyPayoutTable)
        return 0;

    static auto Value = FScalableFloat::StaticStruct()->FindPropertyByName(FName(TEXT("Value")));
    static auto Curve = FScalableFloat::StaticStruct()->FindPropertyByName(FName(TEXT("Curve")));
    static auto RegistryType = FScalableFloat::StaticStruct()->FindPropertyByName(FName(TEXT("RegistryType")));

    TArray<uint8> CurrencyPayout;
    CurrencyPayout.AddUninitialized(FScalableFloat::StaticStruct()->GetPropertiesSize());
    memset(CurrencyPayout.GetData(), 0, CurrencyPayout.Num());

    auto& CurrencyPayoutCurve = *Curve->ContainerPtrToValuePtr<FCurveTableRowHandle>(CurrencyPayout.GetData());

    *Value->ContainerPtrToValuePtr<float>(CurrencyPayout.GetData()) = 1.0f;
    CurrencyPayoutCurve = FCurveTableRowHandle{ CurrencyPayoutTable, RowName };

    const float Payout = ((FScalableFloat*)CurrencyPayout.GetData())->GetValueAtLevel(EvalInput);

    if (RegistryType)
        return CurrencyPayoutTable->FindCurve(RowName, TEXT("UFortControllerComponent_InventoryService::GetCurrencyPayoutsValueForRow")) ? (int32)Payout : 0;

    return *(const void* const*)(&CurrencyPayoutCurve + 1) ? (int32)Payout : 0;
}

void UFortControllerComponent_InventoryService::GenerateCurrencyOnPawnDeath(AFortPawn* KilledPawn, AController* KillerController, const FName& CurrencyPayoutRowName)
{
    static auto DropCurrencyOnPawnDeath = IConsoleManager::Get().FindConsoleVariable(TEXT("Athena.DropCurrencyOnPawnDeath"));

    auto GlobalCurrencyItemDefinition = GetDefaultGlobalCurrencyItemDefinition();
    const int32 Amount = DropCurrencyOnPawnDeath && GlobalCurrencyItemDefinition ? GetCurrencyPayoutsValueForRow(CurrencyPayoutRowName, 1.0f) : 0;

    if (!KilledPawn || Amount <= 0)
        return;

    if (DropCurrencyOnPawnDeath->GetInt())
    {
        if (auto InventoryService = GetInventoryServiceComponent(Cast<AFortPlayerController>(KillerController)))
            InventoryService->GiveGlobalCurrency(Amount);

        return;
    }

    UFortKismetLibrary::K2_SpawnPickupInWorld(KilledPawn, GlobalCurrencyItemDefinition, Amount, KilledPawn->GetActorLocation(), FVector(0.0f, 0.0f, 0.0f), 0, true);
}

void UFortControllerComponent_InventoryService::GiveGlobalCurrency(int32 Amount)
{
    auto PlayerController = Cast<AFortPlayerController>(GetOwner());
    auto GlobalCurrencyItemDefinition = GetDefaultGlobalCurrencyItemDefinition();

    if (!PlayerController || !GlobalCurrencyItemDefinition || Amount <= 0)
        return;

    UFortKismetLibrary::K2_GiveItemToPlayer(PlayerController, GlobalCurrencyItemDefinition, Amount);

    GetTotalCurrencyEarnedInMatch() += Amount;
}

FScalableFloat& UFortControllerComponent_InventoryService::GetShouldDropCurrencyOnDeath()
{
    static auto ShouldDropCurrencyOnDeath = GetClass()->FindPropertyByName(FName(TEXT("ShouldDropCurrencyOnDeath")));

    return *ShouldDropCurrencyOnDeath->ContainerPtrToValuePtr<FScalableFloat>(this);
}

int32& UFortControllerComponent_InventoryService::GetTotalCurrencyEarnedInMatch()
{
    static auto TotalCurrencyEarnedData = GetClass()->FindPropertyByName(FName(TEXT("TotalCurrencyEarnedData")));
    static auto CurrencyTrackedData = TotalCurrencyEarnedData ? TotalCurrencyEarnedData : GetClass()->FindPropertyByName(FName(TEXT("GlobalCurrencyTrackedData")));
    static auto TotalCurrencyEarnedInMatch = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.GlobalCurrencyTrackedData")))->FindPropertyByName(FName(TEXT("TotalCurrencyEarnedInMatch")));

    return *TotalCurrencyEarnedInMatch->ContainerPtrToValuePtr<int32>(CurrencyTrackedData->ContainerPtrToValuePtr<void>(this));
}
