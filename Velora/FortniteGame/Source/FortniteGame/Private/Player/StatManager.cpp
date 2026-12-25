#include "pch.h"
#include "Player/StatManager.h"
#include "Misc/EngineVersion.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

void UStat::ModifyStat(double Amount, EStatMod ModType)
{
    static auto ModifyStat = Anchor::Function<const void*>(TEXT("UStat::ModifyStat"))
        .Event(TEXT("ClientOnPawnRevived"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov r8b, 0x*")
        .Call(2)
        .Is("movd xmm1, edx; cvtdq2pd xmm1, xmm1; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Event(TEXT("ClientOnPawnRevived"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov r8b, 0x*")
        .Call(2)
        .Or()
        .Event(TEXT("ClientOnPawnRevived"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov r8b, 0x*")
        .Call(2)
        .Is("movd xmm1, edx; cvtdq2pd xmm1, xmm1; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Event(TEXT("ClientOnPawnRevived"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov r8b, 0x*")
        .Call(2)
        .Or()
        .String(TEXT("RevivesFromTeammate"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov r8b, 0x*")
        .Call(2)
        .Get();

    auto& Version = FEngineVersion::Current();

    if (Version.GetMajor() > 4 || Version.GetMinor() >= 19)
        ((void (*)(UStat*, double, EStatMod))ModifyStat)(this, Amount, ModType);
    else
        ((void (*)(UStat*, int32, EStatMod))ModifyStat)(this, (int32)Amount, ModType);
}

UStat* UStatManager::AddOrGetStat(FName StatName, EStatRecordingPeriod HighestPeriodToTrack)
{
    static auto AddOrGetStat = Anchor::Function<UStat* (*)(UStatManager*, FName, EStatRecordingPeriod, bool)>(TEXT("UStatManager::AddOrGetStat"))
        .Event(TEXT("ClientOnPawnRevived"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov r8b, 0x*")
        .Call()
        .Or()
        .Event(TEXT("ClientOnPawnRevived"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov r8b, 0x*")
        .Call()
        .Or()
        .String(TEXT("RevivesFromTeammate"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerControllerZone"))
        .Find("mov r8b, 0x*")
        .Call()
        .Get();

    auto& Version = FEngineVersion::Current();

    if (Version.GetMajor() == 4 && Version.GetMinor() < 21 && HighestPeriodToTrack > EStatRecordingPeriod::AthenaSafeZonePhase)
        HighestPeriodToTrack = (EStatRecordingPeriod)((uint8)HighestPeriodToTrack - 1);

    return AddOrGetStat(this, StatName, HighestPeriodToTrack, false);
}
