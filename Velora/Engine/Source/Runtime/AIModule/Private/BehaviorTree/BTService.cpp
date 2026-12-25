#include "pch.h"
#include "BehaviorTree/BTService.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Scanner.h"

void UBTService::ScheduleNextTick(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    static auto ScheduleNextTick = Anchor::VirtualFunction<void (*)(UBTService*, UBehaviorTreeComponent&, uint8*)>(TEXT("UBTService::ScheduleNextTick"))
        .Virtual(TEXT("/Script/AIModule.Default__BTService"), [](const Anchor::FCode& Entry) { return Entry.Has("and eax, 0x7fff"); })
        .Get();

    ScheduleNextTick(this, OwnerComp, NodeMemory);
}
