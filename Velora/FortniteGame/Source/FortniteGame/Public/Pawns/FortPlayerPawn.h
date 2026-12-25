#pragma once

#include "Pawns/FortPawn.h"
#include "Math/Vector.h"
#include "Templates/SubclassOf.h"
#include "UObject/ScriptDelegates.h"
#include "UObject/WeakObjectPtr.h"
#include "Delegates/Delegate.h"

class AActor;
class ABuildingGameplayActor;
class AController;
class AFortAthenaVehicle;
class AFortPickup;
class AFortPlayerController;
class AFortPlayerPawn;
class AFortPlayerPetRepState;
class IFortMovement_ExternalZiplineProvider;
class IFortVehicleInterface;
class UAthenaGliderItemDefinition;
class UFortMontageItemDefinitionBase;
class UAnimMontage;
class UFortWeaponAnimSet;
class UFortWorldItem;
class UFortWorldItemDefinition;
class UGameplayEffect;
class UScriptStruct;
class UStatManager;
struct FActiveGameplayEffectHandle;
struct FFortAthenaLoadout;
struct FFortAthenaVehicleInputStateUnreliable;
struct FFortSwapItemAndVariantData;
struct FFrame;
struct FGameplayTag;
struct FScalableFloat;

enum class ETryExitVehicleBehavior : uint8
{
    DoNotForce,
    ForceOnBlocking,
    ForceAlways,
};

struct FVehicleExitLocationSelectionData
{
    uint8 SelectionBehavior = 0;
    TGameValue<FVector> Location;
};

struct FVehicleExitData
{
    ETryExitVehicleBehavior ExitForceBehavior = ETryExitVehicleBehavior::ForceOnBlocking;
    bool bDestroyVehicleWhenForced = true;
    FVehicleExitLocationSelectionData ExitSelectionData;
};

enum class EFortDBNOCarryEvent : uint8
{
    PickedUp,
    Interrogating,
    Dropped,
    Thrown,
};

struct FFortDBNOCarryHoisterData
{
    static UScriptStruct* StaticStruct();

    AFortPlayerPawn*& GetDBNOHoister();

    EFortDBNOCarryEvent& GetDBNOCarryEvent();
};

enum class EFortAppliedSwapItemAndVariantState : uint8
{
    None,
    Active,
    Inactive,
};

struct FFortCosmeticDependentSwapData
{
    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    bool AreSwapRequirementsMet(const FFortAthenaLoadout& Loadout) const;

    const TArray<FFortSwapItemAndVariantData>& GetSwapData() const;

    const FGuid& GetSwapId() const;
};

struct FVehiclePawnState
{
    static UScriptStruct* StaticStruct();

    AActor* GetVehicle() const;

    uint8 GetSeatIndex() const;
};

struct FFortAthenaVehicleInputStateReliable
{
    uint16 Data;
};

struct FFortPlayerPawnVehicleChangeParams
{
    uint8 bGotOutOfCar : 1;
    uint8 bGotIntoCar : 1;
    uint8 bChangedSeat : 1;
    uint8 bChangedOverrideExit : 1;
    uint8 bWasInDriverSeat : 1;
    uint8 bIsInDriverSeat : 1;
    uint8 bIsInTurretSeat : 1;
    AActor* VehicleActor;
    IFortVehicleInterface* VehicleInterface;
    int32 PrevSeatIndex;
    int32 NewSeatIndex;
};

struct FZiplineVehicleState
{
    bool bWantsToGoFromVehicleToZipline;
    alignas(8) FWeakObjectPtr Vehicle;
    IFortVehicleInterface* VehicleInterface;
};

struct FZiplinePawnState
{
    static UScriptStruct* StaticStruct();

    UObject* GetZipline();

    UObject* GetPreviousZipline();

    void SetPreviousZipline(UObject* InPreviousZipline);

    bool IsZiplining() const;

    int32 GetAuthoritativeValue() const;

    FZiplineVehicleState& GetVehicleState();
};

struct FFortClientObservedStatArray
{
    static UScriptStruct* StaticStruct();

    void SetStatManager(UStatManager* InStatManager, AFortPlayerPawn* OwnerPawn);

    UStatManager* GetMyStatManager() const;
};

class AFortPlayerPawn : public AFortPawn
{
public:
    static UClass* StaticClass();

    static TMulticastDelegate<void, AFortPlayerPawn*, AFortPlayerPetRepState*, AFortPlayerPetRepState*>* GetNotifyPetStateChange();

    static TMulticastDelegate<void, AFortPlayerPawn*, ABuildingGameplayActor*, ABuildingGameplayActor*>* GetNotifyBalloonStateChange();

    static TMulticastDelegate<void, AFortPlayerPawn*, AActor*, AActor*>* GetNotifyPossessedPropStateChange();

    static TMulticastDelegate<void, AFortPlayerPawn*, AActor*, AActor*>* GetVehicleStateChange();

    static TMulticastDelegate<void, AFortPlayerPawn*, bool>* GetNotifyPawnHighFrequencyUpdateChange();

    static FMulticastScriptDelegate* GetOnVehicleSpawnedEvent();

    FMulticastScriptDelegate& GetOnEnteredAircraft();

    AFortAthenaVehicle* GetVehicle() const;

    AActor* GetCurrentVehicle() const;

    IFortVehicleInterface* GetVehicleInterface() const;

    AActor* GetHeldObject() const;

    void SetHeldObject(AActor* InHeldObject);

    AFortAthenaVehicle* ServerOnExitVehicle(ETryExitVehicleBehavior ExitForceBehavior);

    void OnRep_InVehicle();

    void HandleInVehicleUpdate_ExitingVehicle(const FFortPlayerPawnVehicleChangeParams& VehicleChangeParams);

    void HandleInVehicleUpdate_ChangingSeats(const FFortPlayerPawnVehicleChangeParams& VehicleChangeParams);

    void SetIsInsideSafeZone(bool bNewValue);

    void OnRep_IsInsideSafeZone();

    bool GetIsInAnyStorm() const;

    void SetIsInAnyStorm(bool bNewValue);

    void OnRep_IsInAnyStorm();

    bool InPortaStorm() const;

    FActiveGameplayEffectHandle& GetStormEffectHandle();

    bool GetBeingRepossessed() const;

    FGuid* GetLastEquippedWeaponOrGadgetGUID();

    void SetLastEquippedWeaponOrGadget(UFortWorldItem* Item, const UFortWorldItemDefinition* ItemDefinition);

    TArray<UFortItemDefinition*>& GetTempWeaponsStack();

    bool EquipLastWeaponOrGadget(bool bForce);

    void ServerEquipLastWeaponOrGadget_Implementation(bool bForce);

    void AddIgnoredActor(AActor* InActorToIgnore, const float InIgnoreDuration);

    const FVehiclePawnState& GetVehicleStateRep() const;

    const FVehiclePawnState& GetVehicleStateLocal() const;

    void BeginSkydiving(bool bFromBus);

    void OnBlueprintPlace();

    void ServerHandlePickup_Implementation(AFortPickup* Pickup, float InFlyTime, const FVector& InStartDirection, bool bPlayPickupSound);

    void execOnCapsuleBeginOverlap(FFrame& Stack, void* const Z_Param__Result);

    void ServerReviveFromDBNO_Implementation(AController* EventInstigator);

    void ForceReviveFromDBNO(AController* EventInstigator);

    void ServerHoistDBNOPlayer_Implementation(AFortPlayerPawn* InDBNOHoistee);

    void ServerInterrogateDBNOPlayer_Implementation(AFortPlayerPawn* InDBNOHoistee);

    void HoistDBNOPlayer(AFortPlayerPawn* InDBNOHoister, EFortDBNOCarryEvent InDBNOCarryEvent);

    bool CanBeHoistedFromDBNO(AFortPlayerController* HoisterController);

    void OnDBNOHoisterChanged(AFortPlayerPawn* PreviousDBNOHoister, EFortDBNOCarryEvent DBNOCarryEvent);

    FFortDBNOCarryHoisterData& GetDBNOHoisterData();

    AFortPlayerPawn*& GetDBNOHoistee();

    void PlayGroupEmote(const UFortMontageItemDefinitionBase* EmoteAsset);

    void execPlayGroupEmote(FFrame& Stack, void* const Z_Param__Result);

    void UpdateGameStateModifiedGravity(float GravityMultiplier);

    void execUpdateGameStateModifiedGravity(FFrame& Stack, void* const Z_Param__Result);

    void SetClientObservedStatsFromAnotherPawn(AFortPlayerPawn* OtherPawn);

    void execSetClientObservedStatsFromAnotherPawn(FFrame& Stack, void* const Z_Param__Result);

    TArray<const UAthenaGliderItemDefinition*>& GetGliderOverrideStack();

    void PushGliderOverride(const UAthenaGliderItemDefinition* InGliderOverride);

    void execPushGliderOverride(FFrame& Stack, void* const Z_Param__Result);

    void PopGliderOverride(const UAthenaGliderItemDefinition* InGliderToRemove);

    void execPopGliderOverride(FFrame& Stack, void* const Z_Param__Result);

    void ForceOpenParachuteAndOverrideGlider(const UAthenaGliderItemDefinition* InGliderOverride, bool bInResetGliderOverrideOnLanding, bool bForceIntoGliderRedeploy);

    void execForceOpenParachuteAndOverrideGlider(FFrame& Stack, void* const Z_Param__Result);

    void ServerSendZiplineState_Implementation(const FZiplinePawnState& InZiplineState);

    void HandleZiplineStateChanged();

    FZiplinePawnState& GetZiplineState();

    IFortMovement_ExternalZiplineProvider* GetExternalZiplineProvider() const;

    void ServerVehicleEjectForZiplining_Implementation();

    void ServerCancelZipliningAfterVehicleEjection_Implementation();

    bool CanReviveFromDBNO(AController* EventInstigator);

    void UpdateDBNOInteractCollision();

    TSubclassOf<UGameplayEffect>& GetSelfReviveGameplayEffect();

    TSubclassOf<UGameplayEffect>& GetTeammateReviveGameplayEffect();

    FScalableFloat& GetSetByCallerReviveHealth();

    FGameplayTag GetEventReviveTag();

    FFortClientObservedStatArray& GetClientObservedStats();

    APawn* GetTetherPawn() const;

    void UpdateMovementStyle();

    void ServerUnmarkRespawned_Implementation();

    void ServerSetOwnerInFirstPersonCameraMode_Implementation(bool bInFirstPersonCameraMode);

    void ServerSetADSCameraHeldThroughWeaponSwap_Implementation(bool bHeld);

    void ServerDropCarriedPlayer_Implementation();

    void ServerThrowCarriedPlayer_Implementation();

    void ServerEmoteSecondaryFirePressed_Implementation();

    void RootMotionInterruptNotifyStopMontage(UAnimMontage* MontageToStop);

    void ServerRootMotionInterruptNotifyStopMontage_Implementation(UAnimMontage* MontageToStop);

    void ServerPlayUnableToPerformActionMontage_Implementation();

    void ServerStartGliderSwap_Implementation();

    void ServerStopGliderSwap_Implementation();

    void SwapPawnCosmeticItemAndVariant(const FGuid& SwapId, const TArray<FFortSwapItemAndVariantData>& SwapData, bool bAllowActiveHotswap, EFortAppliedSwapItemAndVariantState ForcedSwapState, bool bRefreshSwapIdDataPriority);

    void DisableCosmeticSwap(const FGuid& SwapId);

    FFortAthenaLoadout& GetAthenaLoadout();

    TRuntimeSizedArray<FFortCosmeticDependentSwapData>* GetGlidingSwaps();

    void MulticastSetWeaponOverrideAnimSet(UFortWeaponAnimSet* WeaponOverrideAnimSet);

    void BroadcastSetWeaponOverrideAnimSet_Implementation(UFortWeaponAnimSet* WeaponOverrideAnimSet);

    void MulticastClearWeaponOverrideAnimSet();

    void BroadcastClearWeaponOverrideAnimSet_Implementation();

    void MulticastUpdateVehicleInputStateReliable(FFortAthenaVehicleInputStateReliable ReliableInput);

    void ServerUpdateVehicleInputStateReliable_Implementation(FFortAthenaVehicleInputStateReliable ReliableInput);

    void ClientAcknowledgeVehicleInputState(float Timestamp);

    void ServerUpdateVehicleInputStateUnreliable_Implementation(const FFortAthenaVehicleInputStateUnreliable& ReliableInput, float Timestamp);
};
