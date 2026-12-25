#include "pch.h"
#include "BehaviorTree/Decorators/BTDecorator_BlackboardBase.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UClass* UBTDecorator_BlackboardBase::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BTDecorator_BlackboardBase"));

    return Class;
}

const FBlackboardKeySelector& UBTDecorator_BlackboardBase::GetBlackboardKey() const
{
    static auto BlackboardKey = StaticClass()->FindPropertyByName(FName(TEXT("BlackboardKey")));

    return *BlackboardKey->ContainerPtrToValuePtr<FBlackboardKeySelector>(this);
}
