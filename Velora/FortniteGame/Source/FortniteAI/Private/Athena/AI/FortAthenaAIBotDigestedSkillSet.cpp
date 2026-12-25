#include "pch.h"
#include "Athena/AI/FortAthenaAIBotDigestedSkillSet.h"
#include "AI/FortAthenaAIBotController.h"
#include "UObject/Class.h"
#include "Scanner.h"

UFortAthenaAIBotDigestedSkillSet* UFortAthenaAIBotDigestedSkillSet::GetSkillSet(AFortAthenaAIBotController* BotController, UClass* SkillSetClass, UClass* DigestedSkillSetClass)
{
    static auto GetSkillSet = Anchor::Function<UFortAthenaAIBotDigestedSkillSet* (*)(AFortAthenaAIBotController*, UClass* const&, bool, int32*)>(TEXT("AFortAthenaAIBotController::GetSkillSet"))
        .String("Need a AIRuntimeParametersComponent to retrieve skillset on AI [%ls]")
        .Start()
        .Get();

    if (BotController)
    {
        int32 Result = 0;
        auto SkillSet = GetSkillSet(BotController, SkillSetClass, false, &Result);

        if (SkillSet && SkillSet->IsA(DigestedSkillSetClass))
            return SkillSet;
    }

    return (UFortAthenaAIBotDigestedSkillSet*)DigestedSkillSetClass->GetDefaultObject(true);
}
