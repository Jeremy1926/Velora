#include "pch.h"
#include "Conversation/FortConversationTaskNode_HireNPC.h"
#include "Conversation/FortConversationContextLibrary.h"
#include "Conversation/FortNPCConversationParticipantComponent.h"
#include "ConversationParticipantComponent.h"
#include "Abilities/FortHealthSet.h"
#include "Pawns/FortPawnComponent_Convert.h"
#include "Pawns/FortPlayerPawn.h"
#include "Player/FortPlayerController.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortConversationTaskNode_HireNPC::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortConversationTaskNode_HireNPC"));

    return Class;
}

FConversationTaskResult UFortConversationTaskNode_HireNPC::ExecuteTaskNode_Implementation(const FConversationContext& Context) const
{
    auto PlayerController = UFortConversationContextLibrary::GetParticipantPlayerController(Context);
    auto PlayerPawn = PlayerController ? PlayerController->GetMyFortPawn() : nullptr;
    auto ConvertComponent = PlayerPawn ? PlayerPawn->FindComponentByClass<UFortPawnComponent_Convert>() : nullptr;
    auto NPCComponent = UFortConversationContextLibrary::GetParticipantComponentNPC(Context);
    auto NPCPawn = Cast<AFortPawn>(NPCComponent ? NPCComponent->GetOwner() : nullptr);

    static auto bRefusesDeadPawn = Anchor::Exists()
        .String(TEXT("[%s] Pawn (%s) is being converted by Owner (%s)"))
        .Start()
        .Find("cmp [r*+0x*], rdi; jz 0x*; mov rax, [rdi]; mov rcx, rdi; call [rax+0x*]; xorps xmm1, xmm1; ucomiss xmm1, xmm0; jnb 0x*; test byte ptr [rdi+0x*], 0x20; jnz 0x*")
        .Or()
        .String(TEXT("[%s] Pawn (%s) is being converted by Owner (%s)"))
        .Start()
        .Find("cmp [r*+0x*], rdi; jz 0x*; mov rcx, rdi; call 0x*; test al, al; jnz 0x*")
        .Get();
    static auto bIsDying = (UBoolProperty*)AFortPawn::StaticClass()->FindPropertyByName(FName(TEXT("bIsDying")));

    if (bRefusesDeadPawn && NPCPawn && ((bIsDying && bIsDying->GetPropertyValue_InContainer(NPCPawn)) || (NPCPawn->GetHealthSet() && NPCPawn->GetHealthSet()->GetHealth().GetCurrentValue() <= 0.0f)))
        return FConversationTaskResult::ReturnToCurrentClientChoice();

    if (!ConvertComponent || !NPCPawn || !PayPrice(Context, FindServicePrice(Context, FName(TEXT("HireNPC")), 0)))
        return FConversationTaskResult::ReturnToCurrentClientChoice();

    ConvertComponent->ConvertPawn(NPCPawn);

    return FConversationTaskResult::AdvanceConversation();
}

void UFortConversationTaskNode_HireNPC::GatherStaticExtraData_Implementation(const FConversationContext& Context, TArray<FConversationNodeParameterPair>& InOutExtraData) const
{
    UFortConversationTaskNode::GatherStaticExtraData_Implementation(Context, InOutExtraData);

    if (!Cast<UFortNPCConversationParticipantComponent>(UFortConversationContextLibrary::GetParticipantComponentNPC(Context)))
        return;

    const TOptional<int32> HirePrice = FindServicePrice(Context, FName(TEXT("HireNPC")), 0);

    if (HirePrice.IsSet())
        InOutExtraData.Add({ FString(TEXT("cost")), FString::FromInt(HirePrice.GetValue()) });
}
