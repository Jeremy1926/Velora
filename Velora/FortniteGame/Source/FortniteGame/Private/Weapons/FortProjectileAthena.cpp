#include "pch.h"
#include "Weapons/FortProjectileAthena.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectTypes.h"
#include "GameplayTagContainer.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Pawn.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

void AFortGameplayEffectDeliveryActor::DoExplosion()
{
    static auto DoExplosion = Anchor::VirtualFunction<void (*)(AFortGameplayEffectDeliveryActor*)>(TEXT("AFortGameplayEffectDeliveryActor::DoExplosion"))
        .Exec(TEXT("/Script/FortniteGame.FortGameplayEffectDeliveryActor:DoExplosion"))
        .Find("jmp [*+0x*]")
        .Get();

    DoExplosion(this);
}

void AFortGameplayEffectDeliveryActor::DoExplosionAsync()
{
    static auto DoExplosionAsync = Anchor::VirtualFunction<void (*)(AFortGameplayEffectDeliveryActor*)>(TEXT("AFortGameplayEffectDeliveryActor::DoExplosionAsync"))
        .Exec(TEXT("/Script/FortniteGame.FortGameplayEffectDeliveryActor:DoExplosionAsync"))
        .Find("jmp [*+0x*]")
        .Get();

    DoExplosionAsync(this);
}

void AFortProjectileBase::InternalOnTouched(bool bOverlap, AActor* OtherActor, UPrimitiveComponent* OtherComp, const FHitResult& Hit)
{
    static auto InternalOnTouched = Anchor::VirtualFunction<void (*)(AFortProjectileBase*, bool, AActor*, UPrimitiveComponent*, const FHitResult&)>(TEXT("AFortProjectileBase::InternalOnTouched"))
        .Exec(TEXT("/Script/FortniteGame.FortGameplayEffectDeliveryActor:OnComponentTouch"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortGameplayEffectDeliveryActor"))
        .Find("call [*+0x*]", 2)
        .Get(TEXT("/Script/FortniteGame.Default__FortProjectileBase"));

    if (InternalOnTouched)
        InternalOnTouched(this, bOverlap, OtherActor, OtherComp, Hit);
}

UClass* AFortProjectileAthena::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortProjectileAthena"));

    return Class;
}

void AFortProjectileAthena::ServerNotifyPawnHit_Implementation(const FHitResult& Hit)
{
    DETOUR(AFortProjectileAthena, ServerNotifyPawnHit_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortProjectileAthena:ServerNotifyPawnHit"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortProjectileAthena::ServerNotifyPawnHit_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortProjectileAthena"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto PawnHitResult = StaticClass()->FindPropertyByName(FName(TEXT("PawnHitResult")));
    static auto PawnHitResults = StaticClass()->FindPropertyByName(FName(TEXT("PawnHitResults")));
    static auto EffectContainerSpecToApplyOnTouch = StaticClass()->FindPropertyByName(FName(TEXT("EffectContainerSpecToApplyOnTouch")));
    static auto ImpactCues = ((UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGameplayEffectContainerSpec")))->FindPropertyByName(FName(TEXT("ImpactCues")));
    static auto bExplodeOnPawnHit = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bExplodeOnPawnHit")));
    static auto bIsOverlapPiercingHit = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsOverlapPiercingHit")));
    static auto bUseAsyncExplosions = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bUseAsyncExplosions")));
    static auto bUseAsyncExplosionsOnlyOnce = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bUseAsyncExplosionsOnlyOnce")));

    static auto bMovedByGame = Anchor::Optional<bool*>(TEXT("AFortProjectileAthena::bMovedByGame"))
        .Exec(TEXT("/Script/FortniteGame.FortAttachableProjectileComponent:EjectFromAttachedToActor"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov byte ptr [0x*], 0x1")
        .Target()
        .Get();

    static auto PawnHitTimerHandle = Anchor::Offset(TEXT("AFortProjectileAthena::PawnHitTimerHandle"))
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortProjectileAthena"), "push rsi; push rdi; sub rsp, 0x28; mov esi, edx; mov rdi, rcx; cmp byte ptr [0x*], 0x0; jz 0x*", "push r14; push rsi; push rdi; push rbx; sub rsp, 0x28; mov esi, edx; mov rdi, rcx; cmp byte ptr [0x*], 0x0; jz 0x*")
        .Find("lea r*, [rdi+0x*]")
        .Disp();

    FHitResult HitResult;
    memcpy(&HitResult, &Hit, FHitResult::GetTypeSize());

    const bool bBlockingHit = HitResult.GetBlockingHit();
    auto HitActor = HitResult.GetActor().Get();
    auto FirstFlag = bIsOverlapPiercingHit ? bIsOverlapPiercingHit : bExplodeOnPawnHit;
    auto& Flags = *(FirstFlag->ContainerPtrToValuePtr<uint8>(this) + FirstFlag->GetByteOffset());

    if (bBlockingHit && HitActor)
    {
        const bool bWasMovedByGame = bMovedByGame && *bMovedByGame;

        if (bMovedByGame)
            *bMovedByGame = true;

        Flags |= FirstFlag->GetFieldMask() >> 1;
        SetActorLocation(HitResult.GetLocation(), false, nullptr, ETeleportType::TeleportPhysics);
        Flags &= ~(FirstFlag->GetFieldMask() >> 1);

        if (bMovedByGame)
            *bMovedByGame = bWasMovedByGame;
    }

    if (PawnHitResults)
    {
        auto& HitResults = *PawnHitResults->ContainerPtrToValuePtr<TArray<FHitResult>>(this);
        const int32 HitIndex = HitResults.AddUninitialized();

        memcpy(&HitResults[HitIndex], &HitResult, FHitResult::GetTypeSize());
    }
    else
    {
        memcpy(PawnHitResult->ContainerPtrToValuePtr<void>(this), &HitResult, FHitResult::GetTypeSize());
    }

    if (PawnHitTimerHandle)
        UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(this, *(FTimerHandle*)((uint8_t*)this + PawnHitTimerHandle));

    auto AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetInstigator());

    if (!AbilitySystemComponent)
        AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner());

    if (AbilitySystemComponent)
    {
        for (const FGameplayTag& ImpactCue : ImpactCues->ContainerPtrToValuePtr<FGameplayTagContainer>(EffectContainerSpecToApplyOnTouch->ContainerPtrToValuePtr<void>(this))->GetGameplayTagArray())
        {
            auto Context = AbilitySystemComponent->MakeEffectContext();
            Context.AddHitResult(HitResult);
            Context.AddInstigator(GetInstigator(), this);
            Context.AddSourceObject(GetOwner());

            AbilitySystemComponent->ExecuteGameplayCue(ImpactCue, std::move(Context));
        }
    }

    InternalOnTouched(!bBlockingHit, HitActor, HitResult.GetComponent().Get(), HitResult);

    if (!bBlockingHit || !bExplodeOnPawnHit->GetPropertyValue_InContainer(this))
        return;

    if (!bUseAsyncExplosions->GetPropertyValue_InContainer(this))
    {
        DoExplosion();
        return;
    }

    const uint8 AsyncExplosionMask = bUseAsyncExplosionsOnlyOnce->GetFieldMask() | (bUseAsyncExplosionsOnlyOnce->GetFieldMask() << 1);

    if ((Flags & AsyncExplosionMask) == AsyncExplosionMask)
        return;

    DoExplosionAsync();
    Flags |= bUseAsyncExplosionsOnlyOnce->GetFieldMask() << 1;
}
