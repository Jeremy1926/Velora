#include "pch.h"
#include "BehaviorTree/ValueOrBBKey.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Scanner.h"

bool FValueOrBBKey_Bool::GetValue(const UBehaviorTreeComponent& BehaviorComp) const
{
    static auto GetValue = Anchor::Function<bool (*)(const FValueOrBBKey_Bool*, const UBehaviorTreeComponent&)>(TEXT("FValueOrBBKey_Bool::GetValue"))
        .Exec(TEXT("/Script/AIModule.ValueOrBBKeyBlueprintUtility:GetBool"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("mov [r*], al")
        .Find("mov rcx, r*; call 0x*; jmp 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.ValueOrBBKeyBlueprintUtility:GetBool"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("mov [r*], al")
        .Find("mov rcx, r*; mov rdx, rax; call 0x*; jmp 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetValue(this, BehaviorComp);
}

uint8 FValueOrBBKey_Enum::GetValue(const UBehaviorTreeComponent& BehaviorComp) const
{
    static auto GetValue = Anchor::Function<uint8 (*)(const FValueOrBBKey_Enum*, const UBehaviorTreeComponent&)>(TEXT("FValueOrBBKey_Enum::GetValue"))
        .Exec(TEXT("/Script/AIModule.ValueOrBBKeyBlueprintUtility:GetEnum"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("mov [r*], al")
        .Find("mov rcx, r*; call 0x*; jmp 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.ValueOrBBKeyBlueprintUtility:GetEnum"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("mov [r*], al")
        .Find("mov rcx, r*; mov rdx, rax; call 0x*; jmp 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetValue(this, BehaviorComp);
}
