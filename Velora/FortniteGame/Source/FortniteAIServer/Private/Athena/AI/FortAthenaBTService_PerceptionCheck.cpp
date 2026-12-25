#include "pch.h"
#include "Athena/AI/FortAthenaBTService_PerceptionCheck.h"
#include "AI/FortAIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaBTService_PerceptionCheck::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaBTService_PerceptionCheck"));

    return Class;
}

void UFortAthenaBTService_PerceptionCheck::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_PerceptionCheck, OnBecomeRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_PerceptionCheck"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_PerceptionCheck"), -0x28)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_PerceptionCheck"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (BlackboardComp && GetPerceptionTargetActorIsBeingSeenKeyID() == 0xFFFF)
        GetPerceptionTargetActorIsBeingSeenKeyID() = BlackboardComp->GetKeyID<UBlackboardKeyType_Bool>(GetPerceptionTargetActorIsBeingSeenKeyName());

    if (auto AIController = Cast<AFortAIController>(OwnerComp.GetAIOwner()))
        AIController->GetOnTargetPerceptionUpdatedDelegate().AddUObject(this, &UFortAthenaBTService_PerceptionCheck::OnTargetPerceptionUpdated, &OwnerComp);

    UpdatePerceptionTargetActorIsBeingSeen(&OwnerComp);
}

void UFortAthenaBTService_PerceptionCheck::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTService_PerceptionCheck, OnCeaseRelevant, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_PerceptionCheck"), [](const ::Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_PerceptionCheck"), -0x20)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_PerceptionCheck"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (auto BlackboardComp = OwnerComp.GetBlackboardComponent())
        BlackboardComp->SetValue<UBlackboardKeyType_Bool>(GetPerceptionTargetActorIsBeingSeenKeyID(), false);

    if (auto AIController = Cast<AFortAIController>(OwnerComp.GetAIOwner()))
        AIController->GetOnTargetPerceptionUpdatedDelegate().RemoveAll(this);
}

void UFortAthenaBTService_PerceptionCheck::OnTargetPerceptionUpdated(AActor* SourceActor, const FAIStimulus& Stimulus, UBehaviorTreeComponent* OwnerComp)
{
    if (SourceActor)
        UpdatePerceptionTargetActorIsBeingSeen(OwnerComp);
}

void UFortAthenaBTService_PerceptionCheck::UpdatePerceptionTargetActorIsBeingSeen(UBehaviorTreeComponent* OwnerComp)
{
    static auto UpdatePerceptionTargetActorIsBeingSeen = Anchor::Function<void (*)(UFortAthenaBTService_PerceptionCheck*, UBehaviorTreeComponent*)>(TEXT("UFortAthenaBTService_PerceptionCheck::UpdatePerceptionTargetActorIsBeingSeen"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_PerceptionCheck"), [](const Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_PerceptionCheck"), 0x8)
        .Find("jnz 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Get();

    UpdatePerceptionTargetActorIsBeingSeen(this, OwnerComp);
}

const FName& UFortAthenaBTService_PerceptionCheck::GetPerceptionTargetActorIsBeingSeenKeyName() const
{
    static auto PerceptionTargetActorIsBeingSeenKeyName = StaticClass()->FindPropertyByName(FName(TEXT("PerceptionTargetActorIsBeingSeenKeyName")));

    return *PerceptionTargetActorIsBeingSeenKeyName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaBTService_PerceptionCheck::GetPerceptionTargetActorIsBeingSeenKeyID()
{
    static auto PerceptionTargetActorIsBeingSeenKeyName = StaticClass()->FindPropertyByName(FName(TEXT("PerceptionTargetActorIsBeingSeenKeyName")));

    return *(uint16*)((uint8*)PerceptionTargetActorIsBeingSeenKeyName->ContainerPtrToValuePtr<void>(this) + PerceptionTargetActorIsBeingSeenKeyName->GetSize());
}
