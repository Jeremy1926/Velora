#pragma once

#include "BehaviorTree/BTService.h"
#include "UObject/NameTypes.h"

class AActor;
struct FAIStimulus;

class UFortAthenaBTService_PerceptionCheck : public UBTService
{
public:
    static UClass* StaticClass();

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnTargetPerceptionUpdated(AActor* SourceActor, const FAIStimulus& Stimulus, UBehaviorTreeComponent* OwnerComp);

    void UpdatePerceptionTargetActorIsBeingSeen(UBehaviorTreeComponent* OwnerComp);

    const FName& GetPerceptionTargetActorIsBeingSeenKeyName() const;

    uint16& GetPerceptionTargetActorIsBeingSeenKeyID();
};
