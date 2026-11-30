#include "pch.h"
#include "Weapons/FortDecoTool_ContextTrap.h"
#include "Player/FortPlayerController.h"
#include "Building/BuildingActor.h"
#include "Building/BuildingSMActor.h"
#include "Items/FortItemDefinition.h"
#include "Engine/World.h"
#include "GameplayTagContainer.h"
#include "Containers/Array.h"
#include "Containers/ScriptArray.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

void AFortDecoTool_ContextTrap::ServerCreateBuildingAndSpawnDeco_Implementation(const TGameValue<FVector>& GameBuildingLocation, const TGameValue<FRotator>& GameBuildingRotation, const TGameValue<FVector>& GameLocation, const TGameValue<FRotator>& GameRotation, EBuildingAttachmentType InBuildingAttachmentType, bool bSpawnDecoOnExtraPiece, const TGameValue<FVector>& GameBuildingExtraPieceLocation)
{
    DETOUR(AFortDecoTool_ContextTrap, ServerCreateBuildingAndSpawnDeco_Implementation, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(AFortPlayerController, ServerCreateBuildingActorInternal))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Has("movzx r10d, r8b; test r8b, r8b")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Or()
        .If(!DETOUR_ORIGINAL(AFortPlayerController, ServerCreateBuildingActorInternal))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Or()
        .If(!DETOUR_ORIGINAL(AFortPlayerController, ServerCreateBuildingActorInternal))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Optional()
        .Inline());

    static auto GetSoftObject = Anchor::Function<UObject* (*)(const void*)>(TEXT("FSoftObjectPtr::Get"))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("mov rcx, rsi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("test byte ptr [*+0x*], 0x2")
        .Find("call 0x*")
        .Target()
        .Is("add rcx, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("test byte ptr [*+0x*], 0x2")
        .Find("call 0x*")
        .Target()
        .Find("mov r8b, 0x1; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("mov rax, rsp; mov [rax+0x8], rbx; mov [rax+0x10], rbp; mov [rax+0x18], rsi; mov [rax+0x20], rdi; push r14; sub rsp, 0x20; xor edi, edi; lea rbp, [rcx+0x10]; mov r14b, r8b")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("test byte ptr [*+0x*], 0x2")
        .Find("call 0x*")
        .Target()
        .Find("mov r8b, 0x1; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("test byte ptr [*+0x*], 0x2")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Has("movzx r10d, r8b")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("test byte ptr [*+0x*], 0x2")
        .Find("call 0x*")
        .Target()
        .Is("add rcx, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov rcx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Has("movzx r10d, r8b; test r8b, r8b")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("test byte ptr [*+0x*], 0x2")
        .Find("call 0x*")
        .Target()
        .Is("add rcx, 0x*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call [r10+0x*]; add rsp, 0x*")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("test byte ptr [*+0x*], 0x2")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Has("movzx r10d, r8b")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("test byte ptr [*+0x*], 0x2")
        .Find("call 0x*")
        .Target()
        .Is("mov [rsp+0x8], rbx; mov [rsp+0x10], rbp; mov [rsp+0x18], rsi; push rdi; push r14; push r15")
        .Find("mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto DoesItemDefinitionHaveGameplayTag = Anchor::Function<bool (*)(const UFortItemDefinition*, const void*)>(TEXT("UFortKismetLibrary::DoesItemDefinitionHaveGameplayTag"))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("lea rdx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Has("movzx r10d, r8b; test r8b, r8b")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("lea rdx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("lea rdx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call [r10+0x*]; add rsp, 0x*")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("lea rdx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("mov rcx, rbx; mov rdx, rax; call 0x*")
        .Call()
        .Find("lea rdx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("mov rdx, rax; mov rcx, rbx; call 0x*")
        .Call()
        .Find("lea rdx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto FindAvailableBuildingClassForBuildingTypeAndEditModePattern = Anchor::Function<UClass** (*)(AFortPlayerController*, UClass**, int32, const TArray<UObject*>*, bool, uint8)>(TEXT("AFortPlayerController::FindAvailableBuildingClassForBuildingTypeAndEditModePattern"))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Has("movzx r10d, r8b; test r8b, r8b")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto BuildExtraPieceForSupport = Anchor::Function<void (*)(AFortPlayerController*, UWorld*, UClass*, const TGameValue<FVector>*, const TGameValue<FRotator>*, bool, int32, EFortBuildPreviewMarkerOptionalAdjustment)>(TEXT("AFortPlayerController::BuildExtraPieceForSupport"))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("call [*+0x*]; test eax, eax; jz 0x*")
        .Find("mov r8, rbx")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("call [*+0x*]; test eax, eax; jz 0x*")
        .Find("mov r8, rdi")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Has("movzx r10d, r8b; test r8b, r8b")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("call rbx; test eax, eax; jz 0x*")
        .Find("lea r8, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("call rbx; test eax, eax; jz 0x*")
        .Find("lea r8, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call [r10+0x*]; add rsp, 0x*")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("call [*+0x*]; test eax, eax; jz 0x*")
        .Find("mov r8, rbx")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("call rdi; test eax, eax; jz 0x*")
        .Find("lea r8, [rbp-0x*]")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto bExtraPieceClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Has("movzx r10d, r8b; test r8b, r8b")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("call rbx; test eax, eax; jz 0x*")
        .Find("lea r8, [rsp+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("call rbx; test eax, eax; jz 0x*")
        .Find("lea r8, [rsp+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call *r10*; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("call rdi; test eax, eax; jz 0x*")
        .Find("lea r8, [rbp-0x*]")
        .Get();

    auto ContextTrapItemDefinition = GetContextTrapItemDefinition();

    if (!ContextTrapItemDefinition)
    {
        AFortDecoTool::ServerCreateBuildingAndSpawnDeco_Implementation(GameBuildingLocation, GameBuildingRotation, GameLocation, GameRotation, InBuildingAttachmentType, bSpawnDecoOnExtraPiece, GameBuildingExtraPieceLocation);
        return;
    }

    auto PlayerController = GetPlayerController();
    auto DecoItemDefinition = PlayerController ? GetDecoItemDefinition() : nullptr;

    static auto FloorTrap = ContextTrapItemDefinition->GetClass()->FindPropertyByName(FName(TEXT("FloorTrap")));
    static auto WallTrap = ContextTrapItemDefinition->GetClass()->FindPropertyByName(FName(TEXT("WallTrap")));

    auto FloorTrapItemDefinition = *FloorTrap->ContainerPtrToValuePtr<UFortItemDefinition*>(ContextTrapItemDefinition);

    if (!DecoItemDefinition || !FloorTrapItemDefinition)
        return;

    static auto bAutoCreateAttachmentBuilding = (UBoolProperty*)FloorTrapItemDefinition->GetClass()->FindPropertyByName(FName(TEXT("bAutoCreateAttachmentBuilding")));

    if (!bAutoCreateAttachmentBuilding->GetPropertyValue_InContainer(FloorTrapItemDefinition))
        return;

    const uint8 AttachmentType = (uint8)InBuildingAttachmentType;
    auto BuildingType = EFortBuildingType::Floor;
    auto TrapItemDefinition = FloorTrapItemDefinition;

    if (AttachmentType > 7 || !((0xC5 >> AttachmentType) & 1))
    {
        if (AttachmentType != 1)
            return;

        BuildingType = EFortBuildingType::Wall;
        TrapItemDefinition = *WallTrap->ContainerPtrToValuePtr<UFortItemDefinition*>(ContextTrapItemDefinition);
    }

    if (!TrapItemDefinition)
        return;

    static auto AutoCreateAttachmentBuildingShapes = (UArrayProperty*)TrapItemDefinition->GetClass()->FindPropertyByName(FName(TEXT("AutoCreateAttachmentBuildingShapes")));
    static auto AutoCreateAttachmentBuildingResourceType = DecoItemDefinition->GetClass()->FindPropertyByName(FName(TEXT("AutoCreateAttachmentBuildingResourceType")));

    static auto bKeepLoaded = Anchor::Exists()
        .At((const void*)GetSoftObject)
        .Find("lea r*, [rcx+0x*]; mov *, r8b")
        .Get();

    TArray<UObject*> AllowedShapes;
    auto& Shapes = *AutoCreateAttachmentBuildingShapes->ContainerPtrToValuePtr<FScriptArray>(TrapItemDefinition);
    const int32 ShapeSize = AutoCreateAttachmentBuildingShapes->GetInner()->GetSize();

    for (int32 Index = 0; Index < Shapes.Num(); Index++)
    {
        auto Shape = (const uint8*)Shapes.GetData() + Index * ShapeSize;

        if (auto Object = bKeepLoaded ? ((UObject* (*)(const void*, const void*, bool))GetSoftObject)(Shape, nullptr, true) : GetSoftObject(Shape))
            AllowedShapes.Add(Object);
    }

    if (!AllowedShapes.Num())
        return;

    static auto ExtraPieceCostIgnoreTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Trap.ExtraPiece.Cost.Ignore")));
    static auto IgnoreInteractBuildCheckTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Trap.IgnoreInteractBuildCheck")));
    static auto BuildingValidityIgnoreTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Trap.Building.Validity.Ignore")));
    static auto InteractBuildTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.InteractBuild")));

    UClass* BuildingClass = nullptr;
    FindAvailableBuildingClassForBuildingTypeAndEditModePattern(PlayerController, &BuildingClass, (int32)BuildingType, &AllowedShapes, DoesItemDefinitionHaveGameplayTag(ContextTrapItemDefinition, &ExtraPieceCostIgnoreTag), *AutoCreateAttachmentBuildingResourceType->ContainerPtrToValuePtr<uint8>(DecoItemDefinition));

    if (!BuildingClass || !BuildingClass->IsChildOf(ABuildingSMActor::StaticClass()))
        return;

    FVector SnappedLocation = GameBuildingLocation.Get();
    SnappedLocation.Z = floorf(SnappedLocation.Z * (1.0f / 384.0f) + 0.5f) * 384.0f;

    bool bForceOverrideInteractBuildCheck = false;

    if (!PlayerController->CanPerformNativeAction(InteractBuildTag))
        bForceOverrideInteractBuildCheck = DoesItemDefinitionHaveGameplayTag(ContextTrapItemDefinition, &IgnoreInteractBuildCheckTag);

    TArray<ABuildingActor*> ExistingBuildings;
    auto MarkerOptionalAdjustment = EFortBuildPreviewMarkerOptionalAdjustment::None;
    FRotator BuildRotation = GameBuildingRotation.Get();

    if (PlayerController->CanPlaceBuildableClassInStructuralGrid(BuildingClass, SnappedLocation, BuildRotation, false, &ExistingBuildings, MarkerOptionalAdjustment) != EFortStructuralGridQueryResults::CanAdd)
    {
        const TGameValue<FVector> GameSnappedLocation(SnappedLocation);
        const TGameValue<FRotator> GameBuildRotation(BuildRotation);

        if (bExtraPieceClassByAddress)
            ((void (*)(AFortPlayerController*, UWorld*, UClass* const*, const TGameValue<FVector>*, const TGameValue<FRotator>*, bool, int32, EFortBuildPreviewMarkerOptionalAdjustment))BuildExtraPieceForSupport)(PlayerController, GetWorld(), &BuildingClass, &GameSnappedLocation, &GameBuildRotation, false, 0, EFortBuildPreviewMarkerOptionalAdjustment::FreeWallPieceOnBottom);
        else
            BuildExtraPieceForSupport(PlayerController, GetWorld(), BuildingClass, &GameSnappedLocation, &GameBuildRotation, false, 0, EFortBuildPreviewMarkerOptionalAdjustment::FreeWallPieceOnBottom);
    }

    const bool bIgnoreCostCheck = DoesItemDefinitionHaveGameplayTag(ContextTrapItemDefinition, &ExtraPieceCostIgnoreTag);
    const bool bIgnoreBuildingValidityCheck = DoesItemDefinitionHaveGameplayTag(ContextTrapItemDefinition, &BuildingValidityIgnoreTag);

    FBuildingClassData BuildingClassData{ BuildingClass, -1, 0 };

    auto Building = PlayerController->ServerCreateBuildingActorInternal(BuildingClassData, SnappedLocation, BuildRotation, false, GetWorld()->GetTimeSeconds(), bForceOverrideInteractBuildCheck, bIgnoreCostCheck, bIgnoreBuildingValidityCheck);

    if (!Building)
        return;

    static auto bSpawnDecoOnExtraPieceParam = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco")))->FindPropertyByName(FName(TEXT("bSpawnDecoOnExtraPiece")));

    if (!bSpawnDecoOnExtraPieceParam)
    {
        static auto ServerSpawnDeco_Implementation = Anchor::VirtualFunction<void (*)(AFortDecoTool*, const TGameValue<FVector>*, const TGameValue<FRotator>*, ABuildingSMActor*, EBuildingAttachmentType)>(TEXT("AFortDecoTool::ServerSpawnDeco_Implementation"))
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerSpawnDeco"))
            .Find("call [r10+0x*]; add rsp, 0x*")
            .Get();

        ServerSpawnDeco_Implementation(this, &GameLocation, &GameRotation, Building, InBuildingAttachmentType);

        return;
    }

    static auto SpawnDecoInternal = Anchor::VirtualFunction<void (*)(AFortDecoTool*, const TGameValue<FVector>*, const TGameValue<FRotator>*, ABuildingSMActor*, EBuildingAttachmentType, bool)>(TEXT("AFortDecoTool::SpawnDecoInternal"))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerSpawnDeco"))
        .Find("call r10; test al, al")
        .Find("call [r10+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("call [r10+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerSpawnDeco"))
        .Find("call [r10+0x*]; add rsp, 0x*")
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("call [r10+0x*]")
        .Optional()
        .Get();

    static auto bAllowAutoCreateExtraPiece = (UBoolProperty*)DecoItemDefinition->GetClass()->FindPropertyByName(FName(TEXT("bAllowAutoCreateExtraPiece")));
    static auto bGiveFreeDecoOnUndergroundPiece = (UBoolProperty*)DecoItemDefinition->GetClass()->FindPropertyByName(FName(TEXT("bGiveFreeDecoOnUndergroundPiece")));

    if (bAllowAutoCreateExtraPiece && bAllowAutoCreateExtraPiece->GetPropertyValue_InContainer(DecoItemDefinition) && bSpawnDecoOnExtraPiece)
    {
        static auto GetCurrent = Anchor::Function<UObject* (*)(const UObject*)>(TEXT("UBuildingStructuralSupportSystem::GetCurrent"))
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call [*+0x*]; test eax, eax; jz 0x*")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov r8, *; mov rdx, *; mov rcx, rax; call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("movzx r10d, r8b; test r8b, r8b")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov r8, *; mov rdx, *; mov rcx, rax; call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov r8, *; mov rdx, *; mov rcx, rax; call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call [r10+0x*]; add rsp, 0x*")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call [*+0x*]; test eax, eax; jz 0x*")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov r8, *; mov rdx, *; mov rcx, rax; call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("movzx r10d, r8b; test r8b, r8b")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov rcx, rax; mov r8, *; mov rdx, *; call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov rcx, rax; mov r8, *; mov rdx, *; call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov rdx, *; mov r8, *; mov rcx, rax; call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov r8, *; mov rcx, rax; mov rdx, *; call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rdi; test eax, eax; jz 0x*")
            .Last("mov rdi, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .FindEither("call 0x*; test rax, rax; jz 0x*; mov r8, *; mov rdx, *; mov rcx, rax; call 0x*", "call 0x*; test rax, rax; jz 0x*; mov rcx, rax; mov r8, *; mov rdx, *; call 0x*")
            .Target()
            .Get();

        static auto GetExistingBuildingInGridLocation = Anchor::Function<ABuildingSMActor* (*)(UObject*, const ABuildingSMActor*, const TGameValue<FVector>*)>(TEXT("UBuildingStructuralSupportSystem::GetExistingBuildingInGridLocation"))
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call [*+0x*]; test eax, eax; jz 0x*")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("mov r8, *; mov rdx, *; mov rcx, rax; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("movzx r10d, r8b; test r8b, r8b")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("mov r8, *; mov rdx, *; mov rcx, rax; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("mov r8, *; mov rdx, *; mov rcx, rax; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call [r10+0x*]; add rsp, 0x*")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call [*+0x*]; test eax, eax; jz 0x*")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("mov r8, *; mov rdx, *; mov rcx, rax; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("movzx r10d, r8b; test r8b, r8b")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov rcx, rax; mov r8, *; mov rdx, *; call 0x*")
            .Find("jz 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov rcx, rax; mov r8, *; mov rdx, *; call 0x*")
            .Find("jz 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov rdx, *; mov r8, *; mov rcx, rax; call 0x*")
            .Find("jz 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rbx; test eax, eax; jz 0x*")
            .Last("mov rbx, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .Find("call 0x*; test rax, rax; jz 0x*; mov r8, *; mov rcx, rax; mov rdx, *; call 0x*")
            .Find("jz 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
            .Find("call *r10*; test al, al")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Has("sub r10d, 0x1; jz 0x*; sub r10d, 0x1; jz 0x*")
            .Find("call [r10+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
            .Find("call rdi; test eax, eax; jz 0x*")
            .Last("mov rdi, [rax+0x*]")
            .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
            .FindEither("call 0x*; test rax, rax; jz 0x*; mov r8, *; mov rdx, *; mov rcx, rax; call 0x*", "call 0x*; test rax, rax; jz 0x*; mov rcx, rax; mov r8, *; mov rdx, *; call 0x*")
            .Find("jz 0x*")
            .Find("call 0x*")
            .Target()
            .Get();

        auto StructuralSupportSystem = GetCurrent(this);

        if (!StructuralSupportSystem)
            return;

        if (auto ExistingBuilding = GetExistingBuildingInGridLocation(StructuralSupportSystem, Building, &GameBuildingExtraPieceLocation))
            SpawnDecoInternal(this, &GameBuildingExtraPieceLocation, &GameRotation, ExistingBuilding, InBuildingAttachmentType, false);

        if (bGiveFreeDecoOnUndergroundPiece && bGiveFreeDecoOnUndergroundPiece->GetPropertyValue_InContainer(DecoItemDefinition))
            SpawnDecoInternal(this, &GameLocation, &GameRotation, Building, InBuildingAttachmentType, true);

        return;
    }

    SpawnDecoInternal(this, &GameLocation, &GameRotation, Building, InBuildingAttachmentType, false);
}

UFortItemDefinition* AFortDecoTool_ContextTrap::GetContextTrapItemDefinition() const
{
    static auto ContextTrapItemDefinition = GetClass()->FindPropertyByName(FName(TEXT("ContextTrapItemDefinition")));

    return *ContextTrapItemDefinition->ContainerPtrToValuePtr<UFortItemDefinition*>(this);
}
