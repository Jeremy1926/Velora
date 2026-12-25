#include "pch.h"
#include "Building/BuildingWall.h"
#include "Pawns/FortPawn.h"
#include "GameFramework/Controller.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "Scanner.h"
#include "Detour.h"

UClass* ABuildingWall::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.BuildingWall"));

    return Class;
}

void ABuildingWall::Open_Implementation(AController* ControllerInstigator)
{
    DETOUR(ABuildingWall, Open_Implementation, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor")))
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Call(3)
        .Find("call [r8+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Call(3)
        .Find("call [r8+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Call(3)
        .Find("mov rcx, rax; call [r9+0x*]")
        .Find("call [r9+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Open_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Find("setnz *; add r*, r*")
        .Find("movzx r8d, *; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("add rcx, r*; jz 0x*; mov rax, [rcx]; movzx r8d, *; mov rdx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Open_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Call(3)
        .Find("mov r9, [rax]; mov rcx, rax; *; *; call [r9+0x*]")
        .Find("call [r9+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Open_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Call(3)
        .FindEither("mov r8b, *; mov r9, [rax]; mov rcx, rax; mov rdx, *; call [r9+0x*]", "mov r9, [rax]; mov r8b, *; mov rcx, rax; mov rdx, *; call [r9+0x*]")
        .Find("call [r9+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Open_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Call(3)
        .Find("mov rcx, rax; mov r9, [rax]; mov r8b, *; mov rdx, *; call [r9+0x*]")
        .Find("call [r9+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Open_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Call(3)
        .Find("mov rcx, rax; mov r8b, *; mov r9, [rax]; mov rdx, *; call [r9+0x*]")
        .Find("call [r9+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Open_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Call(3)
        .Find("jmp [r*+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Open_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:OpenActor"))
        .Call(3)
        .Find("mov rax, [rax]; mov r*, [rax+0x*]; mov rcx, [rsp+0x*]")
        .Find("mov r*, [rax+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Open_Implementation"))
        .InInterfaceVTable(TEXT("/Script/FortniteGame.Default__BuildingWall"), TEXT("/Script/FortniteGame.OpenableInterface")));

    static auto DefaultObject = StaticClass()->GetDefaultObject(false);
    static auto PointerOffset = (uint8*)DefaultObject->GetInterfaceAddress((UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.OpenableInterface"))) - (uint8*)DefaultObject;

    auto BuildingWall = (ABuildingWall*)((uint8*)this - PointerOffset);

    BuildingWall->SetIsDoorOpen(EDoorOpenStyle::Open, ControllerInstigator ? Cast<AFortPawn>(ControllerInstigator->GetPawn()) : nullptr);
}

void ABuildingWall::Close_Implementation(AController* ControllerInstigator)
{
    DETOUR(ABuildingWall, Close_Implementation, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor")))
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Call(3)
        .Find("call [r8+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Call(3)
        .Find("call [r8+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov r8, [rax]; mov rdx, *; mov rcx, rax; call [r8+0x*]")
        .Find("call [r8+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Close_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Find("setnz *; add r*, r*")
        .Find("add rcx, r*; jz 0x*; mov rax, [rcx]; mov rdx, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Close_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .FindEither("mov r8, [rax]; mov rcx, rax; mov rdx, *; call [r8+0x*]", "mov rdx, *; mov r8, [rax]; mov rcx, rax; call [r8+0x*]")
        .Find("call [r8+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Close_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov rcx, rax; mov r8, [rax]; mov rdx, *; call [r8+0x*]")
        .Find("call [r8+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Close_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Call(3)
        .Find("jmp [r*+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Close_Implementation"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.FortKismetLibrary:CloseActor"))
        .Call(3)
        .Find("mov rax, [rax]; mov r*, [rax+0x*]; mov rcx, [rsp+0x*]")
        .Find("mov r*, [rax+0x*]")
        .LogSlot(TEXT("IOpenableInterface::Close_Implementation"))
        .InInterfaceVTable(TEXT("/Script/FortniteGame.Default__BuildingWall"), TEXT("/Script/FortniteGame.OpenableInterface")));

    static auto DefaultObject = StaticClass()->GetDefaultObject(false);
    static auto PointerOffset = (uint8*)DefaultObject->GetInterfaceAddress((UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.OpenableInterface"))) - (uint8*)DefaultObject;

    auto BuildingWall = (ABuildingWall*)((uint8*)this - PointerOffset);

    BuildingWall->SetIsDoorOpen(EDoorOpenStyle::Close, ControllerInstigator ? Cast<AFortPawn>(ControllerInstigator->GetPawn()) : nullptr);
}

void ABuildingWall::SetIsDoorOpen(EDoorOpenStyle InDoorOpenStyle, AFortPawn* InteractingPawn)
{
    static auto SetIsDoorOpen = Anchor::Function<void (*)(ABuildingWall*, EDoorOpenStyle, AFortPawn*)>(TEXT("ABuildingWall::SetIsDoorOpen"))
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("mov dl, 0x1; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("jz 0x*")
        .Target()
        .Find("mov dl, 0x1; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("41 B6 03 4D 8B F8 40 8A FA 48 8B F1 44 38 B1 ? ? ? ? 0F 85")
        .Start()
        .Or()
        .Pattern("41 BE 03 00 00 00 4D 8B F8 40 8A FA 48 8B F1 44 38 B1 ? ? ? ? 0F 85")
        .Start()
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("mov dl, 0x1; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("jz 0x*")
        .Target()
        .Find("mov dl, 0x1; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("jmp 0x*")
        .Target()
        .Find("mov dl, 0x1; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("jnz 0x*", 2)
        .Target()
        .Find("mov dl, 0x1; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("mov rcx, *; mov r8, *; mov dl, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("mov r8, *; mov rcx, *; mov dl, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("mov rcx, *; mov dl, 0x1; mov r8, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto bWeakInteractingPawn = Anchor::Exists()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("call 0x*; mov dl, 0x1; mov r8, [rsp+0x*]; mov rcx, *; call 0x*")
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("mov [rsp+0x*], e*; mov dl, 0x1; mov r8, [rsp+0x*]; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Has("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("mov r8, [r*]; mov rcx, *; mov dl, 0x1; call 0x*")
        .Or()
        .Native(TEXT("/Script/FortniteGame.BuildingWall:OnNearDoorTriggerTouched"))
        .Find("shl rax, 0x20; or r*, rax; mov rcx, *; mov dl, 0x1; mov r8, *; call 0x*")
        .Get();

    if (bWeakInteractingPawn)
    {
        const TWeakObjectPtr<AFortPawn> WeakInteractingPawn(InteractingPawn);

        ((void (*)(ABuildingWall*, EDoorOpenStyle, uint64))SetIsDoorOpen)(this, InDoorOpenStyle, *(const uint64*)&WeakInteractingPawn);
        return;
    }

    SetIsDoorOpen(this, InDoorOpenStyle, InteractingPawn);
}
