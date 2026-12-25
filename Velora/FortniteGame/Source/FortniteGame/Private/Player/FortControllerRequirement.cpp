#include "pch.h"
#include "Player/FortControllerRequirement.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

FControllerRequirementTestContext::FControllerRequirementTestContext(const AController* TestSubjectController, const AController* OtherController)
{
    FMemory::Memzero(Data, sizeof(Data));

    StaticStruct()->InitializeStruct(this);

    SetParticipant(TEXT("TestSubjectActor"), TEXT("TestSubjectController"), TestSubjectController);
    SetParticipant(TEXT("OtherActor"), TEXT("OtherController"), OtherController);
}

FControllerRequirementTestContext::~FControllerRequirementTestContext()
{
    StaticStruct()->DestroyStruct(this);
}

UScriptStruct* FControllerRequirementTestContext::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.ControllerRequirementTestContext"));

    return Struct;
}

void FControllerRequirementTestContext::SetParticipant(const TCHAR* ActorName, const TCHAR* ControllerName, const AController* Controller)
{
    *StaticStruct()->FindPropertyByName(FName(ActorName))->ContainerPtrToValuePtr<AActor*>(this) = Controller ? Controller->GetPawn() : nullptr;
    *StaticStruct()->FindPropertyByName(FName(ControllerName))->ContainerPtrToValuePtr<const AController*>(this) = Controller;
}

UClass* UFortControllerRequirement::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortControllerRequirement"));

    return Class;
}

bool UFortControllerRequirement::IsRequirementMet(const AController* Controller, const AController* OtherController) const
{
    static auto IsRequirementMet = Anchor::Function<bool (*)(const UFortControllerRequirement*, const void*)>(TEXT("UFortControllerRequirement::IsRequirementMet"))
        .Native(TEXT("/Script/FortniteGame.FortControllerRequirement:IsRequirementMet"))
        .Get();
    static auto Function = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortControllerRequirement:IsRequirementMet"));
    static auto RequestContext = Function ? Function->FindPropertyByName(FName(TEXT("RequestContext"))) : nullptr;
    static auto bTestContext = RequestContext && !RequestContext->GetOffset_ForInternal() && FControllerRequirementTestContext::StaticStruct();
    static auto HasUnlockedConditionalNPCBenefit = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortControllerRequirement_HasUnlockedConditionalNPCBenefit"));
    static auto HasUnlockedConditionalNPCBenefitLevel = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortControllerRequirement_HasUnlockedConditionalNPCBenefitLevel"));

    if (!bTestContext)
        return IsRequirementMet(this, Controller);

    if ((!OtherController || !OtherController->GetPawn()) && ((HasUnlockedConditionalNPCBenefit && IsA(HasUnlockedConditionalNPCBenefit)) || (HasUnlockedConditionalNPCBenefitLevel && IsA(HasUnlockedConditionalNPCBenefitLevel))))
        return false;

    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortControllerRequirement:IsRequirementMet"))
        .Find("call 0x*; xor al, [r*+0x*]")
        .Get();

    static auto bInverseCondition = bInlined ? (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bInverseCondition"))) : nullptr;

    FControllerRequirementTestContext TestContext(Controller, OtherController);

    return IsRequirementMet(this, &TestContext) != (bInverseCondition && bInverseCondition->GetPropertyValue_InContainer(this));
}
