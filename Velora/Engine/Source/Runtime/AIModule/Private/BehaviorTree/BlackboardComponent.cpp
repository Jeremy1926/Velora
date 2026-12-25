#include "pch.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Scanner.h"

template<>
uint8 UBlackboardComponent::GetValue<UBlackboardKeyType_Enum>(uint16 KeyID) const
{
    static auto GetValue = Anchor::Function<uint8 (*)(const UBlackboardComponent*, uint16)>(TEXT("UBlackboardComponent::GetValue<UBlackboardKeyType_Enum>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:GetValueAsEnum"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return GetValue(this, KeyID);
}

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Enum>(uint16 KeyID, uint8 Value)
{
    static auto SetValue = Anchor::Function<bool (*)(UBlackboardComponent*, uint16, uint8)>(TEXT("UBlackboardComponent::SetValue<UBlackboardKeyType_Enum>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsEnum"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return SetValue(this, KeyID, Value);
}

void UBlackboardComponent::SetValueAsEnum(const FName& KeyName, uint8 EnumValue)
{
    static auto SetValueAsEnum = Anchor::Function<void (*)(UBlackboardComponent*, const FName&, uint8)>(TEXT("UBlackboardComponent::SetValueAsEnum"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsEnum"))
        .Get();

    SetValueAsEnum(this, KeyName, EnumValue);
}
