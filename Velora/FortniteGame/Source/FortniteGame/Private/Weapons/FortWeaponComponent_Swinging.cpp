#include "pch.h"
#include "Weapons/FortWeaponComponent_Swinging.h"
#include "Pawns/FortPawn.h"
#include "Player/FortPlayerController.h"
#include "GameplayEffectTypes.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Pawn.h"
#include "Math/Rotator.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortWeaponComponent_Swinging::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWeaponComponent_Swinging"));

    return Class;
}

void UFortWeaponComponent_Swinging::ServerSetTargetingResults_Implementation(const FHitResult& HitResult, bool bHitSomething)
{
    DETOUR(UFortWeaponComponent_Swinging, ServerSetTargetingResults_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponComponent_Swinging:ServerSetTargetingResults"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UFortWeaponComponent_Swinging::ServerSetTargetingResults_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponComponent_Swinging"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto TargetingHitResult = StaticClass()->FindPropertyByName(FName(TEXT("TargetingHitResult")));
    static auto bFoundTarget = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bFoundTarget")));
    static auto ImpactPoint = FHitResult::StaticStruct()->FindPropertyByName(FName(TEXT("ImpactPoint")));

    const FHitResult NoHitResult;
    const bool bValidTarget = IsValidTargetPosition(ImpactPoint->GetPropertyValue_InContainer<FVector>(&HitResult));

    memcpy(TargetingHitResult->ContainerPtrToValuePtr<void>(this), bValidTarget ? &HitResult : &NoHitResult, FHitResult::GetTypeSize());
    bFoundTarget->SetPropertyValue_InContainer(this, bValidTarget && bHitSomething);
}

bool UFortWeaponComponent_Swinging::IsValidTargetPosition(const FVector& TargetPosition) const
{
    static auto DotForValidTargetPosition = StaticClass()->FindPropertyByName(FName(TEXT("DotForValidTargetPosition")));

    auto Pawn = GetOwner() ? Cast<AFortPawn>(GetOwner()->GetInstigator()) : nullptr;
    auto PlayerController = Pawn ? Cast<AFortPlayerController>(Pawn->GetController()) : nullptr;

    if (!PlayerController)
        return false;

    FVector ViewLocation;
    FRotator ViewRotation;
    PlayerController->GetPlayerViewPoint(ViewLocation, ViewRotation);

    return ((TargetPosition - ViewLocation).GetSafeNormal() | ViewRotation.Vector()) >= DotForValidTargetPosition->ContainerPtrToValuePtr<FScalableFloat>(this)->GetValueAtLevel(0.0f);
}
