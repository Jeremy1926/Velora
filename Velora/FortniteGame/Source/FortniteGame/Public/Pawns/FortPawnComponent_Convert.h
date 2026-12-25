#pragma once

#include "Components/ActorComponent.h"
#include "Containers/Array.h"

class AFortPawn;

enum class EConvertedType : uint8
{
    NPC,
    Creature,
    All,
    Unknown,
};

enum class EUnconvertReason : uint8
{
    StealByOtherPlayer,
    ConverterDeath,
    ConvertedDeath,
    TooManyConverted,
    TooFarFromConverter,
    GameplayTagBlockConvert,
    EndPlay,
    Dismiss,
    TurnAgainstConverter,
    GiveOwnershipToSquadmate,
    Unknown,
};

class UFortPawnComponent_Convert : public UActorComponent
{
public:
    static UClass* StaticClass();

    void ConvertPawn(AFortPawn* PawnToConvert);

    void InternalConvertPawn(AFortPawn* PawnToConvert, UFortPawnComponent_Convert* ConvertedPawnConvertComponent);

    TArray<AFortPawn*> GetConvertedPawns(EConvertedType SpecificConvertedType) const;

    void ReleaseConvertedPawn(UFortPawnComponent_Convert* ConvertedPawnConvertComponent, EUnconvertReason UnconvertReason);

    void ReleaseAllConvertedPawns(EConvertedType SpecificConvertedType, EUnconvertReason UnconvertReason);

    void ServerRequestReleaseAllConvertedPawns_Implementation(EConvertedType SpecificConvertedType, EUnconvertReason UnconvertReason);

    void ServerRequestReleaseLastConvertedPawns_Implementation(EConvertedType SpecificConvertedType, EUnconvertReason UnconvertReason);
};
