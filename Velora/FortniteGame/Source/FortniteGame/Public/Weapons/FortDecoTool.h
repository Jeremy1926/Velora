#pragma once

#include "Weapons/FortWeapon.h"
#include "Math/Vector.h"
#include "Math/Rotator.h"

class AFortPlayerController;
class ABuildingSMActor;
class UFortItemDefinition;
enum class EBuildingAttachmentType : uint8;

enum class EFortCardinalDirection : uint8
{
    North,
    East,
    South,
    West,
    EFortCardinalDirection_MAX
};

class AFortDecoTool : public AFortWeapon
{
public:
    static UClass* StaticClass();

    void SpawnDecoInternal(const TGameValue<FVector>& Location, const TGameValue<FRotator>& Rotation, ABuildingSMActor* AttachedActor, EBuildingAttachmentType AttachmentType, bool bFreeDeco);

    void FinishedSpawnAction(bool bFreeDeco);

    void ServerCreateBuildingAndSpawnDeco_Implementation(const TGameValue<FVector>& GameBuildingLocation, const TGameValue<FRotator>& GameBuildingRotation, const TGameValue<FVector>& GameLocation, const TGameValue<FRotator>& GameRotation, EBuildingAttachmentType InBuildingAttachmentType, bool bSpawnDecoOnExtraPiece, const TGameValue<FVector>& GameBuildingExtraPieceLocation);

    void ServerCreateBuildingAndSpawnDecoFacing_Implementation(const TGameValue<FVector>& BuildingLocation, EFortCardinalDirection BuildingDirection, const TGameValue<FVector>& Location, const TGameValue<FRotator>& Rotation, EBuildingAttachmentType InBuildingAttachmentType, bool bSpawnDecoOnExtraPiece, const TGameValue<FVector>& BuildingExtraPieceLocation);

    void ServerSpawnDeco_Implementation(const TGameValue<FVector>& Location, const TGameValue<FRotator>& Rotation, ABuildingSMActor* AttachedActor, EBuildingAttachmentType InBuildingAttachmentType);

    AFortPlayerController* GetPlayerController() const;

    UFortItemDefinition* GetDecoItemDefinition() const;
};
