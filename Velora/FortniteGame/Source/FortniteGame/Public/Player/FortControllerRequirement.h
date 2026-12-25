#pragma once

#include "UObject/Object.h"

class AController;
class UScriptStruct;

struct alignas(8) FControllerRequirementTestContext
{
    FControllerRequirementTestContext(const AController* TestSubjectController, const AController* OtherController);

    ~FControllerRequirementTestContext();

    static UScriptStruct* StaticStruct();

private:
    void SetParticipant(const TCHAR* ActorName, const TCHAR* ControllerName, const AController* Controller);

    uint8 Data[0x20];
};

class UFortControllerRequirement : public UObject
{
public:
    static UClass* StaticClass();

    bool IsRequirementMet(const AController* Controller, const AController* OtherController) const;
};
