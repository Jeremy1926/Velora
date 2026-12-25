#include "pch.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "Scanner.h"

FVector FEnvQueryResult::GetItemAsLocation(int32 Index) const
{
    static auto GetItemAsLocation = Anchor::Function<TGameValue<FVector>* (*)(const FEnvQueryResult*, TGameValue<FVector>*, int32)>(TEXT("FEnvQueryResult::GetItemAsLocation"))
        .Native(TEXT("/Script/AIModule.EnvQueryInstanceBlueprintWrapper:GetResultsAsLocations"))
        .Find("cmp dword ptr [*+0x*], 0x3; jz 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/AIModule.EnvQueryInstanceBlueprintWrapper:GetResultsAsLocations"))
        .Find("cmp dword ptr [*+0x*], 0x3; jnz 0x*")
        .Find("lea rdx, [*]; xor r8d, r8d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    TGameValue<FVector> Location;

    return GetItemAsLocation(this, &Location, Index)->Get();
}

FEnvQueryRequest& FEnvQueryRequest::SetFloatParam(FName ParamName, float Value)
{
    AddNamedParam(NamedParams, ParamName, Value);

    return *this;
}

void FEnvQueryRequest::AddNamedParam(TMap<FName, float>& NamedParams, FName ParamName, float Value)
{
    static auto Emplace = Anchor::Optional<FSetElementId* (*)(TMap<FName, float>*, FSetElementId*, const TPairInitializer<const FName&, const float&>*, bool*)>(TEXT("TSet<TTuple<FName, float>>::Emplace"))
        .Exec(TEXT("/Script/AIModule.EnvQueryInstanceBlueprintWrapper:SetNamedParam"))
        .Find("setnz *; add r*, r*")
        .Find("lea r8, [*]; lea rax, [*]; lea rdx, [*]; mov [*], rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryInstanceBlueprintWrapper:SetNamedParam"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov [r8+0x8], rax; lea rdx, [*]; xor r9d, r9d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (Emplace)
    {
        const TPairInitializer<const FName&, const float&> Initializer(ParamName, Value);
        FSetElementId ElementId;

        Emplace(&NamedParams, &ElementId, &Initializer, nullptr);

        return;
    }

    static auto EmplaceInPlace = Anchor::Optional<void* (*)(TMap<FName, float>*, TPair<FSetElementId, bool>*, int32, const TPairInitializer<const FName&, const float&>*)>(TEXT("TSet<TTuple<FName, float>>::Emplace in place"))
        .Exec(TEXT("/Script/AIModule.EnvQueryInstanceBlueprintWrapper:SetNamedParam"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov [r9+0x8], rax; lea rdx, [*]; xor r8d, r8d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (EmplaceInPlace)
    {
        const TPairInitializer<const FName&, const float&> Initializer(ParamName, Value);
        TPair<FSetElementId, bool> Element;

        EmplaceInPlace(&NamedParams, &Element, 0, &Initializer);

        return;
    }

    static auto Add = Anchor::Function<float* (*)(TMap<FName, float>*, FName*, float*)>(TEXT("TMap<FName, float>::Add"))
        .Exec(TEXT("/Script/AIModule.EnvQueryInstanceBlueprintWrapper:SetNamedParam"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("lea r*, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    Add(&NamedParams, &ParamName, &Value);
}

UScriptStruct* FAIDynamicParam::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.AIDynamicParam"));

    return Struct;
}

int32 FAIDynamicParam::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

FName FAIDynamicParam::GetParamName()
{
    static auto ParamName = StaticStruct()->FindPropertyByName(FName(TEXT("ParamName")));

    return ParamName->GetPropertyValue_InContainer<FName>(this);
}

EAIParamType& FAIDynamicParam::GetParamType()
{
    static auto ParamType = StaticStruct()->FindPropertyByName(FName(TEXT("ParamType")));

    return *ParamType->ContainerPtrToValuePtr<EAIParamType>(this);
}

float& FAIDynamicParam::GetValue()
{
    static auto Value = StaticStruct()->FindPropertyByName(FName(TEXT("Value")));

    return *Value->ContainerPtrToValuePtr<float>(this);
}
