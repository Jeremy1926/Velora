#include "pch.h"
#include "Athena/Vehicles/FortVehicleSeatWeaponComponent.h"
#include "Athena/Vehicles/FortVehicleInterface.h"
#include "Athena/FortPlayerControllerAthena.h"
#include "Pawns/FortPawn.h"
#include "Pawns/FortPlayerPawn.h"
#include "Items/FortInventory.h"
#include "Items/FortWorldItem.h"
#include "Items/FortWeaponItemDefinition.h"
#include "Weapons/FortWeapon.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UScriptStruct* FWeaponSeatDefinition::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.WeaponSeatDefinition"));

    return Struct;
}

int32 FWeaponSeatDefinition::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

int32 FWeaponSeatDefinition::GetSeatIndex()
{
    static auto SeatIndex = StaticStruct()->FindPropertyByName(FName(TEXT("SeatIndex")));

    return *SeatIndex->ContainerPtrToValuePtr<int32>(this);
}

UFortWeaponItemDefinition* FWeaponSeatDefinition::GetVehicleWeapon()
{
    static auto VehicleWeapon = StaticStruct()->FindPropertyByName(FName(TEXT("VehicleWeapon")));

    return *VehicleWeapon->ContainerPtrToValuePtr<UFortWeaponItemDefinition*>(this);
}

UFortWeaponItemDefinition* FWeaponSeatDefinition::GetVehicleWeaponOverride()
{
    static auto VehicleWeaponOverride = StaticStruct()->FindPropertyByName(FName(TEXT("VehicleWeaponOverride")));

    return *VehicleWeaponOverride->ContainerPtrToValuePtr<UFortWeaponItemDefinition*>(this);
}

UFortWeaponItemDefinition*& FWeaponSeatDefinition::GetLastEquippedVehicleWeapon()
{
    static auto LastEquippedVehicleWeapon = StaticStruct()->FindPropertyByName(FName(TEXT("LastEquippedVehicleWeapon")));

    return *LastEquippedVehicleWeapon->ContainerPtrToValuePtr<UFortWeaponItemDefinition*>(this);
}

TWeakObjectPtr<UFortWorldItem>& FWeaponSeatDefinition::GetVehicleGrantedWeaponItem()
{
    static auto VehicleGrantedWeaponItem = Anchor::Offset(TEXT("FWeaponSeatDefinition::VehicleGrantedWeaponItem"))
        .Exec(TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Find("lea r*, [r*+0x*]; mov rcx, r*; call 0x*; test al, al; jz 0x*", 2)
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Last("mov ecx, [*+0x*]; test ecx, ecx; js 0x*; mov eax, [0x*]; xor eax, 0x*; not eax; cmp ecx, eax; jnl 0x*; mov r9, [0x*]")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Last("lea rcx, [*+0x*]; call 0x*; test al, al; jz 0x*")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Last("mov eax, [*+0x*]; test eax, eax; js 0x*")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Find("lea rcx, [*+0x*]; call 0x*; test al, al; jnz 0x*")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Last("mov *, [*+0x*]; test *, *; js 0x*")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1")
        .Find("call 0x*")
        .Target()
        .Find("lea r8d, [r9+0x1]; movdqu [rsp+0x*], xmm0; call r*")
        .Find("mov [r*+0x*], r*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r8d, 0x1; xor r9d, r9d; call [rax+0x*]; mov qword ptr [r*+0x*], 0x0")
        .Find("mov qword ptr [r*+0x*], 0x0")
        .Disp();

    return VehicleGrantedWeaponItem ? *(TWeakObjectPtr<UFortWorldItem>*)((uint8*)this + VehicleGrantedWeaponItem) : *(TWeakObjectPtr<UFortWorldItem>*)(&GetLastEquippedVehicleWeapon() + 1);
}

TWeakObjectPtr<AFortWeapon>& FWeaponSeatDefinition::GetVehicleGrantedWeapon()
{
    return *(TWeakObjectPtr<AFortWeapon>*)(&GetVehicleGrantedWeaponItem() + 1);
}

UClass* UFortVehicleSeatWeaponComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent"));

    return Class;
}

void UFortVehicleSeatWeaponComponent::OnPawnEnterSeat(IFortVehicleInterface* Vehicle, int32 SeatIdx, bool bSwitchingSeats)
{
    DETOUR(UFortVehicleSeatWeaponComponent, OnPawnEnterSeat, Anchor::Hook()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Log(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov r8, *; mov rdx, *; mov rcx, *; ")
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov rcx, *; mov r8, *; mov rdx, *; ")
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov r8, *; mov rcx, *; mov rdx, *; ")
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r8, *; mov r9b, 0x1; mov rcx, *; mov rdx, *; ")
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r8, *; mov rcx, *; mov r9b, 0x1; mov rdx, *; ")
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov rdx, *; mov r8, *; mov rcx, *; ")
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov rcx, *; mov r8, *; mov r9b, 0x1; mov rdx, *; ")
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov rcx, *; mov r9b, 0x1; mov r8, *; mov rdx, *; ")
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov rdx, *; mov r9b, 0x1; mov r8, *; mov rcx, *; ")
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Native(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1")
        .Find("call 0x*")
        .Target()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")))
        .Exec(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .LogSlot(TEXT("UFortVehicleSeatWeaponComponent::OnPawnEnterSeat"))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent")));
    DETOUR(UFortVehicleAimingWeaponComp, OnPawnEnterSeat, Anchor::Hook(&UFortVehicleSeatWeaponComponent::OnPawnEnterSeat)
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov r8, *; mov rdx, *; mov rcx, *; ")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov rcx, *; mov r8, *; mov rdx, *; ")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov r8, *; mov rcx, *; mov rdx, *; ")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r8, *; mov r9b, 0x1; mov rcx, *; mov rdx, *; ")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r8, *; mov rcx, *; mov r9b, 0x1; mov rdx, *; ")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov rdx, *; mov r8, *; mov rcx, *; ")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov rcx, *; mov r8, *; mov r9b, 0x1; mov rdx, *; ")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov rcx, *; mov r9b, 0x1; mov r8, *; mov rdx, *; ")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov rdx, *; mov r9b, 0x1; mov r8, *; mov rcx, *; ")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .Native(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1")
        .Find("call 0x*")
        .Target()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleSeatWeaponComponent:EquipVehicleWeapon")) && StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")))
        .Exec(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), -(int64_t)sizeof(void*))
        .InVTable(TEXT("/Script/FortniteGame.Default__FortVehicleAimingWeaponComp")));

    static auto AimingWeaponComp = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortVehicleAimingWeaponComp"));

    if (AimingWeaponComp && IsA(AimingWeaponComp))
        ORIGINAL_OF(UFortVehicleAimingWeaponComp, OnPawnEnterSeat)(Vehicle, SeatIdx, bSwitchingSeats);
    else
        Original(Vehicle, SeatIdx, bSwitchingSeats);

    for (auto& WeaponSeatDefinition : GetWeaponSeatDefinitions())
    {
        if (WeaponSeatDefinition.GetSeatIndex() != SeatIdx)
            continue;

        if (auto PlayerPawn = Vehicle->GetPawnAtSeat(SeatIdx))
            EquipVehicleWeapon(PlayerPawn, WeaponSeatDefinition, 0);
    }
}

void UFortVehicleSeatWeaponComponent::OnPawnExitSeat(IFortVehicleInterface* Vehicle, AFortPlayerPawn* PlayerPawn, int32 SeatIdx)
{
    static auto OnPawnExitSeat = Anchor::VirtualFunction<void (*)(UFortVehicleSeatWeaponComponent*, IFortVehicleInterface*, AFortPlayerPawn*, int32)>(TEXT("UFortVehicleSeatWeaponComponent::OnPawnExitSeat"))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov r8, *; mov rdx, *; mov rcx, *; ")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov rcx, *; mov r8, *; mov rdx, *; ")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov r8, *; mov rcx, *; mov rdx, *; ")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r8, *; mov r9b, 0x1; mov rcx, *; mov rdx, *; ")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r8, *; mov rcx, *; mov r9b, 0x1; mov rdx, *; ")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov r9b, 0x1; mov rdx, *; mov r8, *; mov rcx, *; ")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov rcx, *; mov r8, *; mov r9b, 0x1; mov rdx, *; ")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov rcx, *; mov r9b, 0x1; mov r8, *; mov rdx, *; ")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"), "mov rdx, *; mov r9b, 0x1; mov r8, *; mov rcx, *; ")
        .Or()
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"))
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1")
        .Find("call 0x*")
        .Target()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortVehicleSeatWeaponComponent"))
        .Get();

    OnPawnExitSeat(this, Vehicle, PlayerPawn, SeatIdx);
}

void UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon(AFortPawn* FortPawn, FWeaponSeatDefinition& WeaponSeatDefinition, bool bEquipLastWeapon, bool bKeepWeaponItem)
{
    DETOUR(UFortVehicleSeatWeaponComponent, UnEquipVehicleWeapon, Anchor::Hook()
        .If(DETOUR_ORIGINAL(UFortVehicleSeatWeaponComponent, OnPawnEnterSeat) && DETOUR_ORIGINAL(AFortWeapon, OnUnEquip))
        .String(TEXT("UFortVehicleSeatWeaponComponent::UnEquipVehicleWeapon failed to cleanup WeaponSeatDefinition.VehicleGrantedWeaponItem properly. PawnValid:%d"))
        .Start()
        .Or()
        .If(DETOUR_ORIGINAL(UFortVehicleSeatWeaponComponent, OnPawnEnterSeat) && DETOUR_ORIGINAL(AFortWeapon, OnUnEquip))
        .Native(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(DETOUR_ORIGINAL(UFortVehicleSeatWeaponComponent, OnPawnEnterSeat) && DETOUR_ORIGINAL(AFortWeapon, OnUnEquip))
        .Exec(TEXT("/Script/FortniteGame.FortVehicleModComponent:AuthorityTryUnequipModSeatWeapon"))
        .Find("mov r9b, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Inline());

    auto bHadItem = WeaponSeatDefinition.GetVehicleGrantedWeaponItem().IsValid();
    auto Weapon = WeaponSeatDefinition.GetVehicleGrantedWeapon().Get();

    Original(FortPawn, WeaponSeatDefinition, bEquipLastWeapon, bKeepWeaponItem);

    AFortWeapon::FlushPendingUnequipRemovals();

    if (Weapon && bHadItem && !WeaponSeatDefinition.GetVehicleGrantedWeaponItem().IsValid())
        Weapon->AttemptRemoveGrantedAbilities(EFortWeaponAbilityRemovalReason::RemovedFromInventory);
}

void UFortVehicleSeatWeaponComponent::EquipVehicleWeapon(AFortPawn* FortPawn, FWeaponSeatDefinition& WeaponSeatDefinition, int32 ItemLevel)
{
    auto PlayerController = FortPawn ? Cast<AFortPlayerControllerAthena>(FortPawn->GetController()) : nullptr;
    auto WorldInventory = PlayerController ? PlayerController->GetWorldInventory() : nullptr;
    auto VehicleWeapon = WeaponSeatDefinition.GetVehicleWeaponOverride() ? WeaponSeatDefinition.GetVehicleWeaponOverride() : WeaponSeatDefinition.GetVehicleWeapon();

    if (!VehicleWeapon || !WorldInventory || !FortPawn->HasAuthority())
        return;

    auto CachedWeaponState = GetCachedWeaponState();
    auto bRestoreWeaponData = GetSaveAndRestoreWeaponData() && CachedWeaponState && CachedWeaponState->bHasPrevious;
    auto& Inventory = WorldInventory->GetInventory();
    auto ItemEntry = new(Inventory.GetReplicatedEntries()) FFortItemEntry(VehicleWeapon, 1, ItemLevel);
    const FGuid ItemGuid = ItemEntry->GetItemGuid();

    if (bRestoreWeaponData)
        ItemEntry->SetLoadedAmmo(CachedWeaponState->AmmoInClip);
    else if (auto WeaponStats = VehicleWeapon->GetWeaponStats<FFortBaseWeaponStats>())
        ItemEntry->SetLoadedAmmo(VehicleWeapon->GetBaseClipSizeWithMods(nullptr, ItemEntry, WeaponStats, ItemEntry->GetLevel()));

    ItemEntry->GetParentInventory() = WorldInventory;
    ItemEntry->GetIsReplicatedCopy() = true;
    WorldInventory->SetItemRequiresUpdate(*ItemEntry);
    ItemEntry->GetIsDirty() = true;

    WorldInventory->HandleInventoryLocalUpdate();

    FGuid TrackerGuid;

    for (auto Item : Inventory.GetItemInstances())
    {
        if (Item->GetItemGuid() == ItemGuid)
        {
            WeaponSeatDefinition.GetVehicleGrantedWeaponItem() = Item;
            TrackerGuid = Item->GetTrackerGuid();
        }
    }

    WeaponSeatDefinition.GetLastEquippedVehicleWeapon() = VehicleWeapon;

    auto Weapon = FortPawn->EquipWeaponDefinition(VehicleWeapon, ItemGuid, TrackerGuid);

    WeaponSeatDefinition.GetVehicleGrantedWeapon() = Weapon;

    if (Weapon && bRestoreWeaponData)
        Weapon->GetLastFireTimeVerified() = CachedWeaponState->LastFireTime;
}

TArray<FWeaponSeatDefinition>& UFortVehicleSeatWeaponComponent::GetWeaponSeatDefinitions()
{
    static auto WeaponSeatDefinitions = StaticClass()->FindPropertyByName(FName(TEXT("WeaponSeatDefinitions")));

    return *WeaponSeatDefinitions->ContainerPtrToValuePtr<TArray<FWeaponSeatDefinition>>(this);
}

bool UFortVehicleSeatWeaponComponent::GetSaveAndRestoreWeaponData() const
{
    static auto bSaveAndRestoreWeaponData = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bSaveAndRestoreWeaponData")));

    return bSaveAndRestoreWeaponData && bSaveAndRestoreWeaponData->GetPropertyValue_InContainer(this);
}

FVehicleWeapon_RetainedData* UFortVehicleSeatWeaponComponent::GetCachedWeaponState()
{
    static auto CachedWeaponState = StaticClass()->FindPropertyByName(FName(TEXT("CachedWeaponState")));

    return CachedWeaponState ? CachedWeaponState->ContainerPtrToValuePtr<FVehicleWeapon_RetainedData>(this) : nullptr;
}
