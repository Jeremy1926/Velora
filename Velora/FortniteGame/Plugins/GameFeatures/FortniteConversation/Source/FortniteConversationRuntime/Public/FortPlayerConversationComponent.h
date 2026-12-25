#pragma once

#include "ConversationParticipantComponent.h"

class UFortNonPlayerConversationParticipantComponent;

class UFortPlayerConversationComponent : public UConversationParticipantComponent
{
public:
    static UClass* StaticClass();

    void RequestServerAbortConversation_Implementation();

    void RequestServerAbortConversationWithParticipant_Implementation(UFortNonPlayerConversationParticipantComponent* Participant);
};
