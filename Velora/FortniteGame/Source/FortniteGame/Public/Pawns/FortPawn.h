#pragma once

#include "GameFramework/Character.h"
#include "Math/Vector.h"
#include "Misc/Guid.h"
#include "Templates/SubclassOf.h"
#include "UObject/ScriptDelegates.h"
#include "Delegates/Delegate.h"

class AController;
class AFortWeapon;
class UAbilitySystemComponent;
class UAnimInstance;
class UAthenaItemWrapDefinition;
class UFortHealthSet;
class UFortMovementSet;
class UFortItemDefinition;
class UFortWeaponItemDefinition;
struct FFrame;
struct FGameplayEventData;
struct FGameplayTag;
struct FGameplayTagContainer;
struct FGuid;
struct FHitResult;
template<class T> class TSoftObjectPtr;

namespace EFortMovementStyle
{
    enum Type
    {
        Running,
        Walking,
        Charging,
        Sprinting,
        PersonalVehicle,
        Flying,
        Tethered,
    };
}

class AFortPawn : public ACharacter
{
public:
    static UClass* StaticClass();

    static TMulticastDelegate<void, AFortPawn*, AFortWeapon*, AFortWeapon*>* GetNotifyWeaponChange();

    static TMulticastDelegate<void, AFortPawn*, float>* GetNotifyPawnNetCullDistanceChanged();

    AFortWeapon* GetCurrentWeapon() const;

    void UnequipCurrentWeapon(bool bSetWeaponAttachment);

    AFortWeapon* EquipWeaponDefinition(const UFortWeaponItemDefinition* WeaponData, const FGuid& ItemEntryGuid, const FGuid& TrackerGuid = FGuid());

    bool EquipBestWeapon();

    UAbilitySystemComponent* GetAbilitySystemComponent() const;

    void StopPerformingNativeAction(const FGameplayTag& ActionTag);

    EFortMovementStyle::Type GetCurrentMovementStyle() const;

    void SetCurrentMovementStyle(EFortMovementStyle::Type NewMovementStyle);

    bool GetIsDBNO() const;

    void SetIsDBNO(bool bInIsDBNO);

    bool GetIsInvulnerable() const;

    void SetIsInvulnerable(bool bInIsInvulnerable);

    bool GetIsInVortex() const;

    bool GetWasDBNOOnDeath() const;

    void SetPlayedDying(bool bInPlayedDying);

    void SetMovingEmote(bool bInMovingEmote);

    void SetMovingEmoteForwardOnly(bool bInMovingEmoteForwardOnly);

    void SetMovingEmoteFollowingOnly(bool bInMovingEmoteFollowingOnly);

    void SetMovingEmoteSkipLandingFX(bool bInMovingEmoteSkipLandingFX);

    void SetEmoteWalkSpeed(float InEmoteWalkSpeed);

    void MovingEmoteStopped();

    void execMovingEmoteStopped(FFrame& Stack, void* const Z_Param__Result);

    FMulticastScriptDelegate& GetOnWeaponUnEquippedDelegate();

    UFortItemDefinition* GetLastReplicatedEmoteExecuted() const;

    void SetLastReplicatedEmoteExecuted(UFortItemDefinition* InLastReplicatedEmoteExecuted);

    void OnRep_LastReplicatedEmoteExecuted(const UFortItemDefinition* PreviousValue = nullptr);

    UFortHealthSet* GetHealthSet() const;

    float GetHealth() const;

    float GetShield() const;

    bool IsDead() const;

    FMulticastScriptDelegate& GetOnPawnHealthChanged();

    void SetHealth(float NewHealth);

    bool DropLootOnDeath();

    UFortMovementSet* GetMovementSet() const;

    void SetCustomTimeDilation(float InCustomTimeDilation);

    void LaunchCharacterJump(const FVector& LaunchVelocity, bool bXYOverride, bool bZOverride, bool bIgnoreFallDamage, bool bPlayFeedbackEvent);

    void SetGravityMultiplier(float NewGravityVal);

    void Suicide();

    TArray<AFortWeapon*>& GetCurrentWeaponList();

    void PossessedBy(AController* NewController);

    void UnPossessed();

    void UpdateCullDistance();

    bool UpdateSharedReplication();

    FGameplayEventData* GetLandedEventData(FGameplayEventData* OutEventData, float FallDistance, const FHitResult& Hit);

    void HandleFallingDamage(float FallDistance, UAbilitySystemComponent* InAbilitySystemComponent, const FGameplayEventData* EventData, float DamageMultiplier);

    void ForceKillWithTags(const FGameplayTagContainer& DeathReasons, AController* KillerController, AActor* KillerActor);

    bool InternalEquipWeapon(AFortWeapon* Weapon);

    void ServerInternalEquipWeapon_Implementation(AFortWeapon* Weapon);

    void MulticastLinkAnimLayer(TSubclassOf<UAnimInstance> AnimLayer);

    void BroadcastLinkAnimLayer_Implementation(TSubclassOf<UAnimInstance> AnimLayer);

    void MulticastUnlinkAnimLayer(TSubclassOf<UAnimInstance> AnimLayer);

    void BroadcastUnlinkAnimLayer_Implementation(TSubclassOf<UAnimInstance> AnimLayer);

    void ServerClearOverriddenItemWrap_Implementation(FGuid ItemGuid);

    void ServerClearOverrideWrapFromItems_Implementation(const TSoftObjectPtr<UAthenaItemWrapDefinition>& ItemWrap);
};
