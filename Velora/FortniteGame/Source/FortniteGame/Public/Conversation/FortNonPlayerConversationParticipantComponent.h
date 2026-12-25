#pragma once

#include "ConversationParticipantComponent.h"
#include "GameplayTagContainer.h"

class UDataTable;
class UScriptStruct;

struct FSupportedService
{
    FSupportedService(const uint8* ServiceRow);

    FSupportedService(const FSupportedService& Other);

    ~FSupportedService();

    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    FGameplayTag GetServiceTag() const;

private:
    alignas(void*) uint8 Data[0x18];
};

class UFortNonPlayerConversationParticipantComponent : public UConversationParticipantComponent
{
public:
    static UClass* StaticClass();

    void InitializeServices();

    bool HasServiceData() const;

    FGameplayTag GetServiceProviderTag() const;

    TArray<const uint8*> GetSupportedSaleRows() const;

    FGameplayTag GetConversationEntryTag() const;

    FGameplayTag GetInteractorParticipantTag() const;

    FGameplayTag GetSelfParticipantTag() const;

    void AddSupportedService(const uint8* ServiceRow);

    static bool IsSupportedServicesArray();

    FGameplayTagContainer GetSupportedServices() const;

    UDataTable*& GetServices() const;

    UDataTable*& GetSalesInventory() const;
};
