#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator_ReloadWeapon.h"
#include "AI/FortAthenaAIBotController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "Items/FortWorldItem.h"
#include "Pawns/FortPlayerPawn.h"
#include "Weapons/FortWeapon.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaAIBotEvaluator_ReloadWeapon::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_ReloadWeapon"));

    return Class;
}

void UFortAthenaAIBotEvaluator_ReloadWeapon::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_ReloadWeapon, OnInit, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_ReloadWeapon"), -0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!IsA(StaticClass()))
    {
        Original(OwnerComp);
        return;
    }

    UFortAthenaAIBotEvaluator::OnInit(OwnerComp);

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (BlackboardComp && GetWeaponKeyID() == 0xFFFF)
        GetWeaponKeyID() = BlackboardComp->GetKeyID(GetWeaponKeyName());
}

void UFortAthenaAIBotEvaluator_ReloadWeapon::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    DETOUR(UFortAthenaAIBotEvaluator_ReloadWeapon, Evaluate, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_ReloadWeapon"), 0x0)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (!IsA(StaticClass()))
    {
        Original(OwnerComp, Reason, bOnSearchStart);
        return;
    }

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if ((Reason & 1) && BlackboardComp)
        EvaluateReload(BlackboardComp);
}

void UFortAthenaAIBotEvaluator_ReloadWeapon::EvaluateReload(UBlackboardComponent* BlackboardComp)
{
    auto BotController = GetCachedBotController();

    if (!BotController)
        return;

    auto Pawn = BotController->GetPlayerBotPawn();

    if (auto Weapon = Pawn ? Pawn->GetCurrentWeapon() : nullptr)
    {
        if (Weapon->IsReloading())
            return;

        const int32 BulletsPerClip = Weapon->GetBulletsPerClip();

        if (BulletsPerClip > 0 && Weapon->GetMagazineAmmoCount() < BulletsPerClip && Weapon->GetReserveAmmo() > 0)
        {
            UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionAllowed);
            return;
        }
    }

    if (GetExecutionStatus(BlackboardComp, GetOwnExecutionStatusKeyID()) > EExecutionStatus::ExecutionSuccess)
        UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionDenied);

    auto WeaponItem = GetbCanReloadWeaponsInInventory() ? BotController->FindWeaponItemToReload() : nullptr;

    if (!WeaponItem)
        return;

    if (WeaponItem == BotController->GetCurrentWeaponItem())
    {
        UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionError);
        return;
    }

    if (GetWeaponKeyID() != 0xFFFF)
        BlackboardComp->SetValue<UBlackboardKeyType_Object>(GetWeaponKeyID(), WeaponItem);

    if (WeaponItem == BotController->GetCurrentWeaponItem())
        UpdateExecutionStatus(BlackboardComp, EExecutionStatus::ExecutionAllowed);
}

const FName& UFortAthenaAIBotEvaluator_ReloadWeapon::GetWeaponKeyName() const
{
    static auto WeaponKeyName = StaticClass()->FindPropertyByName(FName(TEXT("WeaponKeyName")));

    return *WeaponKeyName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaAIBotEvaluator_ReloadWeapon::GetWeaponKeyID()
{
    static auto WeaponKeyName = StaticClass()->FindPropertyByName(FName(TEXT("WeaponKeyName")));

    return *(uint16*)((uint8*)WeaponKeyName->ContainerPtrToValuePtr<void>(this) + WeaponKeyName->GetSize());
}

bool UFortAthenaAIBotEvaluator_ReloadWeapon::GetbCanReloadWeaponsInInventory() const
{
    static auto bCanReloadWeaponsInInventory = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bCanReloadWeaponsInInventory")));

    return bCanReloadWeaponsInInventory->GetPropertyValue_InContainer(this);
}
