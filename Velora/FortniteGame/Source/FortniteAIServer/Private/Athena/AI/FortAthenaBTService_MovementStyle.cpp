#include "pch.h"
#include "Athena/AI/FortAthenaBTService_MovementStyle.h"
#include "AbilitySystemComponent.h"
#include "AI/FortAthenaAIBotController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/ValueOrBBKey.h"
#include "GameplayTagContainer.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaBTService_MovementStyle::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaBTService_MovementStyle"));

    return Class;
}

void UFortAthenaBTService_MovementStyle::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_MovementStyle, OnBecomeRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_MovementStyle"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_MovementStyle"), -0x28)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_MovementStyle"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto Memory = (FFortAthenaBTService_MovementStyleMemory*)NodeMemory;
    auto BlackboardComp = OwnerComp.GetBlackboardComponent();
    const uint16 KeyID = GetBlackboardCondition().GetSelectedKeyID();

    if (KeyID != 0xFFFF && BlackboardComp)
        BlackboardComp->RegisterObserver(KeyID, this, FOnBlackboardChangeNotification::CreateUObject(this, &UFortAthenaBTService_MovementStyle::OnBlackboardConditionChanged, Memory));

    if (!GetTagCondition().IsEmpty())
    {
        auto Controller = Cast<AController>(OwnerComp.GetOwner());
        auto Pawn = Controller ? Cast<AFortPawn>(Controller->GetPawn()) : nullptr;

        if (auto AbilitySystemComponent = Pawn ? Pawn->GetAbilitySystemComponent() : nullptr)
        {
            Memory->AbilitySystemComponent = AbilitySystemComponent;
            Memory->GameplayTagEventHandle = AbilitySystemComponent->RegisterGenericGameplayTagEvent().AddUObject(this, &UFortAthenaBTService_MovementStyle::OnGameplayTagChanged, &OwnerComp, Memory);
        }
    }

    UpdateMovementStyle(OwnerComp, Memory);
}

void UFortAthenaBTService_MovementStyle::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_MovementStyle, OnCeaseRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_MovementStyle"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_MovementStyle"), -0x20)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_MovementStyle"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto Memory = (FFortAthenaBTService_MovementStyleMemory*)NodeMemory;
    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    RestoreMovementStyle(OwnerComp, Memory);

    if (GetBlackboardCondition().GetSelectedKeyID() != 0xFFFF && BlackboardComp)
        BlackboardComp->UnregisterObserversFrom(this);

    if (!Memory->GameplayTagEventHandle.IsValid())
        return;

    if (auto AbilitySystemComponent = Memory->AbilitySystemComponent.Get())
        AbilitySystemComponent->RegisterGenericGameplayTagEvent().Remove(Memory->GameplayTagEventHandle);
}

EBlackboardNotificationResult UFortAthenaBTService_MovementStyle::OnBlackboardConditionChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID, FFortAthenaBTService_MovementStyleMemory* Memory)
{
    static auto BehaviorTreeComponentClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BehaviorTreeComponent"));

    auto BrainComp = BlackboardComp.GetBrainComponent();

    if (BrainComp && BrainComp->IsA(BehaviorTreeComponentClass))
        UpdateMovementStyle(*(UBehaviorTreeComponent*)BrainComp, Memory);

    return EBlackboardNotificationResult::ContinueObserving;
}

void UFortAthenaBTService_MovementStyle::OnGameplayTagChanged(FGameplayTag Tag, int32 NewCount, UBehaviorTreeComponent* OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory)
{
    if (OwnerComp && GetTagConditionTags().HasTag(Tag))
        UpdateMovementStyle(*OwnerComp, Memory);
}

void UFortAthenaBTService_MovementStyle::UpdateMovementStyle(UBehaviorTreeComponent& OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory)
{
    if (!AreConditionsMet(OwnerComp, Memory))
        RestoreMovementStyle(OwnerComp, Memory);
    else if (!Memory->PreviousMovementStyle.IsSet())
        ApplyMovementStyle(OwnerComp, Memory);
}

bool UFortAthenaBTService_MovementStyle::AreConditionsMet(UBehaviorTreeComponent& OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory) const
{
    auto& BlackboardCondition = GetBlackboardCondition();
    auto& TagCondition = GetTagCondition();

    if (BlackboardCondition.GetSelectedKeyName() != NAME_None)
    {
        auto BlackboardComp = OwnerComp.GetBlackboardComponent();
        const uint16 KeyID = BlackboardCondition.GetSelectedKeyID();

        if (!BlackboardComp || KeyID == 0xFFFF || BlackboardComp->GetValue<UBlackboardKeyType_Bool>(KeyID) == GetInvertBlackboardCondition().GetValue(OwnerComp))
            return false;
    }

    auto AbilitySystemComponent = TagCondition.IsEmpty() ? nullptr : Memory->AbilitySystemComponent.Get();

    return !AbilitySystemComponent || TagCondition.Matches(AbilitySystemComponent->GetOwnedGameplayTags());
}

void UFortAthenaBTService_MovementStyle::ApplyMovementStyle(UBehaviorTreeComponent& OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory)
{
    auto Controller = Cast<AController>(OwnerComp.GetOwner());

    Memory->PreviousMovementStyle.bIsSet = false;

    if (!Controller)
        return;

    if (auto BotController = Cast<AFortAthenaAIBotController>(Controller))
    {
        Memory->PreviousMovementStyle = BotController->GetMovementStyleOverride();
        BotController->SetMovementStyleOverride({ (EFortMovementStyle::Type)GetNewMovementStyle().GetValue(OwnerComp), true });
    }
    else if (auto Pawn = Cast<AFortPawn>(Controller->GetPawn()))
    {
        Memory->PreviousMovementStyle = { Pawn->GetCurrentMovementStyle(), true };
        Pawn->SetCurrentMovementStyle((EFortMovementStyle::Type)GetNewMovementStyle().GetValue(OwnerComp));
    }
}

void UFortAthenaBTService_MovementStyle::RestoreMovementStyle(UBehaviorTreeComponent& OwnerComp, FFortAthenaBTService_MovementStyleMemory* Memory)
{
    auto Controller = Cast<AController>(OwnerComp.GetOwner());

    if (auto BotController = Cast<AFortAthenaAIBotController>(Controller))
    {
        BotController->SetMovementStyleOverride(Memory->PreviousMovementStyle);
    }
    else if (Controller && Memory->PreviousMovementStyle.IsSet())
    {
        if (auto Pawn = Cast<AFortPawn>(Controller->GetPawn()))
            Pawn->SetCurrentMovementStyle(Memory->PreviousMovementStyle.GetValue());
    }

    Memory->PreviousMovementStyle.bIsSet = false;
}

const FValueOrBBKey_Enum& UFortAthenaBTService_MovementStyle::GetNewMovementStyle() const
{
    static auto NewMovementStyle = StaticClass()->FindPropertyByName(FName(TEXT("NewMovementStyle")));

    return *NewMovementStyle->ContainerPtrToValuePtr<FValueOrBBKey_Enum>(this);
}

const FGameplayTagQuery& UFortAthenaBTService_MovementStyle::GetTagCondition() const
{
    static auto TagCondition = StaticClass()->FindPropertyByName(FName(TEXT("TagCondition")));

    return *TagCondition->ContainerPtrToValuePtr<FGameplayTagQuery>(this);
}

const FBlackboardKeySelector& UFortAthenaBTService_MovementStyle::GetBlackboardCondition() const
{
    static auto BlackboardCondition = StaticClass()->FindPropertyByName(FName(TEXT("BlackboardCondition")));

    return *BlackboardCondition->ContainerPtrToValuePtr<FBlackboardKeySelector>(this);
}

const FValueOrBBKey_Bool& UFortAthenaBTService_MovementStyle::GetInvertBlackboardCondition() const
{
    static auto InvertBlackboardCondition = StaticClass()->FindPropertyByName(FName(TEXT("InvertBlackboardCondition")));

    return *InvertBlackboardCondition->ContainerPtrToValuePtr<FValueOrBBKey_Bool>(this);
}

const FGameplayTagContainer& UFortAthenaBTService_MovementStyle::GetTagConditionTags() const
{
    static auto InvertBlackboardCondition = StaticClass()->FindPropertyByName(FName(TEXT("InvertBlackboardCondition")));

    return *(const FGameplayTagContainer*)((const uint8*)InvertBlackboardCondition->ContainerPtrToValuePtr<void>(this) + InvertBlackboardCondition->GetSize());
}
