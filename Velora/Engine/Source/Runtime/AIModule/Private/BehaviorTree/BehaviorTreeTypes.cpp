#include "pch.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UScriptStruct* FBlackboardKeySelector::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BlackboardKeySelector"));

    return Struct;
}

const FName& FBlackboardKeySelector::GetSelectedKeyName() const
{
    static auto SelectedKeyName = StaticStruct()->FindPropertyByName(FName(TEXT("SelectedKeyName")));

    return *SelectedKeyName->ContainerPtrToValuePtr<FName>(this);
}

uint16 FBlackboardKeySelector::GetSelectedKeyID() const
{
    static auto SelectedKeyID = StaticStruct()->FindPropertyByName(FName(TEXT("SelectedKeyID")));

    return *SelectedKeyID->ContainerPtrToValuePtr<uint16>(this);
}
