#include "pch.h"
#include "Athena/AthenaMarkerComponent.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/FortPlayerStateAthena.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "Scanner.h"
#include "Detour.h"

struct AthenaMarkerComponent_eventClientAddMarker_Parms
{
    AFortPlayerState* MarkerOwner;
    FFortWorldMarkerData MarkerData;
};

struct AthenaMarkerComponent_eventClientCancelMarker_Parms
{
    FMarkerID MarkerID;
};

void UAthenaMarkerComponent::ClientAddMarker(AFortPlayerState* MarkerOwner, const FFortWorldMarkerData& MarkerData)
{
    static auto ClientAddMarker = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ClientAddMarker"));
    static auto bMarkerOwner = ClientAddMarker->FindPropertyByName(FName(TEXT("MarkerOwner"))) != nullptr;

    if (!bMarkerOwner)
    {
        CallRemoteFunction(ClientAddMarker, (void*)&MarkerData, nullptr, nullptr);
        return;
    }

    AthenaMarkerComponent_eventClientAddMarker_Parms Parms{ MarkerOwner, MarkerData };

    CallRemoteFunction(ClientAddMarker, &Parms, nullptr, nullptr);
}

void UAthenaMarkerComponent::ClientCancelMarker(FMarkerID MarkerID)
{
    static auto ClientCancelMarker = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ClientCancelMarker"));

    AthenaMarkerComponent_eventClientCancelMarker_Parms Parms{ MarkerID };

    CallRemoteFunction(ClientCancelMarker, &Parms, nullptr, nullptr);
}

void UAthenaMarkerComponent::ServerAddMapMarker_Implementation(FFortWorldMarkerData MarkerData)
{
    DETOUR(UAthenaMarkerComponent, ServerAddMapMarker_Implementation, Anchor::Hook(static_cast<void (UAthenaMarkerComponent::*)(FFortWorldMarkerData)>(&UAthenaMarkerComponent::ServerAddMapMarker_Implementation))
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker"))
        .Optional()
        .Has("call [rax+0x80]; test al, al")
        .If([] { return !((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker")))->FindPropertyByName(FName(TEXT("MarkerRequest"))); })
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerAddMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker"))
        .Optional()
        .If([] { return !((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker")))->FindPropertyByName(FName(TEXT("MarkerRequest"))); })
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerAddMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker"))
        .Optional()
        .If([] { return !((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker")))->FindPropertyByName(FName(TEXT("MarkerRequest"))); })
        .Find("add [*+0x20], *; mov rax, [*]; mov rbx, [rax+0x*]")
        .Find("mov rbx, [rax+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerAddMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker"))
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerAddMapMarker_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__AthenaMarkerComponent")));

    auto PlayerController = Cast<AFortPlayerControllerAthena>(GetOwner());
    auto PlayerState = PlayerController ? Cast<AFortPlayerStateAthena>(PlayerController->GetPlayerState()) : nullptr;

    if (!PlayerState)
        return;

    for (auto OtherPlayerState : GetWorld()->GetGameState()->GetPlayerArray())
    {
        auto OtherPlayerController = Cast<AFortPlayerControllerAthena>(OtherPlayerState->GetOwner());

        if (OtherPlayerController && OtherPlayerController != PlayerController && OtherPlayerController->GetSquadId() == PlayerState->GetSquadId())
        {
            if (auto MarkerComponent = OtherPlayerController->GetMarkerComponent())
                MarkerComponent->ClientAddMarker(PlayerState, MarkerData);
        }
    }
}

void UAthenaMarkerComponent::ServerAddMapMarker_Implementation(const FFortClientMarkerRequest& MarkerRequest)
{
    DETOUR(UAthenaMarkerComponent, ServerAddMapMarker_Implementation, Anchor::Hook(static_cast<void (UAthenaMarkerComponent::*)(const FFortClientMarkerRequest&)>(&UAthenaMarkerComponent::ServerAddMapMarker_Implementation))
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker"))
        .Optional()
        .Has("call [rax+0x80]; test al, al")
        .If([] { return ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker")))->FindPropertyByName(FName(TEXT("MarkerRequest"))) != nullptr; })
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerAddMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker"))
        .Optional()
        .If([] { return ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker")))->FindPropertyByName(FName(TEXT("MarkerRequest"))) != nullptr; })
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerAddMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker"))
        .Optional()
        .If([] { return ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker")))->FindPropertyByName(FName(TEXT("MarkerRequest"))) != nullptr; })
        .Find("add [*+0x20], *; mov rax, [*]; mov rbx, [rax+0x*]")
        .Find("mov rbx, [rax+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerAddMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerAddMapMarker"))
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerAddMapMarker_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__AthenaMarkerComponent")));

    static auto ClientAddMarker = StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ClientAddMarker"));
    static auto MarkerDataStruct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWorldMarkerData"));
    static auto MarkerRequestStruct = FFortClientMarkerRequest::StaticStruct();

    static auto BuildMarkerDataForActor = Anchor::Function<bool (*)(UAthenaMarkerComponent*, AActor*, FFortWorldMarkerData*)>(TEXT("UAthenaMarkerComponent::BuildMarkerDataForActor"))
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:MarkActorOnClient"))
        .Find("lea r8, [rsp+0x*]; mov rdx, *; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:MarkActorOnClient"))
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Find("lea r8, [rsp+0x*]; mov rdx, *; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("48 89 5C 24 10 48 89 7C 24 18 4C 89 64 24 20 55 41 56 41 57 48 8B EC 48 83 EC 70 4C 8B B9 ? ? 00 00 49 8B F8 48 8B DA 4D 85 FF")
        .Or()
        .Native(TEXT("/Script/FortniteGame.AthenaMarkerComponent:MarkActorOnClient"))
        .Find("lea r8, [rsp+0x*]")
        .Find("call 0x*; test al, al")
        .Target()
        .Or()
        .String(TEXT("FortMarkableActorInterface"))
        .Start()
        .Caller()
        .Get();
    static auto MarkerID = MarkerDataStruct->FindPropertyByName(FName(TEXT("MarkerID")));
    static auto Owner = MarkerDataStruct->FindPropertyByName(FName(TEXT("Owner")));
    static auto bWeakOwner = Owner->IsWeakObjectProperty();
    static auto MarkerType = MarkerDataStruct->FindPropertyByName(FName(TEXT("MarkerType")));
    static auto WorldPosition = []
    {
        auto WorldPosition = MarkerDataStruct->FindPropertyByName(FName(TEXT("WorldPosition")));

        return WorldPosition ? WorldPosition : MarkerDataStruct->FindPropertyByName(FName(TEXT("BasePosition")));
    }();
    static auto WorldPositionOffset = []
    {
        auto WorldPositionOffset = MarkerDataStruct->FindPropertyByName(FName(TEXT("WorldPositionOffset")));

        return WorldPositionOffset ? WorldPositionOffset : MarkerDataStruct->FindPropertyByName(FName(TEXT("BasePositionOffset")));
    }();
    static auto WorldNormal = MarkerDataStruct->FindPropertyByName(FName(TEXT("WorldNormal")));
    static auto RequestIncludeSquad = (UBoolProperty*)MarkerRequestStruct->FindPropertyByName(FName(TEXT("bIncludeSquad")));
    static auto RequestUseHoveredMarkerDetail = (UBoolProperty*)MarkerRequestStruct->FindPropertyByName(FName(TEXT("bUseHoveredMarkerDetail")));
    static auto bIncludeSquad = (UBoolProperty*)MarkerDataStruct->FindPropertyByName(FName(TEXT("bIncludeSquad")));
    static auto bUseHoveredMarkerDetail = (UBoolProperty*)MarkerDataStruct->FindPropertyByName(FName(TEXT("bUseHoveredMarkerDetail")));

    auto PlayerController = Cast<AFortPlayerControllerAthena>(GetOwner());
    auto PlayerState = PlayerController ? Cast<AFortPlayerStateAthena>(PlayerController->GetPlayerState()) : nullptr;

    if (!PlayerState)
        return;

    static auto PlayerId = PlayerState->GetClass()->FindPropertyByName(FName(TEXT("PlayerId")));

    TArray<uint8> Buffer;
    Buffer.AddUninitialized(MarkerDataStruct->GetPropertiesSize());

    auto MarkerData = (FFortWorldMarkerData*)Buffer.GetData();

    if (ClientAddMarker)
    {
        static auto Constructor = Anchor::Function<void (*)(FFortWorldMarkerData*)>(TEXT("FFortWorldMarkerData::FFortWorldMarkerData"))
            .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ClientAddMarker"))
            .Call()
            .Get();

        Constructor(MarkerData);
    }
    else
        MarkerDataStruct->InitializeStruct(MarkerData);

    if (auto MarkedActor = MarkerRequest.GetMarkedActor())
        BuildMarkerDataForActor(this, MarkedActor, MarkerData);

    *MarkerID->ContainerPtrToValuePtr<FMarkerID>(MarkerData) = FMarkerID{ *PlayerId->ContainerPtrToValuePtr<int32>(PlayerState), MarkerRequest.GetInstanceId() };

    if (bWeakOwner)
        *Owner->ContainerPtrToValuePtr<FWeakObjectPtr>(MarkerData) = PlayerState;
    else
        *Owner->ContainerPtrToValuePtr<AFortPlayerState*>(MarkerData) = PlayerState;

    *MarkerType->ContainerPtrToValuePtr<EFortWorldMarkerType>(MarkerData) = MarkerRequest.GetMarkerType();
    WorldPosition->SetPropertyValue_InContainer<FVector>(MarkerData, MarkerRequest.GetWorldPosition());
    WorldPositionOffset->SetPropertyValue_InContainer<FVector>(MarkerData, MarkerRequest.GetWorldPositionOffset());
    WorldNormal->SetPropertyValue_InContainer<FVector>(MarkerData, MarkerRequest.GetWorldNormal());

    if (RequestIncludeSquad)
        bIncludeSquad->SetPropertyValue_InContainer(MarkerData, RequestIncludeSquad->GetPropertyValue_InContainer(&MarkerRequest));

    if (RequestUseHoveredMarkerDetail)
        bUseHoveredMarkerDetail->SetPropertyValue_InContainer(MarkerData, RequestUseHoveredMarkerDetail->GetPropertyValue_InContainer(&MarkerRequest));

    for (auto OtherPlayerState : GetWorld()->GetGameState()->GetPlayerArray())
    {
        auto OtherPlayerController = Cast<AFortPlayerControllerAthena>(OtherPlayerState->GetOwner());

        if (OtherPlayerController && OtherPlayerController != PlayerController && OtherPlayerController->GetSquadId() == PlayerState->GetSquadId())
        {
            if (auto MarkerComponent = OtherPlayerController->GetMarkerComponent())
            {
                if (ClientAddMarker)
                {
                    MarkerComponent->ClientAddMarker(PlayerState, *MarkerData);
                }
                else if (bIncludeSquad->GetPropertyValue_InContainer(MarkerData))
                {
                    auto& MarkerStream = MarkerComponent->GetMarkerStream();
                    MarkerStream.MarkItemDirty((FFastArraySerializerItem&)MarkerStream.AddOrGetMarker(*MarkerData));
                }
            }
        }
    }

    if (ClientAddMarker)
    {
        static auto Destructor = Anchor::Function<void (*)(FFortWorldMarkerData*)>(TEXT("FFortWorldMarkerData::~FFortWorldMarkerData"))
            .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ClientAddMarker"))
            .Find("call [*+0x*]")
            .LogSlot(TEXT("UAthenaMarkerComponent::ClientAddMarker_Implementation"))
            .Entry(TEXT("/Script/FortniteGame.Default__AthenaMarkerComponent"))
            .Find("jmp 0x*")
            .Target()
            .Get();

        Destructor(MarkerData);
    }
    else
        MarkerDataStruct->DestroyStruct(MarkerData);
}

void UAthenaMarkerComponent::ServerRemoveMapMarker_Implementation(FMarkerID MarkerID)
{
    DETOUR(UAthenaMarkerComponent, ServerRemoveMapMarker_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerRemoveMapMarker"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__AthenaMarkerComponent"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerRemoveMapMarker"))
        .Optional()
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerRemoveMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerRemoveMapMarker"))
        .Optional()
        .Find("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerRemoveMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerRemoveMapMarker"))
        .Optional()
        .Find("bt rax, 0x8")
        .Find("setnz *; add r*, r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerRemoveMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerRemoveMapMarker"))
        .Optional()
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerRemoveMapMarker_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.AthenaMarkerComponent:ServerRemoveMapMarker"))
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UAthenaMarkerComponent::ServerRemoveMapMarker_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__AthenaMarkerComponent")));

    static auto ClientCancelMarker = StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaMarkerComponent:ClientCancelMarker"));

    auto PlayerController = Cast<AFortPlayerControllerAthena>(GetOwner());
    auto PlayerState = PlayerController ? Cast<AFortPlayerStateAthena>(PlayerController->GetPlayerState()) : nullptr;

    if (!PlayerState)
        return;

    for (auto OtherPlayerState : GetWorld()->GetGameState()->GetPlayerArray())
    {
        auto OtherPlayerController = Cast<AFortPlayerControllerAthena>(OtherPlayerState->GetOwner());

        if (OtherPlayerController && OtherPlayerController != PlayerController && OtherPlayerController->GetSquadId() == PlayerState->GetSquadId())
        {
            if (auto MarkerComponent = OtherPlayerController->GetMarkerComponent())
            {
                if (ClientCancelMarker)
                    MarkerComponent->ClientCancelMarker(MarkerID);
                else
                    MarkerComponent->GetMarkerStream().RemoveMarker(MarkerID);
            }
        }
    }
}

UScriptStruct* FFortClientMarkerRequest::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortClientMarkerRequest"));

    return Struct;
}

int32 FFortClientMarkerRequest::GetInstanceId() const
{
    static auto InstanceID = StaticStruct()->FindPropertyByName(FName(TEXT("InstanceID")));

    return *InstanceID->ContainerPtrToValuePtr<int32>(this);
}

EFortWorldMarkerType FFortClientMarkerRequest::GetMarkerType() const
{
    static auto MarkerType = StaticStruct()->FindPropertyByName(FName(TEXT("MarkerType")));

    return *MarkerType->ContainerPtrToValuePtr<EFortWorldMarkerType>(this);
}

FVector FFortClientMarkerRequest::GetWorldPosition() const
{
    static auto WorldPosition = []
    {
        auto WorldPosition = StaticStruct()->FindPropertyByName(FName(TEXT("WorldPosition")));

        return WorldPosition ? WorldPosition : StaticStruct()->FindPropertyByName(FName(TEXT("BasePosition")));
    }();

    return WorldPosition->GetPropertyValue_InContainer<FVector>(this);
}

FVector FFortClientMarkerRequest::GetWorldPositionOffset() const
{
    static auto WorldPositionOffset = []
    {
        auto WorldPositionOffset = StaticStruct()->FindPropertyByName(FName(TEXT("WorldPositionOffset")));

        return WorldPositionOffset ? WorldPositionOffset : StaticStruct()->FindPropertyByName(FName(TEXT("BasePositionOffset")));
    }();

    return WorldPositionOffset->GetPropertyValue_InContainer<FVector>(this);
}

FVector FFortClientMarkerRequest::GetWorldNormal() const
{
    static auto WorldNormal = StaticStruct()->FindPropertyByName(FName(TEXT("WorldNormal")));

    return WorldNormal->GetPropertyValue_InContainer<FVector>(this);
}

AActor* FFortClientMarkerRequest::GetMarkedActor() const
{
    static auto MarkedActor = StaticStruct()->FindPropertyByName(FName(TEXT("MarkedActor")));

    return *MarkedActor->ContainerPtrToValuePtr<AActor*>(this);
}

FFortWorldMarkerContainer& UAthenaMarkerComponent::GetMarkerStream()
{
    static auto MarkerStream = GetClass()->FindPropertyByName(FName(TEXT("MarkerStream")));

    return *MarkerStream->ContainerPtrToValuePtr<FFortWorldMarkerContainer>(this);
}

UScriptStruct* FFortWorldMarkerContainer::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWorldMarkerContainer"));

    return Struct;
}

FFortWorldMarkerData& FFortWorldMarkerContainer::AddOrGetMarker(const FFortWorldMarkerData& MarkerData)
{
    static auto MarkerDataStruct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWorldMarkerData"));
    static auto MarkerID = MarkerDataStruct->FindPropertyByName(FName(TEXT("MarkerID")));
    static auto Owner = MarkerDataStruct->FindPropertyByName(FName(TEXT("Owner")));
    static auto TypeSize = MarkerDataStruct->GetPropertiesSize();

    auto& Markers = GetMarkers();
    auto& NewMarkerID = *MarkerID->ContainerPtrToValuePtr<FMarkerID>(&MarkerData);

    for (int32 Index = 0; Index < Markers.Num(); Index++)
    {
        auto Marker = (FFortWorldMarkerData*)((uint8*)Markers.GetData() + Index * TypeSize);
        auto& ExistingMarkerID = *MarkerID->ContainerPtrToValuePtr<FMarkerID>(Marker);

        if (*Owner->ContainerPtrToValuePtr<AFortPlayerState*>(Marker) == *Owner->ContainerPtrToValuePtr<AFortPlayerState*>(&MarkerData) && ExistingMarkerID.PlayerID == NewMarkerID.PlayerID && ExistingMarkerID.InstanceId == NewMarkerID.InstanceId)
            return *Marker;
    }

    auto Index = Markers.Add(1, TypeSize);
    auto Marker = (FFortWorldMarkerData*)((uint8*)Markers.GetData() + Index * TypeSize);

    MarkerDataStruct->InitializeStruct(Marker);
    MarkerDataStruct->CopyScriptStruct(Marker, &MarkerData);

    return *Marker;
}

bool FFortWorldMarkerContainer::RemoveMarker(const FMarkerID& MarkerID)
{
    static auto MarkerDataStruct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWorldMarkerData"));
    static auto MarkerIDProperty = MarkerDataStruct->FindPropertyByName(FName(TEXT("MarkerID")));
    static auto TypeSize = MarkerDataStruct->GetPropertiesSize();

    auto& Markers = GetMarkers();
    int32 NumRemoved = 0;

    for (int32 Index = 0; Index < Markers.Num();)
    {
        auto Marker = (FFortWorldMarkerData*)((uint8*)Markers.GetData() + Index * TypeSize);
        auto& ExistingMarkerID = *MarkerIDProperty->ContainerPtrToValuePtr<FMarkerID>(Marker);

        if (ExistingMarkerID.PlayerID == MarkerID.PlayerID && ExistingMarkerID.InstanceId == MarkerID.InstanceId)
        {
            MarkerDataStruct->DestroyStruct(Marker);
            Markers.Remove(Index, 1, TypeSize);
            NumRemoved++;
        }
        else
        {
            Index++;
        }
    }

    MarkArrayDirty();

    return NumRemoved > 0;
}

FScriptArray& FFortWorldMarkerContainer::GetMarkers()
{
    static auto Markers = StaticStruct()->FindPropertyByName(FName(TEXT("Markers")));

    return *Markers->ContainerPtrToValuePtr<FScriptArray>(this);
}
