#pragma once

#include "BehaviorTree/BTService.h"
#include "Math/Vector.h"
#include "UObject/NameTypes.h"

struct FFortAthenaBTService_AlertLevelKeyIDs
{
    uint16 AlertLevelKeyID;
    uint16 LastKnownPositionKeyID;
    uint16 LastKnownPositionTypeKeyID;
    uint16 LastKnownPositionTimeKeyID;
};

class UFortAthenaBTService_AlertLevel : public UBTService
{
public:
    static UClass* StaticClass();

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnAlertLevelChanged(uint8 OldAlertLevel, uint8 NewAlertLevel, UBehaviorTreeComponent* OwnerComp);

    void OnLastKnownPositionChanged(const TGameValue<FVector>& LastKnownPosition, uint8 LastKnownPositionType, float LastKnownPositionTime, UBehaviorTreeComponent* OwnerComp);

    const FName& GetAlertLevelKeyName() const;

    const FName& GetLastKnownPositionKeyName() const;

    const FName& GetLastKnownPositionTypeKeyName() const;

    const FName& GetLastKnownPositionTimeKeyName() const;

    FFortAthenaBTService_AlertLevelKeyIDs& GetKeyIDs();
};
