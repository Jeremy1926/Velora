#include "pch.h"
#include "Weapons/FortWeaponComponent_TargetModeSelector.h"
#include "UObject/Class.h"
#include "UObject/ScriptDelegates.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortWeaponComponent_TargetModeSelector::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortWeaponComponent_TargetModeSelector"));

    return Class;
}

void UFortWeaponComponent_TargetModeSelector::ServerSetTargetMode_Implementation(int32 NewTargetMode)
{
    DETOUR(UFortWeaponComponent_TargetModeSelector, ServerSetTargetMode_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponComponent_TargetModeSelector:ServerSetTargetMode"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UFortWeaponComponent_TargetModeSelector::ServerSetTargetMode_Implementation"))
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortWeaponComponent_TargetModeSelector"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto TargetMode = StaticClass()->FindPropertyByName(FName(TEXT("TargetMode")));
    static auto OnTargetModeChanged = StaticClass()->FindPropertyByName(FName(TEXT("OnTargetModeChanged")));

    if (NewTargetMode == *TargetMode->ContainerPtrToValuePtr<int32>(this))
        return;

    *TargetMode->ContainerPtrToValuePtr<int32>(this) = NewTargetMode;
    OnTargetModeChanged->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this)->ProcessMulticastDelegate<UObject>(&NewTargetMode);
}
