#include "pch.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "Scanner.h"

template<>
UObject* UBlackboardComponent::GetValue<UBlackboardKeyType_Object>(uint16 KeyID) const
{
    static auto GetValue = Anchor::Function<UObject* (*)(const UBlackboardComponent*, uint16)>(TEXT("UBlackboardComponent::GetValue<UBlackboardKeyType_Object>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:GetValueAsObject"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return GetValue(this, KeyID);
}

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Object>(uint16 KeyID, UObject* Value)
{
    static auto SetValue = Anchor::Function<bool (*)(UBlackboardComponent*, uint16, UObject*)>(TEXT("UBlackboardComponent::SetValue<UBlackboardKeyType_Object>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsObject"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return SetValue(this, KeyID, Value);
}
