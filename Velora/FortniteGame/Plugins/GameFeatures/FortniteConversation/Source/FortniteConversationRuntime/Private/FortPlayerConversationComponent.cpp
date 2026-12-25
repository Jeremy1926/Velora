#include "pch.h"
#include "FortPlayerConversationComponent.h"
#include "Conversation/FortNonPlayerConversationParticipantComponent.h"
#include "ConversationInstance.h"
#include "GameFramework/Actor.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortPlayerConversationComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteConversationRuntime.FortPlayerConversationComponent"));

    return Class;
}

void UFortPlayerConversationComponent::RequestServerAbortConversation_Implementation()
{
    DETOUR(UFortPlayerConversationComponent, RequestServerAbortConversation_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteConversationRuntime.FortPlayerConversationComponent:RequestServerAbortConversation"))
        .Find("jmp [*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteConversationRuntime.Default__FortPlayerConversationComponent"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteConversationRuntime.Default__FortPlayerConversationComponent")));

    AActor* Owner = GetOwner();

    if (Owner && Owner->HasAuthority())
        ServerAbortAllConversations();
}

void UFortPlayerConversationComponent::RequestServerAbortConversationWithParticipant_Implementation(UFortNonPlayerConversationParticipantComponent* Participant)
{
    DETOUR(UFortPlayerConversationComponent, RequestServerAbortConversationWithParticipant_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteConversationRuntime.FortPlayerConversationComponent:RequestServerAbortConversationWithParticipant"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteConversationRuntime.Default__FortPlayerConversationComponent"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteConversationRuntime.FortPlayerConversationComponent:RequestServerAbortConversationWithParticipant"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteConversationRuntime.Default__FortPlayerConversationComponent"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteConversationRuntime.Default__FortPlayerConversationComponent")));

    AActor* Owner = GetOwner();

    if (!Owner || !Owner->HasAuthority() || !Participant)
        return;

    const TArray<UConversationInstance*> Conversations = GetAuth_Conversations();

    for (auto Conversation : Conversations)
    {
        if (Conversation && Participant->GetAuth_Conversations().Contains(Conversation))
            Conversation->ServerAbortConversation();
    }
}
