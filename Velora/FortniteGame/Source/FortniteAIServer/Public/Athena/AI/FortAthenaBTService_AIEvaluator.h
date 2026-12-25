#pragma once

#include "BehaviorTree/BTService.h"
#include "UObject/WeakObjectPtr.h"

class UFortAthenaAIEvaluator;
struct FBehaviorTreeSearchData;

struct FFortAthenaBTService_AIEvaluatorMemory
{
    TWeakObjectPtr<UFortAthenaAIEvaluator> Evaluator;
    bool bIsRelevant;
};

class UFortAthenaBTService_AIEvaluator : public UBTService
{
public:
    static UClass* StaticClass();

    void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

    void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds);

    void OnSearchStart(FBehaviorTreeSearchData& SearchData);

    void OnEvaluationRequested(TWeakObjectPtr<UBehaviorTreeComponent> OwnerComp);

    void EvaluateOnSearchStart(FBehaviorTreeSearchData& SearchData, uint8* NodeMemory);

    UFortAthenaAIEvaluator* GetOrCreateEvaluator(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);
};
