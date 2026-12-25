#include "pch.h"
#include "Building/BuildingSMActor.h"
#include "Athena/FortGameStateAthena.h"
#include "Items/FortInventory.h"
#include "Items/FortLootPackage.h"
#include "Items/FortPickup.h"
#include "Items/FortResourceItemDefinition.h"
#include "Player/FortPlayerController.h"
#include "Player/FortPlayerState.h"
#include "Pawns/FortPawn.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "FortGameData.h"
#include "FortniteGame.h"
#include "Modifiers/FortGameplayMutator.h"
#include "Engine/CurveTable.h"
#include "Engine/World.h"
#include "GameFramework/WorldSettings.h"
#include "GameplayEffectTypes.h"
#include "Logging/LogMacros.h"
#include "Math/Rotator.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"
#include "Detour.h"

struct FPendingResourceSpawn
{
    ABuildingSMActor* Building;
    float ActualDamageDealt;
    bool bJustHitWeakspot;
};

static FPendingResourceSpawn PendingResourceSpawn;

UClass* ABuildingSMActor::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingSMActor"));

    return Class;
}

void ABuildingSMActor::SetMirrored(bool bIsMirrored)
{
    static auto UpdateMirrored = Anchor::Function<void (*)(ABuildingSMActor*)>(TEXT("ABuildingSMActor::SetMirrored update"))
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:SetMirrored"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("mov [*+0x*], cl; mov rcx, *; call 0x*")
        .Call()
        .Optional()
        .Get();

    if (UpdateMirrored)
    {
        static auto bMirrored = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bMirrored")));

        if (bMirrored->GetPropertyValue_InContainer(this) != bIsMirrored)
        {
            bMirrored->SetPropertyValue_InContainer(this, bIsMirrored);
            UpdateMirrored(this);
        }

        return;
    }

    static auto SetCurrentBuildingLevel = Anchor::Slot(TEXT("ABuildingActor::GetCurrentBuildingLevel"))
        .Exec(TEXT("/Script/FortniteGame.BuildingActor:GetCurrentBuildingLevel"))
        .Find("call [*+0x*]")
        .Get() + (int32_t)sizeof(void*);

    static auto SetMirrored = Anchor::VirtualFunction<void (*)(ABuildingSMActor*, bool)>(TEXT("ABuildingSMActor::SetMirrored"))
        .String(TEXT("EditHPBlocked"))
        .Start()
        .Find("call [rax+0x???]", 5)
        .LogSlot(TEXT("ABuildingSMActor::CanBePlayerEdited"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__BuildingSMActor"), -2 * (int64_t)sizeof(void*))
        .Entry(TEXT("/Script/FortniteGame.Default__BuildingSMActor"))
        .FindSlotCall(SetCurrentBuildingLevel)
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .FindSlotCall(SetCurrentBuildingLevel)
        .Find("call [*+0x*]")
        .Get();

    SetMirrored(this, bIsMirrored);
}

ABuildingSMActor* ABuildingSMActor::ReplaceBuildingActor(EBuildingReplacementType ReplacementType, UClass* NewBuildingClass, int32 BuildingLevel, int32 RotationIterations, bool bMirrored, AFortPlayerController* PlayerController)
{
    static auto NativeReplaceBuildingActor = Anchor::Function<ABuildingSMActor* (*)(ABuildingSMActor*, EBuildingReplacementType, UClass*, int32, int32, bool, AFortPlayerController*)>(TEXT("ABuildingSMActor::ReplaceBuildingActor"))
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .Optional()
        .Get();

    static auto ReplaceBuildingActor = Anchor::VirtualFunction<ABuildingSMActor* (*)(ABuildingSMActor*, EBuildingReplacementType, UClass*, int32, int32, bool, AFortPlayerController*)>(TEXT("ABuildingSMActor::ReplaceBuildingActor"))
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__BuildingSMActor"))
        .Or()
        .String(TEXT("EditHPBlocked"))
        .Start()
        .Find("call [rax+0x???]", 5)
        .SlotShift(TEXT("/Script/FortniteGame.Default__BuildingSMActor"), -2 * (int64_t)sizeof(void*))
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .Find("mov [*], *; jnz 0x*; mov *, [r8]; test *, *")
        .Or()
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .Find("cmp byte ptr [*+0x*], 0x3; mov [*], *; jnz 0x*; mov *, [r*]; test *, *")
        .Or()
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .Find("mov rsi, r8")
        .Find("cmp byte ptr [*+0x*], 0x3")
        .Find("jnz 0x*; mov *, [rsi]; test *, *")
        .Or()
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .Find("cmp byte ptr [*+0x*], 0x3")
        .Find("jnz 0x*; mov *, [r8]; test *, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .Find("cmp byte ptr [*+0x*], 0x3; jnz 0x*; mov r*, [r1?]; test *, *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .Find("cmp byte ptr [*+0x*], 0x3; mov *, *; jnz 0x*; mov r*, [r1?]; test *, *")
        .Or()
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .Find("mov rbx, r8")
        .Find("cmp byte ptr [*+0x*], 0x3")
        .Find("jnz 0x*; mov r*, [rbx]; test r*, r*")
        .Or()
        .String(TEXT("STAT_Fort_BuildingSMActorReplaceBuildingActor"))
        .Start()
        .Find("mov r14, r8")
        .Find("cmp byte ptr [*+0x*], 0x3")
        .Find("jnz 0x*; mov r*, [r14]; test r*, r*")
        .Get();

    if (NativeReplaceBuildingActor && bClassByAddress)
        return ((ABuildingSMActor* (*)(ABuildingSMActor*, EBuildingReplacementType, UClass* const*, int32, int32, bool, AFortPlayerController*))NativeReplaceBuildingActor)(this, ReplacementType, &NewBuildingClass, BuildingLevel, RotationIterations, bMirrored, PlayerController);

    if (NativeReplaceBuildingActor)
        return NativeReplaceBuildingActor(this, ReplacementType, NewBuildingClass, BuildingLevel, RotationIterations, bMirrored, PlayerController);

    if (bClassByAddress)
        return ReplaceBuildingActor.As<ABuildingSMActor* (*)(ABuildingSMActor*, EBuildingReplacementType, UClass* const*, int32, int32, bool, AFortPlayerController*)>()(this, ReplacementType, &NewBuildingClass, BuildingLevel, RotationIterations, bMirrored, PlayerController);

    return ReplaceBuildingActor(this, ReplacementType, NewBuildingClass, BuildingLevel, RotationIterations, bMirrored, PlayerController);
}

bool ABuildingSMActor::CanBePlayerEdited(AFortPlayerController* PlayerController)
{
    static auto CanBePlayerEdited = Anchor::VirtualFunction<bool (*)(ABuildingSMActor*, AFortPlayerController*)>(TEXT("ABuildingSMActor::CanBePlayerEdited"))
        .String(TEXT("EditHPBlocked"))
        .Start()
        .Find("call [rax+0x???]", 5)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .String(TEXT("EditHPBlocked"))
        .Start()
        .Find("call [rax+0x???]")
        .Get();

    return CanBePlayerEdited(this, PlayerController);
}

AFortPlayerStateZone* ABuildingSMActor::GetEditingPlayer() const
{
    static auto bNativeEditingPlayer = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Get();

    if (bNativeEditingPlayer)
    {
        static auto EditingPlayer = GetClass()->FindPropertyByName(FName(TEXT("EditingPlayer")));

        return *EditingPlayer->ContainerPtrToValuePtr<AFortPlayerStateZone*>(this);
    }

    static auto GetEditingPlayer = Anchor::VirtualFunction<AFortPlayerStateZone* (*)(const ABuildingSMActor*)>(TEXT("ABuildingSMActor::GetEditingPlayer"))
        .String(TEXT("EditHPBlocked"))
        .Start()
        .Find("call [rax+0x???]", 2)
        .Get();

    return GetEditingPlayer(this);
}

void ABuildingSMActor::SetEditingPlayer(AFortPlayerStateZone* NewEditingPlayer)
{
    static auto NativeSetEditingPlayer = Anchor::Function<void (*)(ABuildingSMActor*, AFortPlayerStateZone*)>(TEXT("ABuildingSMActor::SetEditingPlayer"))
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:PreForceMove"))
        .Find("xor edx, edx; call 0x*")
        .Call()
        .FieldHas("cmp qword ptr [*+%x], 0x0", GetClass()->FindPropertyByName(FName(TEXT("EditingPlayer"))))
        .Optional()
        .Get();

    if (NativeSetEditingPlayer)
    {
        NativeSetEditingPlayer(this, NewEditingPlayer);
        return;
    }

    static auto SetEditingPlayer = Anchor::VirtualFunction<void (*)(ABuildingSMActor*, AFortPlayerStateZone*)>(TEXT("ABuildingSMActor::GetEditingPlayer"))
        .String(TEXT("EditHPBlocked"))
        .Start()
        .Find("call [rax+0x???]", 2)
        .Get(sizeof(void*));

    SetEditingPlayer(this, NewEditingPlayer);
}

bool ABuildingSMActor::IsBeingEdited() const
{
    return GetEditingPlayer() != nullptr;
}

bool ABuildingSMActor::NeedsRepair() const
{
    static auto NativeNeedsRepair = Anchor::Function<bool (*)(const ABuildingSMActor*)>(TEXT("ABuildingSMActor::NeedsRepair"))
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Find("call 0x*; test al, al")
        .Call()
        .Optional()
        .Get();

    if (NativeNeedsRepair)
        return NativeNeedsRepair(this);

    static auto NeedsRepair = Anchor::VirtualFunction<bool (*)(const ABuildingSMActor*)>(TEXT("ABuildingSMActor::NeedsRepair"))
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("call [*+0x*]")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov rcx, [r*]; mov r*b, al")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov rcx, [r*]; lea rdx, [*]; mov *, al")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov rcx, [r*]; movzx r*d, al")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov rcx, [r*]; mov r*, [rcx+0x*]; mov r*b, al")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov r*b, al; mov rcx, [r*]; mov r*, [rcx+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__BuildingSMActor"))
        .Find("call [rax+0x*]; test al, al")
        .Get();

    return NeedsRepair(this);
}

void ABuildingSMActor::RepairBuilding(AFortPlayerController* RepairingController, int32 ResourcesSpent)
{
    static auto NativeRepairBuilding = Anchor::Function<void (*)(ABuildingSMActor*, AFortPlayerController*, int32)>(TEXT("ABuildingSMActor::RepairBuilding"))
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Optional()
        .Get();

    if (NativeRepairBuilding)
    {
        NativeRepairBuilding(this, RepairingController, ResourcesSpent);
        return;
    }

    static auto RepairBuilding = Anchor::VirtualFunction<void (*)(ABuildingSMActor*, AFortPlayerController*, int32)>(TEXT("ABuildingSMActor::RepairBuilding"))
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Find("setnz *; add r*, r*")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Find("call [*+0x*]")
        .Get();

    RepairBuilding(this, RepairingController, ResourcesSpent);
}

UObject* ABuildingSMActor::GetEditModePatternData() const
{
    static auto EditModePatternData = GetClass()->FindPropertyByName(FName(TEXT("EditModePatternData")));

    if (EditModePatternData)
        return *EditModePatternData->ContainerPtrToValuePtr<UObject*>(this);

    static auto ClassDataStruct = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingSMActorClassData"));
    static auto ClassEditModePatternData = ClassDataStruct ? ClassDataStruct->FindPropertyByName(FName(TEXT("EditModePatternData"))) : nullptr;

    auto ClassData = ClassEditModePatternData ? GetBuildingSMActorClassData() : nullptr;

    return ClassData ? *ClassEditModePatternData->ContainerPtrToValuePtr<UObject*>(ClassData) : nullptr;
}

void ABuildingSMActor::AttemptSpawnResources(AFortPawn* InstigatorPawn, float Damage, bool bJustHitWeakspot)
{
    if (!InstigatorPawn || !HasAuthority())
        return;

    auto PlayerController = Cast<AFortPlayerController>(InstigatorPawn->GetController());

    if (!PlayerController)
        return;

    const EFortResourceType ResourceType = GetResourceType();
    auto ResourceItemDefinition = UFortGameData::Get()->GetResourceItemDefinition(ResourceType);
    int32 ResourceCount = 0;
    float ResourcesPerDamage = 0.0f;

    if (ResourceItemDefinition)
    {
        auto& MaxResourcesToSpawn = GetMaxResourcesToSpawn();

        if (MaxResourcesToSpawn < 0)
            MaxResourcesToSpawn = (int32)DetermineMaxResourcesToSpawn(true);

        FGameplayTagContainer ResourceTags;
        ResourceItemDefinition->GetOwnedGameplayTags(ResourceTags);

        ResourcesPerDamage = (float)MaxResourcesToSpawn / GetMaxHealth();

        float ResourcesEarned = ResourcesPerDamage * Damage;
        auto PlayerState = (AFortPlayerState*)PlayerController->GetPlayerState();

        if (auto AbilitySystemComponent = PlayerState ? PlayerState->GetAbilitySystemComponent() : nullptr)
        {
            static auto ResourceHarvesting = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerAttrSet")))->FindPropertyByName(FName(TEXT("ResourceHarvesting")));

            bool bSuccess = false;
            const float HarvestedResources = UAbilitySystemBlueprintLibrary::EvaluateAttributeValueWithTagsAndBase((UAbilitySystemComponent*)AbilitySystemComponent, FGameplayAttribute(ResourceHarvesting), FGameplayTagContainer(), ResourceTags, ResourcesEarned, bSuccess);

            if (bSuccess)
                ResourcesEarned = HarvestedResources;
        }

        auto& UndistributedResources = GetUndistributedResources();

        ResourcesEarned += UndistributedResources;
        ResourceCount = (int32)ResourcesEarned;
        UndistributedResources = ResourcesEarned - (float)ResourceCount;
    }

    bool bDestroyed = false;

    if (!HasHealthLeft())
    {
        bDestroyed = true;
        ResourceCount = FMath::Max(ResourceCount, (ResourceItemDefinition && ResourcesPerDamage != 0.0f) ? 1 : 0);

        const FName DestructionLootTierKey = GetDestructionLootTierKey();

        if (DestructionLootTierKey != NAME_None)
        {
            TArray<FFortItemEntry> LootToDrop;
            UFortLootPackage::PickLootDrops(LootToDrop, -1, DestructionLootTierKey, GetStaticGameplayTags(), true, false);

            for (int32 Index = 0; Index < LootToDrop.Num(); ++Index)
            {
                auto& LootDrop = LootToDrop[Index];

                if (Cast<UFortWorldItemDefinition>(LootDrop.GetItemDefinition()))
                {
                    const FVector SpawnLocation = GetRootComponent()->GetBounds().Origin + FMath::VRand() * 200.0f;

                    FFortItemEntry ItemEntry(LootDrop.GetItemDefinition(), LootDrop.GetCount(), 0);
                    ItemEntry.GiveFullAmmo(this);
                    ItemEntry.SetStateValue(EFortItemEntryState::DoNotShowSpawnParticles, 1);

                    if (auto Pickup = AFortPickup::CreateFromData(GetWorld(), ItemEntry, SpawnLocation, FRotator{ 0.0f, 0.0f, 0.0f }, nullptr, nullptr, nullptr, EFortPickupSourceTypeFlag::Destruction))
                    {
                        const FVector StartDirection = FMath::VRandCone(FVector(0.0f, 0.0f, 1.0f), 0.2617994f);
                        const float FlyTime = (float)(Pickup->GetFlyTime() + Index * 0.3);

                        Pickup->SetPickupTarget(InstigatorPawn, FlyTime, StartDirection, true);
                    }
                }
                else
                {
                    UE_LOG(LogFortBuilding, Error, TEXT("Loot tier %s dropped entry with no item data!"), *DestructionLootTierKey.ToString());
                }
            }
        }
    }

    if (ResourceCount > 0)
    {
        if (auto WorldInventory = PlayerController->GetWorldInventory())
        {
            auto& Inventory = WorldInventory->GetInventory();
            const int32 MaxStackSize = ResourceItemDefinition->GetMaxStackSize(InstigatorPawn->GetAbilitySystemComponent());
            FFortItemEntry* ResourceItemEntry = nullptr;

            for (auto& ItemEntry : Inventory.GetReplicatedEntries())
            {
                if (ItemEntry.GetItemDefinition() == ResourceItemDefinition)
                {
                    ResourceItemEntry = &ItemEntry;
                    break;
                }
            }

            if (ResourceItemEntry)
            {
                const int32 NumberToStack = FMath::Min(ResourceCount, MaxStackSize - ResourceItemEntry->GetCount());

                if (NumberToStack > 0)
                {
                    ResourceItemEntry->SetCount(ResourceItemEntry->GetCount() + NumberToStack);
                    Inventory.MarkItemDirty(*ResourceItemEntry);
                }
            }
            else
            {
                auto ItemEntry = new(Inventory.GetReplicatedEntries()) FFortItemEntry(ResourceItemDefinition, FMath::Min(ResourceCount, MaxStackSize), 0);

                ItemEntry->GetParentInventory() = WorldInventory;
                ItemEntry->GetIsReplicatedCopy() = true;

                if (ItemEntry->GetParentInventory().IsValid())
                    ItemEntry->GetParentInventory().Get()->SetItemRequiresUpdate(*ItemEntry);

                ItemEntry->GetIsDirty() = true;
            }

            WorldInventory->HandleInventoryLocalUpdate();
        }

        PlayerController->ClientReportDamagedResourceBuilding(this, ResourceType, ResourceCount, bDestroyed, bJustHitWeakspot);
    }
}

void ABuildingSMActor::AttemptSpawnResources(const FBuildingSMActorAttemptSpawnResourcesParams& Params)
{
    static auto Struct = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingSMActorAttemptSpawnResourcesParams"));
    static auto AttemptSpawnResourcesParams = Struct ? Struct : (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingAttemptSpawnResourcesParams"));
    static auto InstigatorPawn = AttemptSpawnResourcesParams->FindPropertyByName(FName(TEXT("InstigatorPawn")));
    static auto bWeakInstigatorPawn = InstigatorPawn->IsWeakObjectProperty();

    AttemptSpawnResources(bWeakInstigatorPawn ? (AFortPawn*)InstigatorPawn->ContainerPtrToValuePtr<FWeakObjectPtr>(&Params)->Get() : Params.InstigatorPawn, Params.ActualDamageDealt, Params.bJustHitWeakspot);
}

void ABuildingSMActor::OnDamageServer(float Damage, const FGameplayTagContainer& DamageTags, const FVector& Momentum, const FGameplayEffectContextHandle& EffectContext, AController* InstigatedBy, AActor* DamageCauser)
{
    DETOUR(ABuildingSMActor, OnDamageServer, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:RepairBuilding"))
        .String("OwnedBuildingDamaged")
        .Start()
        .Optional()
        .Inline());

    static auto BoneName = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.HitResult")))->FindPropertyByName(FName(TEXT("BoneName")));

    const auto Previous = PendingResourceSpawn;
    const auto HitResult = EffectContext.GetHitResult();
    const float Health = GetHealth();

    PendingResourceSpawn = { this, FMath::Max(Health < 0.0f ? Damage + Health : Damage, 0.0f), HitResult && BoneName->GetPropertyValue_InContainer<FName>(HitResult) == FName(TEXT("WeakSpot")) };

    Original(Damage, DamageTags, Momentum, EffectContext, InstigatedBy, DamageCauser);

    PendingResourceSpawn = Previous;
}

void FBuildingSMActorAttemptSpawnResourcesParams::CopyTags(const FGameplayTagContainer& DamageTags)
{
    DETOUR(FBuildingSMActorAttemptSpawnResourcesParams, CopyTags, Anchor::Hook()
        .If(DETOUR_ORIGINAL(ABuildingSMActor, OnDamageServer) != nullptr)
        .String("OwnedBuildingDamaged")
        .Find("call 0x*; mov [rsp+0x*], r*; xorps xmm*, xmm*; maxss xmm*, xmm*")
        .AtCall());

    Original(DamageTags);

    auto Params = (FBuildingSMActorAttemptSpawnResourcesParams*)((uint8*)this - offsetof(FBuildingSMActorAttemptSpawnResourcesParams, Tags));

    if (PendingResourceSpawn.Building)
        PendingResourceSpawn.Building->AttemptSpawnResources((AFortPawn*)((FWeakObjectPtr*)&Params->InstigatorPawn)->Get(), PendingResourceSpawn.ActualDamageDealt, PendingResourceSpawn.bJustHitWeakspot);
}

float ABuildingSMActor::DetermineMaxResourcesToSpawn(bool bRandomize)
{
    static auto DetermineMaxResourcesToSpawn = Anchor::VirtualFunction<float (*)(ABuildingSMActor*, bool)>(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .String(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .Last("mov rcx, [0x*]")
        .Target()
        .Reference("lea rdx, *")
        .Start()
        .Log(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__BuildingSMActor"))
        .Or()
        .String(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Reference("lea rdx, *")
        .Start()
        .Log(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__BuildingSMActor"))
        .Or()
        .String(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Reference("lea r1?, *")
        .Start()
        .Caller()
        .Log(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__BuildingSMActor"))
        .Or()
        .String(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .Last("lea rcx, [0x*]")
        .Target()
        .Reference("lea rdx, *")
        .Start()
        .Log(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__BuildingSMActor"))
        .Or()
        .String(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Reference("lea rdx, *")
        .Start()
        .Caller()
        .Log(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__BuildingSMActor"))
        .Or()
        .String(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .Last("lea rcx, [0x*]")
        .Target()
        .Reference("lea rdx, *")
        .Start()
        .Caller()
        .Log(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__BuildingSMActor"))
        .Optional()
        .Get();

    if (DetermineMaxResourcesToSpawn)
        return DetermineMaxResourcesToSpawn(this, bRandomize);

    static auto WorldSettingsClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWorldSettings"));
    static auto ResourceRateOverride = WorldSettingsClass->FindPropertyByName(FName(TEXT("ResourceRateOverride")));
    static auto MutatorClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaMutator_ResourceRateOverride"));
    static auto ResourceRateOverrideIndex = MutatorClass->FindPropertyByName(FName(TEXT("ResourceRateOverrideIndex")));
    static auto ResourceRateOverrides = MutatorClass->FindPropertyByName(FName(TEXT("ResourceRateOverrides")));

    const FString ContextString(TEXT("ABuildingSMActor::DetermineMaxResourcesToSpawn"));
    const auto ResourceAmount = GetBuildingResourceAmountOverride();
    auto WorldSettings = GetWorld()->GetWorldSettings();
    auto RateOverride = WorldSettings && WorldSettings->IsA(WorldSettingsClass) ? *ResourceRateOverride->ContainerPtrToValuePtr<UCurveTable*>(WorldSettings) : nullptr;
    auto GameState = Cast<AFortGameStateAthena>(GetWorld()->GetGameState());
    auto Mutator = GameState ? GameState->GetMutatorByClass_Implementation(this, MutatorClass) : nullptr;
    FRealCurve* Curve = nullptr;

    if (Mutator && ResourceAmount.RowName != NAME_None)
    {
        auto& MutatorRates = *ResourceRateOverrides->ContainerPtrToValuePtr<TArray<UCurveTable*>>(Mutator);
        const int32 RateIndex = *ResourceRateOverrideIndex->ContainerPtrToValuePtr<int32>(Mutator);

        if (MutatorRates.IsValidIndex(RateIndex) && MutatorRates[RateIndex])
            Curve = MutatorRates[RateIndex]->FindCurve(ResourceAmount.RowName, ContextString);
    }

    if (!Curve && RateOverride && ResourceAmount.RowName != NAME_None)
        Curve = RateOverride->FindCurve(ResourceAmount.RowName, ContextString);

    if (!Curve && ResourceAmount.CurveTable && ResourceAmount.RowName != NAME_None)
        Curve = ResourceAmount.CurveTable->FindCurve(ResourceAmount.RowName, ContextString);

    if (Curve)
    {
        const float Amount = Curve->Eval(0.0f);

        if (!bRandomize)
            return Amount;

        const float Variance = Curve->Eval(1.0f) * Amount;

        return (float)FMath::RandRange(FMath::Max((int32)(Amount - Variance), 0), FMath::Max((int32)(Amount + Variance), 0));
    }

    static auto bIsPlayerBuildable = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsPlayerBuildable")));

    const float Level = (float)GetCurrentBuildingLevel();
    const float Cost = UFortGameData::Get()->GetBuildingCost(GetResourceType(), Level);
    const float DeconCostMult = UFortGameData::Get()->GetBuildingDeconCostMult(GetResourceType(), Level, bIsPlayerBuildable->GetPropertyValue_InContainer(this));

    return FMath::Clamp((float)FMath::CeilToInt(Cost * FMath::Clamp(DeconCostMult, 0.0f, 1.0f)), 0.0f, Cost);
}

void* ABuildingSMActor::GetBuildingSMActorClassData() const
{
    static auto GetSparseClassData = Anchor::Function<void* (*)(const UClass*, int32)>(TEXT("UClass::GetSparseClassData"))
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:GetDestructionLootTierGroup"))
        .Find("mov dl, 0x1; call 0x*")
        .Call()
        .Optional()
        .Get();

    if (GetSparseClassData)
        return GetSparseClassData(GetClass(), 1);

    static auto GetBuildingSMActorClassData = Anchor::Function<void* (*)(const ABuildingSMActor*)>(TEXT("ABuildingSMActor::GetBuildingSMActorClassData"))
        .Native(TEXT("/Script/FortniteGame.BuildingSMActor:GetDestructionLootTierGroup"))
        .Find("call 0x*; test rax, rax")
        .Call()
        .Get();

    return GetBuildingSMActorClassData(this);
}

FCurveTableRowHandle ABuildingSMActor::GetBuildingResourceAmountOverride() const
{
    static auto BuildingResourceAmountOverride = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingSMActorClassData")))->FindPropertyByName(FName(TEXT("BuildingResourceAmountOverride")));

    auto ClassData = GetBuildingSMActorClassData();

    return ClassData ? *BuildingResourceAmountOverride->ContainerPtrToValuePtr<FCurveTableRowHandle>(ClassData) : FCurveTableRowHandle{ nullptr, NAME_None };
}

EFortResourceType ABuildingSMActor::GetResourceType() const
{
    static auto ResourceType = GetClass()->FindPropertyByName(FName(TEXT("ResourceType")));

    return *ResourceType->ContainerPtrToValuePtr<EFortResourceType>(this);
}

int32& ABuildingSMActor::GetMaxResourcesToSpawn()
{
    static auto Property = GetClass()->FindPropertyByName(FName(TEXT("MaxResourcesToSpawn")));
    static auto MaxResourcesToSpawn = Property ? Property : GetClass()->FindPropertyByName(FName(TEXT("CachedMaxResourcesToSpawn")));

    return *MaxResourcesToSpawn->ContainerPtrToValuePtr<int32>(this);
}

float& ABuildingSMActor::GetUndistributedResources()
{
    return *(float*)(&GetMaxResourcesToSpawn() + 1);
}

FName ABuildingSMActor::GetDestructionLootTierKey() const
{
    static auto DestructionLootTierKey = GetClass()->FindPropertyByName(FName(TEXT("DestructionLootTierKey")));

    return DestructionLootTierKey->GetPropertyValue_InContainer<FName>(this);
}
