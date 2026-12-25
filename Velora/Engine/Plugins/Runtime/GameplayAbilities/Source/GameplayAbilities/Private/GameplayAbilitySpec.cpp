#include "pch.h"
#include "GameplayAbilitySpec.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"

FGameplayAbilitySpec::FGameplayAbilitySpec(UGameplayAbility* InAbility, int32 InLevel, int32 InInputID, UObject* InSourceObject)
{
    static auto SourceObjectProperty = StaticStruct()->FindPropertyByName(FName(TEXT("SourceObject")));
    static auto bWeakSourceObject = SourceObjectProperty && SourceObjectProperty->IsWeakObjectProperty();

    FMemory::Memzero(this, sizeof(FGameplayAbilitySpec));

    StaticStruct()->InitializeStruct(this);

    GetAbility() = InAbility;
    GetLevel() = InLevel;
    GetInputID() = InInputID;

    if (bWeakSourceObject)
        *SourceObjectProperty->ContainerPtrToValuePtr<FWeakObjectPtr>(this) = InSourceObject;
    else
        *SourceObjectProperty->ContainerPtrToValuePtr<UObject*>(this) = InSourceObject;

    GetHandle().GenerateNewHandle();
}

FGameplayAbilitySpec::~FGameplayAbilitySpec()
{
    StaticStruct()->DestroyStruct(this);
}

FGameplayAbilitySpecHandle& FGameplayAbilitySpec::GetHandle()
{
    static auto Handle = StaticStruct()->FindPropertyByName(FName(TEXT("Handle")));

    return *Handle->ContainerPtrToValuePtr<FGameplayAbilitySpecHandle>(this);
}

UGameplayAbility*& FGameplayAbilitySpec::GetAbility()
{
    static auto Ability = StaticStruct()->FindPropertyByName(FName(TEXT("Ability")));

    return *Ability->ContainerPtrToValuePtr<UGameplayAbility*>(this);
}

int32& FGameplayAbilitySpec::GetLevel()
{
    static auto Level = StaticStruct()->FindPropertyByName(FName(TEXT("Level")));

    return *Level->ContainerPtrToValuePtr<int32>(this);
}

int32& FGameplayAbilitySpec::GetInputID()
{
    static auto InputID = StaticStruct()->FindPropertyByName(FName(TEXT("InputID")));

    return *InputID->ContainerPtrToValuePtr<int32>(this);
}

uint8& FGameplayAbilitySpec::GetActiveCount()
{
    static auto ActiveCount = StaticStruct()->FindPropertyByName(FName(TEXT("ActiveCount")));

    return *ActiveCount->ContainerPtrToValuePtr<uint8>(this);
}

void FGameplayAbilitySpec::SetInputPressed(bool bInputPressed)
{
    static auto InputPressed = (UBoolProperty*)StaticStruct()->FindPropertyByName(FName(TEXT("InputPressed")));

    InputPressed->SetPropertyValue_InContainer(this, bInputPressed);
}

UGameplayAbility* FGameplayAbilitySpec::GetPrimaryInstance() const
{
    static auto NonReplicatedInstances = StaticStruct()->FindPropertyByName(FName(TEXT("NonReplicatedInstances")));
    static auto ReplicatedInstances = StaticStruct()->FindPropertyByName(FName(TEXT("ReplicatedInstances")));

    for (auto Instances : { NonReplicatedInstances, ReplicatedInstances })
    {
        if (Instances && Instances->ContainerPtrToValuePtr<TArray<UGameplayAbility*>>(this)->Num() > 0)
            return (*Instances->ContainerPtrToValuePtr<TArray<UGameplayAbility*>>(this))[0];
    }

    return nullptr;
}

TArray<UGameplayAbility*> FGameplayAbilitySpec::GetAbilityInstances() const
{
    static auto NonReplicatedInstances = StaticStruct()->FindPropertyByName(FName(TEXT("NonReplicatedInstances")));
    static auto ReplicatedInstances = StaticStruct()->FindPropertyByName(FName(TEXT("ReplicatedInstances")));

    TArray<UGameplayAbility*> Abilities;

    for (auto Instances : { ReplicatedInstances, NonReplicatedInstances })
    {
        if (!Instances)
            continue;

        for (auto Instance : *Instances->ContainerPtrToValuePtr<TArray<UGameplayAbility*>>(this))
            Abilities.Add(Instance);
    }

    return Abilities;
}

UScriptStruct* FGameplayAbilitySpec::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.GameplayAbilitySpec"));

    return Struct;
}

int32 FGameplayAbilitySpec::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

UScriptStruct* FGameplayAbilitySpecContainer::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.GameplayAbilitySpecContainer"));

    return Struct;
}

TRuntimeSizedArray<FGameplayAbilitySpec>& FGameplayAbilitySpecContainer::GetItems()
{
    static auto Items = StaticStruct()->FindPropertyByName(FName(TEXT("Items")));

    return *Items->ContainerPtrToValuePtr<TRuntimeSizedArray<FGameplayAbilitySpec>>(this);
}

FGameplayAbilitySpecHandle::FGameplayAbilitySpecHandle()
{
    static auto Handle = StaticStruct()->FindPropertyByName(FName(TEXT("Handle")));

    FMemory::Memzero(this, sizeof(FGameplayAbilitySpecHandle));

    *Handle->ContainerPtrToValuePtr<int32>(this) = INDEX_NONE;
}

bool FGameplayAbilitySpecHandle::IsValid() const
{
    static auto bIsValid = (UBoolProperty*)StaticStruct()->FindPropertyByName(FName(TEXT("bIsValid")));

    return bIsValid ? bIsValid->GetPropertyValue_InContainer(this) : *(const int32*)Data != INDEX_NONE;
}

bool FGameplayAbilitySpecHandle::operator==(const FGameplayAbilitySpecHandle& Other) const
{
    static auto HandleValue = StaticStruct()->FindPropertyByName(FName(TEXT("HandleValue")));

    if (HandleValue)
        return *HandleValue->ContainerPtrToValuePtr<uint64>(this) == *HandleValue->ContainerPtrToValuePtr<uint64>(&Other) && IsValid() == Other.IsValid();

    return *(const int32*)Data == *(const int32*)Other.Data;
}

FGameplayAbilitySpecHandle FGameplayAbilitySpecHandle::FromArgument(const void* Argument)
{
    if (GetTypeSize() > (int32)sizeof(Argument))
        return *(const FGameplayAbilitySpecHandle*)Argument;

    return *(const FGameplayAbilitySpecHandle*)&Argument;
}

const void* FGameplayAbilitySpecHandle::AsArgument() const
{
    return GetTypeSize() > (int32)sizeof(void*) ? this : (const void*)(uint64)*(const uint32*)Data;
}

UScriptStruct* FGameplayAbilitySpecHandle::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.GameplayAbilitySpecHandle"));

    return Struct;
}

int32 FGameplayAbilitySpecHandle::GetTypeSize()
{
    static auto TypeSize = StaticStruct()->GetPropertiesSize();

    return TypeSize;
}

void FGameplayAbilitySpecHandle::GenerateNewHandle()
{
    static auto HandleValue = StaticStruct()->FindPropertyByName(FName(TEXT("HandleValue")));

    if (HandleValue)
    {
        static auto GeneratedByServerId = StaticStruct()->FindPropertyByName(FName(TEXT("GeneratedByServerId")));
        static auto bIsValid = (UBoolProperty*)StaticStruct()->FindPropertyByName(FName(TEXT("bIsValid")));

        static auto GHandleValue = Anchor::Data<volatile long long*>(TEXT("FGloballyUniqueHandleBase::GenerateNewHandle::GHandle"))
            .String(TEXT("FGameplayAbilitySpec::FGameplayAbilitySpec for %s from %s"))
            .Start()
            .Find("lock xadd [0x*], r*")
            .Target()
            .Get();

        static auto LocalServerId = (int32)Anchor::Offset(TEXT("FRemoteServerId::LocalServerId"))
            .String(TEXT("FGameplayAbilitySpec::FGameplayAbilitySpec for %s from %s"))
            .Start()
            .Find("lock xadd [0x*], r*")
            .Find("mov dword ptr [r*+0x*], 0x*")
            .Imm();

        auto Value = _InterlockedIncrement64(GHandleValue);

        if (!Value)
            Value = _InterlockedIncrement64(GHandleValue);

        *HandleValue->ContainerPtrToValuePtr<int64>(this) = Value;
        *GeneratedByServerId->ContainerPtrToValuePtr<int32>(this) = LocalServerId;
        bIsValid->SetPropertyValue_InContainer(this, true);

        return;
    }

    static auto& GHandle = *Anchor::Data<int32*>(TEXT("FGameplayAbilitySpecHandle::GenerateNewHandle::GHandle"))
        .String(TEXT("FGameplayAbilitySpec::FGameplayAbilitySpec for %s from %s"))
        .Start()
        .Find("lea eax, [rdx+0x1]")
        .Last("mov edx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("FGameplayAbilitySpec::FGameplayAbilitySpec for %s from %s"))
        .Start()
        .Find("mov eax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("FGameplayAbilitySpec::FGameplayAbilitySpec for %s from %s"))
        .Start()
        .Find("mov edx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("FGameplayAbilitySpec::FGameplayAbilitySpec for %s from %s"))
        .Start()
        .Find("call 0x*; mov eax, [rsi+0xc]")
        .Call()
        .Is("mov eax, [0x*]; lea edx, [rax+0x1]; mov [0x*], edx; mov [rcx], eax")
        .Target()
        .Get();

    *(int32*)Data = GHandle++;
}
