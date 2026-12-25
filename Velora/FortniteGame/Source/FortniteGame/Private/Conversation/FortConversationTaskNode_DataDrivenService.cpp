#include "pch.h"
#include "Conversation/FortConversationTaskNode_DataDrivenService.h"
#include "Conversation/FortConversationContextLibrary.h"
#include "Conversation/FortNPCConversationParticipantComponent.h"
#include "AI/FortAthenaAIBotController.h"
#include "Player/FortControllerEffect.h"
#include "Player/FortPlayerController.h"
#include "GameplayEffectTypes.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "Scanner.h"

struct FDataDrivenServiceUsedStock
{
    TWeakObjectPtr<UConversationParticipantComponent> NPCComponent;
    const UFortConversationTaskNode_DataDrivenService* Service;
    int32 Count;
};

static TArray<FDataDrivenServiceUsedStock> UsedStock;

UClass* UFortConversationTaskNode_DataDrivenService::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortConversationTaskNode_DataDrivenService"));

    return Class;
}

FConversationTaskResult UFortConversationTaskNode_DataDrivenService::ExecuteTaskNode_Implementation(const FConversationContext& Context) const
{
    auto PlayerController = UFortConversationContextLibrary::GetParticipantPlayerController(Context);
    auto NPCComponent = UFortConversationContextLibrary::GetParticipantComponentNPC(Context);

    if (!PlayerController || !NPCComponent || CheckForFailedRequirements(Context))
        return FConversationTaskResult::ReturnToCurrentClientChoice();

    const int32 StockCount = (int32)GetLimitedStockCount().GetValueAtLevel(0.0f);
    FDataDrivenServiceUsedStock* Stock = nullptr;

    for (int32 Index = UsedStock.Num() - 1; Index >= 0; Index--)
    {
        if (!UsedStock[Index].NPCComponent.Get())
        {
            UsedStock.RemoveAt(Index);
            continue;
        }

        if (UsedStock[Index].NPCComponent.Get() == NPCComponent && UsedStock[Index].Service == this)
            Stock = &UsedStock[Index];
    }

    if (StockCount > 0 && Stock && Stock->Count >= StockCount)
        return FConversationTaskResult::ReturnToCurrentClientChoice();

    const TOptional<int32> Price = FindServicePrice(Context, GetPricingKey(), GetPricingColumn());

    if (IsPricingEnabled() && (!Price.IsSet() || !PayPrice(Context, Price)))
        return FConversationTaskResult::ReturnToCurrentClientChoice();

    ApplyEffects(Context);

    if (Stock)
        Stock->Count++;
    else
        UsedStock.Add(FDataDrivenServiceUsedStock{ NPCComponent, this, 1 });

    return FConversationTaskResult::AdvanceConversation();
}

void UFortConversationTaskNode_DataDrivenService::ApplyEffects(const FConversationContext& Context) const
{
    auto PlayerController = UFortConversationContextLibrary::GetParticipantPlayerController(Context);
    auto NPCComponent = Cast<UFortNPCConversationParticipantComponent>(UFortConversationContextLibrary::GetParticipantComponentNPC(Context));
    AController* NPCController = NPCComponent ? NPCComponent->GetBotControllerOwner() : nullptr;

    FEffectRequestContext RequestContext;
    RequestContext.GetInstigatingController() = NPCController;
    RequestContext.SetInstigatingActor(UFortConversationContextLibrary::GetParticipantActorNPC(Context));

    for (auto& Config : GetEffectRecipientConfigs())
    {
        AController* TargetController = Config.Recipient == EDataDrivenEffectRecipient::NPC ? NPCController : (AController*)PlayerController;

        if (!TargetController)
            continue;

        for (auto Effect : Config.Effects)
        {
            if (Effect)
                Effect->ApplyEffect(TargetController, RequestContext);
        }
    }
}

const FConversationParticipantRequirement* UFortConversationTaskNode_DataDrivenService::CheckForFailedRequirements(const FConversationContext& Context) const
{
    static auto CheckForFailedRequirements = Anchor::Optional<const FConversationParticipantRequirement* (*)(const UFortConversationTaskNode_DataDrivenService*, const FConversationContext&)>(TEXT("UFortConversationTaskNode_DataDrivenService::CheckForFailedRequirements"))
        .String(TEXT("[%s]: Service has no cost set, returning FailedAndHidden"))
        .Start()
        .Find("mov rdx, rsi; mov rcx, rdi; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_DataDrivenService"), 0)
        .Find("mov rdx, rsi; mov rcx, rdi; call 0x*; test rax, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s]: Service has no cost set, returning FailedAndHidden"))
        .Start()
        .Find("mov rdx, *; mov rcx, *; call 0x*; test rax, rax; jz 0x*; mov al, [rax+0x10]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_DataDrivenService"), 0)
        .Find("mov rdx, *; mov rcx, *; call 0x*; test rax, rax; jz 0x*; mov al, [rax+0x10]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_DataDrivenService"), 0)
        .Find("mov rcx, *; mov rdx, *; call 0x*; test rax, rax; jz 0x*; mov al, [rax+0x10]")
        .Find("call 0x*")
        .Target()
        .Get();

    if (CheckForFailedRequirements)
        return CheckForFailedRequirements(this, Context);

    static auto IsRequirementMet = Anchor::Optional<bool (*)(const FConversationParticipantRequirement*, const FConversationContext&)>(TEXT("FConversationParticipantRequirement::IsRequirementMet"))
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_DataDrivenService"), 0)
        .Find("mov rcx, *; mov rdx, *; call 0x*; mov edx, eax; not dl")
        .Find("call 0x*")
        .Target()
        .Get();

    if (!IsRequirementMet)
        return nullptr;

    static auto Requirements = StaticClass()->FindPropertyByName(FName(TEXT("Requirements")));
    static auto RequirementMatchPolicy = StaticClass()->FindPropertyByName(FName(TEXT("RequirementMatchPolicy")));

    auto& RequirementData = *Requirements->ContainerPtrToValuePtr<TArray<uint8>>(this);
    const uint8 MatchPolicy = *RequirementMatchPolicy->ContainerPtrToValuePtr<uint8>(this);

    for (int32 Index = 0; Index < RequirementData.Num(); Index++)
    {
        auto Requirement = (const FConversationParticipantRequirement*)(RequirementData.GetData() + Index * FConversationParticipantRequirement::StaticStruct()->GetPropertiesSize());
        const bool bRequirementMet = IsRequirementMet(Requirement, Context);

        if (MatchPolicy == 0 && !bRequirementMet)
            return Requirement;

        if (MatchPolicy == 1 && bRequirementMet)
            return nullptr;
    }

    return nullptr;
}

const TArray<FEffectRecipientConfig>& UFortConversationTaskNode_DataDrivenService::GetEffectRecipientConfigs() const
{
    static auto EffectRecipientConfigs = StaticClass()->FindPropertyByName(FName(TEXT("EffectRecipientConfigs")));

    return *EffectRecipientConfigs->ContainerPtrToValuePtr<TArray<FEffectRecipientConfig>>(this);
}

bool UFortConversationTaskNode_DataDrivenService::IsPricingEnabled() const
{
    static auto bPricingEnabled = StaticClass()->FindPropertyByName(FName(TEXT("bPricingEnabled")));

    return !bPricingEnabled || *bPricingEnabled->ContainerPtrToValuePtr<bool>(this);
}

FName UFortConversationTaskNode_DataDrivenService::GetPricingKey() const
{
    static auto PricingKey = StaticClass()->FindPropertyByName(FName(TEXT("PricingKey")));

    return PricingKey->GetPropertyValue_InContainer<FName>(this);
}

int32 UFortConversationTaskNode_DataDrivenService::GetPricingColumn() const
{
    static auto PricingColumn = StaticClass()->FindPropertyByName(FName(TEXT("PricingColumn")));

    return *PricingColumn->ContainerPtrToValuePtr<int32>(this);
}

const FScalableFloat& UFortConversationTaskNode_DataDrivenService::GetLimitedStockCount() const
{
    static auto LimitedStockCount = StaticClass()->FindPropertyByName(FName(TEXT("LimitedStockCount")));

    return *LimitedStockCount->ContainerPtrToValuePtr<FScalableFloat>(this);
}

UObject* UFortConversationTaskNode_DataDrivenService::GetServiceBriefConfigCollection() const
{
    static auto ServiceBriefConfigCollection = StaticClass()->FindPropertyByName(FName(TEXT("ServiceBriefConfigCollection")));

    return ServiceBriefConfigCollection ? *ServiceBriefConfigCollection->ContainerPtrToValuePtr<UObject*>(this) : nullptr;
}

FName UFortConversationTaskNode_DataDrivenService::GetServiceBriefCollectionKeyOveride() const
{
    static auto ServiceBriefCollectionKeyOveride = StaticClass()->FindPropertyByName(FName(TEXT("ServiceBriefCollectionKeyOveride")));

    return ServiceBriefCollectionKeyOveride ? ServiceBriefCollectionKeyOveride->GetPropertyValue_InContainer<FName>(this) : NAME_None;
}

void UFortConversationTaskNode_DataDrivenService::GatherStaticExtraData_Implementation(const FConversationContext& Context, TArray<FConversationNodeParameterPair>& InOutExtraData) const
{
    UFortConversationTaskNode::GatherStaticExtraData_Implementation(Context, InOutExtraData);

    const TOptional<int32> Price = FindServicePrice(Context, GetPricingKey(), GetPricingColumn());

    if (Price.IsSet())
        InOutExtraData.Add({ FString(TEXT("cost")), FString::FromInt(Price.GetValue()) });

    if (auto FailedRequirement = CheckForFailedRequirements(Context))
        InOutExtraData.Add({ FString(TEXT("cannotusereason")), FailedRequirement->GetCannotUseReasonParameter() });
    else if (IsPricingEnabled() && !CanPlayerAffordPrice(Context, Price))
        InOutExtraData.Add({ FString(TEXT("cannotusereason")), FString(TEXT("cannotafford")) });

    if (auto ServiceBriefConfigCollection = GetServiceBriefConfigCollection())
        InOutExtraData.Add({ FString(TEXT("configdef")), UKismetSystemLibrary::GetPathName(ServiceBriefConfigCollection) });

    const FName ServiceBriefCollectionKeyOveride = GetServiceBriefCollectionKeyOveride();

    if (ServiceBriefCollectionKeyOveride != NAME_None)
        InOutExtraData.Add({ FString(TEXT("configkey")), ServiceBriefCollectionKeyOveride.ToString() });
}

UScriptStruct* FConversationParticipantRequirement::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.ConversationParticipantRequirement"));

    return Struct;
}

const FString& FConversationParticipantRequirement::GetCannotUseReasonParameter() const
{
    static auto CannotUseReasonParameter = StaticStruct()->FindPropertyByName(FName(TEXT("CannotUseReasonParameter")));

    return *CannotUseReasonParameter->ContainerPtrToValuePtr<FString>(this);
}
