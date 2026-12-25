#include "pch.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Bool.h"
#include "Scanner.h"

template<>
bool UBlackboardComponent::GetValue<UBlackboardKeyType_Bool>(uint16 KeyID) const
{
    static auto GetValue = Anchor::Function<bool (*)(const UBlackboardComponent*, uint16)>(TEXT("UBlackboardComponent::GetValue<UBlackboardKeyType_Bool>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:GetValueAsBool"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return GetValue(this, KeyID);
}
