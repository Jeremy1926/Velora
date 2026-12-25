#include "pch.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemLog.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

FGameplayAbilitySpecHandle UAbilitySystemComponent::GiveAbility(const FGameplayAbilitySpec& Spec)
{
    static auto GiveAbility = Anchor::Function<FGameplayAbilitySpecHandle* (*)(UAbilitySystemComponent*, FGameplayAbilitySpecHandle*, const FGameplayAbilitySpec&)>(TEXT("UAbilitySystemComponent::GiveAbility"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:K2_GiveAbility"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("lea r8, [rsp+0x*]; mov rcx, *; mov rdx, *; call 0x*")
        .Call()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:K2_GiveAbility"))
        .Find("lea r8, [rsp+0x*]; mov rcx, *; mov rdx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Is("push rbp; push rbx; push rsi; push rdi; push r12; push r13; push r14; lea rbp, [rsp-0x*]")
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Is("mov [rsp+0x20], rbx; push rbp; push rsi; push rdi; push r12; push r13; push r14; push r15; lea rbp, [rsp-0x*]")
        .Or()
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Find("lea rdx, [rbp+0x*]")
        .Call()
        .Or()
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Is("sub rsp, *; mov rax, [r9]; lea r8, [0x*]")
        .Caller()
        .Find("lea rdx, [rbp+0x*]; mov r8, *; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Call()
        .Or()
        .String(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Find("lea rdx, [rbp+0x*]; mov r8, *; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Find("lea rdx, [rsp+0x*]; mov r8, *; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Is("mov [rsp+0x8], rbx; push rbp; push rsi; push rdi; push r12; push r13; push r14; push r15; lea rbp, [rsp-0x*]; sub rsp, 0x*; mov rax, [r8+0x10]")
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Is("mov [rsp+0x8], rbx; push rbp; push rsi; push rdi; push r12; push r13; push r14; push r15; lea rbp, [rsp-0x*]; add rsp, 0x*; xor edi, edi; mov rax, [r8+0x10]")
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Is("mov [rsp+0x8], rbx; push rbp; push rsi; push rdi; push r12; push r13; push r14; push r15; lea rbp, [rsp-0x*]; add rsp, 0x*")
        .Get();

    static auto InternalServerTryActiveAbility = Anchor::Hook(TEXT("UAbilitySystemComponent::InternalServerTryActiveAbility"), &UAbilitySystemComponent::InternalServerTryActiveAbility)
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:ServerTryActivateAbility"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .LogSlot(TEXT("UAbilitySystemComponent::ServerTryActivateAbility_Implementation"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"))
        .Find("call [*]")
        .LogSlot(TEXT("UAbilitySystemComponent::InternalServerTryActiveAbility"))
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:ServerTryActivateAbility"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]", 2)
        .LogSlot(TEXT("UAbilitySystemComponent::ServerTryActivateAbility_Implementation"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"))
        .Find("call [*]")
        .LogSlot(TEXT("UAbilitySystemComponent::InternalServerTryActiveAbility"))
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:ServerTryActivateAbility"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("mov rbx, [rax+0x*]", 2)
        .LogSlot(TEXT("UAbilitySystemComponent::ServerTryActivateAbility_Implementation"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"))
        .Find("call [*]")
        .LogSlot(TEXT("UAbilitySystemComponent::InternalServerTryActiveAbility"))
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:ServerTryActivateAbility"))
        .Has("bt rax, 0x8")
        .Find("setnz *; *; add r*, r*")
        .Find("call [rax+0x*]", 2)
        .LogSlot(TEXT("UAbilitySystemComponent::ServerTryActivateAbility_Implementation"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"))
        .Find("call [*]")
        .LogSlot(TEXT("UAbilitySystemComponent::InternalServerTryActiveAbility"))
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:ServerTryActivateAbility"))
        .Find("call [rax+0x*]", 2)
        .LogSlot(TEXT("UAbilitySystemComponent::ServerTryActivateAbility_Implementation"))
        .Entry(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"))
        .Find("call [*]")
        .LogSlot(TEXT("UAbilitySystemComponent::InternalServerTryActiveAbility"))
        .InVTable(*(void***)this);

    FGameplayAbilitySpecHandle Handle;

    GiveAbility(this, &Handle, Spec);

    return Handle;
}

FGameplayAbilitySpecHandle UAbilitySystemComponent::GiveAbilityAndActivateOnce(const FGameplayAbilitySpec& Spec, const FGameplayEventData* GameplayEventData)
{
    static auto GiveAbilityAndActivateOnce = Anchor::Function<FGameplayAbilitySpecHandle* (*)(UAbilitySystemComponent*, FGameplayAbilitySpecHandle*, const FGameplayAbilitySpec&, const FGameplayEventData*)>(TEXT("UAbilitySystemComponent::GiveAbilityAndActivateOnce"))
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Is("sub rsp, *; mov rax, [r9]; lea r8, [0x*]")
        .Caller()
        .Or()
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Or()
        .String(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:K2_GiveAbilityAndActivateOnce"))
        .Find("lea r8, [rsp+0x*]; mov rcx, *; mov rdx, *; xor r9d, r9d; call 0x*")
        .Call()
        .Get();

    FGameplayAbilitySpecHandle Handle;

    GiveAbilityAndActivateOnce(this, &Handle, Spec, GameplayEventData);

    return Handle;
}

void UAbilitySystemComponent::ClearAbility(const FGameplayAbilitySpecHandle& Handle)
{
    static auto ClearAbility = Anchor::Function<void (*)(UAbilitySystemComponent*, const FGameplayAbilitySpecHandle&)>(TEXT("UAbilitySystemComponent::ClearAbility"))
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Find("test al, al; jnz *; lea rdx, [*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Is("sub rsp, *; mov rax, [r9]; lea r8, [0x*]")
        .Caller()
        .Find("test al, al; jnz *; lea rdx, [*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Find("test al, al; jnz *; lea rdx, [*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Find("test al, al; jnz *; mov rcx, *; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:ClearAbility"))
        .Get();

    ClearAbility(this, Handle);
}

FGameplayAbilitySpec* UAbilitySystemComponent::FindAbilitySpecFromHandle(FGameplayAbilitySpecHandle Handle)
{
    for (FGameplayAbilitySpec& Spec : GetActivatableAbilities().GetItems())
    {
        if (Spec.GetHandle() == Handle)
        {
            return &Spec;
        }
    }

    return nullptr;
}

FGameplayAbilitySpec* UAbilitySystemComponent::FindAbilitySpecFromClass(TSubclassOf<UGameplayAbility> InAbilityClass)
{
    for (FGameplayAbilitySpec& Spec : GetActivatableAbilities().GetItems())
    {
        if (Spec.GetAbility()->GetClass() == InAbilityClass)
        {
            return &Spec;
        }
    }

    return nullptr;
}

void UAbilitySystemComponent::MarkAbilitySpecDirty(FGameplayAbilitySpec& Spec, bool WasAddOrRemove)
{
    static auto MarkAbilitySpecDirty = Anchor::Function<void (*)(UAbilitySystemComponent*, FGameplayAbilitySpec&, bool)>(TEXT("UAbilitySystemComponent::MarkAbilitySpecDirty"))
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Call()
        .Find("mov r8b, 0x1; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Find("lea rdx, [rbp+0x*]")
        .Call()
        .Find("ret")
        .Last("call 0x*")
        .Call()
        .Or()
        .Smallest(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Is("sub rsp, *; mov rax, [r9]; lea r8, [0x*]")
        .Caller()
        .Find("lea rdx, [rbp+0x*]; mov r8, *; mov rcx, *; call 0x*")
        .Call()
        .Find("mov r8b, 0x1; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Find("lea rdx, [rbp+0x*]; mov r8, *; mov rcx, *; call 0x*")
        .Call()
        .Find("mov r8b, 0x1; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbilityAndActivateOnce called on ability %s on the client, not allowed!"))
        .Start()
        .Find("lea rdx, [rsp+0x*]; mov r8, *; mov rcx, *; call 0x*")
        .Call()
        .Find("mov r8b, *; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Is("mov [rsp+0x8], rbx; push rbp; push rsi; push rdi; push r12; push r13; push r14; push r15; lea rbp, [rsp-0x*]; sub rsp, 0x*; mov rax, [r8+0x10]")
        .Find("mov r8b, 0x1; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Is("mov [rsp+0x8], rbx; push rbp; push rsi; push rdi; push r12; push r13; push r14; push r15; lea rbp, [rsp-0x*]; sub rsp, 0x*; mov rax, [r8+0x10]")
        .Find("mov r8b, 0x1; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Is("mov [rsp+0x8], rbx; push rbp; push rsi; push rdi; push r12; push r13; push r14; push r15; lea rbp, [rsp-0x*]; add rsp, 0x*; xor edi, edi; mov rax, [r8+0x10]")
        .Find("mov r8b, 0x1; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Is("mov [rsp+0x8], rbx; push rbp; push rsi; push rdi; push r12; push r13; push r14; push r15; lea rbp, [rsp-0x*]; add rsp, 0x*")
        .Find("mov r8b, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Find("mov r8b, 0x1; mov rcx, *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Find("mov rcx, *; mov r8b, 0x1; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("GiveAbility called with an invalid Ability Class."))
        .Start()
        .Find("mov r8b, 0x1")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:K2_GiveAbility"))
        .Find("lea r8, [rsp+0x*]; mov rcx, *; mov rdx, *; call 0x*")
        .Call()
        .Find("mov rcx, *; mov rdx, *; mov r8b, 0x1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    MarkAbilitySpecDirty(this, Spec, WasAddOrRemove);
}

bool UAbilitySystemComponent::InternalTryActivateAbility(FGameplayAbilitySpecHandle Handle, FPredictionKey InPredictionKey, UGameplayAbility** OutInstancedAbility, FOnGameplayAbilityEnded::FDelegate* OnGameplayAbilityEndedDelegate, const FGameplayEventData* TriggerEventData)
{
    static auto InternalTryActivateAbility = Anchor::Function<bool (*)(UAbilitySystemComponent*, const void*, FPredictionKey*, UGameplayAbility**, FOnGameplayAbilityEnded::FDelegate*, const FGameplayEventData*)>(TEXT("UAbilitySystemComponent::InternalTryActivateAbility"))
        .String(TEXT("InternalTryActivateAbility called with invalid Ability"))
        .Start()
        .Or()
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:TryActivateAbility"))
        .Find("movups [rsp+0x20], xmm0")
        .Find("xor r9d, r9d; call 0x*")
        .Call()
        .Get();

    return InternalTryActivateAbility(this, Handle.AsArgument(), &InPredictionKey, OutInstancedAbility, OnGameplayAbilityEndedDelegate, TriggerEventData);
}

FGameplayTagContainer& UAbilitySystemComponent::GetInternalTryActivateAbilityFailureTags()
{
    static auto FailureTagsReset = Anchor::Offset(TEXT("UAbilitySystemComponent::InternalTryActivateAbilityFailureTags"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:TryActivateAbility"))
        .Find("movups [rsp+0x20], xmm0")
        .Find("xor r9d, r9d; call 0x*")
        .Call()
        .Find("lea r*, [r*+0x*]; cmp dword ptr [r*+0x*], 0x0")
        .Optional()
        .Disp();

    if (FailureTagsReset)
        return *(FGameplayTagContainer*)((uint8_t*)this + FailureTagsReset);

    static auto InternalTryActivateAbilityFailureTags = Anchor::Optional<FGameplayTagContainer*>(TEXT("UAbilitySystemComponent::InternalTryActivateAbilityFailureTags"))
        .String(TEXT("InternalTryActivateAbility called with invalid Ability"))
        .Start()
        .Find("xor edx, edx")
        .AdjacentOrLast("lea rcx, [*]", "lea *, [*]")
        .Is("lea *, [0x*]")
        .Target()
        .Get();

    if (InternalTryActivateAbilityFailureTags)
        return *InternalTryActivateAbilityFailureTags;

    static auto Offset = Anchor::Offset(TEXT("UAbilitySystemComponent::InternalTryActivateAbilityFailureTags"))
        .String(TEXT("InternalTryActivateAbility called with invalid Ability"))
        .Start()
        .Find("call 0x*; lea r*, [rax+0x*]; xor edx, edx; lea r*, [r*+0x*]; mov rcx, r*")
        .Find("lea r*, [r*+0x*]", 2)
        .Or()
        .String(TEXT("InternalTryActivateAbility called with invalid Ability"))
        .Start()
        .Find("call 0x*; add rax, 0x*; xor edx, edx; lea r*, [r*+0x*]; mov rcx, r*")
        .Find("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("InternalTryActivateAbility called with invalid Ability"))
        .Start()
        .Find("call 0x*; lea r*, [r*+0x*]; lea r*, [rax+0x*]; xor edx, edx; mov rcx, r*")
        .Find("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("InternalTryActivateAbility called with invalid Ability"))
        .Start()
        .Find("xor edx, edx; lea r*, [r*+0x*]; mov rcx, r*; lea r*, [rax+0x*]")
        .Find("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("InternalTryActivateAbility called with invalid Ability"))
        .Start()
        .Find("call 0x*; xor edx, edx; lea r*, [rax+0x*]; lea r*, [r*+0x*]; mov rcx, r*")
        .Find("lea r*, [r*+0x*]", 2)
        .Or()
        .String(TEXT("InternalTryActivateAbility called with invalid Ability"))
        .Start()
        .Find("call 0x*; sub rax, *; xor edx, edx; lea r*, [r*+0x*]; mov rcx, r*")
        .Find("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("InternalTryActivateAbility called with invalid Ability"))
        .Start()
        .Find("xor edx, edx")
        .AdjacentOrLast("lea rcx, [*]", "lea *, [*]")
        .Disp();

    return *(FGameplayTagContainer*)((uint8_t*)this + Offset);
}

void UAbilitySystemComponent::ClientActivateAbilityFailed(FGameplayAbilitySpecHandle AbilityToActivate, int16 PredictionKey)
{
    static auto ClientActivateAbilityFailed = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayAbilities.AbilitySystemComponent:ClientActivateAbilityFailed"));

    static auto PredictionKeyProperty = ClientActivateAbilityFailed->FindPropertyByName(FName(TEXT("PredictionKey")));

    alignas(8) uint8 Parms[sizeof(FGameplayAbilitySpecHandle) + sizeof(int64)] = {};
    *(FGameplayAbilitySpecHandle*)Parms = AbilityToActivate;
    *PredictionKeyProperty->ContainerPtrToValuePtr<int16>(Parms) = PredictionKey;

    CallRemoteFunction(ClientActivateAbilityFailed, Parms, nullptr, nullptr);
}

void UAbilitySystemComponent::InternalServerTryActiveAbility(const void* HandleArgument, bool InputPressed, const FPredictionKey& PredictionKey, const FGameplayEventData* TriggerEventData)
{
    const FGameplayAbilitySpecHandle Handle = FGameplayAbilitySpecHandle::FromArgument(HandleArgument);

    FGameplayAbilitySpec* Spec = FindAbilitySpecFromHandle(Handle);
    if (!Spec)
    {
        ABILITY_LOG(Display, TEXT("InternalServerTryActiveAbility. Rejecting ClientActivation of ability with invalid SpecHandle!"));
        ClientActivateAbilityFailed(Handle, PredictionKey.GetCurrent());
        return;
    }

    ConsumeAllReplicatedData(Handle, PredictionKey);

    FScopedPredictionWindow ScopedPredictionWindow(this, PredictionKey);

    UGameplayAbility* InstancedAbility = nullptr;
    Spec->SetInputPressed(true);

    const bool bActivated = InternalTryActivateAbility(Handle, PredictionKey, &InstancedAbility, nullptr, TriggerEventData);

    Spec = FindAbilitySpecFromHandle(Handle);

    if (!bActivated)
    {
        ABILITY_LOG(Display, TEXT("InternalServerTryActiveAbility. Rejecting ClientActivation of %s. InternalTryActivateAbility failed: %s"), *GetNameSafe(Spec ? Spec->GetAbility() : nullptr),*GetInternalTryActivateAbilityFailureTags().ToStringSimple());
        ClientActivateAbilityFailed(Handle, PredictionKey.GetCurrent());

        if (Spec)
            Spec->SetInputPressed(false);
    }

    if (Spec)
        MarkAbilitySpecDirty(*Spec);
}

void UAbilitySystemComponent::ConsumeAllReplicatedData(FGameplayAbilitySpecHandle AbilityHandle, FPredictionKey AbilityOriginalPredictionKey)
{
    static auto bReplicatedDataContainer = Anchor::Exists()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:ServerSetReplicatedTargetDataCancelled"))
        .Find("call [rax+0x*]", 2)
        .Entry(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"))
        .Find("mov r9b, 0x1; call 0x*; add r*, 0x*")
        .Get() || !Anchor::Exists()
        .String(TEXT("Ability %s is overriding pending replicated target data."))
        .Start()
        .Find("imul *, *, 0x*")
        .Find("mov *, [*+0x*]; cmp *, 0xffffffff")
        .Get();

    auto& AbilityTargetDataMap = GetAbilityTargetDataMap();
    FAbilityReplicatedDataCache* CachedData = bReplicatedDataContainer ? ((FGameplayAbilityReplicatedDataContainer&)AbilityTargetDataMap).Find(FGameplayAbilitySpecHandleAndPredictionKey(AbilityHandle, AbilityOriginalPredictionKey)) : AbilityTargetDataMap.Find(FGameplayAbilitySpecHandleAndPredictionKey(AbilityHandle, AbilityOriginalPredictionKey));
    if (CachedData)
    {
        CachedData->Reset();
    }
}

FGameplayAbilitySpecContainer& UAbilitySystemComponent::GetActivatableAbilities()
{
    static auto ActivatableAbilities = GetClass()->FindPropertyByName(FName(TEXT("ActivatableAbilities")));

    return *ActivatableAbilities->ContainerPtrToValuePtr<FGameplayAbilitySpecContainer>(this);
}

void UAbilitySystemComponent::CancelAbilities(const FGameplayTagContainer* WithTags, const FGameplayTagContainer* WithoutTags, UGameplayAbility* Ignore)
{
    static auto CancelAbilities = Anchor::Function<void (*)(UAbilitySystemComponent*, const FGameplayTagContainer*, const FGameplayTagContainer*, UGameplayAbility*)>(TEXT("UAbilitySystemComponent::CancelAbilities"))
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("xor r9d, r9d; lea rdx, *; xor r8d, r8d; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("xor r9d, r9d; lea rdx, *; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("call [*+0x18]; test al, al; jnz *")
        .Find("jnz 0x*")
        .Target()
        .Find("xor r9d, r9d; lea rdx, *; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Last("xor r9d, r9d; lea rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("mov rcx, *; xor r9d, r9d; lea rdx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("xor r9d, r9d; mov rcx, *; lea rdx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("Unexpected Gameplay.Action.Player.Sprint tag, attempting to recover (FORT-34412)"))
        .Start()
        .Find("lea rdx, *; xor r9d, r9d; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortAbilitySystemComponent:BP_CancelAbilitiesWithTags"))
        .Get();

    CancelAbilities(this, WithTags, WithoutTags, Ignore);
}

int32 UAbilitySystemComponent::HandleGameplayEvent(FGameplayTag EventTag, const FGameplayEventData* Payload)
{
    static auto HandleGameplayEvent = Anchor::VirtualFunction<int32 (*)(UAbilitySystemComponent*, FGameplayTag, const FGameplayEventData*)>(TEXT("UAbilitySystemComponent::HandleGameplayEvent"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:SendGameplayEventToActor"))
        .Find("mov rcx, [rsp+0x*]; call 0x*")
        .Call()
        .Find("call [*+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:SendGameplayEventToActor"))
        .Find("mov rcx, [rsp+0x*]; call 0x*")
        .Call()
        .Find("mov r9, [*]; mov r8, *; mov ?dx, *; mov rcx, *; call [r9+0x*]")
        .Find("call [r9+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:SendGameplayEventToActor"))
        .Find("mov rcx, [rsp+0x*]; call 0x*")
        .Call()
        .Find("mov r*, [r*]; mov r8, *; mov ?dx, *; mov rcx, *; call [r*+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:SendGameplayEventToActor"))
        .Find("mov rcx, [rsp+0x*]; mov r8, rax; call 0x*")
        .Call()
        .Find("mov r*, [r*]; mov r8, *; mov rcx, *; mov ?dx, *; call [r*+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:SendGameplayEventToActor"))
        .Find("mov rcx, [rsp+0x*]; mov r8, rax; call 0x*")
        .Call()
        .Find("call [*+0x*]", 2)
        .Or()
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemBlueprintLibrary:SendGameplayEventToActor"))
        .Find("mov edx, [rsp+0x*]; mov rcx, [rsp+0x*]; mov r8, *; call 0x*")
        .Call()
        .Find("mov rax, [*]; mov rcx, *; mov edx, *; mov r8, *; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Get();

    return HandleGameplayEvent(this, EventTag, Payload);
}

TMap<FGameplayAbilitySpecHandleAndPredictionKey, FAbilityReplicatedDataCache>& UAbilitySystemComponent::GetAbilityTargetDataMap()
{
    static auto AbilityTargetDataMap = Anchor::Offset(TEXT("UAbilitySystemComponent::AbilityTargetDataMap"))
        .Exec(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:ServerSetReplicatedTargetDataCancelled"))
        .Find("call [rax+0x*]", 2)
        .Entry(TEXT("/Script/GameplayAbilities.Default__AbilitySystemComponent"))
        .Find("mov r9b, 0x1; call 0x*; add r*, 0x*")
        .Find("add r*, 0x*")
        .Or()
        .String(TEXT("Ability %s is overriding pending replicated target data."))
        .Start()
        .Find("lea *, [*+0x???]")
        .Get();

    return *(TMap<FGameplayAbilitySpecHandleAndPredictionKey, FAbilityReplicatedDataCache>*)((uint8_t*)this + AbilityTargetDataMap);
}

FAbilityReplicatedDataCache* TMap<FGameplayAbilitySpecHandleAndPredictionKey, FAbilityReplicatedDataCache>::Find(const FGameplayAbilitySpecHandleAndPredictionKey& Key)
{
    static auto ElementSize = (int32)Anchor::Offset(TEXT("TSetElement<TPair<FGameplayAbilitySpecHandleAndPredictionKey, FAbilityReplicatedDataCache>>"))
        .String(TEXT("Ability %s is overriding pending replicated target data."))
        .Start()
        .Find("imul *, *, 0x*")
        .Imm();

    static auto HashNextId = Anchor::Offset(TEXT("TSetElement<TPair<FGameplayAbilitySpecHandleAndPredictionKey, FAbilityReplicatedDataCache>>::HashNextId"))
        .String(TEXT("Ability %s is overriding pending replicated target data."))
        .Start()
        .Find("imul *, *, 0x*")
        .Find("mov *, [*+0x*]; cmp *, 0xffffffff")
        .Disp();

    if (Elements.Num() == NumFreeIndices)
        return nullptr;

    for (FSetElementId ElementId = Hash.GetAllocation()[GetTypeHash(Key) & (HashSize - 1)]; ElementId.IsValidId(); ElementId = *(FSetElementId*)(Elements.GetData() + ElementId * ElementSize + HashNextId))
    {
        if (*(FGameplayAbilitySpecHandleAndPredictionKey*)(Elements.GetData() + ElementId * ElementSize) == Key)
            return (FAbilityReplicatedDataCache*)(Elements.GetData() + ElementId * ElementSize + ElementSize - HashNextId);
    }

    return nullptr;
}

FAbilityReplicatedDataCache* FGameplayAbilityReplicatedDataContainer::Find(const FGameplayAbilitySpecHandleAndPredictionKey& Key)
{
    const int32 PairSize = FGameplayAbilitySpecHandleAndPredictionKey::GetTypeSize() + (int32)sizeof(TSharedRef<FAbilityReplicatedDataCache>);

    for (int32 Index = 0; Index < InUseData.Num(); Index++)
    {
        auto Pair = InUseData.GetData() + Index * PairSize;

        if (*(const FGameplayAbilitySpecHandleAndPredictionKey*)Pair == Key)
        {
            return &((const TSharedRef<FAbilityReplicatedDataCache>*)(Pair + FGameplayAbilitySpecHandleAndPredictionKey::GetTypeSize()))->Get();
        }
    }

    return nullptr;
}

bool UAbilitySystemComponent::TryActivateAbilitiesByTag(const FGameplayTagContainer& GameplayTagContainer, bool bAllowRemoteActivation)
{
    static auto TryActivateAbilitiesByTag = Anchor::Function<bool (*)(UAbilitySystemComponent*, const FGameplayTagContainer&, bool)>(TEXT("UAbilitySystemComponent::TryActivateAbilitiesByTag"))
        .Native(TEXT("/Script/GameplayAbilities.AbilitySystemComponent:TryActivateAbilitiesByTag"))
        .Get();

    return TryActivateAbilitiesByTag(this, GameplayTagContainer, bAllowRemoteActivation);
}

UAnimMontage* UAbilitySystemComponent::GetCurrentMontage() const
{
    static auto GetCurrentMontage = Anchor::Function<UAnimMontage* (*)(const UAbilitySystemComponent*)>(TEXT("UAbilitySystemComponent::GetCurrentMontage"))
        .Exec(TEXT("/Script/Engine.Character:StopAnimMontage"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Find("call 0x*")
        .Target()
        .Get();

    return GetCurrentMontage(this);
}
