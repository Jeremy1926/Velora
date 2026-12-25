#include "pch.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UClass* UBTService_BlackboardBase::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BTService_BlackboardBase"));

    return Class;
}

const FName& UBTService_BlackboardBase::GetSelectedBlackboardKey() const
{
    static auto BlackboardKey = StaticClass()->FindPropertyByName(FName(TEXT("BlackboardKey")));
    static auto SelectedKeyName = FBlackboardKeySelector::StaticStruct()->FindPropertyByName(FName(TEXT("SelectedKeyName")));

    return *SelectedKeyName->ContainerPtrToValuePtr<FName>(BlackboardKey->ContainerPtrToValuePtr<void>(this));
}
