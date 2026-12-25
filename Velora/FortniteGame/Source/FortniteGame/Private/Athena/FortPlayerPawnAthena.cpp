#include "pch.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "AI/FortAthenaAIBotController.h"
#include "AI/FortAthenaAIRuntimeParameters_Inventory.h"
#include "AI/FortAthenaAIRuntimeParametersComponent.h"
#include "Components/FortControllerComponent_InventoryService.h"
#include "HAL/IConsoleManager.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/FortPlayerStateAthena.h"
#include "Athena/GameStateComponents/FortGameStateComponent_BattleRoyaleGamePhaseLogic.h"
#include "Building/BuildingGameplayActorConsumable.h"
#include "Engine/World.h"
#include "GameFramework/Controller.h"
#include "Kismet/KismetSystemLibrary.h"
#include "TimerManager.h"
#include "GameplayTagAssetInterface.h"
#include "FortRegisteredPlayerInfo.h"
#include "Items/FortQuickBars.h"
#include "Items/FortPickup.h"
#include "Items/FortInventory.h"
#include "Items/FortItemDefinition.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "FortInteractInterface.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/Stack.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"
#include <intrin.h>

PATCH(, PerformAntiCheatStandaloneCheckNDF, Anchor::Patch()
    .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), [](const Anchor::FCode& Entry) { return Entry.Has("inc al; mov rcx, *; and al, 0x3; mov [0x*], al"); })
    .Find("inc al; mov rcx, *; and al, 0x3; mov [0x*], al")
    .Last("call 0x*")
    .Target()
    .Optional()
    .Is("test rcx, rcx; jz 0x*")
    .Find("jz 0x*")
    .Or()
    .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), [](const Anchor::FCode& Entry) { return Entry.Has("mov rcx, *; inc al; and al, 0x3; mov [0x*], al"); })
    .Find("mov rcx, *; inc al; and al, 0x3; mov [0x*], al")
    .Last("call 0x*")
    .Target()
    .Is("test rcx, rcx; jz 0x*")
    .Find("jz 0x*")
    .Or()
    .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), [](const Anchor::FCode& Entry) { return Entry.Has("inc al; and al, 0x3; mov rcx, *; mov [0x*], al"); })
    .Find("inc al; and al, 0x3; mov rcx, *; mov [0x*], al")
    .Last("call 0x*")
    .Target()
    .Is("test rcx, rcx; jz 0x*")
    .Find("jz 0x*")
    .Optional()
    .Jump())

UClass* AFortPlayerPawnAthena::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawnAthena"));

    return Class;
}

void AFortPlayerPawnAthena::HandleDeath(float Damage, const FGameplayTagContainer& DamageTags, const FGameplayEffectContextHandle& EffectContext, AController* InstigatedBy, AActor* DamageCauser)
{
    DETOUR(AFortPlayerPawnAthena, HandleDeath, Anchor::Hook()
        .String(TEXT("Player State is null"))
        .Optional()
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Inline());

    static auto DropCurrencyOnPawnDeath = IConsoleManager::Get().FindConsoleVariable(TEXT("Athena.DropCurrencyOnPawnDeath"));

    auto BotController = DropCurrencyOnPawnDeath ? Cast<AFortAthenaAIBotController>(GetController()) : nullptr;

    Original(Damage, DamageTags, EffectContext, InstigatedBy, DamageCauser);

    auto RuntimeParametersComponent = BotController ? BotController->GetCachedAIRuntimeParametersComponent() : nullptr;
    auto InventoryParameters = RuntimeParametersComponent && UFortAthenaAIRuntimeParameters_Inventory::StaticClass() ? Cast<UFortAthenaAIRuntimeParameters_Inventory>(RuntimeParametersComponent->GetOrCreateAIRuntimeParameters(UFortAthenaAIRuntimeParameters_Inventory::StaticClass(), 0, 2)) : nullptr;

    if (InventoryParameters && InventoryParameters->GetbShouldDropCurrencyOnDeath())
        UFortControllerComponent_InventoryService::GenerateCurrencyOnPawnDeath(this, InstigatedBy, InventoryParameters->GetCurrencyPayoutRowName());
}

void AFortPlayerPawnAthena::PossessedBy(AController* NewController)
{
    DETOUR(AFortPlayerPawnAthena, PossessedBy, Anchor::Hook()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; mov rcx, *; and al, 0x3; mov [0x*], al")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "mov rcx, *; inc al; and al, 0x3; mov [0x*], al")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov rcx, *; mov [0x*], al")
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "cmp qword ptr [r*+0x*], 0x0; jz 0x*; mov r*, [r*+%x]; test r*, r*", StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))))
        .Optional()
        .InChildVTables(StaticClass()));

    Original(NewController);

    if (auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(this))
        GamePhaseLogic->HandlePawnPossessed(this);
}

void AFortPlayerPawnAthena::OnPlayerPawnReady()
{
    DETOUR(AFortPlayerPawnAthena, OnPlayerPawnReady, Anchor::Hook()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; mov rcx, *; call 0x*; mov rcx, *; call 0x*; test rax, rax")
        .Start()
        .Or()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; jmp 0x*; xor *, *; mov rcx, *; call 0x*; test *, *")
        .Start()
        .Or()
        .String(TEXT("ExitAircraft: %s (Pawn %s)"))
        .Caller()
        .Or()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; mov rcx, *; call 0x*; mov rax, [*]; mov rcx, *; call [rax+0x*]; test al, al")
        .Start()
        .Or()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; mov rcx, *; call 0x*; test *, *; jz *; mov rcx, *; call 0x*; test rax, rax; jz *; cmp *[rax+0x*], *")
        .Start()
        .Or()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; mov rcx, *; call 0x*; mov rax, [*]; lea rdx, [0x*]; mov rcx, *; call [rax+0x*]; test rax, rax")
        .Start()
        .Inline());

    static auto bIsPlayerPawnReady = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsPlayerPawnReady")));
    static auto PlayerPawnReady = Anchor::Address()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; mov rcx, *; call 0x*; mov rcx, *; call 0x*; test rax, rax")
        .Start()
        .Or()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; jmp 0x*; xor *, *; mov rcx, *; call 0x*; test *, *")
        .Start()
        .Or()
        .String(TEXT("ExitAircraft: %s (Pawn %s)"))
        .Caller()
        .Or()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; mov rcx, *; call 0x*; mov rax, [*]; mov rcx, *; call [rax+0x*]; test al, al")
        .Start()
        .Or()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; mov rcx, *; call 0x*; test *, *; jz *; mov rcx, *; call 0x*; test rax, rax; jz *; cmp *[rax+0x*], *")
        .Start()
        .Or()
        .String(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .Start()
        .Reference("call 0x*; mov rcx, *; call 0x*; mov rax, [*]; lea rdx, [0x*]; mov rcx, *; call [rax+0x*]; test rax, rax")
        .Start()
        .Get();

    static auto bChecksPlayerPawnReady = Anchor::Exists()
        .At(PlayerPawnReady)
        .FieldHas("cmp byte ptr [rcx+%x], *", bIsPlayerPawnReady)
        .Get();

    static auto PlayerPawnReadyUpdateAbilitySystemActor = THook(TEXT("UFortRegisteredPlayerInfo::PlayerPawnReadyUpdateAbilitySystemActor"), &UFortRegisteredPlayerInfo::PlayerPawnReadyUpdateAbilitySystemActor)
        .If(bChecksPlayerPawnReady)
        .At(PlayerPawnReady)
        .FindCallToString(TEXT("UpdateAbilitySystemActor with no profile/world, clearing [%s]"))
        .AtCall();

    auto PlayerController = Cast<AFortPlayerControllerAthena>(GetController());
    auto bWasPlayerPawnReady = bIsPlayerPawnReady->GetPropertyValue_InContainer(this);

    if (PlayerController && !bChecksPlayerPawnReady)
    {
        if (auto MyPlayerInfo = PlayerController->GetMyPlayerInfo())
            MyPlayerInfo->UpdateAbilitySystemActor(false);
    }

    Original();

    if (bChecksPlayerPawnReady && (bWasPlayerPawnReady || !bIsPlayerPawnReady->GetPropertyValue_InContainer(this)))
        return;

    if (PlayerController)
    {
        if (auto QuickBars = PlayerController->GetQuickBars())
        {
            QuickBars->ActivateSlot(EFortQuickBars::Primary, 0, 0.f, true);

            auto& Slots = QuickBars->GetQuickBar(EFortQuickBars::Primary).Slots;

            if (Slots.Num() && Slots[0].Items.Num())
                PlayerController->ClientExecuteInventoryItem(Slots[0].Items[0], 0.0f, false, true);
        }
    }
}

void AFortPlayerPawnAthena::ServerHandlePickup_Implementation(AFortPickup* Pickup, float InFlyTime, const TGameValue<FVector>& GameStartDirection, bool bPlayPickupSound)
{
    AFortPlayerPawn::ServerHandlePickup_Implementation(Pickup, InFlyTime / GetPickupSpeedMultiplier(), GameStartDirection.Get(), bPlayPickupSound);
}

void AFortPlayerPawnAthena::ServerHandlePickupWithSwap_Implementation(AFortPickup* Pickup, const FGuid& Swap, float InFlyTime, const TGameValue<FVector>& GameStartDirection, bool bPlayPickupSound)
{
    ServerHandlePickup_Implementation(Pickup, InFlyTime, GameStartDirection, bPlayPickupSound);

    if (Pickup && !Pickup->IsPendingKill() && Pickup->GetPickupLocationData().GetPickupTarget() == this)
        Pickup->SetSwapItemGuid(Swap);
}

void AFortPlayerPawnAthena::ServerHandlePickupWithRequestedSwap_Implementation(AFortPickup* Pickup, const FGuid& Swap, float InFlyTime, const TGameValue<FVector>& GameStartDirection, bool bPlayPickupSound)
{
    ServerHandlePickupWithSwap_Implementation(Pickup, Swap, InFlyTime, GameStartDirection, bPlayPickupSound);
}

void AFortPlayerPawnAthena::ServerHandlePickupInfo_Implementation(AFortPickup* Pickup, const FFortPickupRequestInfo& Params)
{
    if (Params.GetUseRequestedSwap() || Params.GetSwapWithItem().IsValid())
        return ServerHandlePickupWithRequestedSwap_Implementation(Pickup, Params.GetSwapWithItem(), Params.GetFlyTime(), Params.GetDirection(), Params.GetPlayPickupSound());

    ServerHandlePickup_Implementation(Pickup, Params.GetFlyTime(), Params.GetDirection(), Params.GetPlayPickupSound());
}

void AFortPlayerPawnAthena::ServerSetInteractingItem_Implementation(AActor* InteractingItem, bool bClearInteraction)
{
    DETOUR(AFortPlayerPawnAthena, ServerSetInteractingItem_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawnAthena:ServerSetInteractingItem"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto ItemInteractionActor = StaticClass()->FindPropertyByName(FName(TEXT("ItemInteractionActor")));

    auto LockOnConsumable = Cast<ABuildingGameplayActorLockOnConsumable>(InteractingItem);

    if (!LockOnConsumable)
        return;

    if (bClearInteraction)
    {
        if (LockOnConsumable->GetInteractingPawn() != this)
            return;

        UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(this, LockOnConsumable->GetInteractingPawnTimerHandle());
        LockOnConsumable->ClearInteractingPawn();
        return;
    }

    if (LockOnConsumable->GetInteractingPawn())
        return;

    LockOnConsumable->GetInteractingPawn() = this;
    LockOnConsumable->FlushNetDormancy();
    *ItemInteractionActor->ContainerPtrToValuePtr<AActor*>(this) = LockOnConsumable;

    if (FTimerManager::CanSetTimers())
        GetWorld()->GetTimerManager().SetTimer(LockOnConsumable->GetInteractingPawnTimerHandle(), LockOnConsumable, &ABuildingGameplayActorLockOnConsumable::ClearInteractingPawn, 6.0f);
}

void AFortPlayerPawnAthena::OnCapsuleBeginOverlap(AActor* OtherActor)
{
    static auto AutoResourceGathering = IConsoleManager::Get().FindConsoleVariable(TEXT("Athena.AutoResourceGathering"));

    if (!AutoResourceGathering || !AutoResourceGathering->GetInt() || !HasAuthority() || GetIsDBNO())
        return;

    auto Pickup = Cast<AFortPickup>(OtherActor);

    if (!Pickup || Pickup->GetPawnWhoDroppedPickup() == this || GetCharacterMovement()->GetVelocity().IsNearlyZero())
        return;

    auto ItemDefinition = Pickup->GetPrimaryPickupItemEntry().GetItemDefinition();

    if (!ItemDefinition)
        return;

    static auto Ammo = (EFortItemType)StaticEnum<EFortItemType>()->GetValueByName(FName(TEXT("EFortItemType::Ammo")));
    static auto Trap = (EFortItemType)StaticEnum<EFortItemType>()->GetValueByName(FName(TEXT("EFortItemType::Trap")));
    static auto WorldResource = (EFortItemType)StaticEnum<EFortItemType>()->GetValueByName(FName(TEXT("EFortItemType::WorldResource")));
    const auto ItemType = ItemDefinition->GetItemType();

    if (ItemType != Ammo && ItemType != Trap && ItemType != WorldResource)
        return;

    if (Pickup->CanInteract(FInteractionType(this, ETInteractionType::IT_Simple)))
        ServerHandlePickup_Implementation(Pickup, Pickup->GetFlyTime(), FVector(0.0f, 0.0f, 1.0f), true);
}

void AFortPlayerPawnAthena::ServerReviveFromDBNO_Implementation(AController* EventInstigator)
{
    AFortPlayerPawn::ServerReviveFromDBNO_Implementation(EventInstigator);

    if (!GetIsDBNO())
    {
        if (auto DBNORevivalStacking = GetDBNORevivalStacking())
            *DBNORevivalStacking = 0;

        static auto DBNOBeingRevivedTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Status.DBNOBeingRevived")));
        static auto BeingRevivedFromDBNOCueTag = FGameplayTag::RequestGameplayTag(FName(TEXT("GameplayCue.Athena.Player.BeingRevivedFromDBNO")));

        auto AbilitySystemComponent = GetAbilitySystemComponent();
        AbilitySystemComponent->RemoveLooseGameplayTag(DBNOBeingRevivedTag);
        AbilitySystemComponent->RemoveGameplayCue(BeingRevivedFromDBNOCueTag);
    }
}

void AFortPlayerPawnAthena::ForceReviveFromDBNO(AController* EventInstigator)
{
    AFortPlayerPawn::ForceReviveFromDBNO(EventInstigator);

    if (!GetIsDBNO())
    {
        if (auto DBNORevivalStacking = GetDBNORevivalStacking())
            *DBNORevivalStacking = 0;

        static auto DBNOBeingRevivedTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Status.DBNOBeingRevived")));
        static auto BeingRevivedFromDBNOCueTag = FGameplayTag::RequestGameplayTag(FName(TEXT("GameplayCue.Athena.Player.BeingRevivedFromDBNO")));

        auto AbilitySystemComponent = GetAbilitySystemComponent();
        AbilitySystemComponent->RemoveLooseGameplayTag(DBNOBeingRevivedTag);
        AbilitySystemComponent->RemoveGameplayCue(BeingRevivedFromDBNOCueTag);
    }
}

void AFortPlayerPawnAthena::execForceReviveFromDBNO(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerPawnAthena, execForceReviveFromDBNO, Anchor::Hook()
        .Body(TEXT("/Script/FortniteGame.FortPlayerPawnAthena:ForceReviveFromDBNO"))
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortPlayerPawnAthena:ForceReviveFromDBNO"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerPawnAthena:ForceReviveFromDBNO")));

    static auto bHasEventInstigator = ((UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawnAthena:ForceReviveFromDBNO")))->FindPropertyByName(FName(TEXT("EventInstigator"))) != nullptr;

    AController* EventInstigator = nullptr;

    if (bHasEventInstigator)
        Stack.StepCompiledIn(&EventInstigator);

    Stack.Code += !!Stack.Code;

    if (GetIsDBNO())
        ForceReviveFromDBNO(GetController());
}

EDeathCause AFortPlayerPawnAthena::ToDeathCause(const FGameplayTagContainer& InTags, bool bWasDBNO)
{
    static auto ToDeathCause = Anchor::Function<EDeathCause (*)(AFortPlayerPawnAthena*, const FGameplayTagContainer&, bool)>(TEXT("AFortPlayerPawnAthena::ToDeathCause"))
        .Event(TEXT("ClientReportDBNO"))
        .CallSite()
        .Start()
        .Find("cmov* rsi, r*; xor r8d, r8d; call 0x*")
        .Call()
        .Get();

    return ToDeathCause(this, InTags, bWasDBNO);
}

void AFortPlayerPawnAthena::InitializeDeathInfoOnPawnDeath(const FGameplayTagContainer& InTags, AController* EventInstigator, AController* DBNOFinisher, AActor* DamageCauser)
{
    static auto bWasDBNOOnDeath = AFortPawn::StaticClass()->FindPropertyByName(FName(TEXT("bWasDBNOOnDeath")));

    static auto bPawnToDeathCause = Anchor::Exists()
        .Event(TEXT("ClientReportDBNO"))
        .CallSite()
        .Start()
        .Find("cmov* rsi, r*; xor r8d, r8d; call 0x*")
        .Get();

    static auto bToDeathCause = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerStateAthena:ToDeathCause"))
        .Or()
        .Event(TEXT("ClientReportDBNO"))
        .CallSite()
        .Start()
        .Find("cmov* rsi, r*")
        .Find("call 0x*")
        .LastSince("xor edx, edx", "cmov* rsi, r*")
        .Get();

    static auto GameplayTagAssetInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayTags.GameplayTagAssetInterface"));

    auto PlayerState = Cast<AFortPlayerStateAthena>(GetPlayerState());

    if (!PlayerState)
        return;

    auto bWasDBNO = bWasDBNOOnDeath ? GetWasDBNOOnDeath() : GetIsDBNO();
    auto Finisher = DBNOFinisher ? DBNOFinisher : EventInstigator;
    auto FinisherPawn = Finisher ? Cast<AFortPawn>(Finisher->GetPawn()) : nullptr;

    FDeathInfo DeathInfo;

    DeathInfo.SetFinisherOrDowner(EventInstigator ? Cast<AFortPlayerStateAthena>(Finisher->GetPlayerState()) : PlayerState);
    DeathInfo.SetDBNO(false);

    if (bPawnToDeathCause)
        DeathInfo.GetDeathCause() = ToDeathCause(InTags, bWasDBNO);
    else if (bToDeathCause)
        DeathInfo.GetDeathCause() = AFortPlayerStateAthena::ToDeathCause(InTags, bWasDBNO);

    if (auto Downer = DeathInfo.GetDowner(); Downer && bWasDBNO)
        *Downer = *PlayerState->GetDeathInfo().GetDowner();

    if (auto Distance = DeathInfo.GetDistance(); Distance && FinisherPawn)
        *Distance = FinisherPawn->GetDistanceTo(this);

    DeathInfo.SetDeathLocation(GetActorLocation());

    if (auto DeathCircumstance = DeathInfo.GetDeathCircumstance())
        *DeathCircumstance = AFortPlayerStateAthena::ToDeathCircumstance(this);

    if (auto DeathTags = DeathInfo.GetDeathTags())
        *DeathTags = InTags;

    auto FinisherAbilitySystemComponent = FinisherPawn ? FinisherPawn->GetAbilitySystemComponent() : nullptr;

    if (auto FinisherOrDownerTags = DeathInfo.GetFinisherOrDownerTags(); FinisherOrDownerTags && FinisherAbilitySystemComponent)
        ((IGameplayTagAssetInterface*)FinisherAbilitySystemComponent->GetInterfaceAddress(GameplayTagAssetInterface))->GetOwnedGameplayTags(*FinisherOrDownerTags);

    if (auto VictimTags = DeathInfo.GetVictimTags(); VictimTags && GetAbilitySystemComponent())
        ((IGameplayTagAssetInterface*)GetAbilitySystemComponent()->GetInterfaceAddress(GameplayTagAssetInterface))->GetOwnedGameplayTags(*VictimTags);

    PlayerState->InitializeDeathInfo(DeathInfo);
}

float AFortPlayerPawnAthena::GetPickupSpeedMultiplier() const
{
    static auto PickupSpeedMultiplier = GetClass()->FindPropertyByName(FName(TEXT("PickupSpeedMultiplier")));

    return *PickupSpeedMultiplier->ContainerPtrToValuePtr<float>(this);
}

uint8* AFortPlayerPawnAthena::GetDBNORevivalStacking()
{
    static auto DBNORevivalStacking = GetClass()->FindPropertyByName(FName(TEXT("DBNORevivalStacking")));
    static auto DBNORevivingActorsCount = GetClass()->FindPropertyByName(FName(TEXT("DBNORevivingActorsCount")));
    static auto DBNORevivingActorsReplicatedCount = GetClass()->FindPropertyByName(FName(TEXT("DBNORevivingActorsReplicatedCount")));
    auto RevivalStacking = DBNORevivalStacking ? DBNORevivalStacking : DBNORevivingActorsCount ? DBNORevivingActorsCount : DBNORevivingActorsReplicatedCount;

    return RevivalStacking ? RevivalStacking->ContainerPtrToValuePtr<uint8>(this) : nullptr;
}

FGameplayEventData* AFortPlayerPawnAthena::GetLandedEventData(FGameplayEventData* OutEventData, float FallDistance, const FHitResult& Hit)
{
    DETOUR(AFortPlayerPawnAthena, GetLandedEventData, Anchor::Hook()
        .If(DETOUR_ORIGINAL(AFortPawn, GetLandedEventData))
        .Exec(TEXT("/Script/Engine.Character:OnWalkingOffLedge"))
        .Find("call [rax+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), -0x8)
        .Find("cmp byte ptr [*+0x*], 0x1; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("call [rax+0x*]; lea rcx, [*]; mov rax, [rcx]; call [rax+0x10]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .Exec(TEXT("/Script/Engine.Character:OnWalkingOffLedge"))
        .Find("call [rax+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), -0x8)
        .Find("call [rax+0x*]; lea rcx, [*]; mov rax, [r*+0x*]; call [rax+0x10]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Inline());

    const bool bIsLandedCall = Anchor::At(_ReturnAddress()).Is("lea rcx, [*]; mov rax, [*]; call [rax+0x10]");

    Original(OutEventData, FallDistance, Hit);

    if (auto OwnAbilitySystemComponent = bIsLandedCall && HasAuthority() ? GetAbilitySystemComponent() : nullptr)
        HandleFallingDamage(FallDistance, OwnAbilitySystemComponent, OutEventData, 1.0f);

    return OutEventData;
}
