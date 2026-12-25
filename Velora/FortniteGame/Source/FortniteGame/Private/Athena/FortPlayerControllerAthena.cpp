#include "pch.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/FortGameModeAthena.h"
#include "Athena/FortGameStateAthena.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "Athena/FortPlayerStateAthena.h"
#include "Athena/Cosmetics/AthenaPickaxeItemDefinition.h"
#include "FortKismetLibrary.h"
#include "FortniteGame.h"
#include "GameDataCosmetics.h"
#include "Items/FortItem.h"
#include "Items/FortWorldItemDefinition.h"
#include "Components/FortControllerComponent_Aircraft.h"
#include "Components/FortControllerComponent_InventoryService.h"
#include "FortGameStateComponent_BlastBerryManager.h"
#include "Pawns/FortPlayerPawn.h"
#include "Weapons/FortWeapon.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "GameplayEffectTypes.h"
#include "GameplayTagAssetInterface.h"
#include "HAL/IConsoleManager.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Engine/World.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UScriptStruct* FFortAthenaLoadout::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaLoadout"));

    return Struct;
}

UAthenaCharacterItemDefinition*& FFortAthenaLoadout::GetCharacter()
{
    static auto Character = StaticStruct()->FindPropertyByName(FName(TEXT("Character")));

    return *Character->ContainerPtrToValuePtr<UAthenaCharacterItemDefinition*>(this);
}

UAthenaGliderItemDefinition*& FFortAthenaLoadout::GetGlider()
{
    static auto Glider = StaticStruct()->FindPropertyByName(FName(TEXT("Glider")));

    return *Glider->ContainerPtrToValuePtr<UAthenaGliderItemDefinition*>(this);
}

UAthenaSkyDiveContrailItemDefinition*& FFortAthenaLoadout::GetSkyDiveContrail()
{
    static auto SkyDiveContrail = StaticStruct()->FindPropertyByName(FName(TEXT("SkyDiveContrail")));

    return *SkyDiveContrail->ContainerPtrToValuePtr<UAthenaSkyDiveContrailItemDefinition*>(this);
}

UAthenaBackpackItemDefinition*& FFortAthenaLoadout::GetBackpack()
{
    static auto Backpack = StaticStruct()->FindPropertyByName(FName(TEXT("Backpack")));

    return *Backpack->ContainerPtrToValuePtr<UAthenaBackpackItemDefinition*>(this);
}

UAthenaPickaxeItemDefinition*& FFortAthenaLoadout::GetPickaxe()
{
    static auto Pickaxe = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaLoadout")))->FindPropertyByName(FName(TEXT("Pickaxe")));

    return *Pickaxe->ContainerPtrToValuePtr<UAthenaPickaxeItemDefinition*>(this);
}

UScriptStruct* FCosmeticLoadoutSlot::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CosmeticsFrameworkLoadouts.CosmeticLoadoutSlot"));

    return Struct;
}

int32 FCosmeticLoadoutSlot::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

FPrimaryAssetId FCosmeticLoadoutSlot::GetPendingEquippedItemDefinitionId() const
{
    static auto PendingEquippedItemDefinitionId = StaticStruct()->FindPropertyByName(FName(TEXT("PendingEquippedItemDefinitionId")));

    return PendingEquippedItemDefinitionId->GetPropertyValue_InContainer<FPrimaryAssetId>(this);
}

const TArray<FCosmeticLoadoutSlot>& FCosmeticLoadout::GetSlots() const
{
    static auto Slots = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CosmeticsFrameworkLoadouts.CosmeticLoadout")))->FindPropertyByName(FName(TEXT("Slots")));

    return *Slots->ContainerPtrToValuePtr<TArray<FCosmeticLoadoutSlot>>(this);
}

FCosmeticLoadoutActiveArchetype::FCosmeticLoadoutActiveArchetype(const FCosmeticLoadoutActiveArchetype& Other)
{
    memcpy(this, &Other, GetTypeSize());
}

int32 FCosmeticLoadoutActiveArchetype::GetTypeSize()
{
    return FGameplayTag::GetTypeSize() * 2;
}

UClass* AFortPlayerControllerAthena::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerControllerAthena"));

    return Class;
}

UScriptStruct* FQuickBarEquippedItemGuids::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.QuickBarEquippedItemGuids"));

    return Struct;
}

void AFortPlayerControllerAthena::ServerUpdatePrimaryQuickBarSlots_Implementation(const FQuickBarEquippedItemGuids& SlotItemGuids)
{
    DETOUR(AFortPlayerControllerAthena, ServerUpdatePrimaryQuickBarSlots_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerUpdatePrimaryQuickBarSlots"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto PrimaryQuickBarSlotItemGuids = GetClass()->FindPropertyByName(FName(TEXT("PrimaryQuickBarSlotItemGuids")));

    FQuickBarEquippedItemGuids::StaticStruct()->CopyScriptStruct(PrimaryQuickBarSlotItemGuids->ContainerPtrToValuePtr<void>(this), &SlotItemGuids);
}

void AFortPlayerControllerAthena::ServerAttemptInventoryDropAndUpdatePrimaryQuickbarSlots_Implementation(FGuid ItemGuid, int32 Count, bool bTrash, const FQuickBarEquippedItemGuids& SlotItemGuids)
{
    DETOUR(AFortPlayerControllerAthena, ServerAttemptInventoryDropAndUpdatePrimaryQuickbarSlots_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerAttemptInventoryDropAndUpdatePrimaryQuickbarSlots"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    ServerSpawnInventoryDrop_Implementation(ItemGuid, Count);
    ServerUpdatePrimaryQuickBarSlots_Implementation(SlotItemGuids);
}

void AFortPlayerControllerAthena::ServerRestartPlayer_Implementation()
{
    DETOUR(AFortPlayerControllerAthena, ServerRestartPlayer_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/Engine.PlayerController:ServerRestartPlayer"))
        .Find("jmp [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    Super::ServerRestartPlayer_Implementation();
}

void AFortPlayerControllerAthena::ServerAttemptAircraftJump(const FRotator& ClientRotation)
{
    if (auto AircraftComponent = UFortControllerComponent_Aircraft::StaticClass() ? FindComponentByClass<UFortControllerComponent_Aircraft>() : nullptr)
    {
        AircraftComponent->ServerAttemptAircraftJump_Implementation(TGameValue<FRotator>(ClientRotation));
        return;
    }

    static auto ServerAttemptAircraftJump = Anchor::VirtualFunction<void (*)(AFortPlayerControllerAthena*, TGameValue<FRotator>)>(TEXT("AFortPlayerControllerAthena::ServerAttemptAircraftJump_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerAttemptAircraftJump"))
        .Find("call r8; test al, al")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerAttemptAircraftJump"))
        .Find("call [*+0x*]; test al, al")
        .Find("call [*+0x*]")
        .Get();

    if (ServerAttemptAircraftJump)
        ServerAttemptAircraftJump(this, TGameValue<FRotator>(ClientRotation));
}

void AFortPlayerControllerAthena::OnPawnDied(AFortPlayerPawn* KilledPawn, float Damage, const FGameplayTagContainer& InTags, const FGameplayEffectContextHandle& EffectContext, AController* EventInstigator, AActor* DamageCauser, AController* DBNOFinisher)
{
    DETOUR(AFortPlayerControllerAthena, OnPawnDied, Anchor::Hook((void*)+[](AFortPlayerControllerAthena* PlayerController, AFortPlayerPawn* KilledPawn, float Damage, const FGameplayTagContainer& InTags, const FGameplayEffectContextHandle& EffectContext, AController* EventInstigator, AActor* DamageCauser, AController* DBNOFinisher)
        {
            PlayerController->OnPawnDied(KilledPawn, Damage, InTags, EffectContext, EventInstigator, DamageCauser, DBNOFinisher);
        })
        .If(!::Anchor::Exists().String(TEXT("FortGameModeAthena: Player [%s] killed after %d seconds*")).Get())
        .String(TEXT("Deaths"))
        .Start()
        .Find("movaps xmm6, xmm*")
        .Is("movaps xmm6, xmm2")
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Or()
        .String(TEXT("Deaths"))
        .Start()
        .Find("movaps xmm6, xmm*")
        .Is("movaps xmm6, xmm1")
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .With((void*)+[](AFortPlayerControllerAthena* PlayerController, float Damage, const FGameplayTagContainer& InTags, const FGameplayEffectContextHandle& EffectContext, AController* EventInstigator, AActor* DamageCauser)
        {
            PlayerController->OnPawnDied(PlayerController->GetMyFortPawn(), Damage, InTags, EffectContext, EventInstigator, DamageCauser, nullptr);
        })
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bKilledPawn = Anchor::Exists()
        .String(TEXT("Deaths"))
        .Start()
        .Find("movaps xmm6, xmm*")
        .Is("movaps xmm6, xmm2")
        .Get();

    if (bKilledPawn)
        ((void (*)(AFortPlayerControllerAthena*, AFortPlayerPawn*, float, const FGameplayTagContainer&, const FGameplayEffectContextHandle&, AController*, AActor*, AController*))DETOUR_ORIGINAL(AFortPlayerControllerAthena, OnPawnDied))(this, KilledPawn, Damage, InTags, EffectContext, EventInstigator, DamageCauser, DBNOFinisher);
    else
        ((void (*)(AFortPlayerControllerAthena*, float, const FGameplayTagContainer&, const FGameplayEffectContextHandle&, AController*, AActor*))DETOUR_ORIGINAL(AFortPlayerControllerAthena, OnPawnDied))(this, Damage, InTags, EffectContext, EventInstigator, DamageCauser);

    if (auto PlayerPawn = Cast<AFortPlayerPawnAthena>(KilledPawn))
        PlayerPawn->InitializeDeathInfoOnPawnDeath(InTags, EventInstigator, DBNOFinisher, DamageCauser);

    auto PlayerState = Cast<AFortPlayerStateAthena>(GetPlayerState());
    auto KillerPlayerState = EventInstigator ? Cast<AFortPlayerStateAthena>(EventInstigator->GetPlayerState()) : nullptr;

    if (PlayerState && KillerPlayerState)
    {
        if (KillerPlayerState != PlayerState && KillerPlayerState->GetTeamIndex() != PlayerState->GetTeamIndex() && GetMarkedAlive())
        {
            KillerPlayerState->GetKillScore()++;

            static auto GenerateCurrencyOnPawnDeath = IConsoleManager::Get().FindConsoleVariable(TEXT("Athena.GenerateCurrencyOnPawnDeath"));

            auto InventoryService = GenerateCurrencyOnPawnDeath && GenerateCurrencyOnPawnDeath->GetInt() ? UFortControllerComponent_InventoryService::GetInventoryServiceComponent(this) : nullptr;

            if (InventoryService && InventoryService->GetShouldDropCurrencyOnDeath().GetValueAtLevel(0.0f) > 0.0f)
                UFortControllerComponent_InventoryService::GenerateCurrencyOnPawnDeath(KilledPawn, EventInstigator, FName(TEXT("PlayerKill")));

            for (auto OtherPlayerState : GetWorld()->GetGameState()->GetPlayerArray())
            {
                auto TeamMember = Cast<AFortPlayerStateAthena>(OtherPlayerState);

                if (TeamMember && TeamMember->GetTeamIndex() == KillerPlayerState->GetTeamIndex())
                    TeamMember->ClientReportTeamKill(++TeamMember->GetTeamKillScore());
            }
        }

        KillerPlayerState->ClientReportKill(PlayerState);
    }

    static auto bWasDBNOOnDeath = AFortPawn::StaticClass()->FindPropertyByName(FName(TEXT("bWasDBNOOnDeath")));

    auto bWasDBNO = KilledPawn && (bWasDBNOOnDeath ? KilledPawn->GetWasDBNOOnDeath() : KilledPawn->GetIsDBNO());

    auto World = GetWorld();
    auto GameMode = Cast<AFortGameModeAthena>(World->GetAuthGameMode());
    auto GameState = Cast<AFortGameStateAthena>(World->GetGameState());

    if (!GameMode || !GameState || GameState->GetGamePhase() <= EAthenaGamePhase::Warmup || !GetMarkedAlive() || GameState->IsRespawningAllowed(Cast<AFortPlayerState>(GetPlayerState())))
        return;

    if (PlayerState && GameState->GetGamePhase() > EAthenaGamePhase::Aircraft)
    {
        auto bTeamEliminated = true;

        for (auto AlivePlayer : GameMode->GetAlivePlayers())
        {
            auto AlivePlayerState = AlivePlayer && AlivePlayer != this ? Cast<AFortPlayerStateAthena>(AlivePlayer->GetPlayerState()) : nullptr;

            if (AlivePlayerState && AlivePlayerState->GetTeamIndex() == PlayerState->GetTeamIndex())
                bTeamEliminated = false;
        }

        if (bTeamEliminated)
        {
            SetMatchPlacement(GameState->GetTeamsLeft());

            if (auto BlastBerryManager = UFortGameStateComponent_BlastBerryManager::Get(this))
                BlastBerryManager->HandleTeamRemovedFromGame(PlayerState->GetTeamIndex());
        }
    }

    auto& PlayerDeathReport = GetPlayerDeathReport();

    GameMode->RemoveFromAlivePlayers(this, PlayerDeathReport.GetKillerPlayerState(), PlayerDeathReport.GetKillerPawn(), PlayerDeathReport.GetKillerWeapon(), AFortPlayerStateAthena::ToDeathCause(InTags, bWasDBNO), false);
}

void AFortPlayerControllerAthena::FixupInvalidRespawnStats()
{
    DETOUR(AFortPlayerControllerAthena, FixupInvalidRespawnStats, Anchor::Hook()
        .String("AFortPlayerControllerAthena::FixupInvalidRespawnStats")
        .Start()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:RespawnPlayerAfterDeath"))
        .Find("test r*b, r*b; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, r*; call 0x*; test al, al; jz 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r*; call 0x*; mov rcx, r*; call 0x*; mov al, 0x1")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:RespawnPlayerAfterDeath"))
        .Find("test r*b, r*b; jz 0x*; mov rcx, r*; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r*; call 0x*; mov rcx, r*; call 0x*; mov al, 0x1")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:RespawnPlayerAfterDeath"))
        .Find("test r8b, r8b")
        .Find("call 0x*; test al, al")
        .Target()
        .Find("call 0x*; mov al, 0x1")
        .Target()
        .Call()
        .Optional()
        .Inline());

    Original();

    auto World = GetWorld();
    auto GameMode = Cast<AFortGameModeAthena>(World->GetAuthGameMode());
    auto GameState = Cast<AFortGameStateAthena>(World->GetGameState());
    auto PlayerState = Cast<AFortPlayerStateAthena>(GetPlayerState());

    if (!UFortGameStateComponent_BlastBerryManager::Get(this) || !GameMode || !GameState || !PlayerState || GetMyFortPawn() || GameState->GetGamePhase() <= EAthenaGamePhase::Warmup || !GetMarkedAlive() || GameState->IsRespawningAllowed(PlayerState))
        return;

    if (GameState->GetGamePhase() > EAthenaGamePhase::Aircraft)
    {
        auto bTeamEliminated = true;

        for (auto AlivePlayer : GameMode->GetAlivePlayers())
        {
            auto AlivePlayerState = AlivePlayer && AlivePlayer != this ? Cast<AFortPlayerStateAthena>(AlivePlayer->GetPlayerState()) : nullptr;

            if (AlivePlayerState && AlivePlayerState->GetTeamIndex() == PlayerState->GetTeamIndex())
                bTeamEliminated = false;
        }

        if (bTeamEliminated)
        {
            SetMatchPlacement(GameState->GetTeamsLeft());

            if (auto BlastBerryManager = UFortGameStateComponent_BlastBerryManager::Get(this))
                BlastBerryManager->HandleTeamRemovedFromGame(PlayerState->GetTeamIndex());
        }
    }

    auto& PlayerDeathReport = GetPlayerDeathReport();

    GameMode->RemoveFromAlivePlayers(this, PlayerDeathReport.GetKillerPlayerState(), PlayerDeathReport.GetKillerPawn(), PlayerDeathReport.GetKillerWeapon(), PlayerState->GetDeathInfo().GetDeathCause(), false);
}

void AFortPlayerControllerAthena::SetMatchPlacement(int32 Placement)
{
    static auto SetMatchPlacement = Anchor::Function<void (*)(AFortPlayerControllerAthena*, int32)>(TEXT("AFortPlayerControllerAthena::SetMatchPlacement"))
        .String(TEXT("FortGameModeAthena: %s won the match!"))
        .Start()
        .Find("mov rcx, r*; mov edx, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("push *; push *; sub rsp, 0x*; cmp qword ptr [rcx+0x*], 0x0; jz 0x*")
        .Or()
        .String(TEXT("FortGameModeAthena: %s won the match!"))
        .Start()
        .Find("cmovz r*, rax; mov rcx, r*; mov edx, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("FortGameModeAthena: %s won the match!"))
        .Start()
        .Find("mov edx, 0x1; mov rcx, r*; mov *, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("FortGameModeAthena: %s won the match!"))
        .Start()
        .Find("mov edx, *; mov rcx, r*; call 0x*")
        .Call()
        .Or()
        .String(TEXT("FortGameModeAthena: %s won the match!"))
        .Start()
        .Find("mov edx, 0x1; mov rcx, r*; mov *, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("FortGameModeAthena: %s won the match!"))
        .Start()
        .Find("mov rcx, r*; mov edx, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    SetMatchPlacement(this, Placement);
}

bool AFortPlayerControllerAthena::GetMarkedAlive() const
{
    static auto bMarkedAlive = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bMarkedAlive")));

    return bMarkedAlive->GetPropertyValue_InContainer(this);
}

FFortAthenaLoadout* AFortPlayerControllerAthena::GetCustomizationLoadout()
{
    static auto Property = GetClass()->FindPropertyByName(FName(TEXT("CustomizationLoadout")));
    static auto CustomizationLoadout = Property ? Property : GetClass()->FindPropertyByName(FName(TEXT("CosmeticLoadoutPC")));

    return CustomizationLoadout ? CustomizationLoadout->ContainerPtrToValuePtr<FFortAthenaLoadout>(this) : nullptr;
}

UAthenaPickaxeItemDefinition* AFortPlayerControllerAthena::GetCustomizationPickaxe()
{
    static auto GetItemDefinitionFromLoadoutWithController = Anchor::Optional<UObject* (*)(AController*, FGameplayTag)>(TEXT("UFortCosmeticLoadoutBlueprintLibrary::GetItemDefinitionFromLoadoutWithController"))
        .Native(TEXT("/Script/FortniteGame.FortCosmeticLoadoutBlueprintLibrary:GetItemDefinitionFromLoadoutWithController"))
        .Get();

    auto CustomizationLoadout = GetCustomizationLoadout();

    if (auto Pickaxe = CustomizationLoadout ? CustomizationLoadout->GetPickaxe() : nullptr)
        return Pickaxe;

    static auto PickaxeClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.AthenaPickaxeItemDefinition"));

    auto Pickaxe = GetItemDefinitionFromLoadoutWithController ? GetItemDefinitionFromLoadoutWithController(this, FGameplayTag::RequestGameplayTag(FName(TEXT("LoadoutSlot.Pickaxe")), false)) : nullptr;

    return Pickaxe && Pickaxe->IsA(PickaxeClass) ? (UAthenaPickaxeItemDefinition*)Pickaxe : nullptr;
}

void AFortPlayerControllerAthena::GivePickaxe()
{
    auto FallbackPickaxe = UGameDataCosmetics::GetFallbackPickaxe();
    auto CustomizationPickaxe = GetCustomizationPickaxe();
    auto Pickaxe = CustomizationPickaxe ? CustomizationPickaxe : FallbackPickaxe;

    if (Pickaxe && !K2_FindExistingItemForDefinition(Pickaxe->GetWeaponDefinition(), false))
    {
        if (!CustomizationPickaxe)
        {
            UE_LOG(LogVelora, Log, TEXT("No pickaxe in the loadout of %s, giving the default pickaxe"), *GetName());
        }

        UFortKismetLibrary::K2_GiveItemToPlayer(this, Pickaxe->GetWeaponDefinition(), 1);
    }

    RemoveReplacedPickaxe(FallbackPickaxe);
}

void AFortPlayerControllerAthena::RemoveReplacedPickaxe(UAthenaPickaxeItemDefinition* Pickaxe)
{
    auto CurrentPickaxe = GetCustomizationPickaxe();

    if (!Pickaxe || !CurrentPickaxe || Pickaxe->GetWeaponDefinition() == CurrentPickaxe->GetWeaponDefinition())
        return;

    auto Item = K2_FindExistingItemForDefinition(Pickaxe->GetWeaponDefinition(), false);
    auto CurrentItem = K2_FindExistingItemForDefinition(CurrentPickaxe->GetWeaponDefinition(), false);

    if (!Item || !CurrentItem)
        return;

    const FGuid ItemGuid = Item->GetItemGuid();
    auto Pawn = GetMyFortPawn();
    auto Weapon = Pawn ? Pawn->GetCurrentWeapon() : nullptr;

    if (Weapon && Weapon->GetItemEntryGuid() == ItemGuid)
        Pawn->EquipWeaponDefinition(CurrentPickaxe->GetWeaponDefinition(), CurrentItem->GetItemGuid(), CurrentItem->GetTrackerGuid());

    RemoveInventoryItem(ItemGuid, 1, true);
}

void AFortPlayerControllerAthena::OnCosmeticLoadoutChanged(const FCosmeticLoadout& Loadout, const FCosmeticLoadoutChanges& Changes)
{
    DETOUR(AFortPlayerControllerAthena, OnCosmeticLoadoutChanged, Anchor::Hook()
        .String("SetCosmeticLoadout: Pickaxe to %ls for player controller %ls.")
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerGameplay"))
        .Optional()
        .InChildVTables(StaticClass()));

    Original(Loadout, Changes);

    static auto bIsDying = (UBoolProperty*)AFortPawn::StaticClass()->FindPropertyByName(FName(TEXT("bIsDying")));

    auto Pawn = HasAuthority() ? GetMyFortPawn() : nullptr;
    auto FortPlayerState = Cast<AFortPlayerState>(GetPlayerState());

    if (!Pawn || !FortPlayerState || (bIsDying && bIsDying->GetPropertyValue_InContainer(Pawn)))
        return;

    GivePickaxe();

    static auto HasLockerLoadout = Anchor::Optional<bool (*)(AFortPlayerController*)>(TEXT("AFortPlayerControllerZone::HasLockerLoadout"))
        .String("Applying the locker loadout to %ls, possessed by %ls before the locker query answered")
        .Start()
        .Find("call 0x*; test al, al; jz 0x*; mov qword ptr [*+0x*], 0x0")
        .Target()
        .Get();

    static bool bApplying = false;

    if (bApplying || (HasLockerLoadout && HasLockerLoadout(this)))
        return;

    bApplying = true;
    FortPlayerState->ApplyCharacterCustomization(Pawn);
    bApplying = false;
}

void AFortPlayerControllerAthena::ServerSetMultiProductCosmeticLoadout_Implementation(const FCosmeticLoadout& Loadout, const TArray<FCosmeticLoadoutActiveArchetype>& Archetypes, uint32 ShuffleValue)
{
    DETOUR(AFortPlayerControllerAthena, ServerSetMultiProductCosmeticLoadout_Implementation, Anchor::Hook()
        .If(::Anchor::Exists().String("Resolution went async - publish deferred until the load completes").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerSetMultiProductCosmeticLoadout"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto SetCosmeticLoadout = Anchor::Function<void (*)(UActorComponent*, const FCosmeticLoadout&)>(TEXT("UFortControllerComponent_CosmeticLoadout::SetCosmeticLoadout"))
        .String("Resolution went async - publish deferred until the load completes")
        .Start()
        .Get();

    static auto CosmeticLoadoutComponent = GetClass()->FindPropertyByName(FName(TEXT("CosmeticLoadoutComponent")));

    auto LoadoutComponent = *CosmeticLoadoutComponent->ContainerPtrToValuePtr<UActorComponent*>(this);

    if (!LoadoutComponent)
        return;

    static auto ActiveArchetypes = LoadoutComponent->GetClass()->FindPropertyByName(FName(TEXT("ActiveArchetypes")));
    static auto AuthCachedShuffleValue = LoadoutComponent->GetClass()->FindPropertyByName(FName(TEXT("AuthCachedShuffleValue")));

    auto PreviousPickaxe = GetCustomizationPickaxe();

    for (auto& Slot : Loadout.GetSlots())
        UKismetSystemLibrary::GetSoftObjectReferenceFromPrimaryAssetId(Slot.GetPendingEquippedItemDefinitionId()).LoadSynchronous();

    *ActiveArchetypes->ContainerPtrToValuePtr<TArray<FCosmeticLoadoutActiveArchetype>>(LoadoutComponent) = Archetypes;
    *AuthCachedShuffleValue->ContainerPtrToValuePtr<uint32>(LoadoutComponent) = ShuffleValue;

    SetCosmeticLoadout(LoadoutComponent, Loadout);
    RemoveReplacedPickaxe(PreviousPickaxe);
}

void AFortPlayerControllerAthena::ClientEquipItem(const FGuid& ItemGuid, bool bForceExecution)
{
    static auto ClientEquipItem = Anchor::Function<void (*)(AFortPlayerControllerAthena*, const FGuid&, bool)>(TEXT("AFortPlayerControllerAthena::ClientEquipItem"))
        .If(!::Anchor::Exists().Event(TEXT("ClientEquipItem")).Is("mov [rsp+0x8], rbx; push rdi; sub rsp, 0x40; movups xmm0, [rdx]; mov rax, [rcx]").Get())
        .String(TEXT("ClientEquipItem"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Reference("mov edx, [0x*]; movups [rsp+0x*], xmm0; mov [rsp+0x*], r8b; mov rbx, [rax+0x*]; call 0x*")
        .Start()
        .Is("mov [rsp+0x8], rbx; push rdi; sub rsp, 0x40; movups xmm0, [rdx]; mov rax, [rcx]")
        .Or()
        .Event(TEXT("ClientEquipItem"))
        .Get();

    ClientEquipItem(this, ItemGuid, bForceExecution);
}

void AFortPlayerControllerAthena::ClientReportPhaseFound(const FString& Phase)
{
    static auto ClientReportPhaseFound = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ClientReportPhaseFound"));

    if (!ClientReportPhaseFound)
        return;

    struct
    {
        FString Phase;
    } Parms{ Phase };

    CallRemoteFunction(ClientReportPhaseFound, &Parms, nullptr, nullptr);
}

UAthenaMarkerComponent* AFortPlayerControllerAthena::GetMarkerComponent() const
{
    static auto MarkerComponent = GetClass()->FindPropertyByName(FName(TEXT("MarkerComponent")));

    return *MarkerComponent->ContainerPtrToValuePtr<UAthenaMarkerComponent*>(this);
}

uint8 AFortPlayerControllerAthena::GetSquadId() const
{
    auto FortPlayerState = Cast<AFortPlayerStateAthena>(GetPlayerState());

    return FortPlayerState ? FortPlayerState->GetSquadId() : 0;
}

AFortPlayerState* AFortPlayerControllerAthena::GetSkydiveLeader() const
{
    static auto SkydiveLeader = GetClass()->FindPropertyByName(FName(TEXT("SkydiveLeader")));

    return *SkydiveLeader->ContainerPtrToValuePtr<AFortPlayerState*>(this);
}

void AFortPlayerControllerAthena::RespawnPlayerAfterDeath(const FGameplayTag& RespawnReason, bool bEnterSkydiving, bool bPeformValidRespawnCheck)
{
    static auto Function = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerControllerAthena:RespawnPlayerAfterDeath"));
    static auto bRespawnReason = Function && Function->FindPropertyByName(FName(TEXT("RespawnReason")));
    static auto RespawnPlayerAfterDeath = Anchor::Function<void (*)(AFortPlayerControllerAthena*, bool, bool)>(TEXT("AFortPlayerControllerAthena::RespawnPlayerAfterDeath"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:RespawnPlayerAfterDeath"))
        .Get();

    if (bRespawnReason)
        ((void (*)(AFortPlayerControllerAthena*, FGameplayTag, bool, bool))RespawnPlayerAfterDeath)(this, RespawnReason, bEnterSkydiving, bPeformValidRespawnCheck);
    else
        RespawnPlayerAfterDeath(this, bEnterSkydiving, bPeformValidRespawnCheck);
}

bool AFortPlayerControllerAthena::ExternalShouldAlwaysDropItemOnDeathOrLogout(const UFortWorldItem* Item, bool bIgnoreItemMutators)
{
    static auto ExternalShouldAlwaysDropItemOnDeathOrLogout = Anchor::Function<bool (*)(const UFortWorldItem*, bool)>(TEXT("AFortPlayerControllerAthena::ExternalShouldAlwaysDropItemOnDeathOrLogout"))
        .At(DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .Find("mov byte ptr [rbp+0x*], 0x0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .FindEither("xor edx, edx; mov rcx, r*; call 0x*", "xor edx, edx; mov [rbp+0x*], r*; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .Find("mov rcx, r*; xor edx, edx; mov [rbp+0x*], r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .Find("xor edx, edx; mov rcx, r*; mov [rbp+0x*], r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .Find("mov byte ptr [rsp+0x*], 0x0; mov rcx, r*; xor edx, edx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "mov rcx, rdx; mov edx, r8d; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return ExternalShouldAlwaysDropItemOnDeathOrLogout(Item, bIgnoreItemMutators);
}

void AFortPlayerControllerAthena::ExternalShouldDropOrDestroyByItemType(AController* Controller, const UFortWorldItemDefinition* ItemDefinition, bool* bShouldDrop, bool* bShouldDestroy)
{
    static auto ExternalShouldDropOrDestroyByItemType = Anchor::Optional<void (*)(AController*, const UFortWorldItemDefinition*, bool*, bool*)>(TEXT("AFortPlayerControllerAthena::ExternalShouldDropOrDestroyByItemType"))
        .At(DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .Find("lea r9, [rbp+0x*]")
        .Find("call 0x*")
        .Target()
        .Has("test byte ptr [r*+0x*], 0x*; jnz 0x*; mov byte ptr [r*], 0x0")
        .Or()
        .At(DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .Find("lea r8, [rsp+0x*]; lea r9, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Has("test byte ptr [r*+0x*], 0x*; jnz 0x*; mov byte ptr [r*], 0x0")
        .Get();

    if (ExternalShouldDropOrDestroyByItemType)
        return ExternalShouldDropOrDestroyByItemType(Controller, ItemDefinition, bShouldDrop, bShouldDestroy);

    auto World = Controller ? Controller->GetWorld() : nullptr;

    if (auto GameState = World ? Cast<AFortGameStateAthena>(World->GetGameState()) : nullptr)
        GameState->ShouldDropOrDestroyItem(bShouldDrop, bShouldDestroy, Controller, ItemDefinition);

    if (ItemDefinition && !ItemDefinition->CanBeDropped())
        *bShouldDrop = false;
}

AFortBroadcastRemoteClientInfo* AFortPlayerControllerAthena::GetBroadcastRemoteClientInfo() const
{
    static auto BroadcastRemoteClientInfo = GetClass()->FindPropertyByName(FName(TEXT("BroadcastRemoteClientInfo")));

    return *BroadcastRemoteClientInfo->ContainerPtrToValuePtr<AFortBroadcastRemoteClientInfo*>(this);
}

void AFortPlayerControllerAthena::ServerUpdateLevelStreamingHandshakeData_Implementation(bool bClientLevelStreamingState)
{
    DETOUR(AFortPlayerControllerAthena, ServerUpdateLevelStreamingHandshakeData_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerUpdateLevelStreamingHandshakeData"))
        .Find("sbb r*, *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerUpdateLevelStreamingHandshakeData"))
        .Find("sbb r*, *")
        .Find("call [rax+0x*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    if (!HasAuthority())
        return;

    static auto LevelStreamRequestHandshakeState = StaticClass()->FindPropertyByName(FName(TEXT("LevelStreamRequestHandshakeState")));

    *LevelStreamRequestHandshakeState->ContainerPtrToValuePtr<bool>(this) = bClientLevelStreamingState;

    if (bClientLevelStreamingState)
        GetOnLevelStreamingCompleted().Broadcast();
}

FSimpleMulticastDelegate& AFortPlayerControllerAthena::GetOnLevelStreamingCompleted()
{
    static auto OnLevelStreamingCompleted = Anchor::Offset(TEXT("AFortPlayerControllerAthena::OnLevelStreamingCompleted"))
        .Exec(TEXT("/Script/FortniteGame.FortAsyncAction_TeleportAndWaitForLevelStreaming:OnLevelStreamingComplete"))
        .Find("jmp 0x*")
        .Target()
        .Find("add rcx, 0x*; mov rdx, r*; call 0x*")
        .Get();

    return *(FSimpleMulticastDelegate*)((uint8*)this + OnLevelStreamingCompleted);
}

void AFortPlayerControllerAthena::ServerClientIsReadyToRespawn_Implementation()
{
    DETOUR(AFortPlayerControllerAthena, ServerClientIsReadyToRespawn_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerClientIsReadyToRespawn"))
        .Find("sbb r*, *")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    if (auto FortPlayerState = Cast<AFortPlayerStateAthena>(GetPlayerState()))
        FortPlayerState->GetRespawnData().GetClientIsReady() = true;
}

void AFortPlayerControllerAthena::ServerThankBusDriver_Implementation()
{
    DETOUR(AFortPlayerControllerAthena, ServerThankBusDriver_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerThankBusDriver"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (auto MyPlayerState = Cast<AFortPlayerStateAthena>(GetPlayerState()))
    {
        MyPlayerState->SetThankedBusDriver(true);

        if (auto AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MyPlayerState))
        {
            FGameplayEventData Payload;
            AbilitySystemComponent->HandleGameplayEvent(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.ThankBusDriver"))), &Payload);
        }
    }
}

void AFortPlayerControllerAthena::ServerThankBusDriverCheck_Implementation()
{
    DETOUR(AFortPlayerControllerAthena, ServerThankBusDriverCheck_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerThankBusDriverCheck"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto MyPlayerState = Cast<AFortPlayerStateAthena>(GetPlayerState());

    if (MyPlayerState && !MyPlayerState->GetThankedBusDriver())
    {
        if (auto AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MyPlayerState))
        {
            FGameplayEventData Payload;
            AbilitySystemComponent->HandleGameplayEvent(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.DidNotThankBusDriver"))), &Payload);
        }
    }
}

void AFortPlayerControllerAthena::ServerEnteredCameraMode_Implementation()
{
    DETOUR(AFortPlayerControllerAthena, ServerEnteredCameraMode_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerEnteredCameraMode"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto FortPlayerState = Cast<AFortPlayerState>(GetPlayerState());

    if (auto AbilitySystemComponent = FortPlayerState ? UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(FortPlayerState) : nullptr)
        AbilitySystemComponent->RemoveLooseGameplayTag(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Status.Athena.InCursorMode"))));
}

void AFortPlayerControllerAthena::ServerEnteredCursorMode_Implementation()
{
    DETOUR(AFortPlayerControllerAthena, ServerEnteredCursorMode_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerAthena:ServerEnteredCursorMode"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto GameplayTagAssetInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayTags.GameplayTagAssetInterface"));

    auto FortPlayerState = Cast<AFortPlayerState>(GetPlayerState());
    auto AbilitySystemComponent = FortPlayerState ? UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(FortPlayerState) : nullptr;

    if (!AbilitySystemComponent)
        return;

    auto InCursorModeTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Status.Athena.InCursorMode")));

    if (!((IGameplayTagAssetInterface*)AbilitySystemComponent->GetInterfaceAddress(GameplayTagAssetInterface))->HasMatchingGameplayTag(InCursorModeTag))
        AbilitySystemComponent->AddLooseGameplayTag(InCursorModeTag);
}
