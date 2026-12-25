#include "pch.h"
#include "Athena/AI/FortAthenaBTService_JumpOffBus.h"
#include "AI/FortAthenaAIBotController.h"
#include "Athena/AI/FortAthenaAIEvaluator.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Components/FortControllerComponent_Aircraft.h"
#include "Math/Rotator.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaBTService_JumpOffBus::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaBTService_JumpOffBus"));

    return Class;
}

void UFortAthenaBTService_JumpOffBus::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_JumpOffBus, OnBecomeRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_JumpOffBus"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_JumpOffBus"), -0x28)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_JumpOffBus"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!BlackboardComp)
        return;

    auto& KeyID = GetJumpOffBusExecutionStatusKeyID();

    if (KeyID == 0xFFFF)
        KeyID = BlackboardComp->GetKeyID(GetJumpOffBusExecutionStatusName());

    BlackboardComp->RegisterObserver(KeyID, this, FOnBlackboardChangeNotification::CreateUObject(this, &UFortAthenaBTService_JumpOffBus::OnJumpOffBusExecutionStatusChanged));
}

void UFortAthenaBTService_JumpOffBus::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_JumpOffBus, OnCeaseRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_JumpOffBus"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_JumpOffBus"), -0x20)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_JumpOffBus"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (auto BlackboardComp = OwnerComp.GetBlackboardComponent())
        BlackboardComp->UnregisterObserversFrom(this);
}

EBlackboardNotificationResult UFortAthenaBTService_JumpOffBus::OnJumpOffBusExecutionStatusChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID)
{
    static auto BehaviorTreeComponentClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BehaviorTreeComponent"));
    static auto AIOwner = UBrainComponent::StaticClass()->FindPropertyByName(FName(TEXT("AIOwner")));

    auto BrainComp = BlackboardComp.GetBrainComponent();
    auto BotController = BrainComp && BrainComp->IsA(BehaviorTreeComponentClass) ? Cast<AFortAthenaAIBotController>(*AIOwner->ContainerPtrToValuePtr<AAIController*>(BrainComp)) : nullptr;

    if (!BotController)
        return EBlackboardNotificationResult::RemoveObserver;

    if ((EExecutionStatus)BlackboardComp.GetValue<UBlackboardKeyType_Enum>(ChangedKeyID) != EExecutionStatus::ExecutionAllowed)
        return EBlackboardNotificationResult::ContinueObserving;

    if (auto AircraftComponent = BotController->FindComponentByClass<UFortControllerComponent_Aircraft>())
    {
        AircraftComponent->ServerAttemptAircraftJump_Implementation(BotController->GetControlRotation());
        UFortAthenaAIEvaluator::SetExecutionStatus((UBlackboardComponent*)&BlackboardComp, GetJumpOffBusExecutionStatusKeyID(), *(&AircraftComponent->GetIsAttemptingAircraftJump() - 1) ? EExecutionStatus::ExecutionSuccess : EExecutionStatus::ExecutionDenied);
    }

    return EBlackboardNotificationResult::ContinueObserving;
}

const FName& UFortAthenaBTService_JumpOffBus::GetJumpOffBusExecutionStatusName() const
{
    static auto JumpOffBusExecutionStatusName = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffBusExecutionStatusName")));

    return *JumpOffBusExecutionStatusName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaBTService_JumpOffBus::GetJumpOffBusExecutionStatusKeyID()
{
    static auto JumpOffBusExecutionStatusName = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffBusExecutionStatusName")));

    return *(uint16*)((uint8*)JumpOffBusExecutionStatusName->ContainerPtrToValuePtr<void>(this) + JumpOffBusExecutionStatusName->GetSize());
}
