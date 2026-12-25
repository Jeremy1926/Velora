#include "pch.h"
#include "Weapons/FortWeaponRanged.h"
#include "Abilities/FortGameplayAbility_RangedWeapon.h"
#include "Items/FortWeaponItemDefinition.h"
#include "Pawns/FortPawn.h"
#include "AbilitySystemComponent.h"
#include "Engine/EngineTypes.h"
#include "HAL/IConsoleManager.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* AFortWeaponRanged::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWeaponRanged"));

    return Class;
}

void AFortWeaponRanged::ServerNotifyPawnHit_Implementation(const FHitResult& Hit)
{
    DETOUR(AFortWeaponRanged, ServerNotifyPawnHit_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:ServerNotifyPawnHit"))
        .Optional()
        .Find("add [*+0x20], *")
        .Find("mov r9, [rax+0x*]")
        .LogSlot(TEXT("AFortWeaponRanged::ServerNotifyPawnHit_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRanged"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:ServerNotifyPawnHit"))
        .Find("add [*+0x20], *")
        .Find("mov r10, [rax+0x*]")
        .LogSlot(TEXT("AFortWeaponRanged::ServerNotifyPawnHit_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRanged"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:ServerNotifyPawnHit"))
        .Find("add [*+0x20], *")
        .Find("mov r11, [rax+0x*]")
        .LogSlot(TEXT("AFortWeaponRanged::ServerNotifyPawnHit_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRanged"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:ServerNotifyPawnHit"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortWeaponRanged::ServerNotifyPawnHit_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRanged"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto TargetDataStruct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.GameplayAbilityTargetDataHandle"));

    auto Pawn = Cast<AFortPawn>(GetInstigator());
    auto AbilitySystemComponent = Pawn ? Pawn->GetAbilitySystemComponent() : nullptr;
    auto Ability = Cast<UFortGameplayAbility_RangedWeapon>(GetActiveAbility());

    if (!Ability && AbilitySystemComponent)
    {
        auto Spec = AbilitySystemComponent->FindAbilitySpecFromHandle(GetPrimaryAbilitySpecHandle());

        Ability = Spec ? Cast<UFortGameplayAbility_RangedWeapon>(Spec->GetPrimaryInstance()) : nullptr;
    }

    if (!Ability || !HasAuthority())
        return;

    TArray<uint8> TargetData;
    TargetData.AddUninitialized(TargetDataStruct->GetPropertiesSize());

    FMemory::Memzero(TargetData.GetData(), TargetData.Num());

    Ability->MakeTargetDataHandleFromHitResults(*(FGameplayAbilityTargetDataHandle*)TargetData.GetData(), Hit);
    Ability->ApplyGameplayEffectContainer(*(FGameplayAbilityTargetDataHandle*)TargetData.GetData(), Ability->GetEffectContainerApplicationTag(), (int32)Ability->GetCurrentAbilitySourceLevel());
}

bool AFortWeaponRanged::HasLightweightProjectile() const
{
    auto RangedItemDefinition = Cast<UFortWeaponRangedItemDefinition>(GetWeaponData());

    return RangedItemDefinition && RangedItemDefinition->HasLightweightProjectile();
}

void AFortWeaponRanged::ServerLWProjectile_EndActiveAbility_Implementation(float FiringTimestamp)
{
    DETOUR(AFortWeaponRanged, ServerLWProjectile_EndActiveAbility_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:ServerLWProjectile_EndActiveAbility"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortWeaponRanged::ServerLWProjectile_EndActiveAbility_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRanged"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    MulticastLWProjectile_EndActiveAbility(FiringTimestamp);
}

void AFortWeaponRanged::MulticastLWProjectile_EndActiveAbility(float FiringTimestamp)
{
    static auto MulticastLWProjectile_EndActiveAbility = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWeaponRanged:MulticastLWProjectile_EndActiveAbility"));

    CallRemoteFunction(MulticastLWProjectile_EndActiveAbility, &FiringTimestamp, nullptr, nullptr);
    MulticastLWProjectile_EndActiveAbility_Implementation(FiringTimestamp);
}

void AFortWeaponRanged::MulticastLWProjectile_EndActiveAbility_Implementation(float FiringTimestamp)
{
    static auto MulticastLWProjectile_EndActiveAbility_Implementation = Anchor::VirtualFunction<void (*)(AFortWeaponRanged*, float)>(TEXT("AFortWeaponRanged::MulticastLWProjectile_EndActiveAbility_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:MulticastLWProjectile_EndActiveAbility"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .Get();

    MulticastLWProjectile_EndActiveAbility_Implementation(this, FiringTimestamp);
}

void AFortWeaponRanged::ServerLWProjectile_SetDamageStartAndDirection_Implementation(const TGameValue<FVector>& InDamageStart, const TGameValue<FVector>& InDamageDirection)
{
    DETOUR(AFortWeaponRanged, ServerLWProjectile_SetDamageStartAndDirection_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:ServerLWProjectile_SetDamageStartAndDirection"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortWeaponRanged::ServerLWProjectile_SetDamageStartAndDirection_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRanged"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto LWProjectile_DamageStart = StaticClass()->FindPropertyByName(FName(TEXT("LWProjectile_DamageStart")));
    static auto LWProjectile_DamageDirection = StaticClass()->FindPropertyByName(FName(TEXT("LWProjectile_DamageDirection")));
    static auto UseLoopingRequestsForLightweightProjectiles = IConsoleManager::Get().FindConsoleVariable(TEXT("Weapon.UseLoopingRequestsForLightweightProjectiles"));

    if (!UseLoopingRequestsForLightweightProjectiles || !UseLoopingRequestsForLightweightProjectiles->GetInt() || !HasLightweightProjectile())
        return;

    LWProjectile_DamageStart->SetPropertyValue_InContainer(this, InDamageStart.Get());
    LWProjectile_DamageDirection->SetPropertyValue_InContainer(this, InDamageDirection.Get());
}

void AFortWeaponRanged::ServerStopProjectileRequest_Implementation()
{
    DETOUR(AFortWeaponRanged, ServerStopProjectileRequest_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:ServerStopProjectileRequest"))
        .Find("jmp [*+0x*]")
        .LogSlot(TEXT("AFortWeaponRanged::ServerStopProjectileRequest_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRanged"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (HasLightweightProjectile() && GetTriggerType() == EFortWeaponTriggerType::Automatic)
        MulticastStopProjectileRequestUnreliable();
}

void AFortWeaponRanged::MulticastStopProjectileRequestUnreliable()
{
    static auto MulticastStopProjectileRequestUnreliable = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWeaponRanged:MulticastStopProjectileRequestUnreliable"));

    CallRemoteFunction(MulticastStopProjectileRequestUnreliable, nullptr, nullptr, nullptr);
    MulticastStopProjectileRequestUnreliable_Implementation();
}

void AFortWeaponRanged::MulticastStopProjectileRequestUnreliable_Implementation()
{
    static auto MulticastStopProjectileRequestUnreliable_Implementation = Anchor::VirtualFunction<void (*)(AFortWeaponRanged*)>(TEXT("AFortWeaponRanged::MulticastStopProjectileRequestUnreliable_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:MulticastStopProjectileRequestUnreliable"))
        .Find("jmp [*+0x*]")
        .Get();

    MulticastStopProjectileRequestUnreliable_Implementation(this);
}

void AFortWeaponRanged::ServerSetMuzzleTraceNearWall_Implementation(bool bIsNearWall)
{
    DETOUR(AFortWeaponRanged, ServerSetMuzzleTraceNearWall_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponRanged:ServerSetMuzzleTraceNearWall"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortWeaponRanged::ServerSetMuzzleTraceNearWall_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponRanged"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bIsMuzzleTraceNearWall = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsMuzzleTraceNearWall")));

    auto Pawn = Cast<AFortPawn>(GetInstigator());

    if (!Pawn)
        return;

    bIsMuzzleTraceNearWall->SetPropertyValue_InContainer(this, bIsNearWall);
    Pawn->ForceNetUpdate();
    ForceNetUpdate();
}
