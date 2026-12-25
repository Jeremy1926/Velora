#include "pch.h"
#include "AttributeSet.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "Scanner.h"

FGameplayAttribute::FGameplayAttribute(UProperty* NewProperty)
{
    if (FField::StaticClass())
    {
        static auto GameplayAttribute = Anchor::Function<FGameplayAttribute* (*)(FGameplayAttribute*, UProperty*)>(TEXT("FGameplayAttribute::FGameplayAttribute"))
            .String(TEXT("IncomingDuration"))
            .Find("mov rdx, [0x*]; lea rcx, *; call 0x*")
            .Call()
            .Or()
            .String(TEXT("IncomingDuration"))
            .Start()
            .CallSite()
            .Is("call 0x*; lea rcx, *; mov rdx, rax; call 0x*")
            .Call(2)
            .Or()
            .String(TEXT("IncomingDuration"))
            .Start()
            .CallSite()
            .Find("mov rdx, rax; lea rcx, *; call 0x*")
            .Call()
            .Or()
            .String(TEXT("IncomingDuration"))
            .Start()
            .CallSite()
            .Find("mov rcx, *; mov rdx, rax; call 0x*")
            .Call()
            .Or()
            .String("IncomingDuration")
            .Start()
            .CallSite()
            .Find("mov rcx, *; mov rdx, rax; call 0x*")
            .Call()
            .Get();

        GameplayAttribute(this, NewProperty);
        return;
    }

    AttributeName = NewProperty ? NewProperty->GetName() : FString();
    *(UProperty**)&Attribute = NewProperty;
    *(UStruct**)((uint8*)&Attribute + sizeof(UProperty*)) = NewProperty ? (UStruct*)NewProperty->GetOuter() : nullptr;
}

float FGameplayAttributeData::GetCurrentValue() const
{
    return CurrentValue;
}

void FGameplayAttributeData::SetCurrentValue(float NewValue)
{
    CurrentValue = NewValue;
}

void FGameplayAttributeData::SetBaseValue(float NewValue)
{
    BaseValue = NewValue;
}
