#pragma once

#include "AIController.h"
#include "Delegates/Delegate.h"

struct FAIStimulus;

class AFortAIController : public AAIController
{
public:
    static UClass* StaticClass();

    TMulticastDelegate<void, AActor*, const FAIStimulus&>& GetOnTargetPerceptionUpdatedDelegate();
};
