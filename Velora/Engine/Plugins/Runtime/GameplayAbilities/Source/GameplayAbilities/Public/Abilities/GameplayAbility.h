#pragma once

#include "UObject/Object.h"
#include "Delegates/Delegate.h"

class AActor;
class UGameplayAbility;
struct FGameplayTagContainer;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnGameplayAbilityEnded, UGameplayAbility*);

class UGameplayAbility : public UObject
{
public:
    AActor* GetAvatarActorFromActorInfo() const;

    void K2_CancelAbility();

    const FGameplayTagContainer& GetAssetTags() const;
};
