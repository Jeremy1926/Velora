#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"

class AActor;
class UClass;
class UConversationInstance;
struct FFrame;

class UConversationLibrary : public UBlueprintFunctionLibrary
{
public:
    static UConversationInstance* StartConversation(FGameplayTag ConversationEntryTag, AActor* Instigator, FGameplayTag InstigatorTag, AActor* Target, FGameplayTag TargetTag);

    static const uint8* GetStrippedStartConversation();

    static UConversationInstance* StartConversationByReference(const void* ConversationEntryTag, AActor* Instigator, const void* InstigatorTag, AActor* Target, const void* TargetTag, UClass* const* ConversationInstanceClass);

    void execStartConversation(FFrame& Stack, void* const Z_Param__Result);
};
