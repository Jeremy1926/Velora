#pragma once

#include "HAL/Platform.h"
#include "Misc/CoreMiscDefines.h"
#include "Containers/Array.h"
#include "Containers/Map.h"
#include "Containers/EnumAsByte.h"
#include "Templates/TypeHash.h"
#include "Engine/NetSerialization.h"
#include "GameplayEffectTypes.h"
#include "GameplayPrediction.h"

class UAbilitySystemComponent;
class UGameplayAbility;
class UObject;
class UScriptStruct;

struct FGameplayAbilitySpecHandle
{
    FGameplayAbilitySpecHandle();

    FGameplayAbilitySpecHandle(const FGameplayAbilitySpecHandle& Other)
    {
        *this = Other;
    }

    FGameplayAbilitySpecHandle& operator=(const FGameplayAbilitySpecHandle& Other)
    {
        memmove(Data, Other.Data, GetTypeSize());

        return *this;
    }

    bool IsValid() const;

    void GenerateNewHandle();

    bool operator==(const FGameplayAbilitySpecHandle& Other) const;

    bool operator!=(const FGameplayAbilitySpecHandle& Other) const
    {
        return !(*this == Other);
    }

    friend uint32 GetTypeHash(const FGameplayAbilitySpecHandle& SpecHandle)
    {
        return ::GetTypeHash(*(const int32*)SpecHandle.Data);
    }

    static FGameplayAbilitySpecHandle FromArgument(const void* Argument);

    const void* AsArgument() const;

    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

private:
    alignas(4) uint8 Data[0x18];
};

template<>
class TArray<FGameplayAbilitySpecHandle, FDefaultAllocator> : public TRuntimeSizedArray<FGameplayAbilitySpecHandle>
{
public:
    void Empty()
    {
        RemoveAt(0, Num());
    }
};

struct alignas(8) FGameplayAbilitySpec : public FFastArraySerializerItem
{
    FGameplayAbilitySpec(UGameplayAbility* InAbility, int32 InLevel = 1, int32 InInputID = INDEX_NONE, UObject* InSourceObject = nullptr);

    FGameplayAbilitySpec(const FGameplayAbilitySpec&) = delete;

    ~FGameplayAbilitySpec();

    FGameplayAbilitySpecHandle& GetHandle();

    UGameplayAbility*& GetAbility();

    int32& GetLevel();

    int32& GetInputID();

    uint8& GetActiveCount();

    void SetInputPressed(bool bInputPressed);

    UGameplayAbility* GetPrimaryInstance() const;

    TArray<UGameplayAbility*> GetAbilityInstances() const;

    static UScriptStruct* StaticStruct();

    static int32 GetTypeSize();

private:
    uint8 Data[0x134];
};

struct FGameplayAbilitySpecContainer : public FFastArraySerializer
{
    static UScriptStruct* StaticStruct();

    TRuntimeSizedArray<FGameplayAbilitySpec>& GetItems();
};
