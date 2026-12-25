#include "pch.h"
#include "Components/FortControllerComponent_Interaction.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Athena/FortPlayerStateAthena.h"
#include "GameFramework/Pawn.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "Pawns/FortPlayerPawn.h"
#include "Player/FortPlayerController.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortControllerComponent_Interaction::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortControllerComponent_Interaction"));

    return Class;
}

float UFortControllerComponent_Interaction::GetInteractDistance() const
{
    static auto GetInteractDistance = Anchor::Function<float (*)(const UFortControllerComponent_Interaction*, bool)>(TEXT("UFortControllerComponent_Interaction::GetInteractDistance"))
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:ServerAttemptInteract"))
        .Find("call r10; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction"))
        .Find("call 0x*")
        .Target()
        .Has("movss xmm6, dword ptr [rbx+0x*]; cmp byte ptr [rbx+0x*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:ServerAttemptInteract"))
        .Find("call r10; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction"))
        .Find("mov rcx, rbx; call 0x*", 2)
        .Find("call 0x*")
        .Target()
        .Has("movss xmm6, dword ptr [rbx+0x*]; cmp byte ptr [rbx+0x*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:ServerAttemptInteract"))
        .Find("call r10; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction"))
        .Find("call 0x*; mov e*, [rsp+0x*]; movaps xmm2, xmm0")
        .Target()
        .Has("movss xmm6, dword ptr [rbx+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:ServerAttemptInteract"))
        .Find("call [r*+0x*]; test al, al")
        .Find("call [r*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction"))
        .Find("call 0x*; mov [rsp+0x*], *; mov [rsp+0x*], *; mov [rsp+0x*], *; mov [rsp+0x*], *; mov rcx, *; mov rdx, *; movaps xmm2, xmm0")
        .Target()
        .Or()
        .String("[%s] override distance for validating interaction to %.1f")
        .Start()
        .Find("xor edx, edx; call 0x*; movaps xmm6, xmm0")
        .Find("call 0x*")
        .Target()
        .Or()
        .String("[%s] override distance for validating interaction to %.1f")
        .Start()
        .Find("mov rcx, r*; call 0x*; movaps xmm6, xmm0")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetInteractDistance(this, false);
}

AFortPlayerPawn* UFortControllerComponent_Interaction::GetMyFortPawn() const
{
    auto Controller = Cast<AController>(GetOwner());

    return Controller ? Cast<AFortPlayerPawn>(Controller->GetPawn()) : nullptr;
}

bool UFortControllerComponent_Interaction::BP_ServerAttemptInteractInternal(APawn* InteractingPawn, float InInteractDistance, AActor* ReceivingActor, UPrimitiveComponent* InteractComponent, ETInteractionType InteractType, UObject* OptionalObjectData, EInteractionBeingAttempted InteractionBeingAttempted)
{
    static auto BP_ServerAttemptInteractInternal = Anchor::Optional<bool (*)(UFortControllerComponent_Interaction*, APawn*, float, AActor*, UPrimitiveComponent*, ETInteractionType, UObject*, EInteractionBeingAttempted)>(TEXT("UFortControllerComponent_Interaction::BP_ServerAttemptInteractInternal"))
        .Native(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:BP_ServerAttemptInteractInternal"))
        .Has("call [rax+0x*]; test al, al")
        .Get();

    if (BP_ServerAttemptInteractInternal)
        return BP_ServerAttemptInteractInternal(this, InteractingPawn, InInteractDistance, ReceivingActor, InteractComponent, InteractType, OptionalObjectData, InteractionBeingAttempted);

    auto MyFortPawn = GetMyFortPawn();

    if (!MyFortPawn || !InteractingPawn)
        return false;

    auto PlayerController = (AFortPlayerController*)GetOwner();
    FInteractionType InteractionType(MyFortPawn, InteractType);

    if (InteractComponent)
        InteractionType.GetInteractComponent() = InteractComponent;

    if (OptionalObjectData)
        InteractionType.GetOptionalObjectData() = OptionalObjectData;

    InteractionType.GetInteractionBeingAttempted() = InteractionBeingAttempted;

    auto InteractInterface = IFortInteractInterface::GetInteractInterface(ReceivingActor);

    if (!PlayerController->CanPerformNativeAction(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.InteractAny")))))
    {
        if (!PlayerController->HasAuthority() || InteractingPawn != MyFortPawn || MyFortPawn->IsPendingKill() || InteractingPawn != PlayerController->GetPawn())
            return false;

        if (!ReceivingActor || MyFortPawn->GetController() != PlayerController || ReceivingActor->IsPendingKill() || ReceivingActor->GetWorld() != GetWorld())
            return false;

        if (!InteractInterface || !InteractInterface->CanInteractWithBlockedNativeAction(InteractionType))
            return false;
    }

    if (!PlayerController->CanPerformNativeAction(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.InteractActive")))))
        return false;

    if (!InteractInterface || !ReceivingActor->GetWorld())
        return false;

    FVector Origin(0.f, 0.f, 0.f);
    FVector BoxExtent(0.f, 0.f, 0.f);
    ReceivingActor->GetActorBounds(true, Origin, BoxExtent, false);

    const FVector ToActor = Origin - InteractingPawn->GetActorLocation();

    if (FMath::Sqrt(ToActor.X * ToActor.X + ToActor.Y * ToActor.Y) > FMath::Sqrt(BoxExtent.X * BoxExtent.X + BoxExtent.Y * BoxExtent.Y) + InInteractDistance * 2.f)
        return false;

    if (FMath::Abs(ToActor.Z) > BoxExtent.Z + InInteractDistance * 2.f)
        return false;

    if (!InteractInterface->ServerOnAttemptInteract(InteractionType))
        return false;

    static auto GameplayTagAssetInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayTags.GameplayTagAssetInterface"));

    FGameplayTagContainer TargetTags;

    if (auto TagAssetInterface = (IGameplayTagAssetInterface*)ReceivingActor->GetInterfaceAddress(GameplayTagAssetInterface))
        TagAssetInterface->GetOwnedGameplayTags(TargetTags);

    if (auto AbilitySystemComponent = MyFortPawn->GetAbilitySystemComponent())
    {
        auto InteractionTypeContext = NewObject<UInteractionTypeContext>(GetTransientPackage(), UInteractionTypeContext::StaticClass());

        if (InteractionTypeContext)
            InteractionTypeContext->SetInteractionType(InteractionType);

        FGameplayEventData Payload;
        Payload.Instigator = MyFortPawn;
        Payload.Target = ReceivingActor;
        Payload.OptionalObject = InteractionTypeContext;
        Payload.GetTargetTags() = TargetTags;
        AbilitySystemComponent->HandleGameplayEvent(FGameplayTag::RequestGameplayTag(FName(TEXT("Event.Interact.Completed"))), &Payload);
    }

    if (auto PlayerState = Cast<AFortPlayerStateAthena>(MyFortPawn->GetPlayerState()))
        PlayerState->OnInteractionEventOccurred(TargetTags);

    return true;
}

void UFortControllerComponent_Interaction::ServerAttemptInteract_Implementation(AActor* ReceivingActor, UPrimitiveComponent* InteractComponent, ETInteractionType InteractType, UObject* OptionalObjectData, EInteractionBeingAttempted InteractionBeingAttempted, int32 RequestId)
{
    DETOUR(UFortControllerComponent_Interaction, ServerAttemptInteract_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:ServerAttemptInteract"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction")));

    auto PlayerController = Cast<AController>(GetOwner());
    auto InteractingPawn = PlayerController ? Cast<APawn>(PlayerController->GetViewTarget()) : nullptr;

    if (!InteractingPawn)
        InteractingPawn = GetMyFortPawn();

    BP_ServerAttemptInteractInternal(InteractingPawn, GetInteractDistance(), ReceivingActor, InteractComponent, InteractType, OptionalObjectData, InteractionBeingAttempted);
}

void UFortControllerComponent_Interaction::UpdateStartInteractTime()
{
    static auto UpdateStartInteractTime = Anchor::Function<void (*)(UFortControllerComponent_Interaction*)>(TEXT("UFortControllerComponent_Interaction::UpdateStartInteractTime"))
        .Event(TEXT("ServerUpdateStartInteractTime"))
        .Get();

    UpdateStartInteractTime(this);
}

void UFortControllerComponent_Interaction::ServerUpdateStartInteractTime_Implementation()
{
    DETOUR(UFortControllerComponent_Interaction, ServerUpdateStartInteractTime_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:ServerUpdateStartInteractTime"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction")));

    UpdateStartInteractTime();
}

void UFortControllerComponent_Interaction::ResetStartInteractTime()
{
    static auto ResetStartInteractTime = Anchor::Function<void (*)(UFortControllerComponent_Interaction*)>(TEXT("UFortControllerComponent_Interaction::ResetStartInteractTime"))
        .Event(TEXT("ServerResetStartInteractTime"))
        .Get();

    ResetStartInteractTime(this);
}

void UFortControllerComponent_Interaction::ServerResetStartInteractTime_Implementation()
{
    DETOUR(UFortControllerComponent_Interaction, ServerResetStartInteractTime_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortControllerComponent_Interaction:ServerResetStartInteractTime"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortControllerComponent_Interaction")));

    ResetStartInteractTime();
}
