#include "pch.h"
#include "Building/BuildingFoundation.h"
#include "FortGameState.h"
#include "FortWorldManager.h"
#include "Engine/World.h"
#include "Misc/EngineVersion.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/Stack.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UScriptStruct* FDynamicBuildingFoundationRepData::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.DynamicBuildingFoundationRepData"));

    return Struct;
}

void FDynamicBuildingFoundationRepData::SetTranslation(const FVector& InTranslation)
{
    static auto Translation = StaticStruct()->FindPropertyByName(FName(TEXT("Translation")));

    Translation->SetPropertyValue_InContainer<FVector>(this, InTranslation);
}

void FDynamicBuildingFoundationRepData::SetRotation(const FQuat& InRotation)
{
    static auto Rotation = StaticStruct()->FindPropertyByName(FName(TEXT("Rotation")));

    if (Rotation->GetSize() == TGameLayout<FQuat>::Size())
        Rotation->SetPropertyValue_InContainer<FQuat>(this, InRotation);
    else
        Rotation->SetPropertyValue_InContainer<FRotator>(this, InRotation.Rotator());
}

EDynamicFoundationEnabledState& FDynamicBuildingFoundationRepData::GetEnabledState()
{
    static auto EnabledState = StaticStruct()->FindPropertyByName(FName(TEXT("EnabledState")));

    return *EnabledState->ContainerPtrToValuePtr<EDynamicFoundationEnabledState>(this);
}

void ABuildingFoundation::SetDynamicFoundationTransform(const TGameValue<FTransform>& GameNewTransform)
{
    DETOUR(ABuildingFoundation, SetDynamicFoundationTransform, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:SetDynamicFoundationTransform"))
        .Find("mov [*+0x20], *; call 0x*")
        .Find("call 0x*")
        .IsTarget("ret*")
        .Optional()
        .AtCall());

    static auto Offset = Anchor::Offset(TEXT("ABuildingFoundation::TransformIsSet"))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("call 0x*; test al, al")
        .Target()
        .Is("mov dl, [rcx+0x*]; cmp dl, 0x2; jb 0x*; xor al, al; cmp dl, 0x2; jnz 0x*; cmp [rcx+0x*], al; jl 0x*")
        .Find("cmp [rcx+0x*], al")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("call 0x*; test al, al")
        .Target()
        .Is("mov dl, [rcx+0x*]; cmp dl, 0x2; jb 0x*; xor al, al; cmp dl, 0x2; jnz 0x*; cmp [rcx+0x*], al; jl 0x*")
        .Find("cmp [rcx+0x*], al")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Log(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("test byte ptr [*+0x*], 0x*")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Log(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("test byte ptr [*+0x*], 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Caller()
        .Find("cmp byte ptr [*+0x*], 0x0; js 0x*")
        .DispValue();

    static auto bSignBit = Anchor::Exists()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("call 0x*; test al, al")
        .Target()
        .Is("mov dl, [rcx+0x*]; cmp dl, 0x2; jb 0x*; xor al, al; cmp dl, 0x2; jnz 0x*; cmp [rcx+0x*], al; jl 0x*")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("call 0x*; test al, al")
        .Target()
        .Is("mov dl, [rcx+0x*]; cmp dl, 0x2; jb 0x*; xor al, al; cmp dl, 0x2; jnz 0x*; cmp [rcx+0x*], al; jl 0x*")
        .Get();

    static auto Mask = bSignBit ? (uint8_t)0x80 : (uint8_t)Anchor::Offset(TEXT("ABuildingFoundation::TransformIsSet"))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("test byte ptr [*+0x*], 0x*")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("test byte ptr [*+0x*], 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Caller()
        .Find("cmp byte ptr [*+0x*], 0x0; js 0x*")
        .Value();

    static auto DynamicFoundationRepData = GetClass()->FindPropertyByName(FName(TEXT("DynamicFoundationRepData")));
    static auto DynamicFoundationTransform = GetClass()->FindPropertyByName(FName(TEXT("DynamicFoundationTransform")));

    const FTransform NewTransform = GameNewTransform.Get();

    FlushNetDormancy();

    DynamicFoundationTransform->SetPropertyValue_InContainer<FTransform>(this, NewTransform);
    *((uint8_t*)this + Offset) |= Offset && !Mask ? 0x80 : Mask;

    if (!DynamicFoundationRepData)
    {
        OnRep_DynamicFoundationTransform();
        return;
    }

    auto& RepData = *DynamicFoundationRepData->ContainerPtrToValuePtr<FDynamicBuildingFoundationRepData>(this);
    RepData.SetTranslation(NewTransform.GetTranslation());
    RepData.SetRotation(NewTransform.GetRotation());

    static auto FoundationEnabledState = GetClass()->FindPropertyByName(FName(TEXT("FoundationEnabledState")));

    if (!FoundationEnabledState || *FoundationEnabledState->ContainerPtrToValuePtr<EDynamicFoundationEnabledState>(this) != EDynamicFoundationEnabledState::Disabled)
        OnRep_DynamicFoundationRepData();
}

void ABuildingFoundation::execSetDynamicFoundationTransform(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(ABuildingFoundation, execSetDynamicFoundationTransform, Anchor::Hook()
        .StubExec(TEXT("/Script/FortniteGame.BuildingFoundation:SetDynamicFoundationTransform"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.BuildingFoundation:SetDynamicFoundationTransform")));

    TGameValue<FTransform> NewTransform;

    Stack.StepCompiledIn(&NewTransform);
    Stack.Code += !!Stack.Code;

    SetDynamicFoundationTransform(NewTransform);
}

void ABuildingFoundation::PostUpdate(EFortBuildingPersistentState PersistentState, const FReservedRandomValues* ReservedRandomValues)
{
    DETOUR(ABuildingFoundation, PostUpdate, Anchor::Hook()
        .If(DETOUR_ORIGINAL(ABuildingFoundation, SetDynamicFoundationTransform) || DETOUR_ORIGINAL(ABuildingFoundation, execSetDynamicFoundationTransform))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Log(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Start()
        .Or()
        .If(DETOUR_ORIGINAL(ABuildingFoundation, SetDynamicFoundationTransform) || DETOUR_ORIGINAL(ABuildingFoundation, execSetDynamicFoundationTransform))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Log(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Start()
        .Or()
        .If(DETOUR_ORIGINAL(ABuildingFoundation, SetDynamicFoundationTransform) || DETOUR_ORIGINAL(ABuildingFoundation, execSetDynamicFoundationTransform))
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Log(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .Caller()
        .Inline());

    if (!TransformIsSet())
        SetDynamicFoundationTransform(GetTransform());

    Original(PersistentState, ReservedRandomValues);

    static auto FoundationEnabledState = GetClass()->FindPropertyByName(FName(TEXT("FoundationEnabledState")));

    if (FoundationEnabledState && *FoundationEnabledState->ContainerPtrToValuePtr<EDynamicFoundationEnabledState>(this) == EDynamicFoundationEnabledState::Disabled && GetLevelToStream() != NAME_None)
        StreamOutMyBuilding();
}

void ABuildingFoundation::SetDynamicFoundationEnabled(bool bEnabled)
{
    static auto FoundationEnabledState = GetClass()->FindPropertyByName(FName(TEXT("FoundationEnabledState")));
    static auto DynamicFoundationRepData = GetClass()->FindPropertyByName(FName(TEXT("DynamicFoundationRepData")));
    static auto bFoundationEnabled = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bFoundationEnabled")));
    static auto bConditionalFoundation = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bConditionalFoundation")));
    static auto Offset = Anchor::Offset(TEXT("ABuildingFoundation::bPostUpdateCalled"))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Log(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Find("or byte ptr [*+0x*], 0x*")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Log(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Find("or byte ptr [*+0x*], 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Caller()
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Disp();

    static auto Mask = (uint8_t)Anchor::Offset(TEXT("ABuildingFoundation::bPostUpdateCalled"))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Find("or byte ptr [*+0x*], 0x*")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Find("or byte ptr [*+0x*], 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Caller()
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Value();

    FlushNetDormancy();

    if (FoundationEnabledState)
    {
        auto& State = *FoundationEnabledState->ContainerPtrToValuePtr<EDynamicFoundationEnabledState>(this);
        State = bEnabled ? EDynamicFoundationEnabledState::Enabled : EDynamicFoundationEnabledState::Disabled;

        if (DynamicFoundationRepData)
        {
            DynamicFoundationRepData->ContainerPtrToValuePtr<FDynamicBuildingFoundationRepData>(this)->GetEnabledState() = State;

            if (bEnabled)
                OnRep_DynamicFoundationRepData();
        }
        else
        {
            OnRep_FoundationEnabledState();
        }
    }
    else
    {
        auto bOldEnabled = bFoundationEnabled->GetPropertyValue_InContainer(this);
        bFoundationEnabled->SetPropertyValue_InContainer(this, bEnabled);
        OnRep_FoundationEnabled(bOldEnabled);
    }

    if (!(*((uint8_t*)this + Offset) & Mask) || bConditionalFoundation->GetPropertyValue_InContainer(this) || bEnabled == (GetLevelToStream() != NAME_None))
        return;

    if (!bEnabled)
    {
        StreamOutMyBuilding();
        return;
    }

    if (auto GameState = Cast<AFortGameState>(GetWorld()->GetGameState()))
    {
        if (auto WorldManager = GameState->GetWorldManager())
            SelectAndStreamInLevel(&WorldManager->GetFoundationBuildingActorsRRV());
    }
}

void ABuildingFoundation::HandleFoundationEnabledChanged()
{
    DETOUR(ABuildingFoundation, HandleFoundationEnabledChanged, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov rcx, r*; call 0x*; mov r*, [rsp+0x*]; xor r*, rsp")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FEngineVersion::Current().GetMajor() > 4)
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov rcx, rdi; call 0x*; mov rcx, [rbp+0x*]; xor rcx, rsp")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FEngineVersion::Current().GetMajor() > 4)
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov rcx, r*; call 0x*; mov rcx, [rbp]; xor rcx, rsp")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FEngineVersion::Current().GetMajor() > 4)
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov rcx, r*; call 0x*; mov rcx, [rbp+0x*]; xor rcx, rsp")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FEngineVersion::Current().GetMajor() > 4)
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov rcx, r*; call 0x*; movaps xmm*, [rsp+0x*]; mov rcx, [rbp]; xor rcx, rsp")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FEngineVersion::Current().GetMajor() > 4)
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*; jmp 0x*")
        .Target()
        .Or()
        .If(FEngineVersion::Current().GetMajor() > 4)
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov rcx, rdi; call 0x*; mov rcx, [rbp+0x*]; xor rcx, rsp")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(FEngineVersion::Current().GetMajor() > 4)
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov rcx, r*; call 0x*; mov rcx, [rbp+0x*]; xor rcx, rsp")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Inline());

    static auto FoundationEnabledState = GetClass()->FindPropertyByName(FName(TEXT("FoundationEnabledState")));

    if (FoundationEnabledState && *FoundationEnabledState->ContainerPtrToValuePtr<EDynamicFoundationEnabledState>(this) == EDynamicFoundationEnabledState::Disabled)
        return;

    Original();
}

void ABuildingFoundation::execSetDynamicFoundationEnabled(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(ABuildingFoundation, execSetDynamicFoundationEnabled, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.BuildingFoundation:SetDynamicFoundationEnabled"))
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.BuildingFoundation:SetDynamicFoundationEnabled"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.BuildingFoundation:SetDynamicFoundationEnabled")));

    uint32 bEnabled = 0;

    Stack.StepCompiledIn(&bEnabled);
    Stack.Code += !!Stack.Code;

    SetDynamicFoundationEnabled(!!bEnabled);
}

void ABuildingFoundation::SelectAndStreamInLevel(const FReservedRandomValues* ReservedRandomValues)
{
    static auto SelectAndStreamInLevel = Anchor::Function<void (*)(ABuildingFoundation*, const FReservedRandomValues*)>(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Target()
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Get();

    SelectAndStreamInLevel(this, ReservedRandomValues);
}

bool ABuildingFoundation::StreamOutMyBuilding()
{
    static auto bNeverStreamOut = GetClass()->FindPropertyByName(FName(TEXT("bNeverStreamOut")));

    if (!bNeverStreamOut || !bNeverStreamOut->GetOffset_ForInternal())
        return false;

    static auto StreamOutMyBuilding = Anchor::Function<bool (*)(ABuildingFoundation*)>(TEXT("ABuildingFoundation::StreamOutMyBuilding"))
        .FieldPattern("80 B9 %o 00 48 8B D9", bNeverStreamOut)
        .Start()
        .Get();

    return StreamOutMyBuilding(this);
}

void ABuildingFoundation::OnRep_DynamicFoundationTransform()
{
    static auto OnRep_DynamicFoundationTransform = Anchor::Function<void (*)(ABuildingFoundation*)>(TEXT("ABuildingFoundation::OnRep_DynamicFoundationTransform"))
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationTransform"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    OnRep_DynamicFoundationTransform(this);
}

void ABuildingFoundation::OnRep_DynamicFoundationRepData()
{
    static auto OnRep_DynamicFoundationRepData = Anchor::Function<void (*)(ABuildingFoundation*)>(TEXT("ABuildingFoundation::OnRep_DynamicFoundationRepData"))
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    OnRep_DynamicFoundationRepData(this);
}

void ABuildingFoundation::OnRep_FoundationEnabledState()
{
    static auto OnRep_FoundationEnabledState = Anchor::Function<void (*)(ABuildingFoundation*)>(TEXT("ABuildingFoundation::OnRep_FoundationEnabledState"))
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_FoundationEnabledState"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    OnRep_FoundationEnabledState(this);
}

void ABuildingFoundation::OnRep_FoundationEnabled(bool bOldEnabled)
{
    static auto bTakesOldEnabled = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_FoundationEnabled"))
        .Has("setnz dl; call 0x*")
        .Get();

    if (bTakesOldEnabled)
    {
        static auto OnRep_FoundationEnabled = Anchor::Function<void (*)(ABuildingFoundation*, bool)>(TEXT("ABuildingFoundation::OnRep_FoundationEnabled"))
            .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_FoundationEnabled"))
            .Find("setnz dl; call 0x*")
            .Find("call 0x*")
            .Target()
            .Get();

        OnRep_FoundationEnabled(this, bOldEnabled);
        return;
    }

    static auto OnRep_FoundationEnabled = Anchor::Function<void (*)(ABuildingFoundation*)>(TEXT("ABuildingFoundation::OnRep_FoundationEnabled"))
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_FoundationEnabled"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    OnRep_FoundationEnabled(this);
}

bool ABuildingFoundation::TransformIsSet() const
{
    static auto Offset = Anchor::Offset(TEXT("ABuildingFoundation::TransformIsSet"))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("call 0x*; test al, al")
        .Target()
        .Is("mov dl, [rcx+0x*]; cmp dl, 0x2; jb 0x*; xor al, al; cmp dl, 0x2; jnz 0x*; cmp [rcx+0x*], al; jl 0x*")
        .Find("cmp [rcx+0x*], al")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("call 0x*; test al, al")
        .Target()
        .Is("mov dl, [rcx+0x*]; cmp dl, 0x2; jb 0x*; xor al, al; cmp dl, 0x2; jnz 0x*; cmp [rcx+0x*], al; jl 0x*")
        .Find("cmp [rcx+0x*], al")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Log(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("test byte ptr [*+0x*], 0x*")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Log(TEXT("ABuildingFoundation::SelectAndStreamInLevel"))
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("test byte ptr [*+0x*], 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Caller()
        .Find("cmp byte ptr [*+0x*], 0x0; js 0x*")
        .Disp();

    static auto bSignBit = Anchor::Exists()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("call 0x*; test al, al")
        .Target()
        .Is("mov dl, [rcx+0x*]; cmp dl, 0x2; jb 0x*; xor al, al; cmp dl, 0x2; jnz 0x*; cmp [rcx+0x*], al; jl 0x*")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("call 0x*; test al, al")
        .Target()
        .Is("mov dl, [rcx+0x*]; cmp dl, 0x2; jb 0x*; xor al, al; cmp dl, 0x2; jnz 0x*; cmp [rcx+0x*], al; jl 0x*")
        .Get();

    static auto Mask = bSignBit ? 0x80 : Anchor::Offset(TEXT("ABuildingFoundation::TransformIsSet"))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("test byte ptr [*+0x*], 0x*")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("call 0x*; or byte ptr [*+0x*], 0x*")
        .Last("test byte ptr [*+0x*], 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingFoundation:OnRep_DynamicFoundationRepData"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Caller()
        .Find("cmp byte ptr [*+0x*], 0x0; js 0x*")
        .Value();

    static auto FoundationEnabledState = GetClass()->FindPropertyByName(FName(TEXT("FoundationEnabledState")));

    if (!FoundationEnabledState)
        return GetDynamicFoundationType() == EDynamicFoundationType::Static || (*((uint8_t*)this + Offset) & (Offset && !Mask ? 0x80 : Mask));

    switch (GetDynamicFoundationType())
    {
    case EDynamicFoundationType::Static:
    case EDynamicFoundationType::StartEnabled_Stationary:
        return true;
    case EDynamicFoundationType::StartEnabled_Dynamic:
        return (*((uint8_t*)this + Offset) & (Offset && !Mask ? 0x80 : Mask)) != 0;
    case EDynamicFoundationType::StartDisabled:
        return *FoundationEnabledState->ContainerPtrToValuePtr<EDynamicFoundationEnabledState>(this) == EDynamicFoundationEnabledState::Enabled;
    }

    return false;
}

EDynamicFoundationType ABuildingFoundation::GetDynamicFoundationType() const
{
    static auto DynamicFoundationType = GetClass()->FindPropertyByName(FName(TEXT("DynamicFoundationType")));

    return *DynamicFoundationType->ContainerPtrToValuePtr<EDynamicFoundationType>(this);
}

FName ABuildingFoundation::GetLevelToStream() const
{
    static auto LevelToStream = GetClass()->FindPropertyByName(FName(TEXT("LevelToStream")));

    return LevelToStream->GetPropertyValue_InContainer<FName>(this);
}
