#include "pch.h"
#include "Athena/AthenaResurrectionComponent.h"
#include "Building/BuildingGameplayActorSpawnMachine.h"
#include "Player/FortPlayerController.h"
#include "Pawns/FortPlayerPawn.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* ISpawnMachineInterface::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.SpawnMachineInterface"));

    return Class;
}

void ISpawnMachineInterface::BeginResurrectionInteraction(AFortPlayerController* PlayerController, EInteractionBeingAttempted InteractionBeingAttempted)
{
    static auto BeginResurrectionInteraction = Anchor::VirtualFunction<void (*)(ISpawnMachineInterface*, AFortPlayerController*, EInteractionBeingAttempted)>(TEXT("ISpawnMachineInterface::BeginResurrectionInteraction"))
        .String("[%s] [SCM]: from player %ls")
        .Start()
        .SlotIn(ABuildingGameplayActorSpawnMachine::StaticClass()->GetDefaultObject(false)->GetInterfaceAddress(StaticClass()))
        .Or()
        .String(TEXT("[%s] [SCM]: from player %s"))
        .Start()
        .SlotIn(ABuildingGameplayActorSpawnMachine::StaticClass()->GetDefaultObject(false)->GetInterfaceAddress(StaticClass()))
        .Get();

    BeginResurrectionInteraction(this, PlayerController, InteractionBeingAttempted);
}

void ISpawnMachineInterface::InterruptResurrectionInteraction(AFortPlayerController* PlayerController, bool bForceInterrupt)
{
    static auto InterruptResurrectionInteraction = Anchor::VirtualFunction<void (*)(ISpawnMachineInterface*, AFortPlayerController*, bool)>(TEXT("ISpawnMachineInterface::InterruptResurrectionInteraction"))
        .String("[%s] [SCM] - Interrupted Rebooting normally from [%ls]")
        .Start()
        .SlotIn(ABuildingGameplayActorSpawnMachine::StaticClass()->GetDefaultObject(false)->GetInterfaceAddress(StaticClass()))
        .Or()
        .String(TEXT("[%s] [SCM] - Interrupted Rebooting normally from [%s]"))
        .Start()
        .SlotIn(ABuildingGameplayActorSpawnMachine::StaticClass()->GetDefaultObject(false)->GetInterfaceAddress(StaticClass()))
        .Get();

    InterruptResurrectionInteraction(this, PlayerController, bForceInterrupt);
}

UClass* UAthenaResurrectionComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaResurrectionComponent"));

    return Class;
}

bool& UAthenaResurrectionComponent::GetEnhancedResurrectionRequest()
{
    static auto bEnhancedResurrectionRequest = StaticClass()->FindPropertyByName(FName(TEXT("bEnhancedResurrectionRequest")));

    return *bEnhancedResurrectionRequest->ContainerPtrToValuePtr<bool>(this);
}

bool UAthenaResurrectionComponent::DoesPlayerHaveEnoughResourceForEnhancedResurrection(int32& OutEnhancedResurrectionResourceCost, int32& OutPlayerResourceAmount) const
{
    static auto DoesPlayerHaveEnoughResourceForEnhancedResurrection = Anchor::Function<bool (*)(const UAthenaResurrectionComponent*, int32&, int32&)>(TEXT("UAthenaResurrectionComponent::DoesPlayerHaveEnoughResourceForEnhancedResurrection"))
        .Native(TEXT("/Script/FortniteGame.AthenaResurrectionComponent:DoesPlayerHaveEnoughResourceForEnhancedResurrection"))
        .Get();

    return DoesPlayerHaveEnoughResourceForEnhancedResurrection(this, OutEnhancedResurrectionResourceCost, OutPlayerResourceAmount);
}

void UAthenaResurrectionComponent::ServerOnBeginResurrectionInteraction_Implementation(TScriptInterface<ISpawnMachineInterface> SpawnMachine, EInteractionBeingAttempted InteractionBeingAttempted)
{
    DETOUR(UAthenaResurrectionComponent, ServerOnBeginResurrectionInteraction_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.AthenaResurrectionComponent:ServerOnBeginResurrectionInteraction"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__AthenaResurrectionComponent"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__AthenaResurrectionComponent")));

    auto PlayerController = Cast<AFortPlayerController>(GetOwner());

    if (!PlayerController || !SpawnMachine.GetObject() || !SpawnMachine.GetInterface())
        return;

    FInteractionType InteractionType(PlayerController->GetMyFortPawn(), PlayerController, ETInteractionType::IT_LongPress);
    InteractionType.GetInteractionBeingAttempted() = InteractionBeingAttempted;

    auto InteractInterface = IFortInteractInterface::GetInteractInterface(Cast<AActor>(SpawnMachine.GetObject()));

    if (!InteractInterface || !InteractInterface->CanInteract(InteractionType))
        return;

    ((ISpawnMachineInterface*)SpawnMachine.GetInterface())->BeginResurrectionInteraction(PlayerController, InteractionBeingAttempted);
}

void UAthenaResurrectionComponent::ServerOnInterruptResurrectionInteraction_Implementation(TScriptInterface<ISpawnMachineInterface> SpawnMachine)
{
    DETOUR(UAthenaResurrectionComponent, ServerOnInterruptResurrectionInteraction_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.AthenaResurrectionComponent:ServerOnInterruptResurrectionInteraction"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__AthenaResurrectionComponent"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__AthenaResurrectionComponent")));

    auto PlayerController = Cast<AFortPlayerController>(GetOwner());

    if (PlayerController && SpawnMachine.GetObject() && SpawnMachine.GetInterface())
        ((ISpawnMachineInterface*)SpawnMachine.GetInterface())->InterruptResurrectionInteraction(PlayerController, false);
}

void UAthenaResurrectionComponent::ServerOnSetEnhancedResurrectionRequest_Implementation(bool bRequestValue)
{
    DETOUR(UAthenaResurrectionComponent, ServerOnSetEnhancedResurrectionRequest_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.AthenaResurrectionComponent:ServerOnSetEnhancedResurrectionRequest"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__AthenaResurrectionComponent"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__AthenaResurrectionComponent")));

    int32 EnhancedResurrectionResourceCost = -1;
    int32 PlayerResourceAmount = -1;

    if (!bRequestValue || DoesPlayerHaveEnoughResourceForEnhancedResurrection(EnhancedResurrectionResourceCost, PlayerResourceAmount))
        GetEnhancedResurrectionRequest() = bRequestValue;
}
