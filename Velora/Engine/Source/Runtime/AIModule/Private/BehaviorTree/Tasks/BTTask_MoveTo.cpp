#include "pch.h"
#include "BehaviorTree/Tasks/BTTask_MoveTo.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UBTTask_MoveTo::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BTTask_MoveTo"));

    return Class;
}

EBTNodeResult::Type UBTTask_MoveTo::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    static auto ExecuteTask = Anchor::Function<EBTNodeResult::Type (*)(UBTTask_MoveTo*, UBehaviorTreeComponent&, uint8*)>(TEXT("UBTTask_MoveTo::ExecuteTask"))
        .Virtual(TEXT("/Script/AIModule.Default__BTTask_MoveTo"), [](const Anchor::FCode& Entry) { return Entry.Has("mov qword ptr [r8+0x*], 0x0; test byte ptr [rcx+0x*], 0x2"); })
        .SlotShift(TEXT("/Script/AIModule.Default__BTTask_MoveTo"), -0x20)
        .Get();

    return ExecuteTask(this, OwnerComp, NodeMemory);
}

void UBTTask_MoveTo::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
    static auto OnTaskFinished = Anchor::Function<void (*)(UBTTask_MoveTo*, UBehaviorTreeComponent&, uint8*, EBTNodeResult::Type)>(TEXT("UBTTask_MoveTo::OnTaskFinished"))
        .Virtual(TEXT("/Script/AIModule.Default__BTTask_MoveTo"), [](const Anchor::FCode& Entry) { return Entry.Has("mov qword ptr [r8+0x*], 0x0; test byte ptr [rcx+0x*], 0x2"); })
        .Get();

    OnTaskFinished(this, OwnerComp, NodeMemory, TaskResult);
}

const FBlackboardKeySelector& UBTTask_MoveTo::GetBlackboardKey() const
{
    static auto BlackboardKey = StaticClass()->FindPropertyByName(FName(TEXT("BlackboardKey")));

    return *BlackboardKey->ContainerPtrToValuePtr<FBlackboardKeySelector>(this);
}
