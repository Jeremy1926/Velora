#pragma once

#include "Containers/Array.h"
#include "Containers/Map.h"
#include "Containers/SparseArray.h"
#include "Math/IntVector.h"
#include "Math/Vector.h"
#include "UObject/ObjectKey.h"
#include "UObject/WeakObjectPtr.h"

class AActor;

struct FFortAthenaLivingWorldDensityData
{
    FWeakObjectPtr Actor;
    TArray<FIntVector> OccupiedCells;
};

struct FFortAthenaLivingWorldDensityGrid
{
    struct FActorDensityRange
    {
        FWeakObjectPtr Actor;
        float DensityRange;
    };

    static bool HasActorDensityValues();

    static const uint8* GetReplacePreRegistrationWithActor();

    static const uint8* GetAddActorWithDensityGridID();

    static bool HasVerticalCuts();

    static bool HasEventRuntimeAnchors();

    bool IsInitialized() const;

    FIntVector GetCellCoordinates(const FVector& Location) const;

    bool AddActor(AActor* InActor, float DensityValue, float DensityRange);

    int32 PreRegisterActor(const FVector& Location, float DensityRange, float DensityValue);

    int32 MovePreRegistration(int32 Handle, const FVector& Location);

    void RemoveRegistration(int32& Handle);

    void RemoveActor(AActor* InActor);

    float GetActorDensityValue(AActor* InActor);

    void UpdateActorDensityValue(AActor* InActor, float DensityValue);

    float* GetActorDataDensityRange(AActor* InActor);

    void UpdateActor(AActor* InActor);

    void UpdateActors(int32 MaxActorUpdates);

    TMap<FIntVector, TArray<int32>>& GetCellToActorDataIndices();

    TMap<FObjectKey, int32>& GetActorToDataIndexMap();

    TSparseArray<FFortAthenaLivingWorldDensityData>& GetActorDataArray();

private:
    struct FEventRuntimeAnchors
    {
        int32 Initialized;
        int32 ActorDataArray;
        int32 DensityGridCount;
        int32 DensityGridIDSelector;
        int32 SelectDensityGridID;
        bool (*GetGridCellMinAndMaxForBounds)(FFortAthenaLivingWorldDensityGrid*, const void*, int32*, int32*);
        int32 (*GetVerticalCutIndex)(FFortAthenaLivingWorldDensityGrid*, float);
        int32 (*GetDensityGridID)(FFortAthenaLivingWorldDensityGrid*, AActor*, const FVector3d*);
        void* (*AddUninitializedActorData)(void*, void*);
        void (*AddActorDataToOccupiedCellIndex)(FFortAthenaLivingWorldDensityGrid*, void*);
        float (*GetPreRegistrationDensityValue)(FFortAthenaLivingWorldDensityGrid*, int32*);
        float (*GetPreRegistrationDensityRange)(FFortAthenaLivingWorldDensityGrid*, int32*);
        void (*RemoveRegistration)(FFortAthenaLivingWorldDensityGrid*, int32*);
    };

    static const FEventRuntimeAnchors& GetEventRuntimeAnchors();

    void SetActorDataCell(int32 ActorDataIndex, const FIntVector& Cell);

    static int32 NextActorUpdateIndex;

    static TArray<FActorDensityRange> ActorDensityRanges;
};
