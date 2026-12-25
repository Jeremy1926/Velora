#pragma once

#include "GameFramework/PlayerState.h"
#include "GameplayTagContainer.h"

class AFortPlayerPawn;
class AFortTeamPrivateInfo;
class APawn;
class UFortAbilitySystemComponent;

class AFortPlayerState : public APlayerState
{
public:
    static UClass* StaticClass();

    void ApplyCharacterCustomization(APawn* Pawn);

    APawn* GetCurrentPawn() const;

    int32 GetWorldPlayerId() const;

    void SetWorldPlayerId(int32 InWorldPlayerId);

    UFortAbilitySystemComponent*& GetAbilitySystemComponent();

    AFortTeamPrivateInfo* GetPlayerTeamPrivate() const;

    void ServerChangeActiveVariantForCosmeticItem_Implementation(FName ItemTemplateToChange, FGameplayTag VariantChannelToChange, FGameplayTag DesiredActiveVariant, AFortPlayerPawn* PreviewPawn);
};
