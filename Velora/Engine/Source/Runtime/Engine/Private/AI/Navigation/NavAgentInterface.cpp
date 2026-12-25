#include "pch.h"
#include "AI/Navigation/NavAgentInterface.h"
#include "UObject/Class.h"
#include "UObject/Object.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* INavAgentInterface::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.NavAgentInterface"));

    return Class;
}

INavAgentInterface* INavAgentInterface::Get(UObject* Agent)
{
    return Agent ? (INavAgentInterface*)Agent->GetInterfaceAddress(StaticClass()) : nullptr;
}

const FNavAgentProperties& INavAgentInterface::GetNavAgentPropertiesRef() const
{
    static auto GetNavAgentPropertiesRef = Anchor::VirtualFunction<const FNavAgentProperties* (*)(const INavAgentInterface*)>(TEXT("INavAgentInterface::GetNavAgentPropertiesRef"))
        .Native(TEXT("/Script/FortniteAI.FortAthenaAIEvaluator_Movement:EvaluateIsolatedIslandSteering"))
        .Find("mov [rsp+0x28], r13; mov [rsp+0x20], r14")
        .Last("call [rax+0x*]")
        .Last("call [rax+0x*]")
        .Get();

    return *GetNavAgentPropertiesRef(this);
}

FVector INavAgentInterface::GetNavAgentLocation() const
{
    static auto GetNavAgentLocation = Anchor::VirtualFunction<TGameValue<FVector>* (*)(const INavAgentInterface*, TGameValue<FVector>*)>(TEXT("INavAgentInterface::GetNavAgentLocation"))
        .Native(TEXT("/Script/FortniteAI.FortAthenaAIEvaluator_Movement:EvaluateIsolatedIslandSteering"))
        .Find("mov [rsp+0x28], r13; mov [rsp+0x20], r14")
        .Last("call [rax+0x*]")
        .Get();

    TGameValue<FVector> NavAgentLocation;

    return GetNavAgentLocation(this, &NavAgentLocation)->Get();
}
