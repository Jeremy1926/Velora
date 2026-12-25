#pragma once

#include "BehaviorTree/BTService.h"
#include "BehaviorTree/BlackboardComponent.h"

class UFortAthenaBTService_JumpOffBus : public UBTService
{
public:
    static UClass* StaticClass();

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    EBlackboardNotificationResult OnJumpOffBusExecutionStatusChanged(const UBlackboardComponent& BlackboardComp, uint16 ChangedKeyID);

    const FName& GetJumpOffBusExecutionStatusName() const;

    uint16& GetJumpOffBusExecutionStatusKeyID();
};
