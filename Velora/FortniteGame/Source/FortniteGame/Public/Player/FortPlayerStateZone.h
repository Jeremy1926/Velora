#pragma once

#include "Player/FortPlayerState.h"
#include "AttributeSet.h"
#include "Engine/NetSerialization.h"

class UWorld;

enum class ETeamMemberState : uint8
{
    None
};

struct FSimulatedAttributeEntry : public FFastArraySerializerItem
{
    FGameplayAttribute Attribute;
    float CurrentValue;
};

class AFortPlayerStateZone : public AFortPlayerState
{
public:
    static UClass* StaticClass();

    static void TickSimulatedAttributes(UWorld* World);

    void BeginPlay();

    void Tick(float DeltaSeconds);

    void UpdateSimulatedAttributes();

    bool IsPlayerDead() const;

    void BeginSpectating(AFortPlayerStateZone* PlayerToSpectate);

    void SetOvershieldBarVisible_Implementation(bool NewVisible);

    void EndSpectating();

    void ServerRequestTeamMemberStateChange_Implementation(ETeamMemberState NewState);

    void ResetTeamMemberState();
};
