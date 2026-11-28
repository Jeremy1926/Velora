#pragma once

#include "Components/ActorComponent.h"

class AActor;

enum class EFortPawnComponent_DisguiseRevealReason : uint8
{
    ByDamage,
    ByConversation,
    ByProximity,
    Unknown,
};

class UFortPawnComponent_Disguise : public UActorComponent
{
public:
    static UClass* StaticClass();

    void RevealDisguise(const AActor* RevealInstigator, EFortPawnComponent_DisguiseRevealReason RevealReason);
};
