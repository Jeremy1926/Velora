#include "pch.h"
#include "FortInteractInterface.h"
#include "Building/BuildingGameplayActorConversationCompatible.h"
#include "Building/BuildingProp_ConversationCompatible.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "Items/FortPickup.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "Scanner.h"
#include "Detour.h"

FInteractionType::FInteractionType(AFortPlayerPawn* InRequestingPawn, ETInteractionType InInteractionType)
    : InteractionType(ETInteractionType::IT_NoInteraction)
    , Data()
{
    static auto Constructor = Anchor::Function<void (*)(FInteractionType*, AFortPlayerPawn*, ETInteractionType)>(TEXT("FInteractionType::FInteractionType"))
        .String("AFortPlayerPawn::TryToAutoPickupWeapon")
        .Start()
        .Find("sbb rdx, rdx; and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("TryToAutoPickupWeapon: '%s'"))
        .Start()
        .Find("mov r8d, 0x1; lea rcx, [rbp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("TryToAutoPickupWeapon: '%s'"))
        .Start()
        .Find("sbb rdx, rdx; and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String("AFortPlayerPawn::TryToAutoPickupWeapon")
        .Start()
        .Find("sbb rdx, rdx; and rdx, r*; mov r8d, 0x1; lea rcx, [rbp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] TryToAutoPickupWeapon local interact failed: '%s'"))
        .Start()
        .Find("sbb rdx, rdx; and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String("AFortPlayerPawn::TryToAutoPickupWeapon")
        .Start()
        .Find("mov r8d, 0x1; lea rcx, [rbp+0x*]; mov rdx, r15; mov [rsp+0x*], al; mov sil, al; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String("AFortPlayerPawn::TryToAutoPickupWeapon")
        .Start()
        .Find("mov r8d, 0x1; lea rcx, [rbp+0x*]; mov rdx, r14; mov [rsp+0x*], al; mov sil, al; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String("AFortPlayerPawn::TryToAutoPickupWeapon")
        .Start()
        .Find("sbb rdx, rdx; lea rcx, [rbp+0x*]; mov *, al; and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String("AFortPlayerPawn::TryToAutoPickupWeapon")
        .Start()
        .Find("sbb rdx, rdx; mov *, al; and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String("AFortPlayerPawn::TryToAutoPickupWeapon")
        .Start()
        .Find("sbb rdx, rdx")
        .Find("and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] TryToAutoPickupWeapon local interact failed: '%s'"))
        .Start()
        .Find("sbb rdx, rdx; lea rcx, [rbp+0x*]; mov *, al; and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] TryToAutoPickupWeapon local interact failed: '%s'"))
        .Start()
        .Find("sbb rdx, rdx; mov r8d, 0x1; mov *, al; and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] TryToAutoPickupWeapon local interact failed: '%s'"))
        .Start()
        .Find("sbb rdx, rdx; mov *, al; and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] TryToAutoPickupWeapon local interact failed: '%s'"))
        .Start()
        .Find("lea rcx, [rsp+0x*]; mov rdx, r*; mov r8d, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] TryToAutoPickupWeapon local interact failed: '%s'"))
        .Start()
        .Find("sbb rdx, rdx; mov r8d, 0x1; lea rcx, [rbp+0x*]; mov *, al; and rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s] TryToAutoPickupWeapon local interact failed: '%ls'"))
        .Start()
        .Find("lea rcx, [rsp+0x*]; mov rdx, r*; mov r8d, 0x1; call 0x*")
        .Call()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:BP_ServerAttemptInteractInternal"))
        .Find("xor edx, edx; mov r*, [r*+0x*]; lea rcx, [rsp+0x*]; mov r8d, e*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    Constructor(this, InRequestingPawn, InInteractionType);
}

FInteractionType::FInteractionType(AFortPlayerPawn* InRequestingPawn, AFortPlayerController* InRequestingPlayerController, ETInteractionType InInteractionType)
    : InteractionType(ETInteractionType::IT_NoInteraction)
    , Data()
{
    static auto Constructor = Anchor::Function<void (*)(FInteractionType*, AFortPlayerPawn*, AFortPlayerController*, ETInteractionType)>(TEXT("FInteractionType::FInteractionType(AFortPlayerController)"))
        .String("UFortControllerComponent_Interaction_ProcessInteractionTraceResults")
        .Start()
        .Find("mov r9d, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    Constructor(this, InRequestingPawn, InRequestingPlayerController, InInteractionType);
}

UScriptStruct* FInteractionType::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.InteractionType"));

    return Struct;
}

AController* FInteractionType::GetController() const
{
    static auto GetController = Anchor::Optional<AController* (*)(const FInteractionType*)>(TEXT("FInteractionType::GetController"))
        .At(DETOUR_ORIGINAL(ABuildingGameplayActorConversationCompatible, ServerOnAttemptInteract))
        .Find("cmp byte ptr [rbx], 0x1; jnz 0x*; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(DETOUR_ORIGINAL(ABuildingProp_ConversationCompatible, ServerOnAttemptInteract))
        .Find("cmp byte ptr [rbx], 0x1; jnz 0x*; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (GetController)
        return GetController(this);

    static auto InteractionTypeStruct = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.InteractionType"));
    static auto RequestingPlayerController = InteractionTypeStruct ? InteractionTypeStruct->FindPropertyByName(FName(TEXT("RequestingPlayerController"))) : nullptr;
    static auto RequestingPawn = InteractionTypeStruct ? InteractionTypeStruct->FindPropertyByName(FName(TEXT("RequestingPawn"))) : nullptr;

    if (auto Controller = RequestingPlayerController ? RequestingPlayerController->ContainerPtrToValuePtr<TWeakObjectPtr<AController>>(this)->Get() : nullptr)
        return Controller;

    auto Pawn = RequestingPawn ? RequestingPawn->ContainerPtrToValuePtr<TWeakObjectPtr<APawn>>(this)->Get() : nullptr;

    return Pawn ? Pawn->GetController() : nullptr;
}

EInteractionBeingAttempted& FInteractionType::GetInteractionBeingAttempted()
{
    static auto InteractionBeingAttempted = StaticStruct()->FindPropertyByName(FName(TEXT("InteractionBeingAttempted")));

    return *InteractionBeingAttempted->ContainerPtrToValuePtr<EInteractionBeingAttempted>(this);
}

TWeakObjectPtr<UPrimitiveComponent>& FInteractionType::GetInteractComponent()
{
    static auto InteractComponent = StaticStruct()->FindPropertyByName(FName(TEXT("InteractComponent")));

    return *InteractComponent->ContainerPtrToValuePtr<TWeakObjectPtr<UPrimitiveComponent>>(this);
}

TWeakObjectPtr<UObject>& FInteractionType::GetOptionalObjectData()
{
    static auto OptionalObjectData = StaticStruct()->FindPropertyByName(FName(TEXT("OptionalObjectData")));

    return *OptionalObjectData->ContainerPtrToValuePtr<TWeakObjectPtr<UObject>>(this);
}

UClass* IFortInteractInterface::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortInteractInterface"));

    return Class;
}

IFortInteractInterface* IFortInteractInterface::GetInteractInterface(AActor* Actor)
{
    static auto GetInteractInterface = Anchor::Function<IFortInteractInterface* (*)(AActor*)>(TEXT("IFortInteractInterface::GetInteractInterface"))
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:BP_ServerAttemptInteractInternal"))
        .Find("mov [rsp+0x*], r*b; mov rcx, r*; call 0x*; mov r*, rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:BP_ServerAttemptInteractInternal"))
        .Find("mov [rsp+0x*], r*b; mov rcx, r*; call 0x*; mov r*, rax")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetInteractInterface(Actor);
}

bool IFortInteractInterface::CanInteract(const FInteractionType& InteractType) const
{
    static auto CanInteract = Anchor::VirtualFunction<bool (*)(const IFortInteractInterface*, const FInteractionType&)>(TEXT("IFortInteractInterface::CanInteract"))
        .String(TEXT("AFortPickup_CanInteract"))
        .Start()
        .SlotIn(AFortPickup::StaticClass()->GetDefaultObject(false)->GetInterfaceAddress(StaticClass()))
        .Or()
        .String("AFortPickup_CanInteract")
        .Start()
        .SlotIn(AFortPickup::StaticClass()->GetDefaultObject(false)->GetInterfaceAddress(StaticClass()))
        .Get();

    return CanInteract(this, InteractType);
}

bool IFortInteractInterface::CanInteractWithBlockedNativeAction(const FInteractionType& InteractType) const
{
    static auto CanInteractWithBlockedNativeAction = Anchor::VirtualFunction<bool (*)(const IFortInteractInterface*, const FInteractionType&)>(TEXT("IFortInteractInterface::CanInteractWithBlockedNativeAction"))
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:BP_ServerAttemptInteractInternal"))
        .Find("mov rax, [r*]; lea rdx, [rsp+0x*]; mov rcx, r*; call [rax+0x*]; test al, al; jnz 0x*; jmp 0x*")
        .Find("call [rax+0x*]")
        .Get();

    return CanInteractWithBlockedNativeAction(this, InteractType);
}

bool IFortInteractInterface::ServerOnAttemptInteract(const FInteractionType& InteractType)
{
    static auto ServerOnAttemptInteract = Anchor::VirtualFunction<bool (*)(IFortInteractInterface*, const FInteractionType&)>(TEXT("IFortInteractInterface::ServerOnAttemptInteract"))
        .Exec(TEXT("/Script/FortniteGame.FortInteractInterface:ServerOnAttemptInteract"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .Get();

    return ServerOnAttemptInteract(this, InteractType);
}

UClass* UInteractionTypeContext::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.InteractionTypeContext"));

    return Class;
}

void UInteractionTypeContext::SetInteractionType(const FInteractionType& InInteractionType)
{
    static auto InteractionType = StaticClass()->FindPropertyByName(FName(TEXT("InteractionType")));

    memcpy(InteractionType->ContainerPtrToValuePtr<FInteractionType>(this), &InInteractionType, InteractionType->GetSize());
}
