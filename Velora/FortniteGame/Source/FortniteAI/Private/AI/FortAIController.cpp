#include "pch.h"
#include "AI/FortAIController.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* AFortAIController::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAIController"));

    return Class;
}

TMulticastDelegate<void, AActor*, const FAIStimulus&>& AFortAIController::GetOnTargetPerceptionUpdatedDelegate()
{
    static auto OnTargetPerceptionUpdatedDelegate = Anchor::Offset(TEXT("AFortAIController::OnTargetPerceptionUpdatedDelegate"))
        .Exec(TEXT("/Script/FortniteAI.FortAIController:OnTargetPerceptionUpdated"))
        .Find("call [rax+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAIController"), 0x0)
        .Find("add r*, 0x*; lea r8, [rsp+0x*]")
        .Imm();

    return *(TMulticastDelegate<void, AActor*, const FAIStimulus&>*)((uint8*)this + OnTargetPerceptionUpdatedDelegate);
}
