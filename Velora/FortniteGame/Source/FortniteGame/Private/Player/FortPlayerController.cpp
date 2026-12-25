#include "pch.h"
#include "Player/FortPlayerController.h"
#include "Athena/FortGameModeAthena.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "Athena/Cosmetics/AthenaDanceItemDefinition.h"
#include "Athena/Cosmetics/AthenaPickaxeItemDefinition.h"
#include "Athena/Cosmetics/AthenaSprayItemDefinition.h"
#include "Athena/Cosmetics/AthenaToyItemDefinition.h"
#include "Player/FortPlayerState.h"
#include "Player/FortPlayerStateZone.h"
#include "Building/BuildingSMActor.h"
#include "Items/FortInventory.h"
#include "Items/FortMontageItemDefinitionBase.h"
#include "Items/FortPickup.h"
#include "Items/FortPickupAthena.h"
#include "Items/FortQuickBars.h"
#include "Items/FortWeaponItemDefinition.h"
#include "Items/FortWorldItem.h"
#include "Items/FortWorldItemDefinition.h"
#include "Items/FortResourceItemDefinition.h"
#include "Pawns/FortPlayerPawn.h"
#include "Weapons/FortWeap_BuildingTool.h"
#include "Weapons/FortWeap_EditingTool.h"
#include "Abilities/FortAbilitySet.h"
#include "Abilities/FortGameplayAbility.h"
#include "Abilities/FortMovementSet.h"
#include "AI/FortAIFunctionLibrary.h"
#include "Analytics/FortAnalytics.h"
#include "FortGameData.h"
#include "FortGameMode.h"
#include "FortGameStateZone.h"
#include "FortKismetLibrary.h"
#include "FortniteGame.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Logging/LogMacros.h"
#include "Math/TransformVectorized.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/Stack.h"
#include "UObject/ScriptInterface.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HAL/IConsoleManager.h"
#include "Athena/Vehicles/FortVehicleInterface.h"
#include "Misc/Parse.h"
#include "GUI.h"
#include "Scanner.h"
#include "Detour.h"
#include "Config.h"

bool AFortPlayerController::InitializeMcpProfile(const FOnMcpProfilesInitialized& OnMcpProfilesInitialized, bool bForceSync)
{
    DETOUR(AFortPlayerController, InitializeMcpProfile, Anchor::Hook()
        .String(TEXT("Initialized MCP profile for %s*"))
        .Start()
        .Inline());

    static auto ServerCreateBuildingActor = THook(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"), (void (AFortPlayerController::*)(const FCreateBuildingActorData&))&AFortPlayerController::ServerCreateBuildingActor_Implementation)
        .If(((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rax, [rsp+0x*]; xor rax, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .Or()
        .If(((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .Or()
        .If(((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .Or()
        .If(((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("mov *, [rax+0x*]; call 0x*; mov rdx, rax; mov rcx, *; call *", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .Or()
        .If(((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Find("add [*+0x20], *")
        .FirstOf("mov *, [rax+0x*]; lea rcx, [*]; call 0x*; mov rdx, rax; mov rcx, *; call *", "mov *, [rax+0x*]; lea rdx, [*]; lea rcx, [*]; call 0x*; mov rdx, rax; mov rcx, *; call *")
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .Or()
        .If(((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("mov *, [rax+0x*]; lea rcx, [*]; call 0x*; mov rcx, *; mov rdx, rax; call *")
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .Or()
        .If(((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("call r*; test al, al")
        .Find("mov r*, [rax+0x*]")
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .Or()
        .If(((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))) != nullptr)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rcx, [rsp+0x*]; xor rcx, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerCreateBuildingActorClassData = THook(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"), (void (AFortPlayerController::*)(FBuildingClassData, const TGameValue<FVector>&, const TGameValue<FRotator>&, bool))&AFortPlayerController::ServerCreateBuildingActor_Implementation)
        .If(!((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .Or()
        .If(!((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor")))->FindPropertyByName(FName(TEXT("CreateBuildingData"))))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCreateBuildingActor"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerBeginEditingBuildingActor = THook(TEXT("AFortPlayerController::ServerBeginEditingBuildingActor_Implementation"), &AFortPlayerController::ServerBeginEditingBuildingActor_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerBeginEditingBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rax, [rsp+0x*]; xor rax, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerBeginEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerBeginEditingBuildingActor"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerBeginEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerBeginEditingBuildingActor"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerBeginEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerBeginEditingBuildingActor"))
        .Has("bt rax, 0x8")
        .Find("add r*, rax; mov [r*+0x20], r*")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerBeginEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerBeginEditingBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]; test al, al")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerBeginEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerBeginEditingBuildingActor"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerBeginEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerBeginEditingBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rcx, [rsp+0x*]; xor rcx, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerBeginEditingBuildingActor_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerEditBuildingActor = THook(TEXT("AFortPlayerController::ServerEditBuildingActor_Implementation"), &AFortPlayerController::ServerEditBuildingActor_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rax, [rsp+0x*]; xor rax, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerEditBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEditBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("mov rbx, [rax+0x*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEditBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Has("bt rax, 0x8")
        .Find("add r*, rax; mov [r*+0x20], r*")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEditBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("mov rax, [r*]; mov r*, [rax+0x*]; jz 0x*")
        .Find("mov r*, [rax+0x*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEditBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEditBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("mov rbx, [rax+0x*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEditBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rcx, [rsp+0x*]; xor rcx, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerEditBuildingActor_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerEndEditingBuildingActor = THook(TEXT("AFortPlayerController::ServerEndEditingBuildingActor_Implementation"), &AFortPlayerController::ServerEndEditingBuildingActor_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEndEditingBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rax, [rsp+0x*]; xor rax, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerEndEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEndEditingBuildingActor"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEndEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEndEditingBuildingActor"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEndEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEndEditingBuildingActor"))
        .Has("bt rax, 0x8")
        .Find("add r*, rax; mov [r*+0x20], r*")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEndEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEndEditingBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]; test al, al")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerEndEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEndEditingBuildingActor"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerEndEditingBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEndEditingBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rcx, [rsp+0x*]; xor rcx, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerEndEditingBuildingActor_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerRepairBuildingActor = THook(TEXT("AFortPlayerController::ServerRepairBuildingActor_Implementation"), &AFortPlayerController::ServerRepairBuildingActor_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRepairBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rax, [rsp+0x*]; xor rax, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerRepairBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRepairBuildingActor"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerRepairBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRepairBuildingActor"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerRepairBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRepairBuildingActor"))
        .Has("bt rax, 0x8")
        .Find("add r*, rax; mov [r*+0x20], r*")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerRepairBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRepairBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]; test al, al")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerRepairBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRepairBuildingActor"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerRepairBuildingActor_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRepairBuildingActor"))
        .Find("setnz *")
        .Find("call [r*+0x*]; mov rcx, [rsp+0x*]; xor rcx, rsp")
        .LogSlot(TEXT("AFortPlayerController::ServerRepairBuildingActor_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerAcknowledgePossession = AFortPlayerControllerZone::GameServerAcknowledgePossession = THook(TEXT("AFortPlayerControllerZone::ServerAcknowledgePossession_Implementation"), &AFortPlayerControllerZone::ServerAcknowledgePossession_Implementation)
        .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("APlayerController::ServerAcknowledgePossession_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("APlayerController::ServerAcknowledgePossession_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("APlayerController::ServerAcknowledgePossession_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]; test al, al")
        .Find("call [rax+*]")
        .LogSlot(TEXT("APlayerController::ServerAcknowledgePossession_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]; test al, al")
        .Find("call [rax+*]")
        .LogSlot(TEXT("APlayerController::ServerAcknowledgePossession_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("APlayerController::ServerAcknowledgePossession_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("APlayerController::ServerAcknowledgePossession_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ServerAcknowledgePossession"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("APlayerController::ServerAcknowledgePossession_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerExecuteInventoryItem = THook(TEXT("AFortPlayerController::ServerExecuteInventoryItem_Implementation"), &AFortPlayerController::ServerExecuteInventoryItem_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerExecuteInventoryItem"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerExecuteInventoryItem_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerExecuteInventoryItem"))
        .Has("call [rax+*]; test al, al")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerExecuteInventoryItem_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerExecuteInventoryItem"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerExecuteInventoryItem_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerExecuteInventoryItem"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerExecuteInventoryItem_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerSpawnInventoryDrop = THook(TEXT("AFortPlayerController::ServerSpawnInventoryDrop_Implementation"), &AFortPlayerController::ServerSpawnInventoryDrop_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerAttemptInventoryDrop"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerSpawnInventoryDrop_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerSpawnInventoryDrop"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerSpawnInventoryDrop_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerAttemptInventoryDrop"))
        .Has("call [rax+*]; test al, al")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerSpawnInventoryDrop_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerAttemptInventoryDrop"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerSpawnInventoryDrop_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerAttemptInventoryDrop"))
        .Find("setnz *; *; add r*, r*")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerSpawnInventoryDrop_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerAttemptInventoryDropInternal"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerSpawnInventoryDrop_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerRemoveInventoryStateValue = THook(TEXT("AFortPlayerController::ServerRemoveInventoryStateValue_Implementation"), &AFortPlayerController::ServerRemoveInventoryStateValue_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryStateValue"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerRemoveInventoryStateValue_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryStateValue"))
        .Has("call [rax+*]; test al, al")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerRemoveInventoryStateValue_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryStateValue"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerRemoveInventoryStateValue_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryStateValue"))
        .Find("setnz *; *; add r*, r*")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerRemoveInventoryStateValue_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerCheat = THook(TEXT("AFortPlayerController::ServerCheat_Implementation"), &AFortPlayerController::ServerCheat_Implementation)
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCheat"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerCheat_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCheat"))
        .Has("call [rax+*]; test al, al")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerCheat_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCheat"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerCheat_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerCheat"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerCheat_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto bGameServerPlayEmoteItem = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "test rdx, rdx; jz *")
        .HasVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "mov rdx, rbx; mov rcx, rdi; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem"))
        .Has("bt rax, 0x8")
        .Find("add r*, rax; mov [r*+0x20], r*")
        .Find("call [rax+*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "test rdx, rdx; jz *")
        .HasVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "mov rdx, rbx; mov rcx, rdi; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem"))
        .Find("call [rax+*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "test rdx, rdx; jz *")
        .HasVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "mov rdx, rbx; mov rcx, rdi; call 0x*")
        .Get();

    static auto ServerPlayEmoteItem = THook(TEXT("AFortPlayerController::ServerPlayEmoteItem_Implementation"), &AFortPlayerController::ServerPlayEmoteItem_Implementation)
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem")))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerPlayEmoteItem_Implementation"))
        .If(!bGameServerPlayEmoteItem)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerPlayEmoteItem_Implementation"))
        .If(!bGameServerPlayEmoteItem)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem"))
        .Has("bt rax, 0x8")
        .Find("add r*, rax; mov [r*+0x20], r*")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerPlayEmoteItem_Implementation"))
        .If(!bGameServerPlayEmoteItem)
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem")))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]; test al, al")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerPlayEmoteItem_Implementation"))
        .If(!bGameServerPlayEmoteItem)
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem")))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerPlayEmoteItem"))
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerPlayEmoteItem_Implementation"))
        .If(!bGameServerPlayEmoteItem)
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"));

    static auto ServerRemoveItemInternal = THook(TEXT("AFortQuickBars::ServerRemoveItemInternal_Implementation"), &AFortQuickBars::ServerRemoveItemInternal_Implementation)
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortQuickBars:ServerRemoveItemInternal")))
        .Exec(TEXT("/Script/FortniteGame.FortQuickBars:ServerRemoveItemInternal"))
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("AFortQuickBars::ServerRemoveItemInternal_Implementation"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortQuickBars"));

    static auto InventoryOwnerOffset = Anchor::Offset(TEXT("AFortPlayerController::IFortInventoryOwnerInterface"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryItem"))
        .Has("call [rax+*]; test al, al")
        .Find("call [rax+*]", 2)
        .LogSlot(TEXT("AFortPlayerController::ServerRemoveInventoryItem_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Find("call [*+0x*]")
        .Last("add rcx, 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryItem"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerRemoveInventoryItem_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Find("call [*+0x*]")
        .Last("add rcx, 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryItem"))
        .Find("setnz *; *; add r*, r*")
        .Find("call [r*+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerRemoveInventoryItem_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Find("call [*+0x*]")
        .Last("add rcx, 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryItem"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ServerRemoveInventoryItem_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Find("call [*+0x*]")
        .Last("sub rcx, 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ClientTryAddToQuickBar"))
        .Find("call [rax+*]")
        .LogSlot(TEXT("AFortPlayerController::ClientTryAddToQuickBar_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Find("call [rax+*]")
        .Last("add rcx, 0x*")
        .Get();

    static auto RemoveInventoryItem = THook(TEXT("AFortPlayerController::RemoveInventoryItem"), (void*)+[](uint8_t* InventoryOwnerInterface, const FGuid& ItemGuid, int32 Count, bool bForceRemoveFromQuickBars)
        {
            return ((AFortPlayerController*)(InventoryOwnerInterface - InventoryOwnerOffset))->RemoveInventoryItem(ItemGuid, Count, bForceRemoveFromQuickBars);
        })
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryItem"))
        .Has("call [rax+*]; test al, al")
        .Find("call [rax+*]", 2)
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Find("call [*+0x*]")
        .LogSlot(TEXT("IFortInventoryOwnerInterface::RemoveInventoryItem"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryItem"))
        .Find("add [*+0x20], *")
        .Find("call [rax+*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Find("call [*+0x*]")
        .LogSlot(TEXT("IFortInventoryOwnerInterface::RemoveInventoryItem"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryItem"))
        .Find("setnz *; *; add r*, r*")
        .Find("call [r*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Find("call [*+0x*]")
        .LogSlot(TEXT("IFortInventoryOwnerInterface::RemoveInventoryItem"))
        .Or()
        .If(InventoryOwnerOffset > 0)
        .VirtualStartHas(*(const void* const* const*)((uint8_t*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")) + InventoryOwnerOffset), "mov [*+0x10], r8d; mov [*+0x14], r9b; mov byte ptr [*+0x15], 0x0")
        .LogSlot(TEXT("IFortInventoryOwnerInterface::RemoveInventoryItem"))
        .InVTable(*(void***)((uint8_t*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")) + InventoryOwnerOffset));

    static auto SetLoadedAmmo = THook(TEXT("UFortWorldItem::SetLoadedAmmo"), &UFortWorldItem::SetLoadedAmmo)
        .VirtualStartHas(*(const void* const* const*)((uint8_t*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")) + InventoryOwnerOffset), "call [r8+0x*]; test rax, rax; jz *; mov r8, [rax]; mov rcx, rax; mov edx, *; call [r8+0x*]")
        .Find("call [r8+0x*]; test rax, rax; jz *; mov r8, [rax]; mov rcx, rax; mov edx, *; call [r8+0x*]")
        .Find("call [r8+*]")
        .LogSlot(TEXT("UFortWorldItem::SetLoadedAmmo"))
        .Or()
        .VirtualStartHas(*(const void* const* const*)((uint8_t*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")) + InventoryOwnerOffset), "jmp [r8+*]")
        .Start()
        .Find("jmp [r8+*]")
        .LogSlot(TEXT("UFortWorldItem::SetLoadedAmmo"))
        .Or()
        .VirtualStartHas(*(const void* const* const*)((uint8_t*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")) + InventoryOwnerOffset), "call [rax+0x18]; test rax, rax; jz *; mov r8, [rax]; mov edx, *; mov rcx, rax; call [r8+0x*]")
        .Start()
        .Find("call [r8+*]")
        .LogSlot(TEXT("UFortWorldItem::SetLoadedAmmo"))
        .Or()
        .VirtualStartHas(*(const void* const* const*)((uint8_t*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")) + InventoryOwnerOffset), "call [rax+0x*]; test rax, rax; jz *; mov r8, [rax]; mov edx, *; mov rcx, rax; call [r8+0x*]")
        .Start()
        .Find("call [r8+*]")
        .LogSlot(TEXT("UFortWorldItem::SetLoadedAmmo"))
        .Or()
        .VirtualStartHas(*(const void* const* const*)((uint8_t*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")) + InventoryOwnerOffset), "call r8; test rax, rax; jz *; mov *; mov *; mov *; call [r8+0x*]")
        .Start()
        .Find("call r8; test rax, rax; jz *; mov *; mov *; mov *; call [r8+0x*]")
        .Find("call [r8+*]")
        .LogSlot(TEXT("UFortWorldItem::SetLoadedAmmo"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortWorldItem"));

    auto bInitialized = Original(OnMcpProfilesInitialized, bForceSync);

    static auto bServerQuickBars = GetClass()->FindPropertyByName(FName(TEXT("QuickBars"))) != nullptr;

    if (HasAuthority() && bServerQuickBars && !GetQuickBars())
    {
        FActorSpawnParameters SpawnInfo;
        SpawnInfo.Owner = this;

        SetQuickBars((AFortQuickBars*)GetWorld()->SpawnActor(AFortQuickBars::StaticClass(), nullptr, SpawnInfo));
    }

    return bInitialized;
}

void AFortPlayerController::TryAddToQuickBar(UFortItem* Item)
{
    static auto TryAddToQuickBar = Anchor::VirtualFunction<void (*)(AFortPlayerController*, UFortItem*)>(TEXT("AFortPlayerController::TryAddToQuickBar"))
        .String(TEXT("Failed TryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Log(TEXT("AFortPlayerController::TryAddToQuickBar"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Or()
        .String(TEXT("Failed T7ryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Log(TEXT("AFortPlayerController::TryAddToQuickBar"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Optional()
        .Get();

    if (TryAddToQuickBar)
        return TryAddToQuickBar(this, Item);

    static auto NativeTryAddToQuickBar = Anchor::Function<void (*)(AFortPlayerController*, UFortItem*)>(TEXT("AFortPlayerController::TryAddToQuickBar"))
        .String(TEXT("Failed TryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Or()
        .String(TEXT("Failed T7ryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Get();

    NativeTryAddToQuickBar(this, Item);
}

bool AFortPlayerController::CanServerTryAddToQuickBar() const
{
    static auto bAuthorityCheck = Anchor::Exists()
        .String(TEXT("Failed TryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Has("cmp byte ptr [rcx+0x*], 0x3; mov rdi, rdx")
        .Or()
        .String(TEXT("Failed T7ryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Has("cmp byte ptr [rcx+0x*], 0x3; mov rdi, rdx")
        .Get();

    static auto bResultCheck = Anchor::Exists()
        .String(TEXT("Failed TryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Has("call 0x*; cmp eax, 0x1; jz 0x*")
        .Or()
        .String(TEXT("Failed TryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Has("mov eax, *; cmp eax, 0x1; jz 0x*")
        .Or()
        .String(TEXT("Failed TryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Has("call 0x*; cmp eax, 0x1; jmp 0x*")
        .Or()
        .String(TEXT("Failed TryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Has("call 0x*; cmp eax, r13d; jz 0x*")
        .Or()
        .String(TEXT("Failed T7ryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Has("call 0x*; cmp eax, 0x1; jz 0x*")
        .Or()
        .String(TEXT("Failed TryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Has("call 0x*; mov r*d, 0x1; cmp eax, r*d; jz 0x*")
        .Or()
        .String(TEXT("Failed T7ryAddToQuickBar due to invalid ItemDefinition for Item '%s'"))
        .Start()
        .Has("call 0x*; mov r*d, 0x1; cmp eax, r*d; jz 0x*")
        .Get();

    return !bAuthorityCheck && !bResultCheck;
}

void AFortPlayerController::RemoveAllInventoryItems()
{
    DETOUR(AFortPlayerController, RemoveAllInventoryItems, Anchor::Hook()
        .String(TEXT("AFortGameModeAthena::StartAircraftPhase: Initiating aircraft phase"))
        .Find("mov *[rsp+0x20], *; xor r8d, r8d; xor edx, edx; mov rcx, *; call 0x*")
        .Find("call 0x*", 3)
        .IsCallTo(Anchor::Address()
            .String(TEXT("AFortGameModeAthena::StartAircraftPhase: Initiating aircraft phase"))
            .Find("mov *[rsp+0x20], *; xor r8d, r8d; xor edx, edx; mov rcx, *; call 0x*")
            .Find("call 0x*")
            .Target()
            .Get())
        .Optional()
        .AtCall());

    auto WorldInventory = GetWorldInventory();

    if (!WorldInventory)
        return;

    auto GameMode = Cast<AFortGameModeAthena>(GetWorld()->GetAuthGameMode());
    auto PlayerController = Cast<AFortPlayerControllerAthena>(this);
    auto Pickaxe = PlayerController ? PlayerController->GetCustomizationPickaxe() : nullptr;
    auto& ReplicatedEntries = WorldInventory->GetInventory().GetReplicatedEntries();

    for (int32 Index = ReplicatedEntries.Num() - 1; Index >= 0; Index--)
    {
        auto ItemDefinition = ReplicatedEntries[Index].GetItemDefinition();
        auto bKeep = Pickaxe && (UFortItemDefinition*)Pickaxe->GetWeaponDefinition() == ItemDefinition;

        if (GameMode)
        {
            for (auto& StartingItem : GameMode->GetStartingItems())
                bKeep |= StartingItem.Item == ItemDefinition && StartingItem.Count > 0;
        }

        if (bKeep)
            continue;

        const FGuid ItemGuid = ReplicatedEntries[Index].GetItemGuid();

        RemoveInventoryItem(ItemGuid, ReplicatedEntries[Index].GetCount(), true);
    }
}

void AFortPlayerController::ClientActivateSlot(EFortQuickBars InQuickBar, int32 Slot, float ActivateDelay, bool bUpdatePreviousFocusedSlot, bool bForceExecution)
{
    DETOUR(AFortPlayerController, ClientActivateSlot, Anchor::Hook()
        .String(TEXT("AFortGameModeAthena::StartAircraftPhase: Initiating aircraft phase"))
        .Find("mov byte ptr [rsp+0x20], 0x1; xor edx, edx; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Or()
        .String(TEXT("AFortGameModeAthena::StartAircraftPhase: Initiating aircraft phase"))
        .Find("xorps xmm3, xmm3; xor r8d, r8d; mov [rsp+0x20], *; xor edx, edx; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Optional()
        .AtCall());

    static auto ClientActivateSlot = Anchor::Function<void (*)(AFortPlayerController*, EFortQuickBars, int32, float, bool, bool)>(TEXT("AFortPlayerController::ClientActivateSlot"))
        .If(!::Anchor::Exists().Event(TEXT("ClientActivateSlot")).Is("push rbx; push rdi; sub rsp, 0x48; mov rax, [0x*]; xor rax, rsp").Get())
        .String(TEXT("ClientActivateSlot"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Reference("mov edx, [0x*]; movss [rsp+0x*], xmm3; mov rbx, [rax+0x*]; mov [rsp+0x*], r8d; call 0x*")
        .Start()
        .Is("push rbx; push rdi; sub rsp, 0x48; mov rax, [0x*]; xor rax, rsp")
        .Or()
        .Event(TEXT("ClientActivateSlot"))
        .Get();

    ClientActivateSlot(this, InQuickBar, Slot, ActivateDelay, bUpdatePreviousFocusedSlot, bForceExecution);

    if (!DETOUR_ORIGINAL(AFortPlayerController, RemoveAllInventoryItems))
        RemoveAllInventoryItems();
}

void AFortPlayerController::ActivateSlot(EFortQuickBars InQuickBar, int32 Slot, float ActivateDelay, bool bUpdatePreviousFocusedSlot)
{
    DETOUR(AFortPlayerController, ActivateSlot, Anchor::Hook()
        .After(DETOUR_ORIGINAL(AFortPlayerController, RemoveAllInventoryItems))
        .If(!DETOUR_ORIGINAL(AFortPlayerController, ClientActivateSlot))
        .String(TEXT("AFortGameModeAthena::StartAircraftPhase: Initiating aircraft phase"))
        .Find("mov *[rsp+0x20], *; xor r8d, r8d; xor edx, edx; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .AtCall());

    if (GetQuickBars())
        GetQuickBars()->ActivateSlot(InQuickBar, Slot, ActivateDelay, bUpdatePreviousFocusedSlot);

    if (!DETOUR_ORIGINAL(AFortPlayerController, RemoveAllInventoryItems))
        RemoveAllInventoryItems();
}

UFortItem* AFortPlayerController::K2_FindExistingItemForDefinition(const UFortItemDefinition* ItemDefinition, bool bInStorageVault) const
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
        .Find("lea rcx, [*+0x*]; mov rax, [*+0x20]; lea rdx, [*]; movups xmm0, [*]; setnz r8b; test rax, rax; setnz *; add r*, r*; mov [*+0x20], r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
        .Find("setnz *")
        .Find("mov rax, [r*+0x*]; add r*, 0x*; mov rcx, r*; call [rax+0x*]")
        .Get();

    if (bInlined)
    {
        static auto InventoryOwner = Anchor::Offset(TEXT("AFortPlayerController::BP_FindExistingItemForDefinition inventory owner"))
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("lea rcx, [*+0x*]; mov rdx, *; setnz r8b")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("lea rcx, [*+0x*]; movups xmm0, [*]; setnz r8b")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("add [*+0x20], *")
            .Find("lea rdi, [*+0x*]; mov rax, [rdi]; mov rbx, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("add [*+0x20], *")
            .Find("call 0x*")
            .Target()
            .Find("lea rdi, [rcx+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("add rcx, 0x*; add [*+0x20], *")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("lea rcx, [*+0x*]; mov rax, [*+0x20]; lea rdx, [*]; movups xmm0, [*]; setnz r8b")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("add [*+0x20], *")
            .Find("lea r*, [*+0x*]; cmp *[0x*], *; mov rax, [r*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("add [*+0x20], *; cmp *[0x*], *; mov rax, [r*+0x*]; mov r*, [rax+0x*]")
            .Find("mov rax, [r*+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("add [*+0x20], *")
            .Find("call 0x*")
            .Target()
            .Find("add rcx, 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("add [*+0x20], *; cmp [0x*], *; lea r*, [r*+0x*]; mov rax, [r*]")
            .Find("lea r*, [r*+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("mov rax, [r*+0x*]; add r*, 0x*; mov rcx, r*; call [rax+0x*]")
            .Get();

        static auto FindExistingItemForDefinition = Anchor::VirtualFunction<UFortItem* (*)(const void*, const UFortItemDefinition*, bool)>(TEXT("IFortInventoryOwnerInterface::FindExistingItemForDefinition"))
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("mov r9, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("mov rbx, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call 0x*")
            .Target()
            .Find("mov rbx, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *; add r*, r*; mov [*+0x20], r*")
            .Find("mov r9, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea r*, [*+0x*]; cmp *[0x*], *; mov rax, [r*]; mov r*, [rax+0x*]")
            .Find("mov r*, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("add [*+0x20], *; cmp *[0x*], *; mov rax, [r*+0x*]; mov r*, [rax+0x*]")
            .Find("mov r*, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call 0x*")
            .Target()
            .NotBarrier()
            .Find("call [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea r*, [r*+0x*]; mov rax, [r*]; mov r*, [rax+0x*]")
            .Find("mov r*, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
            .Find("setnz *")
            .Find("mov rax, [r*+0x*]; add r*, 0x*; mov rcx, r*; call [rax+0x*]")
            .Find("call [rax+0x*]")
            .Get();

        static auto bItemVariantGuid = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition")))->FindPropertyByName(FName(TEXT("ItemVariantGuid"))) != nullptr;

        if (!InventoryOwner)
            return nullptr;

        if (bItemVariantGuid)
        {
            struct
            {
                const UFortItemDefinition* ItemDefinition;
                FGuid ItemVariantGuid;
                uint8 Padding[0x8];
            } const ItemAndVariant{ ItemDefinition, FGuid(), {} };

            return FindExistingItemForDefinition.As<UFortItem* (*)(const void*, const void*, bool)>()((const uint8*)this + InventoryOwner, &ItemAndVariant, bInStorageVault);
        }

        return FindExistingItemForDefinition((const uint8*)this + InventoryOwner, ItemDefinition, bInStorageVault);
    }

    static auto K2_FindExistingItemForDefinition = Anchor::Function<UFortItem* (*)(const AFortPlayerController*, const UFortItemDefinition*, bool)>(TEXT("AFortPlayerController::K2_FindExistingItemForDefinition"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerController:K2_FindExistingItemForDefinition"))
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPlayerController:BP_FindExistingItemForDefinition"))
        .Get();

    return K2_FindExistingItemForDefinition(this, ItemDefinition, bInStorageVault);
}

void AFortPlayerController::ServerExecuteInventoryItem_Implementation(FGuid ItemGuid)
{
    auto WorldInventory = GetWorldInventory();

    if (!WorldInventory)
        return;

    for (auto Item : WorldInventory->GetInventory().GetItemInstances())
    {
        if (Item->GetItemGuid() == ItemGuid)
        {
            auto ItemDefinition = Cast<UFortWorldItemDefinition>(Item->GetItemDefinitionBP());

            if (auto MyFortPawn = DETOUR_ORIGINAL(AFortPlayerPawn, SetLastEquippedWeaponOrGadget) ? nullptr : GetMyFortPawn())
                MyFortPawn->SetLastEquippedWeaponOrGadget(Item, ItemDefinition);

            if (ItemDefinition)
                ItemDefinition->ServerExecute(Item, this);

            return;
        }
    }
}

void AFortPlayerController::ServerSpawnInventoryDrop_Implementation(FGuid ItemGuid, int32 Count)
{
    auto WorldInventory = GetWorldInventory();
    auto Pawn = GetMyFortPawn();

    if (!WorldInventory || !Pawn || Count <= 0)
        return;

    for (auto& ItemEntry : WorldInventory->GetInventory().GetReplicatedEntries())
    {
        if (ItemEntry.GetItemGuid() != ItemGuid)
            continue;

        auto ItemDefinition = Cast<UFortWorldItemDefinition>(ItemEntry.GetItemDefinition());

        if (!ItemDefinition || !ItemDefinition->CanBeDropped())
            return;

        FFortItemEntry DropItemEntry(ItemEntry.GetItemDefinition(), FMath::Min(Count, ItemEntry.GetCount()), ItemEntry.GetLevel());
        DropItemEntry.GetLoadedAmmo() = ItemEntry.GetLoadedAmmo();
        DropItemEntry.GetDurability() = ItemEntry.GetDurability();
        DropItemEntry.CopyWeaponModStateFrom(ItemEntry);

        const FVector Location = Pawn->GetActorLocation();

        if (auto Pickup = AFortPickup::CreateFromData(GetWorld(), DropItemEntry, Location, FRotator{ 0.0f, 0.0f, 0.0f }, nullptr, AFortPickupAthena::StaticClass(), nullptr, EFortPickupSourceTypeFlag::Player))
        {
            Pickup->SetPawnWhoDroppedPickup(Pawn);
            Pickup->TossPickup(Location, Pawn, 0, true);
        }

        if (DropItemEntry.GetCount() >= ItemEntry.GetCount())
        {
            for (auto Weapon : Pawn->GetCurrentWeaponList())
            {
                if (Weapon && Weapon->GetItemEntryGuid() == ItemGuid)
                    Weapon->AttemptRemoveGrantedAbilities(EFortWeaponAbilityRemovalReason::RemovedFromInventory);
            }
        }

        RemoveInventoryItem(ItemGuid, DropItemEntry.GetCount(), DropItemEntry.GetCount() >= ItemEntry.GetCount());

        return;
    }
}

void AFortPlayerController::ServerRemoveInventoryStateValue_Implementation(FGuid ItemGuid, EFortItemEntryState::Type StateValueType)
{
    auto WorldInventory = GetWorldInventory();

    if (!WorldInventory)
        return;

    auto& Inventory = WorldInventory->GetInventory();

    for (auto& ItemEntry : Inventory.GetReplicatedEntries())
    {
        if (ItemEntry.GetItemGuid() != ItemGuid)
            continue;

        ItemEntry.RemoveStateValue(StateValueType);
        Inventory.MarkItemDirty(ItemEntry);
        WorldInventory->HandleInventoryLocalUpdate();

        return;
    }
}

void AFortPlayerController::ServerRemoveInventoryItem_Implementation(FGuid ItemGuid, int32 Count, bool bForceRemoval, bool bForcePersistWhenEmpty)
{
    DETOUR(AFortPlayerController, ServerRemoveInventoryItem_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRemoveInventoryItem"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [r10+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    if (Count < 0)
        return;

    RemoveInventoryItem(ItemGuid, Count, bForceRemoval);
}

void AFortPlayerController::ServerItemWillBeDestroyed_Implementation(FGuid DestroyedItemGuid, int32 Count)
{
    DETOUR(AFortPlayerController, ServerItemWillBeDestroyed_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerItemWillBeDestroyed"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    ServerRemoveInventoryItem_Implementation(DestroyedItemGuid, Count, true, false);
}

void AFortPlayerController::ServerReleaseInventoryItemKey_Implementation(FGuid ItemGuid)
{
    DETOUR(AFortPlayerController, ServerReleaseInventoryItemKey_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerReleaseInventoryItemKey"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto FortGadgetItemDefinition = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGadgetItemDefinition"));
    static auto bHasChargeUp = (UBoolProperty*)FortGadgetItemDefinition->FindPropertyByName(FName(TEXT("bHasChargeUp")));
    static auto ReleaseChargeUp = Anchor::VirtualFunction<void (*)(UFortItemDefinition*, UFortItem*, AFortPlayerPawn*)>(TEXT("UFortGadgetItemDefinition::ReleaseChargeUp"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortGadgetItemDefinition"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8, rdi; call [rax+0x*]; test al, al; jnz 0x*; mov rax, [rsi]; lea rdi, [rsp+0x*]; mov rcx, rsi; mov rdx, rdi; call [rax+0x*]"); })
        .Get();

    auto Item = BP_GetInventoryItemWithGuid(ItemGuid);
    auto ItemDefinition = Item ? Item->GetItemDefinitionBP() : nullptr;

    if (ItemDefinition && ItemDefinition->IsA(FortGadgetItemDefinition) && bHasChargeUp->GetPropertyValue_InContainer(ItemDefinition))
        ReleaseChargeUp(ItemDefinition, Item, GetMyFortPawn());
}

void AFortPlayerController::ServerSetAutoEquipBetterItems_Implementation(bool bAutoEquip)
{
    DETOUR(AFortPlayerController, ServerSetAutoEquipBetterItems_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerSetAutoEquipBetterItems"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bAutoEquipBetterItems = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bAutoEquipBetterItems")));

    bAutoEquipBetterItems->SetPropertyValue_InContainer(this, bAutoEquip);
}

void AFortPlayerController::ServerEnqueuePhysicsImpulse_Implementation(AActor* PhysicActor, const TGameValue<FVector>& ImpulseValue, const TGameValue<FVector>& ImpulsePoint, int32 ServerFrame)
{
    DETOUR(AFortPlayerController, ServerEnqueuePhysicsImpulse_Implementation, Anchor::Hook()
        .If(::Anchor::Exists().Event(TEXT("ServerEnqueuePhysicsImpulse")).Caller().Find("mov rcx, [r*+0x*]; test rcx, rcx; jz 0x*; movups xmm0, [r*]").Or().Event(TEXT("ServerEnqueuePhysicsImpulse")).Caller().Find("mov edx, [rsp+0x*]; mov [rsp+0x20], r*; mov r8, r*; mov r9, r*; call 0x*").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEnqueuePhysicsImpulse"))
        .Find("call [r10+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto SetNetDormancy = Anchor::Function<void (*)(AActor*, ENetDormancy)>(TEXT("AActor::SetNetDormancy"))
        .Native(TEXT("/Script/Engine.Actor:SetNetDormancy"))
        .Get();

    static auto PhysicsScene = Anchor::Offset(TEXT("UWorld::PhysicsScene"))
        .Event(TEXT("ServerEnqueuePhysicsImpulse"))
        .Caller()
        .Find("mov r*, [rax+0x*]; test r*, r*; jz 0x*; lea rdx, [*]; mov rcx, *; call 0x*; mov rcx, [r*+0x*]; test rcx, rcx")
        .Disp();

    static auto PhysicsImpulses = Anchor::Offset(TEXT("FPhysScene::PhysicsImpulses"))
        .Event(TEXT("ServerEnqueuePhysicsImpulse"))
        .Caller()
        .Find("mov rcx, [r*+0x*]; test rcx, rcx; jz 0x*; movups xmm0, [r*]")
        .Or()
        .Event(TEXT("ServerEnqueuePhysicsImpulse"))
        .Caller()
        .Find("mov rcx, [r*+0x*]; test rcx, rcx; jnz 0x*")
        .Disp();

    static auto EnqueuePhysicsImpulse = Anchor::Function<void (*)(void*, int32, const void*)>(TEXT("AFortPlayerController::EnqueuePhysicsImpulse"))
        .Event(TEXT("ServerEnqueuePhysicsImpulse"))
        .Caller()
        .Find("mov rcx, [r*+0x*]; test rcx, rcx; jz 0x*; movups xmm0, [r*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Event(TEXT("ServerEnqueuePhysicsImpulse"))
        .Caller()
        .Find("mov edx, [rsp+0x*]; mov [rsp+0x20], r*; mov r8, r*; mov r9, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto bSeparateArguments = Anchor::Exists()
        .Event(TEXT("ServerEnqueuePhysicsImpulse"))
        .Caller()
        .Find("mov edx, [rsp+0x*]; mov [rsp+0x20], r*; mov r8, r*; mov r9, r*; call 0x*")
        .Get();

    if (!PhysicActor)
        return;

    SetNetDormancy(PhysicActor, DORM_Awake);

    auto World = (uint8*)GetWorld();
    auto Scene = World && PhysicsScene ? *(uint8**)(World + PhysicsScene) : nullptr;
    auto Impulses = Scene && PhysicsImpulses ? *(void**)(Scene + PhysicsImpulses) : nullptr;

    if (!Impulses)
        return;

    if (bSeparateArguments)
        return ((void (*)(void*, int32, AActor*, const TGameValue<FVector>&, const TGameValue<FVector>&))EnqueuePhysicsImpulse)(Impulses, ServerFrame, PhysicActor, ImpulseValue, ImpulsePoint);

    struct
    {
        AActor* PhysicActor;
        TGameValue<FVector> ImpulseValue;
        TGameValue<FVector> ImpulsePoint;
    } const Impulse{ PhysicActor, ImpulseValue, ImpulsePoint };

    EnqueuePhysicsImpulse(Impulses, ServerFrame, &Impulse);
}

void AFortPlayerController::ServerSetWeaponAutoPickups_Implementation(bool bEnablePickups)
{
    DETOUR(AFortPlayerController, ServerSetWeaponAutoPickups_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerSetWeaponAutoPickups"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerSetWeaponAutoPickups"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+*]; test al, al")
        .Find("call [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bWantsWeaponAutoPickup = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bWantsWeaponAutoPickup")));

    bWantsWeaponAutoPickup->SetPropertyValue_InContainer(this, bEnablePickups);
}

void AFortPlayerController::ServerSetAutoPickUpEnabled_Implementation(bool bInAutoPickUpEnabled)
{
    DETOUR(AFortPlayerController, ServerSetAutoPickUpEnabled_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerSetAutoPickUpEnabled"))
        .Find("sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [rax+*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bAutoPickUpEnabled = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bAutoPickUpEnabled")));

    bAutoPickUpEnabled->SetPropertyValue_InContainer(this, bInAutoPickUpEnabled);
}

void AFortPlayerController::ServerCheat_Implementation(const FString& Msg)
{
    UE_LOG(LogFort, Log, TEXT("ServerCheat (%s): [%s]"), *GetName(), *Msg);

    auto Stream = *Msg;

    if (FParse::Command(&Stream, TEXT("StartAircraft")))
        FGUI::bStartBus = true;
    else if (FParse::Command(&Stream, TEXT("God")))
    {
        if (auto FortPawn = Cast<AFortPawn>(GetPawn()))
        {
            auto bInvulnerable = !FortPawn->GetIsInvulnerable();

            FortPawn->SetIsInvulnerable(bInvulnerable);
            FortPawn->SetCanBeDamaged(!bInvulnerable);
        }
    }
    else if (FParse::Command(&Stream, TEXT("Fly")))
    {
        if (auto Character = Cast<ACharacter>(GetPawn()))
        {
            auto CharacterMovement = Character->GetCharacterMovement();

            if (CharacterMovement && CharacterMovement->GetCheatFlying())
            {
                Character->ClientCheatWalk();
                Character->ClientCheatWalk_Implementation();
            }
            else
            {
                Character->ClientCheatFly();
                Character->ClientCheatFly_Implementation();
            }
        }
    }
    else if (FParse::Command(&Stream, TEXT("FlySpeed")))
    {
        auto FortPawn = Cast<AFortPawn>(GetPawn());
        auto MovementSet = FortPawn ? FortPawn->GetMovementSet() : nullptr;
        auto FlySpeed = (float)_wtof(Stream);

        if (auto FlySpeedAttribute = MovementSet ? MovementSet->GetFlySpeed() : nullptr)
        {
            FlySpeedAttribute->SetBaseValue(FlySpeed);
            FlySpeedAttribute->SetCurrentValue(FlySpeed);
        }
        else if (auto CharacterMovement = FortPawn ? FortPawn->GetCharacterMovement() : nullptr)
            CharacterMovement->SetMaxFlySpeed(FlySpeed);
    }
    else if (FParse::Command(&Stream, TEXT("Speed")))
    {
        auto FortPawn = Cast<AFortPawn>(GetPawn());

        if (auto MovementSet = FortPawn ? FortPawn->GetMovementSet() : nullptr)
        {
            auto SpeedMultiplier = (float)_wtof(Stream);

            MovementSet->GetSpeedMultiplier().SetBaseValue(SpeedMultiplier);
            MovementSet->GetSpeedMultiplier().SetCurrentValue(SpeedMultiplier);

            if (!StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPawn:SetMovementSpeedMultiplier")))
                FortPawn->SetCustomTimeDilation(FMath::Max(SpeedMultiplier, 0.0f));
        }
    }
}

void AFortPlayerController::ServerPlayEmoteItem_Implementation(UFortMontageItemDefinitionBase* EmoteAsset)
{
    if (!EmoteAsset)
        return;

    EmoteAsset->GetAnimation().LoadSynchronous();

    auto MyFortPawn = GetMyFortPawn();
    auto AbilitySystemComponent = MyFortPawn ? MyFortPawn->GetAbilitySystemComponent() : nullptr;

    if (!AbilitySystemComponent || !CanPerformNativeAction(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.InteractUse")))))
        return;

    const TAssetPtr<UClass>* AbilityToGrant = nullptr;

    if (auto ToyAsset = Cast<UAthenaToyItemDefinition>(EmoteAsset))
        AbilityToGrant = ToyAsset->GetToySpawnAbility();
    else if (Cast<UAthenaSprayItemDefinition>(EmoteAsset))
        AbilityToGrant = UFortGameData::Get()->GetSprayGameplayAbility();
    else if (auto DanceAsset = Cast<UAthenaDanceItemDefinition>(EmoteAsset))
        AbilityToGrant = DanceAsset->GetCustomDanceAbility();

    if (!AbilityToGrant || AbilityToGrant->IsNull())
        AbilityToGrant = &UFortGameData::Get()->GetEmoteGameplayAbility();

    auto EmoteGameplayAbility = AbilityToGrant->LoadSynchronous();

    if (!EmoteGameplayAbility || !EmoteGameplayAbility->IsChildOf(UFortGameplayAbility::StaticClass()))
        return;

    AbilitySystemComponent->GiveAbilityAndActivateOnce(FGameplayAbilitySpec(EmoteGameplayAbility->GetDefaultObject<UFortGameplayAbility>(), 1, INDEX_NONE, EmoteAsset));

    auto PreviousEmote = MyFortPawn->GetLastReplicatedEmoteExecuted();

    MyFortPawn->SetLastReplicatedEmoteExecuted(EmoteAsset);
    MyFortPawn->OnRep_LastReplicatedEmoteExecuted(PreviousEmote);

    static auto bHasMovingEmote = AFortPawn::StaticClass()->FindPropertyByName(FName(TEXT("bMovingEmote"))) != nullptr;

    if (auto DanceAsset = bHasMovingEmote ? Cast<UAthenaDanceItemDefinition>(EmoteAsset) : nullptr)
    {
        MyFortPawn->SetMovingEmote(DanceAsset->GetMovingEmote());
        MyFortPawn->SetMovingEmoteForwardOnly(DanceAsset->GetMoveForwardOnly());
        MyFortPawn->SetMovingEmoteFollowingOnly(DanceAsset->GetMoveFollowingOnly());
        MyFortPawn->SetMovingEmoteSkipLandingFX(DanceAsset->GetMovingEmoteSkipLandingFX());
        MyFortPawn->SetEmoteWalkSpeed(DanceAsset->GetWalkForwardSpeed());
    }
}

AActor* AFortPlayerController::SpawnToyInstance(UClass* ToyClass, const FTransform& SpawnPosition)
{
    if (!ToyClass || !HasAuthority())
        return nullptr;

    auto ToyInstance = GetWorld()->SpawnActor(ToyClass, &SpawnPosition);

    if (!ToyInstance)
        return nullptr;

    auto& NumTimesSummoned = GetToySummonCounts().FindOrAdd(ToyClass);
    NumTimesSummoned++;

    GetActiveToyInstances().Add(ToyInstance);

    auto PlayerState = Cast<AFortPlayerStateZone>(GetPlayerState());

    if (auto OwningPawn = ToyClass->FindPropertyByName(FName(TEXT("OwningPawn"))))
        *OwningPawn->ContainerPtrToValuePtr<APawn*>(ToyInstance) = PlayerState ? PlayerState->GetCurrentPawn() : nullptr;

    if (auto InitialSpawnPosition = ToyClass->FindPropertyByName(FName(TEXT("InitialSpawnPosition"))))
        InitialSpawnPosition->SetPropertyValue_InContainer<FVector>(ToyInstance, ToyInstance->GetActorLocation());

    if (auto ProjectileMovement = ToyClass->FindPropertyByName(FName(TEXT("ProjectileMovement"))))
    {
        if (auto ProjectileMovementComponent = *ProjectileMovement->ContainerPtrToValuePtr<UObject*>(ToyInstance))
        {
            if (auto Velocity = ProjectileMovementComponent->GetClass()->FindPropertyByName(FName(TEXT("Velocity"))))
                Velocity->SetPropertyValue_InContainer<FVector>(ProjectileMovementComponent, FVector(0.f, 0.f, 0.f));
        }
    }

    if (auto HasFinishedSpawning = (UBoolProperty*)ToyClass->FindPropertyByName(FName(TEXT("HasFinishedSpawning"))))
        HasFinishedSpawning->SetPropertyValue_InContainer(ToyInstance, true);

    if (auto BallSerialNumber = ToyClass->FindPropertyByName(FName(TEXT("BallSerialNumber"))))
        *BallSerialNumber->ContainerPtrToValuePtr<int32>(ToyInstance) = NumTimesSummoned;

    if (auto StrokeCount = ToyClass->FindPropertyByName(FName(TEXT("StrokeCount"))))
        *StrokeCount->ContainerPtrToValuePtr<int32>(ToyInstance) = 1;

    if (auto StartedAtTeeBoxNumber = ToyClass->FindPropertyByName(FName(TEXT("StartedAtTeeBoxNumber"))))
    {
        auto B_GolfMinigame_TeeBox_C = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Game/Abilities/Toys/Golf/Minigame/B_GolfMinigame_TeeBox.B_GolfMinigame_TeeBox_C"));
        auto HoleNumber = B_GolfMinigame_TeeBox_C ? B_GolfMinigame_TeeBox_C->FindPropertyByName(FName(TEXT("HoleNumber"))) : nullptr;
        auto SphereCollision = ToyClass->FindPropertyByName(FName(TEXT("SphereCollision")));
        auto SphereCollisionComponent = SphereCollision ? *SphereCollision->ContainerPtrToValuePtr<UPrimitiveComponent*>(ToyInstance) : nullptr;

        if (HoleNumber && SphereCollisionComponent)
        {
            TArray<AActor*> OverlappingActors;
            SphereCollisionComponent->GetOverlappingActors(OverlappingActors, B_GolfMinigame_TeeBox_C);

            for (auto TeeBox : OverlappingActors)
                *StartedAtTeeBoxNumber->ContainerPtrToValuePtr<int32>(ToyInstance) = *HoleNumber->ContainerPtrToValuePtr<int32>(TeeBox);
        }
    }

    if (auto OwningPC = ToyClass->FindPropertyByName(FName(TEXT("OwningPC"))))
        *OwningPC->ContainerPtrToValuePtr<AFortPlayerController*>(ToyInstance) = this;

    return ToyInstance;
}

void AFortPlayerController::execSpawnToyInstance(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerController, execSpawnToyInstance, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortPlayerController:SpawnToyInstance"))
        .Is("xor eax, eax; ret")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortPlayerController:SpawnToyInstance"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:SpawnToyInstance"))
        .Find("setnz *; add [*+0x20], *; cmp byte ptr [0x*], 0x0; jz 0x*; mov rcx, [rbp*]; test rcx, rcx; jz 0x*; call 0x*; and qword ptr [*], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:SpawnToyInstance"))
        .Find("xor ebp, ebp")
        .Find("setnz *; add r*, r*; mov [*+0x20], r*; mov [rsi], rbp")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:SpawnToyInstance"))
        .Find("and qword ptr [*], 0x0; mov rcx, [rbp+0x*]; xor rcx, rsp")
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerController:SpawnToyInstance")));

    UClass* ToyClass = nullptr;
    TGameValue<FTransform> SpawnPosition;

    Stack.StepCompiledIn(&ToyClass);
    Stack.StepCompiledIn(&SpawnPosition);
    Stack.Code += !!Stack.Code;

    *(AActor**)Z_Param__Result = SpawnToyInstance(ToyClass, SpawnPosition.Get());
}

TArray<AActor*>& AFortPlayerController::GetActiveToyInstances()
{
    static auto ActiveToyInstances = GetClass()->FindPropertyByName(FName(TEXT("ActiveToyInstances")));

    return *ActiveToyInstances->ContainerPtrToValuePtr<TArray<AActor*>>(this);
}

TMap<UClass*, int32>& AFortPlayerController::GetToySummonCounts()
{
    static auto ToySummonCounts = GetClass()->FindPropertyByName(FName(TEXT("ToySummonCounts")));

    return *ToySummonCounts->ContainerPtrToValuePtr<TMap<UClass*, int32>>(this);
}

UFortAbilitySet* AFortPlayerController::GetPlayerAbilitySetBR() const
{
    static auto PlayerAbilitySetBR = GetClass()->FindPropertyByName(FName(TEXT("PlayerAbilitySetBR")));

    return PlayerAbilitySetBR ? PlayerAbilitySetBR->ContainerPtrToValuePtr<TSoftObjectPtr<UFortAbilitySet>>(this)->LoadSynchronous() : nullptr;
}

void AFortPlayerController::DropItemsOnPawnDestruction(AActor* DamageCauser, const FGameplayTagContainer& DeathTags, AFortPlayerPawn* DestroyedPawn, bool& bDroppedItems)
{
    DETOUR(AFortPlayerController, DropItemsOnPawnDestruction, Anchor::Hook()
        .String(TEXT("Deaths"))
        .Start()
        .Find("mov byte ptr [rsp+0x*], 0x0; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Or()
        .String(TEXT("Deaths"))
        .Start()
        .Find("mov *[r?p+0x*], *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortPlayerController::DropItemsOnPawnDestruction"))
        .Or()
        .String(TEXT("Deaths"))
        .Start()
        .Find("mov [rsp+0x20], rcx")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("AFortPlayerController::DropItemsOnPawnDestruction"))
        .Or()
        .String(TEXT("Deaths"))
        .Start()
        .Find("mov [rsp+0x20], r*; mov rcx, r*; xor edx, edx; mov r8, r*; call [r*+0x*]")
        .Find("call [r*+0x*]")
        .LogSlot(TEXT("AFortPlayerController::DropItemsOnPawnDestruction"))
        .AtCall(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto ShouldAlwaysDropItemOnDeathOrLogout = Anchor::VirtualFunction<bool (*)(AFortPlayerController*, const UFortWorldItem*, bool)>(TEXT("AFortPlayerController::ShouldAlwaysDropItemOnDeathOrLogout"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), [](const ::Anchor::FCode& Entry) { return Entry.Is("mov rcx, rdx; mov dl, r8b; jmp 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), [](const ::Anchor::FCode& Entry) { return Entry.Is("mov rcx, rdx; movzx edx, r8b; jmp 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), [](const ::Anchor::FCode& Entry) { return Entry.Is("mov rcx, rdx; mov edx, r8d; jmp 0x*"); })
        .Optional()
        .Get();

    static auto ShouldDropOrDestroyByItemType = Anchor::VirtualFunction<void (*)(AFortPlayerController*, const UFortWorldItemDefinition*, bool*, bool*)>(TEXT("AFortPlayerController::ShouldDropOrDestroyByItemType"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), [](const ::Anchor::FCode& Entry) { return Entry.Is("jmp 0x*") && ::Anchor::At(Entry.Target()).Has("mov [rsp+0x20], rsi; mov r8, *; mov rdx, *; mov rcx, *; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), [](const ::Anchor::FCode& Entry) { return Entry.Is("jmp 0x*") && ::Anchor::At(Entry.Target()).Has("mov rcx, *; mov [rsp+0x20], rsi; mov r9, *; mov r8, *; mov rdx, *; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), [](const ::Anchor::FCode& Entry) { return Entry.Is("jmp 0x*") && ::Anchor::At(Entry.Target()).Has("mov r9, *; mov r8, *; mov rcx, *; mov [rsp+0x20], rsi; mov rdx, *; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), [](const ::Anchor::FCode& Entry) { return Entry.Is("jmp 0x*") && ::Anchor::At(Entry.Target()).Has("mov r9, *; mov [rsp+0x20], rsi; mov rcx, *; mov r8, *; mov rdx, *; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), [](const ::Anchor::FCode& Entry) { return Entry.Is("jmp 0x*") && ::Anchor::At(Entry.Target()).Has("mov r9, *; mov r8, *; mov [rsp+0x20], rsi; mov rcx, *; mov rdx, *; call 0x*"); })
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), [](const ::Anchor::FCode& Entry) { return Entry.Is("jmp 0x*") && ::Anchor::At(Entry.Target()).Has("test byte ptr [r*+0x*], 0x*; jnz 0x*; mov byte ptr [r*], 0x0"); })
        .Optional()
        .Get();

    auto WorldInventory = GetWorldInventory();

    if (!WorldInventory || !DestroyedPawn)
        return;

    auto& ReplicatedEntries = WorldInventory->GetInventory().GetReplicatedEntries();
    const FVector Location = DestroyedPawn->GetActorLocation();

    for (int32 Index = ReplicatedEntries.Num() - 1; Index >= 0; Index--)
    {
        auto ItemDefinition = Cast<UFortWorldItemDefinition>(ReplicatedEntries[Index].GetItemDefinition());

        if (!ItemDefinition)
            continue;

        const FGuid ItemGuid = ReplicatedEntries[Index].GetItemGuid();
        const int32 Count = ReplicatedEntries[Index].GetCount();
        bool bShouldDrop = Count > 0 && ItemDefinition->ShouldDropOnDeath();
        bool bShouldDestroy = false;

        if (ShouldAlwaysDropItemOnDeathOrLogout && ShouldDropOrDestroyByItemType)
        {
            static auto DropAsPickup = (EWorldItemDropBehavior)StaticEnum<EWorldItemDropBehavior>()->GetValueByName(FName(TEXT("EWorldItemDropBehavior::DropAsPickup")));
            static auto DropAsPickupDestroyOnEmpty = (EWorldItemDropBehavior)StaticEnum<EWorldItemDropBehavior>()->GetValueByName(FName(TEXT("EWorldItemDropBehavior::DropAsPickupDestroyOnEmpty")));
            static auto DropAsPickupEvenWhenEmpty = (EWorldItemDropBehavior)StaticEnum<EWorldItemDropBehavior>()->GetValueByName(FName(TEXT("EWorldItemDropBehavior::DropAsPickupEvenWhenEmpty")));

            for (auto Item : WorldInventory->GetInventory().GetItemInstances())
            {
                if (Item && Item->GetItemGuid() == ItemGuid && ShouldAlwaysDropItemOnDeathOrLogout(this, Item, false))
                    bShouldDrop = true;
            }

            ShouldDropOrDestroyByItemType(this, ItemDefinition, &bShouldDrop, &bShouldDestroy);

            if (bShouldDrop && !bShouldDestroy)
            {
                const auto DropBehavior = ItemDefinition->GetDropBehavior();

                bShouldDestroy = DropBehavior != DropAsPickup && DropBehavior != DropAsPickupEvenWhenEmpty && (DropBehavior != DropAsPickupDestroyOnEmpty || Count <= 0);
            }
        }

        if (!bShouldDrop && !bShouldDestroy)
            continue;

        if (!bShouldDestroy)
        {
            FFortItemEntry DropItemEntry(ItemDefinition, Count, ReplicatedEntries[Index].GetLevel());
            DropItemEntry.GetLoadedAmmo() = ReplicatedEntries[Index].GetLoadedAmmo();
            DropItemEntry.GetDurability() = ReplicatedEntries[Index].GetDurability();
            DropItemEntry.CopyWeaponModStateFrom(ReplicatedEntries[Index]);

            if (auto Pickup = AFortPickup::CreateFromData(GetWorld(), DropItemEntry, Location, FRotator{ 0.0f, 0.0f, 0.0f }, nullptr, AFortPickupAthena::StaticClass(), nullptr, EFortPickupSourceTypeFlag::Player))
                Pickup->TossPickup(Location, DestroyedPawn, 0, true);

            bDroppedItems = true;
        }

        RemoveInventoryItem(ItemGuid, Count, true);
    }
}

void AFortPlayerController::DropItemsAsPickups(const TArray<UFortWorldItem*>& Items, AFortPawn* Pawn, AFortInventory* Inventory, AFortPlayerController* PlayerController)
{
    DETOUR(AFortPlayerController, DropItemsAsPickups, Anchor::Hook()
        .If(!DETOUR_ORIGINAL(AFortAthenaAIBotController, DropInventoryItems))
        .FieldPattern("80 ? %o 00", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
        .Optional()
        .Call()
        .Find("xor r9d, r9d; call 0x*")
        .Find("call 0x*")
        .Or()
        .FieldPattern("80 ? %o 00", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
        .Call()
        .Find("xor r9d, r9d; mov dword ptr [rsp+0x20], *; call 0x*")
        .Find("call 0x*")
        .AtCall());

    if (!Pawn)
        return;

    const FVector Location = Pawn->GetActorLocation();

    for (auto Item : Items)
    {
        if (!Item)
            continue;

        auto& ItemEntry = Item->GetItemEntry();
        FFortItemEntry DropItemEntry(ItemEntry.GetItemDefinition(), ItemEntry.GetCount(), ItemEntry.GetLevel());
        DropItemEntry.GetLoadedAmmo() = ItemEntry.GetLoadedAmmo();
        DropItemEntry.GetDurability() = ItemEntry.GetDurability();
        DropItemEntry.CopyWeaponModStateFrom(ItemEntry);

        if (auto Pickup = AFortPickup::CreateFromData(Pawn->GetWorld(), DropItemEntry, Location, FRotator{ 0.0f, 0.0f, 0.0f }, PlayerController, AFortPickupAthena::StaticClass(), nullptr, EFortPickupSourceTypeFlag::AI))
            Pickup->TossPickup(Location, Pawn, 0, true);
    }
}

void AFortPlayerController::DropAllItems(const UFortItemDefinition* IgnoreItemDef, const UFortItemDefinition* AdditionalIgnoreItemDef, bool bIgnoreBuildingMaterials)
{
    static auto WorldResource = (EFortItemType)StaticEnum<EFortItemType>()->GetValueByName(FName(TEXT("EFortItemType::WorldResource")));
    auto WorldInventory = GetWorldInventory();

    if (!WorldInventory)
        return;

    TArray<TPair<FGuid, int32>> ItemsToDrop;

    for (auto& ItemEntry : WorldInventory->GetInventory().GetReplicatedEntries())
    {
        auto ItemDefinition = ItemEntry.GetItemDefinition();

        if (ItemDefinition && ItemDefinition != IgnoreItemDef && ItemDefinition != AdditionalIgnoreItemDef && (!bIgnoreBuildingMaterials || ItemDefinition->GetItemType() != WorldResource))
            ItemsToDrop.Add({ ItemEntry.GetItemGuid(), ItemEntry.GetCount() });
    }

    for (auto& ItemToDrop : ItemsToDrop)
        ServerSpawnInventoryDrop_Implementation(ItemToDrop.Key, ItemToDrop.Value);
}

void AFortPlayerController::execDropAllItems(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerController, execDropAllItems, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortPlayerController:DropAllItems"))
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortPlayerController:DropAllItems"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerController:DropAllItems")));

    static auto Function = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:DropAllItems"));
    static auto bHasAdditionalIgnoreItemDef = Function->FindPropertyByName(FName(TEXT("AdditionalIgnoreItemDef"))) != nullptr;
    static auto bHasIgnoreBuildingMaterials = Function->FindPropertyByName(FName(TEXT("bIgnoreBuildingMaterials"))) != nullptr;
    static auto bHasSpawnPickups = Function->FindPropertyByName(FName(TEXT("bSpawnPickups"))) != nullptr;

    UFortItemDefinition* IgnoreItemDef = nullptr;
    UFortItemDefinition* AdditionalIgnoreItemDef = nullptr;
    uint32 bIgnoreBuildingMaterials = 0;
    uint32 bSpawnPickups = 0;

    Stack.StepCompiledIn(&IgnoreItemDef);

    if (bHasAdditionalIgnoreItemDef)
        Stack.StepCompiledIn(&AdditionalIgnoreItemDef);

    if (bHasIgnoreBuildingMaterials)
        Stack.StepCompiledIn(&bIgnoreBuildingMaterials);

    if (bHasSpawnPickups)
        Stack.StepCompiledIn(&bSpawnPickups);

    Stack.Code += !!Stack.Code;

    DropAllItems(IgnoreItemDef, AdditionalIgnoreItemDef, !!bIgnoreBuildingMaterials);
}

void AFortPlayerController::DropSpecificItem(const UFortItemDefinition* DropItemDef)
{
    auto WorldInventory = GetWorldInventory();

    if (!WorldInventory || !DropItemDef)
        return;

    TArray<TPair<FGuid, int32>> ItemsToDrop;

    for (auto& ItemEntry : WorldInventory->GetInventory().GetReplicatedEntries())
    {
        if (ItemEntry.GetItemDefinition() == DropItemDef)
            ItemsToDrop.Add({ ItemEntry.GetItemGuid(), ItemEntry.GetCount() });
    }

    for (auto& ItemToDrop : ItemsToDrop)
        ServerSpawnInventoryDrop_Implementation(ItemToDrop.Key, ItemToDrop.Value);
}

void AFortPlayerController::execDropSpecificItem(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPlayerController, execDropSpecificItem, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortPlayerController:DropSpecificItem"))
        .Is("ret*")
        .Or()
        .StubExec(TEXT("/Script/FortniteGame.FortPlayerController:DropSpecificItem"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPlayerController:DropSpecificItem")));

    static auto bHasSpawnPickups = ((UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:DropSpecificItem")))->FindPropertyByName(FName(TEXT("bSpawnPickups"))) != nullptr;

    UFortItemDefinition* DropItemDef = nullptr;
    uint32 bSpawnPickups = 0;

    Stack.StepCompiledIn(&DropItemDef);

    if (bHasSpawnPickups)
        Stack.StepCompiledIn(&bSpawnPickups);

    Stack.Code += !!Stack.Code;

    DropSpecificItem(DropItemDef);
}

TMulticastDelegate<void, AFortPlayerController*, const FName&, const FName&>& FFortPlayerControllerEvents::GetOnPlayerStateChangedEvent()
{
    static auto OnPlayerStateChangedEvent = Anchor::Data<TMulticastDelegate<void, AFortPlayerController*, const FName&, const FName&>*>(TEXT("FFortPlayerControllerEvents::OnPlayerStateChangedEvent"))
        .Exec(TEXT("/Script/Engine.PlayerController:ClientGotoState"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ClientGotoState"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ClientGotoState"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ClientGotoState"))
        .Find("add r*, rax; mov [r*+0x20], r*; mov rax, [r*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ClientGotoState"))
        .Has("bt eax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.PlayerController:ClientGotoState"))
        .Find("setnz *")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("mov rax, [rax+0x*]; jmp rax")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return *OnPlayerStateChangedEvent;
}

UClass* AFortPlayerController::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController"));

    return Class;
}

void AFortPlayerController::ClientReportDamagedResourceBuilding(ABuildingSMActor* BuildingSMActor, EFortResourceType PotentialResourceType, int32 PotentialResourceCount, bool bDestroyed, bool bJustHitWeakspot)
{
    static auto ClientReportDamagedResourceBuilding = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ClientReportDamagedResourceBuilding"));

    struct
    {
        ABuildingSMActor* BuildingSMActor;
        EFortResourceType PotentialResourceType;
        int32 PotentialResourceCount;
        bool bDestroyed;
        bool bJustHitWeakspot;
    } Parms{ BuildingSMActor, PotentialResourceType, PotentialResourceCount, bDestroyed, bJustHitWeakspot };

    CallRemoteFunction(ClientReportDamagedResourceBuilding, &Parms, nullptr, nullptr);
}

bool AFortPlayerController::RemoveInventoryItem(const FGuid& ItemGuid, int32 Count, bool bForceRemoveFromQuickBars)
{
    auto WorldInventory = GetWorldInventory();

    if (!WorldInventory || Count < 0)
        return false;

    auto& Inventory = WorldInventory->GetInventory();

    for (int32 Index = 0; Index < Inventory.GetReplicatedEntries().Num(); Index++)
    {
        auto& ItemEntry = Inventory.GetReplicatedEntries()[Index];

        if (ItemEntry.GetItemGuid() != ItemGuid)
            continue;

        auto ItemDefinition = ItemEntry.GetItemDefinition();

        if (ItemEntry.GetCount() > Count)
        {
            ItemEntry.SetCount(ItemEntry.GetCount() - Count);
            Inventory.MarkItemDirty(ItemEntry);

            if (bForceRemoveFromQuickBars)
                RemoveItemFromQuickBars(ItemDefinition);
        }
        else
        {
            auto WorldItemDefinition = Cast<UFortWorldItemDefinition>(ItemDefinition);
            bool bFinalStack = !bForceRemoveFromQuickBars && WorldItemDefinition && WorldItemDefinition->ShouldPersistInInventoryWhenFinalStackEmpty();

            for (int32 OtherIndex = 0; bFinalStack && OtherIndex < Inventory.GetReplicatedEntries().Num(); OtherIndex++)
                bFinalStack = OtherIndex == Index || Inventory.GetReplicatedEntries()[OtherIndex].GetItemDefinition() != ItemDefinition;

            if (bFinalStack)
            {
                ItemEntry.SetCount(0);
                Inventory.MarkItemDirty(ItemEntry);
            }
            else
            {
                RemoveItemFromQuickBars(ItemDefinition);

                Inventory.GetReplicatedEntries().RemoveAt(Index);
                Inventory.MarkArrayDirty();
                WorldInventory->ForceNetUpdate();
            }
        }

        WorldInventory->HandleInventoryLocalUpdate();

        return true;
    }

    return false;
}

void AFortPlayerController::RemoveItemFromQuickBars(UFortItemDefinition* ItemDefinition)
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .Get();

    if (bInlined)
    {
        static auto GetItemType = Anchor::VirtualFunction<uint8 (*)(const UFortItemDefinition*)>(TEXT("UFortItemDefinition::GetItemType"))
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *; add r*, r*")
            .Find("call [rax+0x*]")
            .Get();

        static auto IsQuickbarItemType = Anchor::Function<bool (*)(uint8)>(TEXT("AFortPlayerController::RemoveItemFromQuickBars item type check"))
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call [rax+0x*]")
            .Find("call 0x*")
            .Target()
            .Optional()
            .Get();

        static auto QuickbarItemTypeMax = IsQuickbarItemType ? 0 : Anchor::Offset(TEXT("AFortPlayerController::RemoveItemFromQuickBars item type check max"))
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *; add r*, r*")
            .Find("call [rax+0x*]")
            .Find("cmp al, 0x*; jnbe 0x*; mov ecx, 0x*; bt ecx, eax")
            .Imm();

        static auto QuickbarItemTypeMask = IsQuickbarItemType ? 0 : Anchor::Offset(TEXT("AFortPlayerController::RemoveItemFromQuickBars item type check mask"))
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *; add r*, r*")
            .Find("call [rax+0x*]")
            .Find("cmp al, 0x*; jnbe 0x*; mov ecx, 0x*; bt ecx, eax")
            .Find("mov ecx, 0x*")
            .Imm();

        static auto InventoryOwner = Anchor::Offset(TEXT("AFortPlayerController::RemoveItemFromQuickBars inventory owner"))
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea rdi, [r14+0x*]; mov rax, [rdi]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea rcx, [rsi+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea rcx, [r14+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea r*, [r*+0x*]; mov rax, [r*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *; add r*, r*")
            .Find("lea rcx, [r*+0x*]; mov *, *; mov rax, [rcx]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea r*, [r*+0x*]; cmp *[0x*], *; mov rax, [r*]")
            .Disp();

        static auto FindItemInstancesFromDefinition = Anchor::VirtualFunction<int32 (*)(void*, UFortItemDefinition*, TArray<UFortItem*>*)>(TEXT("IFortInventoryOwnerInterface::FindItemInstancesFromDefinition"))
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea rdi, [r14+0x*]; mov rax, [rdi]")
            .Find("mov rbx, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea r*, [r*+0x*]; mov rax, [r*]")
            .Find("mov r1?, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea r*, [r*+0x*]; cmp *[0x*], *; mov rax, [r*]")
            .Find("mov r1?, [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call [rax+0x*]", 2)
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *; add r*, r*")
            .Find("call [rax+0x*]", 2)
            .Get();

        static auto RemoveItemFromQuickBar = Anchor::VirtualFunction<void (*)(AFortPlayerController*, bool, UFortItem*, uint8, int32)>(TEXT("AFortPlayerController::RemoveItemFromQuickBars remove item"))
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("mov r9b, 0x3")
            .Find("call [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call [rax+0x*]", 3)
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call rbx")
            .Find("call [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *; add r*, r*")
            .Find("mov r9b, 0x3")
            .Find("call [rax+0x*]")
            .Get();

        static auto ItemTypeInterfaceCall = Anchor::Address()
            .Exec(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea rcx, [*+0x*]; mov rax, [rcx]; call [rax+0x*]; mov cl, al; call 0x*")
            .Optional()
            .Get();

        if (!ItemDefinition || !InventoryOwner)
            return;

        uint8 ItemType;

        if (ItemTypeInterfaceCall)
        {
            static auto ItemTypeInterfaceOffset = ::Anchor::At(ItemTypeInterfaceCall).Disp();
            static auto ItemTypeSlot = ::Anchor::At(ItemTypeInterfaceCall).Find("call [rax+0x*]").Disp();

            auto ItemTypeInterface = (const uint8*)ItemDefinition + ItemTypeInterfaceOffset;

            ItemType = (*(uint8 (**)(const void*))(*(const uint8* const*)ItemTypeInterface + ItemTypeSlot))(ItemTypeInterface);
        }
        else
        {
            ItemType = GetItemType(ItemDefinition);
        }

        if (IsQuickbarItemType ? !IsQuickbarItemType(ItemType) : (ItemType > QuickbarItemTypeMax || !((QuickbarItemTypeMask >> ItemType) & 1)))
            return;

        static auto ItemVariantHandleStruct = StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.ItemVariantHandle"));

        TArray<UFortItem*> Items;
        alignas(8) uint8 ItemVariantHandle[0x20] = {};
        *(UFortItemDefinition**)ItemVariantHandle = ItemDefinition;

        if (FindItemInstancesFromDefinition((uint8*)this + InventoryOwner, ItemVariantHandleStruct ? (UFortItemDefinition*)ItemVariantHandle : ItemDefinition, &Items) <= 0)
            return;

        for (auto Item : Items)
            RemoveItemFromQuickBar(this, true, Item, 3, -2);

        return;
    }

    static auto RemoveItemFromQuickBars = Anchor::Function<void (*)(AFortPlayerController*, UFortItemDefinition*)>(TEXT("AFortPlayerController::RemoveItemFromQuickBars"))
        .Native(TEXT("/Script/FortniteGame.FortPlayerController:RemoveItemFromQuickBars"))
        .Get();

    RemoveItemFromQuickBars(this, ItemDefinition);
}

AFortQuickBars* AFortPlayerController::GetQuickBars()
{
    static auto QuickBars = GetClass()->FindPropertyByName(FName(TEXT("QuickBars")));

    return QuickBars ? *QuickBars->ContainerPtrToValuePtr<AFortQuickBars*>(this) : nullptr;
}

void AFortPlayerController::SetQuickBars(AFortQuickBars* InQuickBars)
{
    static auto QuickBars = GetClass()->FindPropertyByName(FName(TEXT("QuickBars")));

    *QuickBars->ContainerPtrToValuePtr<AFortQuickBars*>(this) = InQuickBars;
}

UFortControllerComponent_Interaction* AFortPlayerController::GetInteractionComponent()
{
    static auto InteractionComponent = StaticClass()->FindPropertyByName(FName(TEXT("InteractionComponent")));

    return InteractionComponent ? *InteractionComponent->ContainerPtrToValuePtr<UFortControllerComponent_Interaction*>(this) : nullptr;
}

AFortInventory*& AFortPlayerController::GetWorldInventory()
{
    static auto WorldInventory = GetClass()->FindPropertyByName(FName(TEXT("WorldInventory")));

    return *WorldInventory->ContainerPtrToValuePtr<AFortInventory*>(this);
}

void AFortPlayerController::SetWorldInventory(AFortInventory* InWorldInventory)
{
    static auto WorldInventory = GetClass()->FindPropertyByName(FName(TEXT("WorldInventory")));
    static auto FortInventoryInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortInventoryInterface"));

    if (WorldInventory->GetSize() == sizeof(FScriptInterface))
    {
        auto ScriptInterface = WorldInventory->ContainerPtrToValuePtr<FScriptInterface>(this);

        ScriptInterface->SetObject(InWorldInventory);
        ScriptInterface->SetInterface(InWorldInventory ? InWorldInventory->GetInterfaceAddress(FortInventoryInterface) : nullptr);

        return;
    }

    *WorldInventory->ContainerPtrToValuePtr<AFortInventory*>(this) = InWorldInventory;
}

UClass* AFortPlayerController::GetWorldInventoryClass()
{
    static auto WorldInventoryClass = GetClass()->FindPropertyByName(FName(TEXT("WorldInventoryClass")));

    return *WorldInventoryClass->ContainerPtrToValuePtr<UClass*>(this);
}

AFortPlayerController*& AFortPlayerController::GetLastDamager()
{
    static auto LastDamager = GetClass()->FindPropertyByName(FName(TEXT("LastDamager")));

    return *LastDamager->ContainerPtrToValuePtr<AFortPlayerController*>(this);
}

AFortPlayerController*& AFortPlayerController::GetLastFallInstigator()
{
    static auto LastFallInstigator = GetClass()->FindPropertyByName(FName(TEXT("LastFallInstigator")));

    return *LastFallInstigator->ContainerPtrToValuePtr<AFortPlayerController*>(this);
}

UFortRegisteredPlayerInfo*& AFortPlayerController::GetMyPlayerInfo()
{
    static auto MyPlayerInfo = GetClass()->FindPropertyByName(FName(TEXT("MyPlayerInfo")));

    return *MyPlayerInfo->ContainerPtrToValuePtr<UFortRegisteredPlayerInfo*>(this);
}

void AFortPlayerController::ServerCreateBuildingActor_Implementation(FBuildingClassData BuildingClassData, const TGameValue<FVector>& GameBuildLoc, const TGameValue<FRotator>& GameBuildRot, bool bMirrored)
{
    ServerCreateBuildingActorInternal(BuildingClassData, GameBuildLoc, GameBuildRot, bMirrored, 0.0f, false, false, false);
}

ABuildingSMActor* AFortPlayerController::ServerCreateBuildingActorInternal(FBuildingClassData BuildingClassData, const TGameValue<FVector>& GameBuildLoc, const TGameValue<FRotator>& GameBuildRot, bool bMirrored, float SyncKey, bool bForceOverrideInteractBuildCheck, bool bIgnoreCostCheck, bool bIgnoreBuildingValidityCheck)
{
    DETOUR(AFortPlayerController, ServerCreateBuildingActorInternal, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco")))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call [*+0x*]", 2)
        .LogSlot(TEXT("AFortDecoTool::ServerCreateBuildingAndSpawnDeco_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("movss [rsp+0x28], xmm0; mov byte ptr [rsp+0x20], 0x0; call 0x*; test rax, rax")
        .Find("call 0x*")
        .IsTarget("xor eax, eax; ret*")
        .Optional()
        .AtCall(), Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap")))
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call [*+0x*]", 2)
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool_ContextTrap"))
        .Find("movss [rsp+0x28], xmm0; mov byte ptr [rsp+0x20], 0x0; call 0x*; test rax, rax")
        .Find("call 0x*")
        .IsTarget("xor eax, eax; ret*")
        .Optional()
        .AtCall());

    FVector BuildLoc = GameBuildLoc.Get();
    FRotator BuildRot = GameBuildRot.Get();

    static auto bHasBuildChecks = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortDecoTool:ServerCreateBuildingAndSpawnDeco"))
        .Find("call [*+0x*]", 2)
        .Entry(TEXT("/Script/FortniteGame.Default__FortDecoTool"))
        .Find("mov *[rsp+0x40], *")
        .Or()
        .At(DETOUR_ORIGINAL(AFortDecoTool, ServerCreateBuildingAndSpawnDeco_Implementation))
        .Get();

    bForceOverrideInteractBuildCheck = bHasBuildChecks && bForceOverrideInteractBuildCheck;
    bIgnoreCostCheck = bHasBuildChecks && bIgnoreCostCheck;
    bIgnoreBuildingValidityCheck = bHasBuildChecks && bIgnoreBuildingValidityCheck;

    static auto UpgradeLevel = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingClassData")))->FindPropertyByName(FName(TEXT("UpgradeLevel")));
    int32 BuildingLevel = 0;

    memcpy(&BuildingLevel, UpgradeLevel->ContainerPtrToValuePtr<void>(&BuildingClassData), UpgradeLevel->GetSize());

    BuildingClassData.UpgradeLevel = BuildingLevel;

    if (!ValidateBuildingClassData(BuildingClassData) || !BuildingClassData.BuildingClass)
        return nullptr;

    auto BuildingClass = BuildingClassData.BuildingClass;

    if (!BuildingClass->IsChildOf(ABuildingSMActor::StaticClass()))
        return nullptr;

    if (!bForceOverrideInteractBuildCheck && !CanPerformNativeAction(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Action.Player.InteractBuild")))))
        return nullptr;

    const bool bBuildingRestricted = IsBuildingRestricted(BuildingClassData, BuildLoc, BuildRot);
    TArray<ABuildingActor*> ExistingBuildings;
    auto MarkerOptionalAdjustment = EFortBuildPreviewMarkerOptionalAdjustment::None;
    bool bCanAfford = false;
    auto QueryResults = EFortStructuralGridQueryResults::CanAdd;

    if (!bBuildingRestricted)
    {
        bCanAfford = bIgnoreCostCheck || CanAffordToPlaceBuildableClass(BuildingClassData, MarkerOptionalAdjustment);

        const bool bHasRequiredBuildingLevel = HasRequiredBuildingLevel(BuildingClassData);
        const FVector OldBuildLoc = BuildLoc;
        const FRotator OldBuildRot = BuildRot;

        QueryResults = CanPlaceBuildableClassInStructuralGrid(BuildingClass, BuildLoc, BuildRot, bMirrored, &ExistingBuildings, MarkerOptionalAdjustment);

        if (!BuildLoc.Equals(OldBuildLoc) || !BuildRot.Equals(OldBuildRot))
        {
            UE_LOG(LogFort, Warning, TEXT("ServerCreateBuildingActor_Implementation() yielded different build location after calling CanPlaceBuildableClassInStructuralGrid() - X=%3.3f Y=%3.3f Z=%3.3f P=%f Y=%f R=%f  to  X=%3.3f Y=%3.3f Z=%3.3f P=%f Y=%f R=%f"), OldBuildLoc.X, OldBuildLoc.Y, OldBuildLoc.Z, OldBuildRot.Pitch, OldBuildRot.Yaw, OldBuildRot.Roll, BuildLoc.X, BuildLoc.Y, BuildLoc.Z, BuildRot.Pitch, BuildRot.Yaw, BuildRot.Roll);
        }

        if (bCanAfford && bHasRequiredBuildingLevel && QueryResults == EFortStructuralGridQueryResults::CanAdd)
        {
            for (auto ExistingBuilding : ExistingBuildings)
            {
                if (ExistingBuilding && ExistingBuilding->GetDestroyOnPlayerBuildingPlacement())
                    ExistingBuilding->Die(FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Effect.InstantDeath.StructuralSupport"))), nullptr, nullptr, nullptr);
            }

            static auto bDeferConstruction = Anchor::Exists()
                .String(TEXT("Failed to remove item %s during pay building costs, item duplicated!"))
                .Caller()
                .FindCall(Anchor::Address()
                    .Native(TEXT("/Script/Engine.GameplayStatics:FinishSpawningActor"))
                    .Get())
                .Or()
                .String(TEXT("AFortAthenaAIBotController::TryBuildConstructionInternal: BuildPreviewMarkerExtraPiece didn't build when we tried."))
                .Start()
                .FindCall(Anchor::Address()
                    .Native(TEXT("/Script/Engine.GameplayStatics:FinishSpawningActor"))
                    .Get())
                .Or()
                .String(TEXT("AFortPlayerController::ServerCreateBuildingActor_Implementation: BuildPreviewMarkerExtraPiece didn't build when we tried."))
                .Start()
                .FindCall(Anchor::Address()
                    .Native(TEXT("/Script/Engine.GameplayStatics:FinishSpawningActor"))
                    .Get())
                .Get();

            const FTransform SpawnTransform(BuildRot, BuildLoc, FVector(1.0f, 1.0f, 1.0f));
            ABuildingSMActor* BuildingActor = nullptr;

            if (bDeferConstruction)
            {
                BuildingActor = (ABuildingSMActor*)UGameplayStatics::BeginDeferredActorSpawnFromClass(this, BuildingClass->IsChildOf(ABuildingActor::StaticClass()) ? BuildingClass : nullptr, SpawnTransform, ESpawnActorCollisionHandlingMethod::AlwaysSpawn, nullptr);
            }
            else
            {
                FActorSpawnParameters SpawnParameters;
                SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

                BuildingActor = (ABuildingSMActor*)GetWorld()->SpawnActor(BuildingClass->IsChildOf(ABuildingActor::StaticClass()) ? BuildingClass : nullptr, &BuildLoc, &BuildRot, SpawnParameters);
            }

            if (!BuildingActor)
                return nullptr;

            BuildingActor->SetCurrentBuildingLevel(BuildingClassData.UpgradeLevel);
            BuildingActor->SetMirrored(bMirrored);
            BuildingActor->InitializeBuildingActor(EFortBuildingInitializationReason::Spawned, GetWorldPlayerId(), nullptr, nullptr, false);
            BuildingActor->PostInitializeSpawnedBuildingActor(EFortBuildingInitializationReason::Spawned);

            if (bDeferConstruction)
                UGameplayStatics::FinishSpawningActor(BuildingActor, SpawnTransform);

            UFortAnalytics::FireEvent_BuildingAction(this, TEXT("Create"), BuildingActor, bIgnoreCostCheck ? 0 : PayBuildableClassPlacementCost(BuildingClassData));

            if (auto GameMode = Cast<AFortGameMode>(GetWorld()->GetAuthGameMode()))
                GameMode->OnPlayerCreatedBuilding(this, BuildingActor);

            if (auto MyFortPawn = GetMyFortPawn())
            {
                UFortAIFunctionLibrary::MakeNoiseEventAtLocation(MyFortPawn, 1000.0f, BuildingActor->GetActorLocation());

                MyFortPawn->OnBlueprintPlace();

                if (auto BuildingTool = Cast<AFortWeap_BuildingTool>(MyFortPawn->GetCurrentWeapon()))
                    BuildingTool->PlayWeaponFireFX(false);
            }

            return BuildingActor;
        }
    }

    static auto BuildingIsRestrictedText = Anchor::Data<const FText*>(TEXT("BuildingIsRestrictedText"))
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov dword ptr [rdx+0x8], 0xffffffff")
        .Find("cmp byte ptr [rsi+0x*], 0x0; jnz 0x*")
        .FirstOf("mov rcx, [0x*]", "lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea rdx, [0x*]; lea rcx, *; call 0x*")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov rax, [0x*]; mov [*], rax; mov rax, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Find("lea rdx, [0x*]; lea rcx, *; call 0x*")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov rcx, [0x*]; mov r*, [rsp+0x*]; cmp r*, rcx")
        .Target()
        .Get();

    static auto UnableToAfford = Anchor::Data<const FText*>(TEXT("UnableToAfford"))
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .TryCall("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("movzx *, byte ptr [rax+0x*]; call 0x*; mov rcx, rax; lea rdx, *; mov r8d, *; call 0x*")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rbp-0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx *, byte ptr [rax+0x*]; call 0x*; mov rcx, rax; lea rdx, *; mov r8d, *; call 0x*")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rbp-0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx r8d, byte ptr [rax+0x*]; call 0x*; lea rdx, [0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rbp-0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx *, byte ptr [rax+0x*]; call 0x*; mov rcx, rax; call 0x*; mov r8d, *; lea rdx, *; mov rcx, rax; call 0x*")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Call()
        .Find("movzx r8d, byte ptr [rax+0x*]; call 0x*; lea rdx, [0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx r8d, byte ptr [rax+0x*]; call 0x*; mov r8b, 0x1; lea rdx, [0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx r8d, byte ptr [rax+0x*]; call 0x*; mov r8b, 0x1; lea rdx, [0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; mov [rsp+0x20], al; lea rdx, [rsp+0x*]; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx r8d, byte ptr [rax+0x*]; call 0x*; mov r8b, 0x1; lea rdx, [0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Pattern("44 0F B6 80 ? ? 00 00 E8 ? ? ? ? 48 8D 15 ? ? ? ? 4C 8B E0 48 8D 4D ? E8")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx *, byte ptr [rax+0x*]; call 0x*; mov rcx, rax; call 0x*; mov r8d, *; lea rdx, *; mov rcx, rax; call 0x*")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov [rsp+0x20], al; lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx r8d, byte ptr [rax+0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx r8d, byte ptr [rax+0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea r9, [*]; mov [rsp+0x20], al; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx r8d, byte ptr [rax+0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; mov [rsp+0x20], al; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx r8d, byte ptr [rax+0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov [rsp+0x20], al; lea r8, [rsp+0x*]; lea rdx, [rsp+0x*]; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("movzx r8d, byte ptr [rax+0x*]")
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov [rsp+0x20], al; lea rdx, [rsp+0x*]; lea r8, [rsp+0x*]; lea r9, [rsp+0x*]; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("lea rdx, [0x*]; mov r8b, 0x1; call 0x*")
        .Target()
        .Get();

    FText Message;

    if (!bBuildingRestricted)
        Message = GetErrorMessageFromStructuralQuery(QueryResults);
    else if (BuildingIsRestrictedText)
        Message = *BuildingIsRestrictedText;

    if (Message.IsEmpty() && UnableToAfford)
    {
        auto BuildingSMActor = (ABuildingSMActor*)BuildingClass->GetDefaultObject();

        Message = FText::Format(FTextFormat(*UnableToAfford), FFormatArgumentValue(UFortGameData::Get()->GetBuildingResourceName(BuildingSMActor->GetResourceType())));
    }

    if (!Message.IsEmpty())
        ClientSendMessage(Message);

    TriggerUIFeedbackEvent(!bBuildingRestricted && !bCanAfford ? FName(TEXT("BuildPreviewUnableToAfford")) : FName(TEXT("BuildPreviewUnableToPlace")));

    return nullptr;
}

void AFortPlayerController::ServerCreateBuildingActor_Implementation(const FCreateBuildingActorData& CreateBuildingData)
{
    auto GameState = Cast<AFortGameStateZone>(GetWorld()->GetGameState());
    auto BuildingClassData = CreateBuildingData.GetBuildingClassData(GameState);

    if (Config::bLogReplication)
    {
        UE_LOG(LogVelora, Log, TEXT("ServerCreateBuildingActor %s class %s game state %d"), *GetName(), BuildingClassData.BuildingClass ? *BuildingClassData.BuildingClass->GetName() : TEXT("None"), (int32)(GameState != nullptr));
    }

    if (!GameState)
        return;

    ServerCreateBuildingActor_Implementation(BuildingClassData, CreateBuildingData.GetBuildLoc(), CreateBuildingData.GetBuildRot(), CreateBuildingData.GetMirrored());
}

void AFortPlayerController::ServerBeginEditingBuildingActor_Implementation(ABuildingSMActor* BuildingActorToEdit)
{
    if (!BuildingActorToEdit || !GetMyFortPawn() || !BuildingActorToEdit->CanBePlayerEdited(this))
        return;

    auto PlayerState = GetPlayerState();

    if (!PlayerState)
        return;

    BuildingActorToEdit->SetEditingPlayer(Cast<AFortPlayerStateZone>(PlayerState));

    auto EditToolItemDefinition = UFortGameData::Get()->GetEditToolItem();
    auto EditToolItem = K2_FindExistingItemForDefinition(EditToolItemDefinition, false);

    if (EditToolItem && EditToolItemDefinition && EditToolItemDefinition->ServerExecute((UFortWorldItem*)EditToolItem, this))
    {
        if (auto EditTool = Cast<AFortWeap_EditingTool>(GetMyFortPawn()->GetCurrentWeapon()))
            EditTool->SetEditActor(BuildingActorToEdit);
    }
}

void AFortPlayerController::ServerEditBuildingActor_Implementation(ABuildingSMActor* BuildingActorToEdit, UClass* NewBuildingClass, uint8 RotationIterations, bool bMirrored)
{
    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [rbp-0x*]; mov r9b, *; mov [rsp+0x20], *; mov rcx, *; call rbx")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [rbp-0x*]; mov r9b, *; mov [rsp+0x20], *; mov rcx, *; call rdi")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [rbp-0x*]; mov r9b, *; mov rcx, *; mov [rsp+0x20], *; call rbx")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("mov rcx, *; mov r9b, *; lea r8, [rbp-0x*]; mov [rsp+0x20], *; call rbx")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [rbp-0x*]; *; mov [rsp+0x20], *; call r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [rbp-0x*]; *; *; mov [rsp+0x20], *; call r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [rbp-0x*]; *; *; *; mov [rsp+0x20], *; call r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("lea r8, [rbp-0x*]; mov [rsp+0x20], *; call r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("add [*+0x20], *")
        .Find("mov [rsp+0x20], *; lea r8, [rbp-0x*]; mov r9b, *; mov rcx, *; call r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerEditBuildingActor"))
        .Find("lea r8, [rsp+0x*]; mov [r8], rax; mov rdx, [*]; mov rax, [r*]; test *, *; setnz *; mov rcx, *; call [rax+0x*]")
        .Get();

    if (bClassByAddress && NewBuildingClass)
        NewBuildingClass = *(UClass**)NewBuildingClass;

    if (!BuildingActorToEdit || !BuildingActorToEdit->GetWorld() || (APlayerState*)BuildingActorToEdit->GetEditingPlayer() != GetPlayerState() || BuildingActorToEdit->GetDestroyed())
        return;

    BuildingActorToEdit->SetEditingPlayer(nullptr);
    BuildingActorToEdit->ReplaceBuildingActor(EBuildingReplacementType::BRT_Edited, NewBuildingClass, BuildingActorToEdit->GetCurrentBuildingLevel(), RotationIterations, bMirrored, this);

    UFortAnalytics::FireEvent_BuildingAction(this, TEXT("Edit"), BuildingActorToEdit, 0);

    if (auto GameMode = Cast<AFortGameMode>(GetWorld()->GetAuthGameMode()))
        GameMode->OnPlayerEditedBuilding(this, BuildingActorToEdit);
}

void AFortPlayerController::ServerEndEditingBuildingActor_Implementation(ABuildingSMActor* BuildingActorToStopEditing)
{
    if (!BuildingActorToStopEditing || !GetMyFortPawn() || (APlayerState*)BuildingActorToStopEditing->GetEditingPlayer() != GetPlayerState() || BuildingActorToStopEditing->GetDestroyed())
        return;

    BuildingActorToStopEditing->SetEditingPlayer(nullptr);

    auto EditToolItemDefinition = UFortGameData::Get()->GetEditToolItem();
    auto EditToolItem = K2_FindExistingItemForDefinition(EditToolItemDefinition, false);

    if (EditToolItem && EditToolItemDefinition && EditToolItemDefinition->ServerExecute((UFortWorldItem*)EditToolItem, this))
    {
        if (auto EditTool = Cast<AFortWeap_EditingTool>(GetMyFortPawn()->GetCurrentWeapon()))
            EditTool->SetEditActor(nullptr);
    }
}

void AFortPlayerController::ServerRepairBuildingActor_Implementation(ABuildingSMActor* BuildingActorToRepair)
{
    if (!BuildingActorToRepair || !BuildingActorToRepair->GetWorld())
        return;

    static auto NoEditPermissionText = Anchor::Data<const FText*>(TEXT("NoEditPermissionText"))
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("or bl, al; jz 0x*; test al, al; jz 0x*; cmp qword ptr [*], 0x0; jz 0x*")
        .Find("jz 0x*")
        .Target()
        .FirstOf("mov rcx, [0x*]", "lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("mov rax, [0x*]; mov [rsp+0x*], rax; mov rax, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("mov rax, [0x*]; mov [*], rax; mov rax, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("mov rax, [0x*]; mov [*], rax; mov rax, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("mov rcx, [0x*]; mov r*, [rsp+0x*]; cmp r*, rcx")
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("mov rcx, [0x*]; mov r*, [rbp-0x*]; cmp r*, rcx")
        .Target()
        .Get();

    static auto BuildingLocked = Anchor::Data<const FText*>(TEXT("BuildingLocked"))
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("or bl, al; jz 0x*; test al, al; jz 0x*; cmp qword ptr [*], 0x0; jz 0x*")
        .FirstOf("mov rcx, [0x*]", "lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("lea rdx, [0x*]", 2)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("mov rax, [0x*]; mov [rsp+0x*], rax; mov rax, [0x*]", 2)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("mov rax, [0x*]; mov [*], rax; mov rax, [0x*]", 2)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("lea rdx, [0x*]", 2)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("mov rax, [0x*]; mov [*], rax; mov rax, [0x*]", 2)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("mov rcx, [0x*]; mov r*, [rsp+0x*]; cmp r*, rcx", 2)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("mov rcx, [0x*]; mov r*, [rbp-0x*]; cmp r*, rcx", 2)
        .Target()
        .Get();

    static auto UnableToAffordRepair = Anchor::Data<const FText*>(TEXT("UnableToAffordRepair"))
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("or bl, al; jz 0x*; test al, al; jz 0x*; cmp qword ptr [*], 0x0; jz 0x*")
        .Find("mov rdx, *; call [rax+0x*]; test al, al; jnz 0x*")
        .FirstOf("mov rcx, [0x*]", "lea rdx, [0x*]")
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("lea rdx, [0x*]", 3)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("mov rax, [0x*]; mov [rsp+0x*], rax; mov rax, [0x*]", 3)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("mov rax, [0x*]; mov [*], rax; mov rax, [0x*]", 3)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("lea rdx, [0x*]", 3)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("mov rax, [0x*]; mov [*], rax; mov rax, [0x*]", 3)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("mov rcx, [0x*]; mov r*, [rsp+0x*]; cmp r*, rcx", 3)
        .Target()
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("mov rcx, [0x*]; mov r*, [rbp-0x*]; cmp r*, rcx", 3)
        .Target()
        .Get();

    const bool bNeedsRepair = BuildingActorToRepair->NeedsRepair();
    const FRotator Rotation = BuildingActorToRepair->GetActorRotation();
    const FVector Location = BuildingActorToRepair->GetActorLocation();
    const bool bHasPermissionToEditWorld = HasPermissionToEditWorld(BuildingActorToRepair, Location, Rotation);

    if (!bNeedsRepair && !bHasPermissionToEditWorld)
    {
        if (NoEditPermissionText)
            ClientSendMessage(*NoEditPermissionText);

        TriggerUIFeedbackEvent(FName(TEXT("BuildPreviewUnableToPlace")));
        return;
    }

    if ((!bNeedsRepair || bHasPermissionToEditWorld) && BuildingActorToRepair->IsBeingEdited())
    {
        if (BuildingLocked)
            ClientSendMessage(*BuildingLocked);

        TriggerUIFeedbackEvent(FName(TEXT("BuildPreviewUnableToPlace")));
        return;
    }

    if (!bNeedsRepair)
        return;

    if (!CanAffordToRepair(BuildingActorToRepair))
    {
        if (UnableToAffordRepair)
            ClientSendMessage(*UnableToAffordRepair);

        TriggerUIFeedbackEvent(FName(TEXT("BuildPreviewUnableToAfford")));
        return;
    }

    BuildingActorToRepair->RepairBuilding(this, PayBuildingRepairCost(BuildingActorToRepair));

    if (auto GameMode = Cast<AFortGameMode>(GetWorld()->GetAuthGameMode()))
        GameMode->OnPlayerRepairedBuilding(this, BuildingActorToRepair);

    if (auto MyFortPawn = GetMyFortPawn())
        UFortAIFunctionLibrary::MakeNoiseEventAtLocation(MyFortPawn, 1000.0f, BuildingActorToRepair->GetActorLocation());

    static auto bStartRepairSound = GetClass()->FindPropertyByName(FName(TEXT("StartRepairSound"))) != nullptr;

    if (auto StartRepairSound = bStartRepairSound ? GetStartRepairSound().LoadSynchronous() : nullptr)
        UFortKismetLibrary::BroadcastSoundAtLocation(this, (USoundBase*)StartRepairSound, BuildingActorToRepair->GetActorLocation(), 1.0f, 1.0f);
}

bool AFortPlayerController::ValidateBuildingClassData(FBuildingClassData& BuildingClassData) const
{
    if (!BuildingClassData.BuildingClass || !BuildingClassData.BuildingClass->IsChildOf(ABuildingSMActor::StaticClass()))
        return false;

    auto BuildingSMActor = (ABuildingSMActor*)BuildingClassData.BuildingClass->GetDefaultObject();

    if (!BuildingSMActor)
        return false;

    if (BuildingSMActor->GetCurrentBuildingLevel() <= 0)
        return true;

    auto GameState = Cast<AFortGameStateZone>(GetWorld()->GetGameState());

    if (!GameState)
        return false;

    FPlayerBuildableClassFilter Filter{ BuildingSMActor->GetResourceType(), BuildingSMActor->GetBuildingType(), 0, BuildingSMActor->GetEditModePatternData() };
    TArray<UClass*> BuildingClasses;

    GameState->GetPlayerBuildableClasses(BuildingClasses, Filter);

    if (BuildingClasses.Num() == 0)
    {
        Filter.EditModePatternData = nullptr;
        GameState->GetPlayerBuildableClasses(BuildingClasses, Filter);
    }

    auto BuildingClass = BuildingClasses.Num() > 0 && BuildingClasses[0] && BuildingClasses[0]->IsChildOf(ABuildingActor::StaticClass()) ? BuildingClasses[0] : nullptr;

    if (!BuildingClass || !BuildingClass->IsChildOf(ABuildingSMActor::StaticClass()))
        return false;

    BuildingClassData.PreviousBuildingLevel = -1;
    BuildingClassData.UpgradeLevel = 0;
    BuildingClassData.BuildingClass = BuildingClass;

    return true;
}

bool AFortPlayerController::CanPerformNativeAction(const FGameplayTag& ActionTag) const
{
    static auto CanPerformNativeAction = Anchor::VirtualFunction<bool (*)(const AFortPlayerController*, const FGameplayTag&)>(TEXT("AFortPlayerController::CanPerformNativeAction"))
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("call 0x*; mov rcx, *; lea rdx, [rax+0x*]; call [*]")
        .Find("call [*]")
        .SlotOrLastImm(this, "add *, 0x*")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("call 0x*; mov *, 0x*; mov rcx, *; lea rdx, [*+rax*1]; call [*]")
        .Find("call [*]")
        .SlotOrLastImm(this, "add *, 0x*")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov *, [rax+0x*]; call 0x*; mov *, 0x*; mov rcx, *; lea rdx, [*+rax*1]; call r*")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov *, [rax+0x*]; call 0x*; mov rcx, *; lea rdx, [rax+0x*]; call r*")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov *, [rax+0x*]; call 0x*; lea rdx, [rax+0x*]; mov rcx, *; call r*")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Find("mov *, [rax+0x*]; call 0x*; mov rcx, *; lea rdx, [rax+0x*]; call r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:CanPerformNativeAction"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea rdx, [0x*]; mov rcx, *; call [rax+0x*]; test al, al; jz 0x*")
        .Find("call [rax+0x*]")
        .Get();

    return CanPerformNativeAction(this, ActionTag);
}

bool AFortPlayerController::IsBuildingRestricted(const FBuildingClassData& BuildingClassData, const FVector& BuildLoc, const FRotator& BuildRot) const
{
    static auto IsBuildingRestricted = Anchor::VirtualFunction<bool (*)(const AFortPlayerController*, const FBuildingClassData&, const TGameValue<FVector>&, const TGameValue<FRotator>&)>(TEXT("AFortPlayerController::IsBuildingRestricted"))
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; mov rcx, *; call r10; mov *, al")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; lea *, *; mov rcx, *; call r10")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; mov rcx, *; call r10")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; lea *, *; lea *, *; mov rcx, *; call r10")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; mov rcx, *; call r10; lea rcx, [*]; mov *, al")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call [*+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; mov rcx, *; call r10; movzx *, al")
        .Get();

    return IsBuildingRestricted(this, BuildingClassData, BuildLoc, BuildRot);
}

bool AFortPlayerController::HasRequiredBuildingLevel(const FBuildingClassData& BuildingClassData) const
{
    if (!BuildingClassData.BuildingClass || !BuildingClassData.BuildingClass->IsChildOf(ABuildingSMActor::StaticClass()))
        return false;

    auto BuildingSMActor = (ABuildingSMActor*)BuildingClassData.BuildingClass->GetDefaultObject();

    if (!BuildingSMActor)
        return false;

    return HasRequiredBuildingLevel(BuildingClassData.UpgradeLevel, BuildingSMActor->GetResourceType());
}

bool AFortPlayerController::HasRequiredBuildingLevel(int32 BuildingLevel, EFortResourceType ResourceType) const
{
    static auto HasRequiredBuildingLevel = Anchor::VirtualFunction<bool (*)(const AFortPlayerController*, int32, EFortResourceType)>(TEXT("AFortPlayerController::HasRequiredBuildingLevel"))
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; mov rcx, *; call r10; mov *, al")
        .SlotShift(this, sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; lea *, *; mov rcx, *; call r10")
        .SlotShift(this, sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; mov rcx, *; call r10")
        .SlotShift(this, sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; lea *, *; lea *, *; mov rcx, *; call r10")
        .SlotShift(this, sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; mov rcx, *; call r10; lea rcx, [*]; mov *, al")
        .LogSlot(TEXT("AFortPlayerController::IsBuildingRestricted"))
        .SlotShift(this, sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; lea *, *; mov rcx, *; call r10")
        .LogSlot(TEXT("AFortPlayerController::IsBuildingRestricted"))
        .SlotShift(this, sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortPlayerController::IsBuildingRestricted"))
        .SlotShift(this, sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; mov rcx, *; call r10; movzx *, al")
        .LogSlot(TEXT("AFortPlayerController::IsBuildingRestricted"))
        .SlotShift(this, sizeof(void*))
        .Get();

    return HasRequiredBuildingLevel(this, BuildingLevel, ResourceType);
}

bool AFortPlayerController::CanAffordToPlaceBuildableClass(FBuildingClassData BuildingClassData, EFortBuildPreviewMarkerOptionalAdjustment MarkerOptionalAdjustment) const
{
    static auto CanAffordAfterRestricted = Anchor::VirtualFunction<bool (*)(const AFortPlayerController*, FBuildingClassData, EFortBuildPreviewMarkerOptionalAdjustment)>(TEXT("AFortPlayerController::CanAffordToPlaceBuildableClass after the restricted check"))
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("call rbx; test al, al")
        .Last("mov r8b, [rbp+0x*]")
        .Last("mov rbx, [rax+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov [rsp+0x20], al; lea rdx, [rsp+0x*]; lea r8, [rsp+0x*]; lea r9, [rsp+0x*]; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rdi, rdx; mov r8d, *; call [rax+0x*]; mov ebp, eax")
        .Find("call [rax+0x*]")
        .Optional()
        .Get();

    if (CanAffordAfterRestricted)
        return CanAffordAfterRestricted(this, BuildingClassData, MarkerOptionalAdjustment);

    static auto CanAffordToPlaceBuildableClass = Anchor::VirtualFunction<bool (*)(const AFortPlayerController*, FBuildingClassData)>(TEXT("AFortPlayerController::CanAffordToPlaceBuildableClass"))
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Call()
        .Find("call [*+0x*]; mov [rsp+0x*], al")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rbp-0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov r8, [*]; lea rdx, [rbp-0x*]; mov rcx, *; movdqa [rbp-0x*], xmm6; call [r8+0x*]")
        .Find("call [r8+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rbp-0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov r8, [rcx+0x*]; mov rcx, *; call r8")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Call()
        .Find("mov r8, [rcx+0x*]; mov rcx, *; call r8")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Call()
        .Find("lea rdx, [rbp-0x*]; movaps xmm6, [rsp+0x*]; mov rcx, *; movdqa [rbp-0x*], xmm6; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; call 0x*; mov rdx, rax; mov rcx, *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; call 0x*; mov rdx, rax; mov rcx, *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; mov [rsp+0x20], al; lea rdx, [rsp+0x*]; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; call 0x*; mov r8b, [rbp+0x*]; mov rdx, rax; mov rcx, *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea rdx, [0x*]; lea rcx, *; call 0x*")
        .Find("call [*+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Call()
        .Find("lea rdx, [rbp-0x*]; movaps xmm6, [rsp+0x*]; mov rcx, *; movdqa [rbp-0x*], xmm6; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; *; mov r8b, [rbp+0x*]; *; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; mov r8b, [rbp+0x*]; *; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; mov r8b, [rbp+0x*]; *; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; mov r8b, [rbp+0x*]; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov r8, [*]; lea rdx, [rbp-0x*]; mov rcx, *; movdqa [rbp-0x*], xmm6; call [r8+0x*]")
        .Find("call [r8+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; mov r8b, [rbp+0x*]; *; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; *; mov r8b, [rbp+0x*]; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; *; *; mov r8b, [rbp+0x*]; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("call rbx; test al, al")
        .Last("mov rbx, [rax+0x*]")
        .Get();

    static auto bMarkerOptionalAdjustment = Anchor::Exists()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("lea r8, [rsp+0x*]; mov [rsp+0x20], al; lea rdx, [rsp+0x*]; mov rcx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; call 0x*; mov r8b, [rbp+0x*]; mov rdx, rax; mov rcx, *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; *; mov r8b, [rbp+0x*]; *; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; mov r8b, [rbp+0x*]; *; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; mov r8b, [rbp+0x*]; *; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("lea rdx, [rsp+0x*]; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; mov r8b, [rbp+0x*]; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; mov r8b, [rbp+0x*]; *; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; *; mov r8b, [rbp+0x*]; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("mov rbx, [rax+0x*]; *; *; *; *; mov r8b, [rbp+0x*]; *; call rbx")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call r10")
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("call rbx; test al, al")
        .Last("mov r8b, [rbp+0x*]")
        .Get();

    if (bMarkerOptionalAdjustment)
        return CanAffordToPlaceBuildableClass.As<bool (*)(const AFortPlayerController*, FBuildingClassData, EFortBuildPreviewMarkerOptionalAdjustment)>()(this, BuildingClassData, MarkerOptionalAdjustment);

    return CanAffordToPlaceBuildableClass(this, BuildingClassData);
}

EFortStructuralGridQueryResults AFortPlayerController::CanPlaceBuildableClassInStructuralGrid(UClass* BuildingClass, FVector& BuildLoc, FRotator& BuildRot, bool bMirrored, TArray<ABuildingActor*>* ExistingBuildings, EFortBuildPreviewMarkerOptionalAdjustment& MarkerOptionalAdjustment)
{
    static auto CanPlaceWithResult = Anchor::Function<EFortStructuralGridQueryResults (*)(AFortPlayerController*, UClass* const*, TGameValue<FVector>&, TGameValue<FRotator>&, bool, TArray<ABuildingActor*>*, EFortBuildPreviewMarkerOptionalAdjustment&)>(TEXT("AFortPlayerController::CanPlaceBuildableClassInStructuralGrid with the query result"))
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("mov [rsp+0x20], bl")
        .Find("call 0x*")
        .Target()
        .Has("mov [*], ax; mov rax, [rcx]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("call 0x*; mov edi, eax; mov r*, [rsi+0x*]")
        .Target()
        .Find("mov [rsp+0x30], r*; mov [rsp+0x28], r*; mov [rsp+0x20], r*")
        .Find("call 0x*")
        .Target()
        .Find("and *, 0x1; mov [rsp+0x20], *; mov rcx, r*")
        .Find("call 0x*")
        .Target()
        .Has("mov al, [*]; mov [r*], al; cmp byte ptr [*], 0x1")
        .Optional()
        .Get();

    static auto bClassByValue = Anchor::Exists()
        .At((const void*)CanPlaceWithResult)
        .Has("mov rdx, r*; mov r8, r*; mov r9, r*; call [rax+0x*]")
        .Get();

    static auto CanPlaceAfterClassCopy = Anchor::VirtualFunction<EFortStructuralGridQueryResults (*)(AFortPlayerController*, UClass* const*, TGameValue<FVector>&, TGameValue<FRotator>&, bool, TArray<ABuildingActor*>*, EFortBuildPreviewMarkerOptionalAdjustment&)>(TEXT("AFortPlayerController::CanPlaceBuildableClassInStructuralGrid after the class copy"))
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("mov rdi, [rax+0x*]; call 0x*")
        .Find("call 0x*")
        .IsTarget("push rbx; *; *; *; mov rcx, [rdx]; mov [rbx], rcx")
        .Last("mov rdi, [rax+0x*]")
        .Or()
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("mov rdi, [rax+0x*]; and *, 0x1; call 0x*")
        .Find("call 0x*")
        .IsTarget("push rbx; *; *; *; mov rcx, [rdx]; mov [rbx], rcx")
        .Last("mov rdi, [rax+0x*]")
        .Or()
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("mov rdi, [rax+0x*]; mov rdx, *; and *, 0x1; call 0x*")
        .Find("call 0x*")
        .IsTarget("push rbx; *; *; *; mov rcx, [rdx]; mov [rbx], rcx")
        .Last("mov rdi, [rax+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; mov rcx, *; call r10; mov *, al")
        .SlotShift(this, 13 * sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; mov rcx, *; call r10")
        .SlotShift(this, 13 * sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; lea *, *; mov rcx, *; call r10")
        .SlotShift(this, 13 * sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; lea *, *; lea *, *; lea *, *; mov rcx, *; call r10")
        .SlotShift(this, 13 * sizeof(void*))
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; mov rcx, *; call r10; lea rcx, [*]; mov *, al")
        .SlotShift(this, 13 * sizeof(void*))
        .Or()
        .If(!Anchor::Exists().String(TEXT("Failed to find intersection point!")).Get())
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("mov r10, [rcx+0x*]; mov rcx, *; call r10; lea rcx, [*]; mov *, al")
        .SlotShift(this, 13 * sizeof(void*))
        .Optional()
        .Get();

    static auto CanPlaceBuildableClassInStructuralGrid = Anchor::VirtualFunction<EFortStructuralGridQueryResults (*)(AFortPlayerController*, UClass*, TGameValue<FVector>&, TGameValue<FRotator>&, bool, TArray<ABuildingActor*>*)>(TEXT("AFortPlayerController::CanPlaceBuildableClassInStructuralGrid"))
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("call [r10+0x*]")
        .Or()
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("mov r10, [rax+0x*]; mov al, [*]; mov [rsp+0x28], rcx")
        .Or()
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("mov rdi, [rax+0x*]; call 0x*")
        .Or()
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("mov rdi, [rax+0x*]; mov rdx, *; and *, 0x1; call 0x*")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("*, 0xffffffff")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortPlayerController::IsBuildingRestricted"))
        .SlotShift(this, 10 * sizeof(void*))
        .Or()
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("mov r10, [rax+0x*]; movzx eax, byte ptr [*]")
        .Get();

    static auto bMarkerOptionalAdjustment = StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.EFortBuildPreviewMarkerOptionalAdjustment")) != nullptr;

    static auto bClassByAddress = Anchor::Exists()
        .String(TEXT("Failed to find intersection point!"))
        .Start()
        .Find("mov rdi, [rax+0x*]; call 0x*")
        .Find("lea rdx, [*]; mov [rsp+0x28], *; mov rcx, *; mov [rsp+0x20], *; call rdi")
        .Get();

    TGameValue<FVector> GameBuildLoc(BuildLoc);
    TGameValue<FRotator> GameBuildRot(BuildRot);

    EFortStructuralGridQueryResults QueryResults;

    if (CanPlaceWithResult)
        QueryResults = CanPlaceWithResult(this, bClassByValue ? (UClass* const*)BuildingClass : &BuildingClass, GameBuildLoc, GameBuildRot, bMirrored, ExistingBuildings, MarkerOptionalAdjustment);
    else if (CanPlaceAfterClassCopy)
        QueryResults = CanPlaceAfterClassCopy(this, &BuildingClass, GameBuildLoc, GameBuildRot, bMirrored, ExistingBuildings, MarkerOptionalAdjustment);
    else if (bClassByAddress)
        QueryResults = CanPlaceBuildableClassInStructuralGrid.As<EFortStructuralGridQueryResults (*)(AFortPlayerController*, UClass* const*, TGameValue<FVector>&, TGameValue<FRotator>&, bool, TArray<ABuildingActor*>*, EFortBuildPreviewMarkerOptionalAdjustment&)>()(this, &BuildingClass, GameBuildLoc, GameBuildRot, bMirrored, ExistingBuildings, MarkerOptionalAdjustment);
    else if (bMarkerOptionalAdjustment)
        QueryResults = CanPlaceBuildableClassInStructuralGrid.As<EFortStructuralGridQueryResults (*)(AFortPlayerController*, UClass*, TGameValue<FVector>&, TGameValue<FRotator>&, bool, TArray<ABuildingActor*>*, EFortBuildPreviewMarkerOptionalAdjustment&)>()(this, BuildingClass, GameBuildLoc, GameBuildRot, bMirrored, ExistingBuildings, MarkerOptionalAdjustment);
    else
        QueryResults = CanPlaceBuildableClassInStructuralGrid(this, BuildingClass, GameBuildLoc, GameBuildRot, bMirrored, ExistingBuildings);

    BuildLoc = GameBuildLoc.Get();
    BuildRot = GameBuildRot.Get();

    return QueryResults;
}

int32 AFortPlayerController::PayBuildableClassPlacementCost(FBuildingClassData BuildingClassData)
{
    static auto PayBuildableClassPlacementCost = Anchor::VirtualFunction<int32 (*)(AFortPlayerController*, FBuildingClassData)>(TEXT("AFortPlayerController::PayBuildableClassPlacementCost"))
        .String(TEXT("Failed to remove item %s during pay building costs, item duplicated!"))
        .VirtualLoading(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Or()
        .If(!Anchor::Exists().String(TEXT("Failed to remove item %s during pay building costs, item duplicated!")).Start().SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")).Get())
        .String(TEXT("Failed to remove item %s during pay building costs, item duplicated!"))
        .Target()
        .InVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), TEXT("AFortPlayerController::PayBuildableClassPlacementCost"))
        .Or()
        .String(TEXT("Failed to remove item %s during pay building costs, item duplicated!"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Or()
        .String(TEXT("Failed to remove item %ls during pay building costs, item duplicated!"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Get();

    return PayBuildableClassPlacementCost(this, BuildingClassData);
}

FText AFortPlayerController::GetErrorMessageFromStructuralQuery(EFortStructuralGridQueryResults QueryResults) const
{
    static auto GetErrorMessageFromStructuralQuery = Anchor::VirtualFunction<FText* (*)(const AFortPlayerController*, FText*, EFortStructuralGridQueryResults)>(TEXT("AFortPlayerController::GetErrorMessageFromStructuralQuery"))
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov rdx, rbx; mov r8d, *; call [rax+0x*]; lea rcx, [*]; mov rdx, rbx; call 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov r8d, *; *; call [*+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov r8d, *; call [*+0x*]; mov rdx, rax")
        .Find("call [*+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Find("mov r8d, *; *; call [*+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov r8d, *; call [*+0x*]; lea rcx, [*]; mov rdx, rax")
        .Find("call [*+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov r8d, *; mov rax, [*]; lea rdx, [*]; mov rcx, *; call [*+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .Event(TEXT("ServerCreateBuildingActor"))
        .Caller()
        .Find("mov r8d, *; lea rdx, [*]; mov rcx, *; call [*+0x*]; mov rdx, rax")
        .Find("call [*+0x*]")
        .Get();

    if (!GetErrorMessageFromStructuralQuery)
        return FText();

    FText Result(NoInit);

    GetErrorMessageFromStructuralQuery(this, &Result, QueryResults);

    return Result;
}

bool AFortPlayerController::HasPermissionToEditWorld(ABuildingActor* BuildingActor, const FVector& Location, const FRotator& Rotation) const
{
    static auto HasPermissionToEditWorld = Anchor::VirtualFunction<bool (*)(const AFortPlayerController*, ABuildingActor*, const TGameValue<FVector>&, const TGameValue<FRotator>&)>(TEXT("AFortPlayerController::HasPermissionToEditWorld"))
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("call [rax+0x*]; or bl, al; jz 0x*; test al, al; jz 0x*; cmp qword ptr [*], 0x0; jz 0x*")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("call [rax+0x*]; mov rcx, [*]; mov *b, al")
        .Find("mov *, [rcx+0x*]")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("call [*+0x*]", 2)
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov rcx, [*]; mov *b, al")
        .Find("mov *, [rcx+0x*]")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov rcx, [*]; lea rdx, [*]; mov *, al")
        .Find("mov *, [rcx+0x*]")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov rcx, [*]; movzx *, al")
        .Find("mov *, [rcx+0x*]")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov rcx, [r*]; mov r*, [rcx+0x*]; mov r*b, al")
        .Find("mov r*, [rcx+0x*]")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; mov r*b, al; mov rcx, [r*]; mov r*, [rcx+0x*]")
        .Find("mov r*, [rcx+0x*]")
        .Get();

    return HasPermissionToEditWorld(this, BuildingActor, Location, Rotation);
}

bool AFortPlayerController::CanAffordToRepair(ABuildingSMActor* BuildingActorToRepair) const
{
    static auto CanAffordToRepair = Anchor::VirtualFunction<bool (*)(const AFortPlayerController*, ABuildingSMActor*)>(TEXT("AFortPlayerController::CanAffordToRepair"))
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("or bl, al; jz 0x*; test al, al; jz 0x*; cmp qword ptr [*], 0x0; jz 0x*")
        .Find("mov rdx, *; call [rax+0x*]; test al, al; jnz 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Caller()
        .Find("call [*+0x*]; test al, al; jz *; mov rdx, *; mov rcx, *; call 0x*")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; test al, al; jz 0x*; mov rax, [*]; mov rcx, *; mov edx, [0x*]")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; test al, al; jz 0x*; mov edx, [0x*]")
        .Or()
        .Event(TEXT("ServerRepairBuildingActor"))
        .Find("call [rax+0x*]; test al, al; jz 0x*; mov rcx, r*; mov edx, [0x*]")
        .Get();

    return CanAffordToRepair(this, BuildingActorToRepair);
}

int32 AFortPlayerController::PayBuildingRepairCost(ABuildingSMActor* BuildingActorToRepair)
{
    static auto PayBuildingRepairCost = Anchor::VirtualFunction<int32 (*)(AFortPlayerController*, ABuildingSMActor*)>(TEXT("AFortPlayerController::PayBuildingRepairCost"))
        .String(TEXT("Failed to remove item %s during repair, item duplicated!"))
        .Start()
        .Log(TEXT("AFortPlayerController::PayBuildingRepairCost"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Or()
        .String(TEXT("Failed to remove item %ls during repair, item duplicated!"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"))
        .Get();

    return PayBuildingRepairCost(this, BuildingActorToRepair);
}

int32 AFortPlayerController::GetWorldPlayerId() const
{
    auto PlayerState = Cast<AFortPlayerState>(GetPlayerState());

    return PlayerState ? PlayerState->GetWorldPlayerId() : -1;
}

void AFortPlayerController::ClientSendMessage(const FText& MESSAGE)
{
    static auto ClientSendMessage = Anchor::Function<void (*)(AFortPlayerController*, const FText&, USoundBase*)>(TEXT("AFortPlayerController::ClientSendMessage"))
        .Event(TEXT("ClientSendMessage"))
        .Get();

    ClientSendMessage(this, MESSAGE, nullptr);
}

void AFortPlayerController::ClientExecuteInventoryItem(const FGuid& ItemGuid, float Delay, bool bForceExecute, bool bActivateSlotAfterSettingFocused)
{
    static auto ClientExecuteInventoryItem = Anchor::Function<void (*)(AFortPlayerController*, const FGuid&, float, bool, bool)>(TEXT("AFortPlayerController::ClientExecuteInventoryItem"))
        .Event(TEXT("ClientExecuteInventoryItem"))
        .Get();

    ClientExecuteInventoryItem(this, ItemGuid, Delay, bForceExecute, bActivateSlotAfterSettingFocused);
}

void AFortPlayerController::TriggerUIFeedbackEvent(FName EventName)
{
    static auto TriggerUIFeedbackEvent = Anchor::Function<void (*)(AFortPlayerController*, FName)>(TEXT("AFortPlayerController::TriggerUIFeedbackEvent"))
        .Event(TEXT("ClientTriggerUIFeedbackEvent"))
        .Has("mov rax, [rcx]; mov e*, edx; mov r*, rcx; xor e*, e*; call [rax+0x*]; test al, al")
        .Or()
        .Event(TEXT("ClientTriggerUIFeedbackEvent"))
        .CallIn(Anchor::Address()
            .Event(TEXT("ServerCreateBuildingActor"))
            .Caller()
            .Get())
        .Target()
        .Or()
        .Event(TEXT("ClientTriggerUIFeedbackEvent"))
        .Caller()
        .Get();

    TriggerUIFeedbackEvent(this, EventName);
}

AFortPlayerPawn* AFortPlayerController::GetMyFortPawn() const
{
    static auto MyFortPawn = GetClass()->FindPropertyByName(FName(TEXT("MyFortPawn")));

    return *MyFortPawn->ContainerPtrToValuePtr<AFortPlayerPawn*>(this);
}

UFortMcpProfile* AFortPlayerController::GetAthenaProfile() const
{
    static auto AthenaProfile = StaticClass()->FindPropertyByName(FName(TEXT("AthenaProfile")));

    return AthenaProfile ? *AthenaProfile->ContainerPtrToValuePtr<UFortMcpProfile*>(this) : nullptr;
}

FMulticastScriptDelegate& AFortPlayerController::GetOnMcpProfilesInitializedEvent()
{
    static auto OnMcpProfilesInitializedEvent = StaticClass()->FindPropertyByName(FName(TEXT("OnMcpProfilesInitializedEvent")));

    return *OnMcpProfilesInitializedEvent->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this);
}

bool AFortPlayerController::IsPlayerAlive()
{
    static auto IsPlayerAlive = Anchor::VirtualFunction<bool (*)(AFortPlayerController*)>(TEXT("AFortPlayerController::IsPlayerAlive"))
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rax, [rdi]; mov rcx, rdi; call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rax, [r14]; mov rcx, r14; call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rax, [r15]; mov rcx, r15; call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rdx, [rax]; mov rcx, rax; call [rdx+0x*]; test al, al")
        .Find("call [rdx+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rcx, rax; mov rdx, [rax]; call [rdx+0x*]; test al, al")
        .Find("call [rdx+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov rax, [rbp*]; mov rcx, rbp; call [rax+0x*]; test al, al; jnz 0x*; mov rcx, rbp; lea rdx, [rsp+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("[SCM] ABuildingGameplayActorSpawnMachine::ServerOnAttemptInteract - Start Rebooting"))
        .Start()
        .Find("mov [rsp+0x*], rcx; call [rax+0x*]; mov rcx, [rsp+0x*]; mov r10, 0x3fff00000000; *; *; test al, al; jnz 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "push rsi; sub rsp, 0x20; mov rsi, [rcx+0x*]; test rsi, rsi; jz 0x*; mov rax, [rsi]; mov rcx, rsi; call [rax+0x*]; xorps xmm1, xmm1; ucomiss xmm1, xmm0; jnb 0x*; test byte ptr [rsi+0x*], 0x20; jnz 0x*")
        .Get();

    return IsPlayerAlive(this);
}

TAssetPtr<UObject>& AFortPlayerController::GetStartRepairSound()
{
    static auto StartRepairSound = GetClass()->FindPropertyByName(FName(TEXT("StartRepairSound")));

    return *StartRepairSound->ContainerPtrToValuePtr<TAssetPtr<UObject>>(this);
}

void AFortPlayerController::ResetQuickBarToPrimary()
{
    static auto ResetQuickBarToPrimary = Anchor::Function<void (*)(AFortPlayerController*, bool)>(TEXT("AFortPlayerController::ResetQuickBarToPrimary"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ClientOnPawnDied"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("call [r*+0x*]")
        .LogSlot(TEXT("AFortPlayerControllerZone::ClientOnPawnDied_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov rcx, r*; xor edx, edx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ClientOnPawnDied"))
        .Find("mov rbx, [rax+0x*]; call 0x*; *; *; call rbx")
        .LogSlot(TEXT("AFortPlayerControllerZone::ClientOnPawnDied_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("xor edx, edx; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ClientOnPawnDied"))
        .Find("mov rbx, [rax+0x*]; call 0x*; *; *; call rbx")
        .LogSlot(TEXT("AFortPlayerControllerZone::ClientOnPawnDied_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov rcx, r*; xor edx, edx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ClientOnPawnDied"))
        .Find("mov rbx, [rax+0x*]; call 0x*; mov rdx, rax; mov rcx, *; call rbx")
        .LogSlot(TEXT("AFortPlayerControllerZone::ClientOnPawnDied_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Call(2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ClientOnPawnDied"))
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AFortPlayerControllerZone::ClientOnPawnDied_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Call(2)
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerControllerZone:ClientOnPawnDied"))
        .Find("mov rbx, [rax+0x*]; call 0x*; mov rcx, *; mov rdx, rax; call rbx")
        .LogSlot(TEXT("AFortPlayerControllerZone::ClientOnPawnDied_Implementation"))
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Call(2)
        .Get();

    ResetQuickBarToPrimary(this, false);
}

bool AFortPlayerController::ForceEquipValidWeapon()
{
    DETOUR(AFortPlayerController, ForceEquipValidWeapon, Anchor::Hook()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Find("call [rax+0x*]; mov edx, [r*]; mov rcx, r*; mov r8, r*; call 0x*")
        .Or()
        .Event(TEXT("ClientEndAbilityWeapon"))
        .Caller()
        .Find("test rdx, rdx; jz *; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Find("call *")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Find("mov rax, [r14]; mov rcx, r14; call [rax+0x*]; jmp 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Find("mov rax, [r12]; mov rcx, r12; call [rax+0x*]; jmp 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Last("mov rax, [rbx]; mov rcx, rbx; call [rax+0x*]; jmp 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Find("call [rax+0x*]; mov edx, [r*]; mov r*, r*; mov r*, r*; call 0x*; jmp 0x*")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Optional()
        .Find("test rdx, rdx; jz *; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Find("call *")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Find("mov rax, [r15]; mov rcx, r15; call [rax+0x*]; jmp 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Last("mov rbx, [rbx+0x*]; test rbx, rbx; jz 0x*; mov rcx, rbx; call 0x*; test al, al; jz 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Last("mov r*, [r*+0x*]; test r*, r*; jz 0x*; mov rcx, r*; call 0x*; test al, al; jz 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Find("call [rax+0x*]; mov r*, r*; mov edx, [r*]; mov r*, r*; call 0x*; jmp 0x*")
        .AtCall(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bRemovedWeaponStaysInList = Anchor::Exists()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Find("mov rdx, [*+0x*]; test rdx, rdx; jz 0x*; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Is("push rbx; sub rsp, 0x20; mov rbx, rcx; test rdx, rdx; jz 0x*; mov rax, [rdx]; mov rcx, rdx; call [rax+0x*]; mov qword ptr [rbx+0x*], 0x0; add rsp, 0x20; pop rbx; ret")
        .Get();

    auto MyFortPawn = GetMyFortPawn();

    if (MyFortPawn && (bRemovedWeaponStaysInList || DETOUR_ORIGINAL(AFortPlayerPawn, ServerEquipLastWeaponOrGadget_Implementation)) && MyFortPawn->GetLastEquippedWeaponOrGadgetGUID())
    {
        MyFortPawn->ServerEquipLastWeaponOrGadget_Implementation(true);

        return true;
    }

    return MyFortPawn && MyFortPawn->EquipBestWeapon();
}

UStatManager* AFortPlayerController::GetStatManager() const
{
    static auto StatManager = GetClass()->FindPropertyByName(FName(TEXT("StatManager")));

    return *StatManager->ContainerPtrToValuePtr<UStatManager*>(this);
}

void AFortPlayerController::SetAirSpawnControlRotation(const FRotator& InAirSpawnControlRotation)
{
    static auto AirSpawnControlRotation = Anchor::Offset(TEXT("AFortPlayerController::AirSpawnControlRotation"))
        .String(TEXT("FortGameModeAthena::FinishRestartPlayer -- Found potential teleport spot. Retrying."))
        .Start()
        .Find("cmp [rax+0x*], *")
        .FirstOf("movups xmm*, [r*+0x*]", "movsd xmm*, qword ptr [r*+0x*]")
        .Or()
        .String(TEXT("FortGameModeAthena::FinishRestartPlayer -- Found potential teleport spot. Retrying."))
        .Start()
        .Find("mov rax, [r*+0x*]; lea rdx, [rsp+0x*]; mov [rdx+0x10], rax; mov* xmm0, [r*+0x*]; mov* [rdx], xmm0; mov rax, [r*]; mov rcx, r*; call [rax+0x*]")
        .Find("mov* xmm0, [r*+0x*]")
        .Or()
        .String(TEXT("FortGameModeAthena::FinishRestartPlayer -- Found potential teleport spot. Retrying."))
        .Start()
        .Find("mov rax, [r*+0x*]; mov r*, r*; lea rbx, [rsp+0x*]; mov [rbx+0x10], rax; mov* xmm0, [r*+0x*]; mov* [rbx], xmm0; call 0x*")
        .Find("mov* xmm0, [r*+0x*]")
        .Disp();

    TGameLayout<FRotator>::Store((uint8*)this + AirSpawnControlRotation, InAirSpawnControlRotation);
}

AFortInventory* AFortPlayerController::GetViewTargetInventory() const
{
    static auto ViewTargetInventory = GetClass()->FindPropertyByName(FName(TEXT("ViewTargetInventory")));

    return *ViewTargetInventory->ContainerPtrToValuePtr<AFortInventory*>(this);
}

void AFortPlayerController::SetInfiniteAmmo(bool bInInfiniteAmmo)
{
    static auto bInfiniteAmmo = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bInfiniteAmmo")));

    if (bInfiniteAmmo)
        bInfiniteAmmo->SetPropertyValue_InContainer(this, bInInfiniteAmmo);
}

void AFortPlayerController::SetBuildFree(bool bInBuildFree)
{
    static auto bBuildFree = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bBuildFree")));

    if (bBuildFree)
        bBuildFree->SetPropertyValue_InContainer(this, bInBuildFree);
}

void AFortPlayerController::ServerBroadcastPlayerChangedBuildMode_Implementation(bool bIsInBuildMode)
{
    DETOUR(AFortPlayerController, ServerBroadcastPlayerChangedBuildMode_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerBroadcastPlayerChangedBuildMode"))
        .Find("ret*")
        .Last("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto OnPlayerChangedBuildMode = GetClass()->FindPropertyByName(FName(TEXT("OnPlayerChangedBuildMode")));

    if (OnPlayerChangedBuildMode)
        OnPlayerChangedBuildMode->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this)->ProcessMulticastDelegate<UObject>(&bIsInBuildMode);
}

void AFortPlayerController::ServerRetryLocalPlaceBuildableClass_Implementation()
{
    DETOUR(AFortPlayerController, ServerRetryLocalPlaceBuildableClass_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerRetryLocalPlaceBuildableClass"))
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto ClientRetryLocalPlaceBuildableClass = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerController:ClientRetryLocalPlaceBuildableClass"));

    CallRemoteFunction(ClientRetryLocalPlaceBuildableClass, nullptr, nullptr, nullptr);
}

void AFortPlayerController::ServerSuicide_Implementation()
{
    static auto ServerSuicide = Anchor::VirtualFunction<void (*)(AFortPlayerController*)>(TEXT("AFortPlayerController::ServerSuicide_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerSuicide"))
        .Find("jmp [rax+0x*]")
        .Get();

    ServerSuicide(this);
}

void AFortPlayerController::SetViewTargetAndNotifyClient(AActor* NewViewTarget, FViewTargetTransitionParams TransitionParams)
{
    static auto SetViewTargetAndNotifyClient = Anchor::VirtualFunction<void (*)(AFortPlayerController*, AActor*, FViewTargetTransitionParams*)>(TEXT("AFortPlayerController::SetViewTargetAndNotifyClient"))
        .Event(TEXT("ClientSetViewTarget"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov rdx, rdi; mov rcx, rsi; movdqu *; ")
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; sub rsp, 0x40; movups xmm0, [r8]; mov rax, [rcx]; mov rdi, r8; lea r8, [rsp+0x20]; mov rbx, rdx; movaps [rsp+0x20], xmm0; mov rsi, rcx; call [rax+0x*]; mov rax, [rsi]; mov rcx, rsi; movups xmm0, [rdi]; mov edx, [0x*]")
        .Or()
        .Event(TEXT("ClientSetViewTarget"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "movdqu [rsp+0x20], *; lea r8, [rsp+0x20]; mov rcx, rsi; ")
        .Or()
        .Event(TEXT("ClientSetViewTarget"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov rdx, rdi; lea r8, [rsp+0x20]; mov rcx, rsi; movdqu *; ")
        .Or()
        .Event(TEXT("ClientSetViewTarget"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov rcx, rsi; ")
        .Or()
        .Event(TEXT("ClientSetViewTarget"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov rdx, rdi; movdqu *; ")
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "push rsi; push rdi; push rbx; sub rsp, 0x*; mov rsi, r8; mov rdi, rdx; mov rbx, rcx; mov rax, [0x*]; xor rax, rsp; mov [rsp+0x*], rax; movups xmm0, [r8]; lea r8, [rsp+0x*]; movaps [r8], xmm0; mov rax, [rcx]; call [rax+0x*]; movups xmm0, [rsi]; lea r8, [rsp+0x*]; movaps [r8], xmm0; mov rcx, rbx; mov rdx, rdi; call 0x*")
        .Get();

    SetViewTargetAndNotifyClient(this, NewViewTarget, &TransitionParams);
}

void AFortPlayerController::ServerReadyToStartMatch_Implementation()
{
    DETOUR(AFortPlayerController, ServerReadyToStartMatch_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerReadyToStartMatch"))
        .Find("sbb r*, *")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    OnReadyToStartMatch();
}

void AFortPlayerController::OnReadyToStartMatch()
{
    static auto OnReadyToStartMatch = Anchor::VirtualFunction<void (*)(AFortPlayerController*)>(TEXT("AFortPlayerController::OnReadyToStartMatch"))
        .FieldUser(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "test byte ptr [r*+%x], 0x10; jnz 0x*; mov rax, [r*]; mov rcx, r*; call [rax+0x*]; test al, al", StaticClass()->FindPropertyByName(FName(TEXT("bReadyToStartMatch"))))
        .Find("jmp [rax+0x*]")
        .Get();

    if (OnReadyToStartMatch)
        OnReadyToStartMatch(this);
}

bool AFortPlayerController::IsReadyToStartMatch() const
{
    static auto bReadyToStartMatch = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bReadyToStartMatch")));

    return bReadyToStartMatch->GetPropertyValue_InContainer(this);
}

void AFortPlayerController::ServerSetClientHasFinishedLoading_Implementation(bool bInHasFinishedLoading)
{
    DETOUR(AFortPlayerController, ServerSetClientHasFinishedLoading_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerSetClientHasFinishedLoading"))
        .Find("sbb r*, *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bHasClientFinishedLoading = StaticClass()->FindPropertyByName(FName(TEXT("bHasClientFinishedLoading")));
    static auto bHasServerFinishedLoading = StaticClass()->FindPropertyByName(FName(TEXT("bHasServerFinishedLoading")));

    auto& bClientFinishedLoading = *bHasClientFinishedLoading->ContainerPtrToValuePtr<bool>(this);
    auto bWasClientFinishedLoading = bClientFinishedLoading;

    bClientFinishedLoading = bInHasFinishedLoading;

    if (*bHasServerFinishedLoading->ContainerPtrToValuePtr<bool>(this) && bInHasFinishedLoading && !bWasClientFinishedLoading)
        OnHasFinishedLoading();
}

void AFortPlayerController::OnHasFinishedLoading()
{
    static auto OnHasFinishedLoading = Anchor::VirtualFunction<void (*)(AFortPlayerController*)>(TEXT("AFortPlayerController::OnHasFinishedLoading"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:OnRep_bHasServerFinishedLoading"))
        .Find("call [rax+0x*]")
        .Get();

    if (OnHasFinishedLoading)
        OnHasFinishedLoading(this);
}

void AFortPlayerController::ServerClientPawnLoaded_Implementation(bool bIsPawnLoaded)
{
    DETOUR(AFortPlayerController, ServerClientPawnLoaded_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerClientPawnLoaded"))
        .Find("sbb r*, *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bClientPawnIsLoaded = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bClientPawnIsLoaded")));

    bClientPawnIsLoaded->SetPropertyValue_InContainer(this, bIsPawnLoaded);

    if (bIsPawnLoaded)
    {
        if (auto GameState = Cast<AFortGameStateZone>(GetWorld()->GetGameState()))
            GameState->OnClientPawnLoaded(this);
    }

    if (auto OnClientPawnLoaded = GetOnClientPawnLoaded())
        OnClientPawnLoaded->Broadcast(bIsPawnLoaded);
}

TMulticastDelegate<void, bool>* AFortPlayerController::GetOnClientPawnLoaded()
{
    static auto OnClientPawnLoaded = Anchor::Offset(TEXT("AFortPlayerController::OnClientPawnLoaded"))
        .FieldUser(TEXT("/Script/FortniteGame.Default__FortPlayerController"), "mov [r*+%x], *; lea rcx, [r*+0x*]; call 0x*", StaticClass()->FindPropertyByName(FName(TEXT("bClientPawnIsLoaded"))))
        .FieldFind("mov [r*+%x], *; lea rcx, [r*+0x*]; call 0x*", StaticClass()->FindPropertyByName(FName(TEXT("bClientPawnIsLoaded"))))
        .Find("lea rcx, [r*+0x*]")
        .Disp();

    return OnClientPawnLoaded > 0 ? (TMulticastDelegate<void, bool>*)((uint8*)this + OnClientPawnLoaded) : nullptr;
}

void AFortPlayerController::ServerLoadingScreenDropped_Implementation()
{
    DETOUR(AFortPlayerController, ServerLoadingScreenDropped_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerLoadingScreenDropped"))
        .Find("sbb r*, *")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bLoadingScreenDropped = StaticClass()->FindPropertyByName(FName(TEXT("bLoadingScreenDropped")));

    *bLoadingScreenDropped->ContainerPtrToValuePtr<bool>(this) = true;
}

void AFortPlayerController::ServerFinishedLevelStreaming_Implementation(UActorComponent* ComponentStreamingFinishedFor)
{
    DETOUR(AFortPlayerController, ServerFinishedLevelStreaming_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerFinishedLevelStreaming"))
        .Find("sbb r*, *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerFinishedLevelStreaming"))
        .Find("sbb r*, *")
        .Find("call [rax+0x*]", 2)
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    auto FortPlayerState = Cast<AFortPlayerState>(GetPlayerState());

    if (!ComponentStreamingFinishedFor || !FortPlayerState)
        return;

    if (auto ReceivedLoadedPlayerStates = ComponentStreamingFinishedFor->GetClass()->FindPropertyByName(FName(TEXT("ReceivedLoadedPlayerStates"))))
        ReceivedLoadedPlayerStates->ContainerPtrToValuePtr<TArray<AFortPlayerState*>>(ComponentStreamingFinishedFor)->AddUnique(FortPlayerState);
}

void AFortPlayerController::ServerUpdateSprintToggleable_Implementation(bool bShouldBeToggleable)
{
    DETOUR(AFortPlayerController, ServerUpdateSprintToggleable_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerUpdateSprintToggleable"))
        .Find("sbb r*, *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bSprintToggleable = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bSprintToggleable")));

    bSprintToggleable->SetPropertyValue_InContainer(this, bShouldBeToggleable);
}

void AFortPlayerController::ServerSetSprintHeldByTouchLock_Implementation(bool bHeld)
{
    DETOUR(AFortPlayerController, ServerSetSprintHeldByTouchLock_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerSetSprintHeldByTouchLock"))
        .Find("sbb r*, *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    static auto bSprintHeldByTouchLock = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bSprintHeldByTouchLock")));

    bSprintHeldByTouchLock->SetPropertyValue_InContainer(this, bHeld);
}

void AFortPlayerController::ServerSetPawnGameplaySettingsTags_Implementation(const FMinimalReplicationTagCountMap& NewTags)
{
    DETOUR(AFortPlayerController, ServerSetPawnGameplaySettingsTags_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerSetPawnGameplaySettingsTags"))
        .Find("sbb r*, *")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    FGameplayTagContainer Tags;

    for (auto& Pair : (const TMap<FNameEntryId, int32>&)NewTags.TagMap)
        Tags.AddTag(TGameLayout<FGameplayTag>::Load(&Pair.Key));

    SetPawnGameplaySettingsTags(Tags);
}

void AFortPlayerController::ServerResetPawnGameplaySettingsTags_Implementation()
{
    DETOUR(AFortPlayerController, ServerResetPawnGameplaySettingsTags_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerResetPawnGameplaySettingsTags"))
        .Find("sbb r*, *")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    SetPawnGameplaySettingsTags(FGameplayTagContainer());
}

void AFortPlayerController::SetPawnGameplaySettingsTags(const FGameplayTagContainer& Tags)
{
    static auto SetPawnGameplaySettingsTags = Anchor::Function<void (*)(AFortPlayerController*, const FGameplayTagContainer&)>(TEXT("AFortPlayerController::SetPawnGameplaySettingsTags"))
        .Event(TEXT("ServerSetPawnGameplaySettingsTags"))
        .Caller()
        .Get();

    SetPawnGameplaySettingsTags(this, Tags);
}

UFortItem* AFortPlayerController::BP_GetInventoryItemWithGuid(const FGuid& ItemGuid) const
{
    static auto InventoryOwner = Anchor::Offset(TEXT("AFortPlayerController::BP_GetInventoryItemWithGuid inventory owner"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_GetInventoryItemWithGuid"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("mov rax, [*+0x*]; add *, 0x*; mov rcx, *; call [rax+0x*]")
        .Get();

    static auto GetInventoryItem = Anchor::VirtualFunction<UFortItem* (*)(const void*, const FGuid&)>(TEXT("IFortInventoryOwnerInterface::GetInventoryItem"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:BP_GetInventoryItemWithGuid"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("mov rax, [*+0x*]; add *, 0x*; mov rcx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    return InventoryOwner ? GetInventoryItem((const uint8*)this + InventoryOwner, ItemGuid) : nullptr;
}

void AFortPlayerController::ExecuteInventoryItem(const FGuid& ItemGuid, float Delay, bool bForceExecute, bool bActivateSlotAfterSettingFocused)
{
    static auto ExecuteInventoryItem = Anchor::Function<void (*)(AFortPlayerController*, const FGuid&, float, bool, bool, bool)>(TEXT("AFortPlayerController::ExecuteInventoryItem"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ClientEquipItem"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerController"))
        .Find("mov byte ptr [rsp+0x20], 0x1; xorps xmm2, xmm2; mov rcx, *; xor r9d, r9d; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    ExecuteInventoryItem(this, ItemGuid, Delay, bForceExecute, bActivateSlotAfterSettingFocused, false);
}

void AFortPlayerController::ServerForcedSuicide_Implementation()
{
    DETOUR(AFortPlayerController, ServerForcedSuicide_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerController:ServerForcedSuicide"))
        .Find("sbb r*, *")
        .Find("jmp [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena"), "ret*")
        .Optional()
        .InVTable(TEXT("/Script/FortniteGame.Default__FortPlayerControllerAthena")));

    auto PlayerPawn = Cast<AFortPlayerPawn>(GetPawn());

    if (!PlayerPawn)
        return;

    static auto ForcedSuicideDestroysVehicle = IConsoleManager::Get().FindConsoleVariable(TEXT("fort.ForcedSuicideDestroysVehicle"));

    if (auto VehicleInterface = PlayerPawn->GetCurrentVehicle() && ForcedSuicideDestroysVehicle && ForcedSuicideDestroysVehicle->GetInt() ? PlayerPawn->GetVehicleInterface() : nullptr)
        return VehicleInterface->DestroyVehicle();

    static auto InstantDeathTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Gameplay.Effect.InstantDeath")));
    static auto PlayerInitiatedDeathTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Event.Death.PlayerInitiated")));

    FGameplayTagContainer DeathReasons;
    DeathReasons.AddTag(InstantDeathTag);
    DeathReasons.AddTag(PlayerInitiatedDeathTag);

    PlayerPawn->ForceKillWithTags(DeathReasons, this, nullptr);
}
