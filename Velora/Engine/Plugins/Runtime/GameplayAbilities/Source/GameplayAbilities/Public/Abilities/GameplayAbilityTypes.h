#pragma once

#include "HAL/Platform.h"
#include "Containers/Array.h"
#include "Containers/Map.h"
#include "Templates/SharedPointer.h"
#include "GameplayAbilitySpec.h"
#include "GameplayPrediction.h"
#include "GameplayEffectTypes.h"
#include "GameplayTagContainer.h"
#include "Abilities/GameplayAbilityTargetTypes.h"

class AActor;
class UObject;
class UScriptStruct;

struct FGameplayEventData
{
    FGameplayEventData();

    FGameplayEventData(const FGameplayEventData&) = delete;

    ~FGameplayEventData();

    static UScriptStruct* StaticStruct();

    FGameplayTagContainer& GetTargetTags();

    FGameplayTag EventTag;

    const AActor* Instigator;

    const AActor* Target;

    const UObject* OptionalObject;

    const UObject* OptionalObject2;

private:
    uint8 Data[0xD8];
};

struct FGameplayAbilitySpecHandleAndPredictionKey
{
    FGameplayAbilitySpecHandleAndPredictionKey()
    {
        GetPredictionKeyAtCreation() = 0;
    }

    FGameplayAbilitySpecHandleAndPredictionKey(const FGameplayAbilitySpecHandle& HandleRef, const FPredictionKey& PredictionKeyAtCreationRef)
        : AbilityHandle(HandleRef)
    {
        GetPredictionKeyAtCreation() = PredictionKeyAtCreationRef.GetCurrent();
    }

    bool operator==(const FGameplayAbilitySpecHandleAndPredictionKey& Other) const
    {
        return AbilityHandle == Other.AbilityHandle && GetPredictionKeyAtCreation() == Other.GetPredictionKeyAtCreation();
    }

    bool operator!=(const FGameplayAbilitySpecHandleAndPredictionKey& Other) const
    {
        return !(*this == Other);
    }

    friend uint32 GetTypeHash(const FGameplayAbilitySpecHandleAndPredictionKey& Handle)
    {
        return GetTypeHash(Handle.AbilityHandle) ^ Handle.GetPredictionKeyAtCreation();
    }

    static int32 GetTypeSize()
    {
        return (FGameplayAbilitySpecHandle::GetTypeSize() + (int32)sizeof(int32) + 7) & ~7;
    }

private:
    int32& GetPredictionKeyAtCreation() const
    {
        return *(int32*)((uint8*)this + FGameplayAbilitySpecHandle::GetTypeSize());
    }

    FGameplayAbilitySpecHandle AbilityHandle;
    int32 PredictionKeyAtCreation;
};

struct FGameplayAbilityReplicatedDataContainer
{
    FAbilityReplicatedDataCache* Find(const FGameplayAbilitySpecHandleAndPredictionKey& Key);

private:
    TArray<uint8> InUseData;
    TArray<TSharedRef<FAbilityReplicatedDataCache>> FreeData;
};
