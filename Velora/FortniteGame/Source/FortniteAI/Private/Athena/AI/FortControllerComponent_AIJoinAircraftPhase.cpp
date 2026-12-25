#include "pch.h"
#include "Athena/AI/FortControllerComponent_AIJoinAircraftPhase.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortControllerComponent_AIJoinAircraftPhase::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortControllerComponent_AIJoinAircraftPhase"));

    return Class;
}

bool UFortControllerComponent_AIJoinAircraftPhase::GetLandingLocation(FVector& OutLandingLocation) const
{
    static auto LandingLocation = Anchor::Offset(TEXT("UFortControllerComponent_AIJoinAircraftPhase::LandingLocation"))
        .Native(TEXT("/Script/FortniteAI.FortControllerComponent_AIJoinAircraftPhase:OnSquadLeaderSetLandingLocation"))
        .Find("lea rax, [rsi+0x*]; cmp rdx, rax")
        .Disp();
    static auto bHasLandingLocation = Anchor::Offset(TEXT("UFortControllerComponent_AIJoinAircraftPhase::bHasLandingLocation"))
        .Native(TEXT("/Script/FortniteAI.FortControllerComponent_AIJoinAircraftPhase:OnSquadLeaderSetLandingLocation"))
        .Find("lea rax, [rsi+0x*]; cmp rdx, rax")
        .Find("mov byte ptr [rsi+0x*], 0x1")
        .Disp();

    if (!*(const bool*)((const uint8*)this + bHasLandingLocation))
        return false;

    OutLandingLocation = ((const TGameValue<FVector>*)((const uint8*)this + LandingLocation))->Get();
    return true;
}
