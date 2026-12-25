#include "pch.h"
#include "Athena/AI/AthenaAIServicePlayerBots.h"
#include "Scanner.h"

FVector UAthenaAIServicePlayerBots::GetSafeZoneLocation(const FVector& Location, AFortAthenaAIBotController* BotController)
{
    static auto GetSafeZoneLocation = Anchor::Function<TGameValue<FVector>* (*)(UAthenaAIServicePlayerBots*, TGameValue<FVector>*, const TGameValue<FVector>&, AFortAthenaAIBotController*)>(TEXT("UAthenaAIServicePlayerBots::GetSafeZoneLocation"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x48)
        .Is("jmp 0x*")
        .Target()
        .Find("lea r8, [rsp+0x*]; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x48)
        .Find("jmp [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Storm"), 0x0)
        .Find("lea r8, [rsp+0x*]; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    TGameValue<FVector> SafeZoneLocation;
    GetSafeZoneLocation(this, &SafeZoneLocation, TGameValue<FVector>(Location), BotController);

    return SafeZoneLocation.Get();
}
