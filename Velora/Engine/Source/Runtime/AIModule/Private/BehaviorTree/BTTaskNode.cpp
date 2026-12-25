#include "pch.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Scanner.h"

void UBTTaskNode::FinishLatentTask(UBehaviorTreeComponent& OwnerComp, EBTNodeResult::Type TaskResult) const
{
    static auto FindTemplateNode = Anchor::Function<UBTTaskNode* (*)(const UBehaviorTreeComponent&, const UBTNode*)>(TEXT("UBehaviorTreeComponent::FindTemplateNode"))
        .Virtual(TEXT("/Script/AIModule.Default__BTTaskNode"), [](const Anchor::FCode& Entry) { return Entry.Has("xor bl, 0x1; movzx ebx, bl"); })
        .Find("call 0x*", 2)
        .Target()
        .Get();
    static auto OnTaskFinished = Anchor::Function<void (*)(UBehaviorTreeComponent&, const UBTTaskNode*, EBTNodeResult::Type)>(TEXT("UBehaviorTreeComponent::OnTaskFinished"))
        .Virtual(TEXT("/Script/AIModule.Default__BTTaskNode"), [](const Anchor::FCode& Entry) { return Entry.Has("xor bl, 0x1; movzx ebx, bl"); })
        .Find("pop rsi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Get();

    OnTaskFinished(OwnerComp, FindTemplateNode(OwnerComp, this), TaskResult);
}
