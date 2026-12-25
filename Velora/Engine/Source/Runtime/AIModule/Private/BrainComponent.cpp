#include "pch.h"
#include "BrainComponent.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UClass* UBrainComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BrainComponent"));

    return Class;
}

UBlackboardComponent* UBrainComponent::GetBlackboardComponent() const
{
    static auto BlackboardComp = StaticClass()->FindPropertyByName(FName(TEXT("BlackboardComp")));

    return *BlackboardComp->ContainerPtrToValuePtr<UBlackboardComponent*>(this);
}

AAIController* UBrainComponent::GetAIOwner() const
{
    static auto AIOwner = StaticClass()->FindPropertyByName(FName(TEXT("AIOwner")));

    return *AIOwner->ContainerPtrToValuePtr<AAIController*>(this);
}
