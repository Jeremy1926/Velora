#include "pch.h"
#include "FortInteractInterface.h"
#include "Building/BuildingGameplayActorConversationCompatible.h"
#include "Building/BuildingProp_ConversationCompatible.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "UObject/Class.h"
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
        .Get();

    Constructor(this, InRequestingPawn, InInteractionType);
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

UClass* IFortInteractInterface::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortInteractInterface"));

    return Class;
}
