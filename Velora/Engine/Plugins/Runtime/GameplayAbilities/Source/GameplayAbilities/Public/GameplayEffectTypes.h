#pragma once

#include "HAL/Platform.h"
#include "Misc/CoreMiscDefines.h"
#include "Containers/Map.h"
#include "Containers/UnrealString.h"
#include "Templates/SharedPointer.h"
#include "GameplayTagContainer.h"
#include "AttributeSet.h"

class AActor;
class UObject;
class UScriptStruct;
struct FGameplayEffectSpec;
struct FHitResult;

struct FActiveGameplayEffectHandle
{
    FActiveGameplayEffectHandle();

    FActiveGameplayEffectHandle(const FActiveGameplayEffectHandle& Other)
    {
        *this = Other;
    }

    FActiveGameplayEffectHandle& operator=(const FActiveGameplayEffectHandle& Other)
    {
        memmove(Data, Other.Data, GetTypeSize());

        return *this;
    }

    bool IsValid() const;

    bool operator==(const FActiveGameplayEffectHandle& Other) const;

    const void* AsArgument() const;

    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

    static int32 GetHandleOffset();

private:
    alignas(4) uint8 Data[0x14];
};

template<>
class TArray<FActiveGameplayEffectHandle, FDefaultAllocator> : public TRuntimeSizedArray<FActiveGameplayEffectHandle>
{
};

enum class EGameplayEffectAttributeCaptureSource : uint8
{
    Source,
    Target
};

struct FGameplayEffectAttributeCaptureDefinition
{
    FGameplayEffectAttributeCaptureDefinition(FGameplayAttribute InAttribute, EGameplayEffectAttributeCaptureSource InSource, bool InSnapshot)
        : AttributeToCapture(InAttribute)
        , AttributeSource(InSource)
        , bSnapshot(InSnapshot)
    {
    }

    FGameplayAttribute AttributeToCapture;
    EGameplayEffectAttributeCaptureSource AttributeSource;
    bool bSnapshot;
};

struct FAggregatorEvaluateParameters
{
    const FGameplayTagContainer* SourceTags = nullptr;
    const FGameplayTagContainer* TargetTags = nullptr;
    FGameplayTagContainer AppliedSourceTagFilter;
    FGameplayTagContainer AppliedTargetTagFilter;
    TArray<FActiveGameplayEffectHandle> IgnoreHandles;
    bool bIncludePredictiveMods = false;
};

struct FGameplayEffectContext
{
    const FHitResult* GetHitResult() const;

    void AddInstigator(AActor* InInstigator, AActor* InEffectCauser);

    void AddSourceObject(const UObject* NewSourceObject);

    void AddHitResult(const FHitResult& InHitResult, bool bReset = false);
};

struct FGameplayEffectContextHandle
{
    FGameplayEffectContextHandle()
    {
    }

    FGameplayEffectContextHandle(FGameplayEffectContextHandle&& Other) = default;

    FGameplayEffectContextHandle& operator=(FGameplayEffectContextHandle&& Other) = default;

    virtual ~FGameplayEffectContextHandle()
    {
    }

    bool IsValid() const
    {
        return Data.IsValid();
    }

    const FHitResult* GetHitResult() const
    {
        return Data.IsValid() ? Data->GetHitResult() : nullptr;
    }

    void AddInstigator(AActor* InInstigator, AActor* InEffectCauser)
    {
        if (IsValid())
            Data->AddInstigator(InInstigator, InEffectCauser);
    }

    void AddSourceObject(const UObject* NewSourceObject)
    {
        if (IsValid())
            Data->AddSourceObject(NewSourceObject);
    }

    void AddHitResult(const FHitResult& InHitResult, bool bReset = false)
    {
        if (IsValid())
            Data->AddHitResult(InHitResult, bReset);
    }

private:
    TSharedPtr<FGameplayEffectContext> Data;
};

struct FGameplayEffectSpecHandle
{
    FGameplayEffectSpecHandle()
        : IsValidCache(false)
    {
    }

    bool IsValid() const
    {
        return Data.IsValid();
    }

    TSharedPtr<FGameplayEffectSpec> Data;

    bool IsValidCache;
};

struct FScalableFloat
{
    static UScriptStruct* StaticStruct();

    float GetValueAtLevel(float Level, const FString* ContextString = nullptr) const;

    bool AsBool(float Level) const;
};

struct FGameplayTagCountContainer
{
    FORCEINLINE bool UpdateTagCount(const FGameplayTag& Tag, int32 CountDelta)
    {
        if (CountDelta != 0)
        {
            return UpdateTagMap_Internal(Tag, CountDelta);
        }

        return false;
    }

private:
    bool UpdateTagMap_Internal(const FGameplayTag& Tag, int32 CountDelta, bool bDeferParentTagsOnRemove = false);
};

struct FMinimalReplicationTagCountMap
{
    TMap<FGameplayTag, int32> TagMap;
};
