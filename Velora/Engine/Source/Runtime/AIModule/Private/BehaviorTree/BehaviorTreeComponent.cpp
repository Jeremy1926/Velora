#include "pch.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BTNode.h"
#include "Containers/Array.h"
#include "Scanner.h"

int32 UBehaviorTreeComponent::FindInstanceContainingNode(const UBTNode* Node) const
{
    static auto FindInstanceContainingNode = Anchor::Function<int32 (*)(const UBehaviorTreeComponent*, const UBTNode*)>(TEXT("UBehaviorTreeComponent::FindInstanceContainingNode"))
        .String(TEXT("UBTTaskNode::ReceivedMessage called while %s node no longer in active BT"))
        .Start()
        .Find("call 0x*; test eax, eax; js 0x*")
        .Target()
        .Get();

    return FindInstanceContainingNode(this, Node);
}

uint8* UBehaviorTreeComponent::GetNodeMemory(const UBTNode* Node, int32 InstanceIdx) const
{
    static auto InstanceStack = Anchor::Offset(TEXT("UBehaviorTreeComponent::InstanceStack"))
        .String(TEXT("UBTTaskNode::ReceivedMessage called while %s node no longer in active BT"))
        .Start()
        .Find("mov r*, [r*+0x*]; mov eax, eax; imul rax, rax, 0x*")
        .Disp();
    static auto InstanceSize = Anchor::Offset(TEXT("FBehaviorTreeInstance size"))
        .String(TEXT("UBTTaskNode::ReceivedMessage called while %s node no longer in active BT"))
        .Start()
        .Find("imul rax, rax, 0x*")
        .Imm();
    static auto MemoryOffset = Anchor::Offset(TEXT("UBTNode::MemoryOffset"))
        .String(TEXT("UBTTaskNode::ReceivedMessage called while %s node no longer in active BT"))
        .Start()
        .Find("movzx r8d, word ptr [r*+0x*]")
        .Disp();
    static auto InstanceMemory = Anchor::Offset(TEXT("FBehaviorTreeInstance::InstanceMemory"))
        .String(TEXT("UBTTaskNode::ReceivedMessage called while %s node no longer in active BT"))
        .Start()
        .Find("add r8, [r*+r*+0x*]")
        .Disp();
    static auto GetInjectedNodeMemory = Anchor::VirtualFunction<uint8* (*)(const UBehaviorTreeComponent*, const UBTNode*, int32)>(TEXT("UBehaviorTreeComponent::IsPaused"))
        .Exec(TEXT("/Script/AIModule.BrainComponent:IsPaused"))
        .Find("call [r*+0x*]")
        .Get(0x10);

    auto& Instances = *(const TArray<uint8>*)((const uint8*)this + InstanceStack);

    if (InstanceIdx >= 0 && InstanceIdx < Instances.Num())
    {
        if (auto NodeMemory = *(uint8**)(Instances.GetData() + InstanceIdx * InstanceSize + InstanceMemory) + *(const uint16*)((const uint8*)Node + MemoryOffset))
            return NodeMemory;
    }

    return GetInjectedNodeMemory(this, Node, InstanceIdx);
}

int32 UBehaviorTreeComponent::GetActiveInstanceIdx() const
{
    static auto ActiveInstanceIdx = Anchor::Offset(TEXT("UBehaviorTreeComponent::ActiveInstanceIdx"))
        .String(TEXT("UBTTaskNode::ReceivedMessage called while %s node no longer in active BT"))
        .Start()
        .Find("call 0x*; test eax, eax; js 0x*")
        .Target()
        .Find("movzx r*, word ptr [r*+0x*]")
        .Disp();

    return *(const uint16*)((const uint8*)this + ActiveInstanceIdx);
}
