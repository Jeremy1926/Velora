#include "pch.h"
#include "Conversation/FortNonPlayerConversationParticipantComponent.h"
#include "Conversation/FortNPCConversationParticipantComponent.h"
#include "Engine/DataTable.h"
#include "FortGameFeatureData.h"
#include "Math/UnrealMathUtility.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

FSupportedService::FSupportedService(const uint8* ServiceRow)
{
    static auto NPCDynamicServiceRow = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.NPCDynamicServiceRow"));
    static auto RowServiceTag = NPCDynamicServiceRow->FindPropertyByName(FName(TEXT("ServiceTag")));
    static auto RowAdditionalRequirementTag = NPCDynamicServiceRow->FindPropertyByName(FName(TEXT("AdditionalRequirementTag")));
    static auto bRowShowAsLockedIfUnavailable = NPCDynamicServiceRow->FindPropertyByName(FName(TEXT("bShowAsLockedIfUnavailable")));
    static auto ServiceTag = StaticStruct()->FindPropertyByName(FName(TEXT("ServiceTag")));
    static auto AdditionalRequirementTag = StaticStruct()->FindPropertyByName(FName(TEXT("AdditionalRequirementTag")));
    static auto bShowAsLockedIfUnavailable = StaticStruct()->FindPropertyByName(FName(TEXT("bShowAsLockedIfUnavailable")));

    StaticStruct()->InitializeStruct(this);
    ServiceTag->SetPropertyValue_InContainer(this, RowServiceTag->GetPropertyValue_InContainer<FGameplayTag>(ServiceRow));

    if (RowAdditionalRequirementTag && AdditionalRequirementTag)
        AdditionalRequirementTag->SetPropertyValue_InContainer(this, RowAdditionalRequirementTag->GetPropertyValue_InContainer<FGameplayTag>(ServiceRow));

    if (bRowShowAsLockedIfUnavailable && bShowAsLockedIfUnavailable)
        *bShowAsLockedIfUnavailable->ContainerPtrToValuePtr<bool>(this) = *bRowShowAsLockedIfUnavailable->ContainerPtrToValuePtr<bool>(ServiceRow);
}

FSupportedService::FSupportedService(const FSupportedService& Other)
{
    StaticStruct()->InitializeStruct(this);
    StaticStruct()->CopyScriptStruct(this, &Other);
}

FSupportedService::~FSupportedService()
{
    StaticStruct()->DestroyStruct(this);
}

UScriptStruct* FSupportedService::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.SupportedService"));

    return Struct;
}

int32 FSupportedService::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

FGameplayTag FSupportedService::GetServiceTag() const
{
    static auto ServiceTag = StaticStruct()->FindPropertyByName(FName(TEXT("ServiceTag")));

    return ServiceTag->GetPropertyValue_InContainer<FGameplayTag>(this);
}

UClass* UFortNonPlayerConversationParticipantComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortNonPlayerConversationParticipantComponent"));

    return Class;
}

void UFortNonPlayerConversationParticipantComponent::InitializeServices()
{
    static auto NPCDynamicServiceRow = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.NPCDynamicServiceRow"));
    static auto NPC = NPCDynamicServiceRow->FindPropertyByName(FName(TEXT("NPC")));
    static auto Chance = NPCDynamicServiceRow->FindPropertyByName(FName(TEXT("Chance")));
    static auto Priority = NPCDynamicServiceRow->FindPropertyByName(FName(TEXT("Priority")));
    static auto MaxServices = UFortNPCConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("MaxServices")));
    static auto bServiceDataInitialized = StaticClass()->FindPropertyByName(FName(TEXT("bServiceDataInitialized")));

    if (!HasServiceData())
        return;

    if (bServiceDataInitialized)
    {
        if (*bServiceDataInitialized->ContainerPtrToValuePtr<bool>(this))
            return;

        *bServiceDataInitialized->ContainerPtrToValuePtr<bool>(this) = true;
    }

    auto& Services = GetServices();

    if (!Services)
        Services = LoadObject<UDataTable>(nullptr, TEXT("/BattlepassS15/Balance/DataTables/NPCServices.NPCServices"));

    if (!GetSalesInventory())
        GetSalesInventory() = LoadObject<UDataTable>(nullptr, TEXT("/BattlepassS15/Balance/DataTables/NPCSales.NPCSales"));

    auto ServicesTable = UFortGameFeatureData::GetPlaylistDataTable(this, Services);

    if (!ServicesTable)
        return;

    const FGameplayTag ProviderTag = GetServiceProviderTag();
    std::vector<const uint8*> RolledServices;

    for (auto& RowPair : ServicesTable->RowMap)
    {
        const uint8* Row = RowPair.Value;

        if (NPC->GetPropertyValue_InContainer<FGameplayTag>(Row) == ProviderTag && FMath::FRand() < *Chance->ContainerPtrToValuePtr<float>(Row))
            RolledServices.push_back(Row);
    }

    std::stable_sort(RolledServices.begin(), RolledServices.end(), [](const uint8* A, const uint8* B)
    {
        return *Priority->ContainerPtrToValuePtr<int32>(A) > *Priority->ContainerPtrToValuePtr<int32>(B);
    });

    const int32 ServiceLimit = *MaxServices->ContainerPtrToValuePtr<int32>(this);

    for (size_t Index = 0; Index < RolledServices.size() && (ServiceLimit <= 0 || Index < (size_t)ServiceLimit); Index++)
        AddSupportedService(RolledServices[Index]);
}

bool UFortNonPlayerConversationParticipantComponent::HasServiceData() const
{
    static auto SupportedServices = StaticClass()->FindPropertyByName(FName(TEXT("SupportedServices")));

    return SupportedServices || Cast<UFortNPCConversationParticipantComponent>(this);
}

FGameplayTag UFortNonPlayerConversationParticipantComponent::GetServiceProviderTag() const
{
    if (auto NPCConversationParticipantComponent = Cast<UFortNPCConversationParticipantComponent>(this))
        return NPCConversationParticipantComponent->GetNPCTag();

    static auto ServiceProviderIDTag = StaticClass()->FindPropertyByName(FName(TEXT("ServicePricingKeyRemappingsTag"))) ? StaticClass()->FindPropertyByName(FName(TEXT("ServiceProviderIDTag"))) : nullptr;

    const FGameplayTag ProviderIDTag = ServiceProviderIDTag ? ServiceProviderIDTag->GetPropertyValue_InContainer<FGameplayTag>(this) : FGameplayTag();

    return ProviderIDTag.IsValid() ? ProviderIDTag : GetConversationEntryTag();
}

TArray<const uint8*> UFortNonPlayerConversationParticipantComponent::GetSupportedSaleRows() const
{
    static auto NPCSaleInventoryRow = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.NPCSaleInventoryRow"));
    static auto NPC = NPCSaleInventoryRow->FindPropertyByName(FName(TEXT("NPC")));
    static auto Priority = NPCSaleInventoryRow->FindPropertyByName(FName(TEXT("Priority")));

    TArray<const uint8*> SaleRows;
    auto SalesInventory = HasServiceData() ? UFortGameFeatureData::GetPlaylistDataTable(this, GetSalesInventory()) : nullptr;

    if (!SalesInventory)
        return SaleRows;

    const FGameplayTag ProviderTag = GetServiceProviderTag();
    std::vector<const uint8*> Rows;

    for (auto& RowPair : SalesInventory->RowMap)
    {
        if (NPC->GetPropertyValue_InContainer<FGameplayTag>(RowPair.Value) == ProviderTag)
            Rows.push_back(RowPair.Value);
    }

    std::stable_sort(Rows.begin(), Rows.end(), [](const uint8* A, const uint8* B)
    {
        return *Priority->ContainerPtrToValuePtr<int32>(A) > *Priority->ContainerPtrToValuePtr<int32>(B);
    });

    for (auto Row : Rows)
        SaleRows.Add(Row);

    return SaleRows;
}

FGameplayTag UFortNonPlayerConversationParticipantComponent::GetConversationEntryTag() const
{
    static auto ConversationEntryTag = StaticClass()->FindPropertyByName(FName(TEXT("ConversationEntryTag")));

    return ConversationEntryTag->GetPropertyValue_InContainer<FGameplayTag>(this);
}

FGameplayTag UFortNonPlayerConversationParticipantComponent::GetInteractorParticipantTag() const
{
    static auto InteractorParticipantTag = StaticClass()->FindPropertyByName(FName(TEXT("InteractorParticipantTag")));

    return InteractorParticipantTag->GetPropertyValue_InContainer<FGameplayTag>(this);
}

FGameplayTag UFortNonPlayerConversationParticipantComponent::GetSelfParticipantTag() const
{
    static auto SelfParticipantTag = StaticClass()->FindPropertyByName(FName(TEXT("SelfParticipantTag")));

    return SelfParticipantTag->GetPropertyValue_InContainer<FGameplayTag>(this);
}

void UFortNonPlayerConversationParticipantComponent::AddSupportedService(const uint8* ServiceRow)
{
    static auto SupportedServices = UFortNPCConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("SupportedServices")));
    static auto ServiceTag = ((UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.NPCDynamicServiceRow")))->FindPropertyByName(FName(TEXT("ServiceTag")));

    if (IsSupportedServicesArray())
        SupportedServices->ContainerPtrToValuePtr<TRuntimeSizedArray<FSupportedService>>(this)->Add(FSupportedService(ServiceRow));
    else
        SupportedServices->ContainerPtrToValuePtr<FGameplayTagContainer>(this)->AddTag(ServiceTag->GetPropertyValue_InContainer<FGameplayTag>(ServiceRow));
}

bool UFortNonPlayerConversationParticipantComponent::IsSupportedServicesArray()
{
    static auto SupportedServices = UFortNPCConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("SupportedServices")));
    static auto Auth_Conversations = UConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("Auth_Conversations")));
    static auto bSupportedServicesArray = Auth_Conversations && ((const FField*)SupportedServices)->GetClass() == ((const FField*)Auth_Conversations)->GetClass();

    return bSupportedServicesArray;
}

FGameplayTagContainer UFortNonPlayerConversationParticipantComponent::GetSupportedServices() const
{
    static auto SupportedServices = UFortNPCConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("SupportedServices")));

    if (!IsSupportedServicesArray())
        return *SupportedServices->ContainerPtrToValuePtr<FGameplayTagContainer>(this);

    FGameplayTagContainer ServiceTags;

    for (auto& SupportedService : *SupportedServices->ContainerPtrToValuePtr<TRuntimeSizedArray<FSupportedService>>(this))
        ServiceTags.AddTag(SupportedService.GetServiceTag());

    return ServiceTags;
}

UDataTable*& UFortNonPlayerConversationParticipantComponent::GetServices() const
{
    static auto Services = UFortNPCConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("Services")));

    return *Services->ContainerPtrToValuePtr<UDataTable*>((void*)this);
}

UDataTable*& UFortNonPlayerConversationParticipantComponent::GetSalesInventory() const
{
    static auto SalesInventory = UFortNPCConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("SalesInventory")));

    return *SalesInventory->ContainerPtrToValuePtr<UDataTable*>((void*)this);
}
