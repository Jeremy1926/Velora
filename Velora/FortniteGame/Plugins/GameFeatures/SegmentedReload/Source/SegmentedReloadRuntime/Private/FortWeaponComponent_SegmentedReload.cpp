#include "pch.h"
#include "FortWeaponComponent_SegmentedReload.h"
#include "UObject/Class.h"
#include "UObject/ScriptDelegates.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortWeaponComponent_SegmentedReload::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/SegmentedReloadRuntime.FortWeaponComponent_SegmentedReload"));

    return Class;
}

void UFortWeaponComponent_SegmentedReload::ServerNotifyCheckpointReached_Implementation(FGameplayTag NewCheckpoint)
{
    DETOUR(UFortWeaponComponent_SegmentedReload, ServerNotifyCheckpointReached_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/SegmentedReloadRuntime.FortWeaponComponent_SegmentedReload:ServerNotifyCheckpointReached"))
        .Find("sbb r*, 0xffffffffffffffff; mov [*+0x20], r*")
        .Find("call [*+0x*]")
        .LogSlot(TEXT("UFortWeaponComponent_SegmentedReload::ServerNotifyCheckpointReached_Implementation"))
        .IsVirtual(TEXT("/Script/SegmentedReloadRuntime.Default__FortWeaponComponent_SegmentedReload"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto CurrentCheckpoint = StaticClass()->FindPropertyByName(FName(TEXT("CurrentCheckpoint")));
    static auto OnReloadCheckpointReached = StaticClass()->FindPropertyByName(FName(TEXT("OnReloadCheckpointReached")));

    TGameValue<FGameplayTag> Parms = NewCheckpoint;

    CurrentCheckpoint->SetPropertyValue_InContainer(this, NewCheckpoint);
    OnReloadCheckpointReached->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this)->ProcessMulticastDelegate<UObject>(&Parms);
}
