#pragma once

#include "GameFramework/Actor.h"
#include "Delegates/Delegate.h"
#include "Containers/Array.h"
#include "Math/Vector.h"
#include "Math/Quat.h"

class UScriptStruct;

struct FReplicatedAthenaVehiclePhysicsState
{
    static UScriptStruct* StaticStruct();

    FVector GetTranslation() const;

    FQuat GetRotation() const;

    FVector GetLinearVelocity() const;

    FVector GetAngularVelocity() const;
};

struct FVehicleDamageablePart
{
    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    void SetbConsideredCriticalHit(bool bInConsideredCriticalHit);

    int32 ConfigIndex;
    int32 BoneIndex;
    int32 ShapeIndex;
    float Health;
};

struct FFortAthenaVehicleInputStateUnreliable
{
    alignas(8) uint8 Data[0x38];
};

enum class EVehicleSeats : uint8
{
    Driver,
    Passenger1,
    Passenger2,
    Passenger3,
    Passenger4,
    Passenger5,
    MaxCount
};

struct FFrame;
struct FGameplayEffectContextHandle;
struct FGameplayTagContainer;
struct FReplicatedAthenaVehicleInputState;
class AController;
class AFortPlayerPawn;
class UPrimitiveComponent;

class AFortAthenaVehicle : public AActor
{
public:
    static UClass* StaticClass();

    static TMulticastDelegate<void, AActor*>* GetNotifyNetCullDistanceChange();

    static void InitializeServerImplementations();

    static const TCHAR* GetServerFunctionPath(const TCHAR* FunctionName);

    void ServerUpdatePhysicsParams_Implementation(const FReplicatedAthenaVehiclePhysicsState& InState);

    void ServerUpdateInputParams_Implementation(const FReplicatedAthenaVehicleInputState& InState);

    void WakeUp();

    AFortPlayerPawn* GetPawnAtSeat(int32 SeatIdx) const;

    bool ForceEnterSeat(AFortPlayerPawn* Pawn, EVehicleSeats Seat, bool bIgnoreDBNOCheck);

    float ModifyIncomingDamage(float Damage, const FGameplayTagContainer& InTags, const FGameplayEffectContextHandle& EffectContext, AController* EventInstigator, AActor* DamageCauser);

    void AbsorbDamageIntoDamagablePart(float Damage, const FGameplayEffectContextHandle& EffectContext);

    void DestroyAllDamageableParts();

    void RepairAllDamageableParts(float NewHealth);

    void execDestroyAllDamageableParts(FFrame& Stack, void* const Z_Param__Result);

    void SetupToggleableShapeCollision();

    void SetupDamageableParts();

    void OnRep_DamageableParts(const TRuntimeSizedArray<FVehicleDamageablePart>& PrevDamageableParts);

    TRuntimeSizedArray<FVehicleDamageablePart>& GetDamageableParts();

    UPrimitiveComponent* GetVehicleBulletCollisionComponent() const;

    void ServerSetMoveStickAcceleratesVehicles_Implementation(bool bNewValue);

    void ServerSetIgnoreAllFallingDamage_Implementation(bool InIgnoreAllFallingDamage);

    void ServerSetIgnoreNextFallingDamage_Implementation(bool InIgnoreNextFallingDamage);

    void MulticastVehicleInputStateUnreliable(const FFortAthenaVehicleInputStateUnreliable& InputState, AFortPlayerPawn* Pawn);

    void SetExploded(bool bNewExploded);

    float GetSelfDestructCleanupDelay() const;
};
