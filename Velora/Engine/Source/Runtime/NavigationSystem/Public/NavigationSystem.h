#pragma once

#include "AI/NavigationSystemBase.h"
#include "Containers/Array.h"

class ANavigationData;
class UWorld;
struct FNavAgentProperties;
struct FVector;

class UNavigationSystemV1 : public UNavigationSystemBase
{
public:
    void ProcessRegistrationCandidates();

    void SpawnMissingNavigationData();

    static UClass* StaticClass();

    static UNavigationSystemV1* GetCurrent(UWorld* World);

    bool ProjectPointToNavigation(const FVector& Point, const FNavAgentProperties& AgentProperties) const;

    TArray<ANavigationData*>& GetNavDataSet();

    TArray<ANavigationData*>& GetNavDataRegistrationQueue();
};
