#include "pch.h"
#include "Abilities/FortGameplayAbility_RangedWeapon.h"
#include "Engine/EngineTypes.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortGameplayAbility_RangedWeapon::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortGameplayAbility_RangedWeapon"));

    return Class;
}

void UFortGameplayAbility_RangedWeapon::MakeTargetDataHandleFromHitResults(FGameplayAbilityTargetDataHandle& OutTargetData, const FHitResult& HitResult)
{
    struct
    {
        const FHitResult* Data;
        int32 ArrayNum;
        int32 ArrayMax;
    } HitResults{ &HitResult, 1, 1 };

    static auto MakeStaticTargetDataHandleFromHitResults = Anchor::Optional<void (*)(FGameplayAbilityTargetDataHandle*, const void*)>(TEXT("UFortGameplayAbility_RangedWeapon::MakeTargetDataHandleFromHitResults"))
        .String(TEXT("STAT_FortGA_Ranged_OnTargetDataReadyCB"))
        .Find("lea rcx, [rsp+0x*]; lea rdx, [rsp+0x*]; call 0x*")
        .Call()
        .Is("push r15; push r14; push r13; push r12; push rsi; push rdi; push rbp; push rbx; sub rsp, 0x*; mov rsi, rcx; mov byte ptr [rcx], 0x0; mov qword ptr [rcx+0x*], 0x0")
        .Get();

    if (MakeStaticTargetDataHandleFromHitResults)
        return MakeStaticTargetDataHandleFromHitResults(&OutTargetData, &HitResults);

    static auto MakeTargetDataHandleFromHitResults = Anchor::Function<void (*)(UFortGameplayAbility_RangedWeapon*, FGameplayAbilityTargetDataHandle*, const void*)>(TEXT("UFortGameplayAbility_RangedWeapon::MakeTargetDataHandleFromHitResults"))
        .String(TEXT("STAT_FortGA_Ranged_OnTargetDataReadyCB"))
        .Find("lea r8, [rsp+0x*]; lea rdx, [rbp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortGA_Ranged_OnTargetDataReadyCB"))
        .Find("lea r8, [rbp-0x*]; lea rdx, [rbp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortGA_Ranged_OnTargetDataReadyCB"))
        .Find("lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_FortGA_Ranged_OnTargetDataReadyCB"))
        .Find("lea rdx, [rbp-0x*]; lea r8, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    MakeTargetDataHandleFromHitResults(this, &OutTargetData, &HitResults);
}
