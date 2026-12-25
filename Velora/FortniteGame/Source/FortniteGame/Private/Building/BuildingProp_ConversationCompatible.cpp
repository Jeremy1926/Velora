#include "pch.h"
#include "Building/BuildingProp_ConversationCompatible.h"
#include "Conversation/FortNonPlayerConversationParticipantComponent.h"
#include "ConversationLibrary.h"
#include "FortInteractInterface.h"
#include "GameFramework/Controller.h"
#include "Player/FortPlayerController.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "Scanner.h"
#include "Detour.h"

UClass* ABuildingProp_ConversationCompatible::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingProp_ConversationCompatible"));

    return Class;
}

bool ABuildingProp_ConversationCompatible::ServerOnAttemptInteract(const FInteractionType& InteractType)
{
    DETOUR(ABuildingProp_ConversationCompatible, ServerOnAttemptInteract, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortInteractInterface:ServerOnAttemptInteract"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__BuildingProp_ConversationCompatible"), TEXT("/Script/FortniteGame.FortInteractInterface"))
        .Has("cmp byte ptr [rbx], 0x1; jnz 0x*; mov rcx, rbx; call 0x*; test rax, rax; jz 0x*; call 0x*; mov rbx, [rsp+0x*]; mov al, sil")
        .Optional()
        .Exec(TEXT("/Script/FortniteGame.FortInteractInterface:ServerOnAttemptInteract"))
        .Find("call [rax+0x*]")
        .InInterfaceVTable(TEXT("/Script/FortniteGame.Default__BuildingProp_ConversationCompatible"), TEXT("/Script/FortniteGame.FortInteractInterface")));

    DETOUR(ABuildingProp_ConversationCompatible, ServerOnAttemptInteract, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:RequestForceAnimTickDuration")))
        .Exec(TEXT("/Script/FortniteGame.FortInteractInterface:ServerOnAttemptInteract"))
        .Find("call [rax+0x*]")
        .InInterfaceVTables(StaticClass(), IFortInteractInterface::StaticClass(), "mov [rsp+0x10], rbx; mov [rsp+0x18], rsi; push rdi; *; *; *; call 0x*; *; *; call 0x*; *; *; jz 0x*; test sil, sil; jz 0x*; cmp byte ptr [rdi], 0x1; jnz 0x*; mov rcx, rdi; call 0x*; test rax, rax; jz 0x*; *; *; *; *; call r8; test al, al; jz 0x*; call 0x*; cmp byte ptr [0x*], 0x0; mov [rsp+0x40], rax"));

    static auto ConversationParticipantComponent = Anchor::Offset(TEXT("ABuildingProp_ConversationCompatible conversation participant component"))
        .At(DETOUR_ORIGINAL(ABuildingProp_ConversationCompatible, ServerOnAttemptInteract))
        .Find("mov eax, [rdi+0x*]")
        .Or()
        .At(DETOUR_ORIGINAL(ABuildingProp_ConversationCompatible, ServerOnAttemptInteract))
        .Has("call r8; test al, al; jz 0x*; call 0x*; cmp byte ptr [0x*], 0x0; mov [rsp+0x40], rax")
        .Find("lea rcx, [rbx+0x*]")
        .Disp();
    static auto CanStartConversationWith = Anchor::VirtualFunction<bool (*)(const UFortNonPlayerConversationParticipantComponent*, const AFortPlayerController*)>(TEXT("UFortNonPlayerConversationParticipantComponent::CanStartConversationWith"))
        .At(DETOUR_ORIGINAL(ABuildingProp_ConversationCompatible, ServerOnAttemptInteract))
        .Has("call r8; test al, al; jz 0x*; call 0x*; cmp byte ptr [0x*], 0x0; mov [rsp+0x40], rax")
        .Find("mov r8, [rcx+0x*]")
        .Optional()
        .Get();
    static auto DefaultObject = StaticClass()->GetDefaultObject(false);
    static auto PointerOffset = (uint8*)DefaultObject->GetInterfaceAddress(IFortInteractInterface::StaticClass()) - (uint8*)DefaultObject;

    const bool bResult = Original(InteractType);
    auto ParticipantComponent = ConversationParticipantComponent > 0 ? ((const TWeakObjectPtr<UFortNonPlayerConversationParticipantComponent>*)((const uint8*)this + ConversationParticipantComponent))->Get() : nullptr;

    if (!ParticipantComponent || !bResult || InteractType.InteractionType != ETInteractionType::IT_Simple)
        return bResult;

    auto Actor = (ABuildingProp_ConversationCompatible*)((uint8*)this - PointerOffset);

    auto PlayerController = Cast<AFortPlayerController>(InteractType.GetController());

    if (!PlayerController || (CanStartConversationWith && !CanStartConversationWith(ParticipantComponent, PlayerController)))
        return bResult;

    ParticipantComponent->InitializeServices();
    UConversationLibrary::StartConversation(ParticipantComponent->GetConversationEntryTag(), PlayerController, ParticipantComponent->GetInteractorParticipantTag(), Actor, ParticipantComponent->GetSelfParticipantTag());

    return bResult;
}
