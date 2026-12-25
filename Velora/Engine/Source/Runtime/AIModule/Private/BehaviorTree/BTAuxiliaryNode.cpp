#include "pch.h"
#include "BehaviorTree/BTAuxiliaryNode.h"
#include "Scanner.h"

void UBTAuxiliaryNode::SetNextTickTime(uint8* NodeMemory, float RemainingTime) const
{
    static auto SetNextTickTime = Anchor::Function<void (*)(const UBTAuxiliaryNode*, uint8*, float)>(TEXT("UBTAuxiliaryNode::SetNextTickTime"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .Find("and eax, 0x7fff")
        .Find("jmp 0x*")
        .Target()
        .Get();

    SetNextTickTime(this, NodeMemory, RemainingTime);
}
