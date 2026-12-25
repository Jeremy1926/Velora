#include "pch.h"
#include "Athena/AI/FortAthenaBTService_AlertLevel.h"
#include "AI/FortAIController.h"
#include "AI/FortPawnComponent_AlertLevel.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaBTService_AlertLevel::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaBTService_AlertLevel"));

    return Class;
}

void UFortAthenaBTService_AlertLevel::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_AlertLevel, OnBecomeRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AlertLevel"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AlertLevel"), -0x28)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AlertLevel"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();
    auto& KeyIDs = GetKeyIDs();

    if (BlackboardComp && KeyIDs.AlertLevelKeyID == 0xFFFF)
        KeyIDs.AlertLevelKeyID = BlackboardComp->GetKeyID<UBlackboardKeyType_Enum>(GetAlertLevelKeyName());

    if (BlackboardComp && KeyIDs.LastKnownPositionKeyID == 0xFFFF)
        KeyIDs.LastKnownPositionKeyID = BlackboardComp->GetKeyID<UBlackboardKeyType_Vector>(GetLastKnownPositionKeyName());

    if (BlackboardComp && KeyIDs.LastKnownPositionTypeKeyID == 0xFFFF)
        KeyIDs.LastKnownPositionTypeKeyID = BlackboardComp->GetKeyID<UBlackboardKeyType_Enum>(GetLastKnownPositionTypeKeyName());

    if (BlackboardComp && KeyIDs.LastKnownPositionTimeKeyID == 0xFFFF)
        KeyIDs.LastKnownPositionTimeKeyID = BlackboardComp->GetKeyID<UBlackboardKeyType_Float>(GetLastKnownPositionTimeKeyName());

    auto AIController = Cast<AFortAIController>(OwnerComp.GetAIOwner());
    auto Pawn = AIController ? AIController->GetPawn() : nullptr;

    if (!Pawn || !NodeMemory)
        return;

    auto AlertLevelComponent = Pawn->FindComponentByClass<UFortPawnComponent_AlertLevel>();

    if (!AlertLevelComponent)
        return;

    if (BlackboardComp)
        BlackboardComp->SetValue<UBlackboardKeyType_Enum>(KeyIDs.AlertLevelKeyID, AlertLevelComponent->GetCurrentAlertLevel());

    AlertLevelComponent->GetOnAlertLevelChangeEvent().AddUObject(this, &UFortAthenaBTService_AlertLevel::OnAlertLevelChanged, &OwnerComp);
    AlertLevelComponent->GetOnLastKnownPositionChangeEvent().AddUObject(this, &UFortAthenaBTService_AlertLevel::OnLastKnownPositionChanged, &OwnerComp);

    *(TWeakObjectPtr<UFortPawnComponent_AlertLevel>*)NodeMemory = AlertLevelComponent;
}

void UFortAthenaBTService_AlertLevel::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_AlertLevel, OnCeaseRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AlertLevel"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AlertLevel"), -0x20)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AlertLevel"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto Memory = (TWeakObjectPtr<UFortPawnComponent_AlertLevel>*)NodeMemory;
    auto AlertLevelComponent = Memory ? Memory->Get() : nullptr;

    if (!AlertLevelComponent)
        return;

    AlertLevelComponent->GetOnAlertLevelChangeEvent().RemoveAll(this);
    AlertLevelComponent->GetOnLastKnownPositionChangeEvent().RemoveAll(this);

    *Memory = nullptr;
}

void UFortAthenaBTService_AlertLevel::OnAlertLevelChanged(uint8 OldAlertLevel, uint8 NewAlertLevel, UBehaviorTreeComponent* OwnerComp)
{
    if (auto BlackboardComp = OwnerComp ? OwnerComp->GetBlackboardComponent() : nullptr)
        BlackboardComp->SetValue<UBlackboardKeyType_Enum>(GetKeyIDs().AlertLevelKeyID, NewAlertLevel);
}

void UFortAthenaBTService_AlertLevel::OnLastKnownPositionChanged(const TGameValue<FVector>& LastKnownPosition, uint8 LastKnownPositionType, float LastKnownPositionTime, UBehaviorTreeComponent* OwnerComp)
{
    auto BlackboardComp = OwnerComp ? OwnerComp->GetBlackboardComponent() : nullptr;

    if (!BlackboardComp)
        return;

    BlackboardComp->SetValue<UBlackboardKeyType_Float>(GetKeyIDs().LastKnownPositionTimeKeyID, LastKnownPositionTime);
    BlackboardComp->SetValue<UBlackboardKeyType_Enum>(GetKeyIDs().LastKnownPositionTypeKeyID, LastKnownPositionType);
    BlackboardComp->SetValue<UBlackboardKeyType_Vector>(GetKeyIDs().LastKnownPositionKeyID, LastKnownPosition.Get());
}

const FName& UFortAthenaBTService_AlertLevel::GetAlertLevelKeyName() const
{
    static auto AlertLevelKeyName = StaticClass()->FindPropertyByName(FName(TEXT("AlertLevelKeyName")));

    return *AlertLevelKeyName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaBTService_AlertLevel::GetLastKnownPositionKeyName() const
{
    static auto LastKnownPositionKeyName = StaticClass()->FindPropertyByName(FName(TEXT("LastKnownPositionKeyName")));

    return *LastKnownPositionKeyName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaBTService_AlertLevel::GetLastKnownPositionTypeKeyName() const
{
    static auto LastKnownPositionTypeKeyName = StaticClass()->FindPropertyByName(FName(TEXT("LastKnownPositionTypeKeyName")));

    return *LastKnownPositionTypeKeyName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaBTService_AlertLevel::GetLastKnownPositionTimeKeyName() const
{
    static auto LastKnownPositionTimeKeyName = StaticClass()->FindPropertyByName(FName(TEXT("LastKnownPositionTimeKeyName")));

    return *LastKnownPositionTimeKeyName->ContainerPtrToValuePtr<FName>(this);
}

FFortAthenaBTService_AlertLevelKeyIDs& UFortAthenaBTService_AlertLevel::GetKeyIDs()
{
    static auto LastKnownPositionTimeKeyName = StaticClass()->FindPropertyByName(FName(TEXT("LastKnownPositionTimeKeyName")));

    return *(FFortAthenaBTService_AlertLevelKeyIDs*)((uint8*)LastKnownPositionTimeKeyName->ContainerPtrToValuePtr<void>(this) + LastKnownPositionTimeKeyName->GetSize());
}
