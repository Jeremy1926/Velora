#include "pch.h"
#include "Pawns/FortPawn.h"
#include "Abilities/FortAbilitySystemComponent.h"
#include "AI/FortAIDirector.h"
#include "AI/FortAthenaAIBotController.h"
#include "AI/FortAthenaAIRuntimeParameters_Inventory.h"
#include "Athena/FortPlayerPawnAthena.h"
#include "Athena/GameStateComponents/FortGameStateComponent_BattleRoyaleGamePhaseLogic.h"
#include "Weapons/FortWeapon.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/Stack.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"
#include <intrin.h>

UClass* AFortPawn::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPawn"));

    return Class;
}

TMulticastDelegate<void, AFortPawn*, AFortWeapon*, AFortWeapon*>* AFortPawn::GetNotifyWeaponChange()
{
    static auto NotifyWeaponChange = Anchor::Data<TMulticastDelegate<void, AFortPawn*, AFortWeapon*, AFortWeapon*>*>(TEXT("AFortPawn::NotifyWeaponChange"))
        .String(TEXT("EquipWeapon - Weapon %s is owned by %s but %s attempted to being equip it."))
        .Find("mov r8, [*+0x*]; mov r9, *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rax, [0x*]")
        .Target()
        .Or()
        .String(TEXT("EquipWeapon - Weapon %s is owned by %s but %s attempted to being equip it."))
        .Find("mov r8, [*+0x*]; lea rcx, [0x*]; mov r9, *; mov rdx, *; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("EquipWeapon - Weapon %s is owned by %s but %s attempted to being equip it."))
        .Find("mov r8, [*+0x*]; mov r9, *; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return NotifyWeaponChange;
}

TMulticastDelegate<void, AFortPawn*, float>* AFortPawn::GetNotifyPawnNetCullDistanceChanged()
{
    static auto NotifyPawnNetCullDistanceChanged = Anchor::Data<TMulticastDelegate<void, AFortPawn*, float>*>(TEXT("AFortPawn::NotifyPawnNetCullDistanceChanged"))
        .FieldPattern("F3 0F 11 83 %o F3 0F 10 93 %o 48 8D 0D", AActor::StaticClass() ? AActor::StaticClass()->FindPropertyByName(FName(TEXT("NetCullDistanceSquared"))) : nullptr)
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .FieldPattern("F3 0F 10 93 %o 48 8D 0D ? ? ? ? 48 8B D3 E8", AActor::StaticClass() ? AActor::StaticClass()->FindPropertyByName(FName(TEXT("NetCullDistanceSquared"))) : nullptr)
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .FieldPattern("F3 0F 11 83 %o ? 8D 0D ? ? ? ? F3 0F 10 93 %o ? 8B D3 E8", AActor::StaticClass() ? AActor::StaticClass()->FindPropertyByName(FName(TEXT("NetCullDistanceSquared"))) : nullptr)
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .FieldPattern("F3 0F 10 93 %o ? 8B D3 ? 8D 0D ? ? ? ? E8", AActor::StaticClass() ? AActor::StaticClass()->FindPropertyByName(FName(TEXT("NetCullDistanceSquared"))) : nullptr)
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return NotifyPawnNetCullDistanceChanged;
}

AFortWeapon* AFortPawn::GetCurrentWeapon() const
{
    static auto CurrentWeapon = GetClass()->FindPropertyByName(FName(TEXT("CurrentWeapon")));

    return *CurrentWeapon->ContainerPtrToValuePtr<AFortWeapon*>(this);
}

void AFortPawn::UnequipCurrentWeapon(bool bSetWeaponAttachment)
{
    DETOUR(AFortPawn, UnequipCurrentWeapon, Anchor::Hook()
        .If(DETOUR_ORIGINAL(AFortWeapon, OnUnEquip))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:UnequipCurrentWeaponById"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .FieldHas("lea rcx, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("OnWeaponUnEquippedDelegate"))))
        .Or()
        .If(DETOUR_ORIGINAL(AFortWeapon, OnUnEquip))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:UnequipCurrentWeaponById"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .FieldHas("lea rdi, [*+%x]", StaticClass()->FindPropertyByName(FName(TEXT("OnWeaponUnEquippedDelegate"))))
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:UnequipCurrentWeaponById"))
        .Find("sbb r*, 0xffffffffffffffff")
        .Find("call 0x*")
        .Target()
        .FieldHas("add r*, %x", StaticClass()->FindPropertyByName(FName(TEXT("OnWeaponUnEquippedDelegate"))))
        .Inline());

    Original(bSetWeaponAttachment);

    AFortWeapon::FlushPendingUnequipRemovals();
}

AFortWeapon* AFortPawn::EquipWeaponDefinition(const UFortWeaponItemDefinition* WeaponData, const FGuid& ItemEntryGuid, const FGuid& TrackerGuid)
{
    static auto EquipWeaponDefinition = Anchor::Function<AFortWeapon* (*)(AFortPawn*, const UFortWeaponItemDefinition*, const FGuid&, const FGuid&)>(TEXT("AFortPawn::EquipWeaponDefinition"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:EquipWeaponDefinition"))
        .Find("setnz *; add r*, r*")
        .Find("cmp byte ptr [*+0x*], 0x3")
        .Smallest(TEXT("STAT_AFortPawn_EquipWeaponDefinition"))
        .Start()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPawn:EquipWeaponDefinition"))
        .Get();

    static auto bTakesDisableEquipAnimation = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPawn:EquipWeaponDefinition")))->FindPropertyByName(FName(TEXT("bDisableEquipAnimation"))) != nullptr;

    if (bTakesDisableEquipAnimation)
        return ((AFortWeapon* (*)(AFortPawn*, const UFortWeaponItemDefinition*, const FGuid&, const FGuid&, bool))EquipWeaponDefinition)(this, WeaponData, ItemEntryGuid, TrackerGuid, false);

    return EquipWeaponDefinition(this, WeaponData, ItemEntryGuid, TrackerGuid);
}

bool AFortPawn::EquipBestWeapon()
{
    static auto EquipBestWeapon = Anchor::VirtualFunction<bool (*)(AFortPawn*)>(TEXT("AFortPawn::EquipBestWeapon"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:EquipBestWeapon"))
        .Find("call [rax+0x*]")
        .Get();

    return EquipBestWeapon(this);
}

UAbilitySystemComponent* AFortPawn::GetAbilitySystemComponent() const
{
    static auto AbilitySystemComponent = GetClass()->FindPropertyByName(FName(TEXT("AbilitySystemComponent")));

    return *AbilitySystemComponent->ContainerPtrToValuePtr<UFortAbilitySystemComponent*>(this);
}

void AFortPawn::StopPerformingNativeAction(const FGameplayTag& ActionTag)
{
    static auto StopPerformingNativeAction = Anchor::VirtualFunction<void (*)(AFortPawn*, const FGameplayTag&)>(TEXT("AFortPawn::StopPerformingNativeAction"))
        .Strings(TEXT("Can't stop native action %s, not active!"), TEXT("Native Action Role(%s) Can't stop %s, not active!"))
        .Start()
        .Log(TEXT("UFortAbilitySystemComponent::StopPerformingNativeAction"))
        .VirtualIs(TEXT("/Script/FortniteGame.Default__FortPawn"), "mov rcx, [rcx+0x*]; test rcx, rcx; jnz %t")
        .Or()
        .Strings(TEXT("Can't stop native action %s, not active!"), TEXT("Native Action Role(%s) Can't stop %s, not active!"))
        .Start()
        .VirtualIs(TEXT("/Script/FortniteGame.Default__FortPawn"), "sub rsp, 0x28; mov rcx, [rcx+0x*]; test rcx, rcx; jz 0x*; call %t")
        .Or()
        .String("OnGoalActorChanged")
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Find("call [*+0x*]; test al, al; jz 0x*")
        .Find("call [*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawn"), "mov rcx, [rcx+0x*]; test rcx, rcx; jnz 0x*; ret")
        .Or()
        .String("OnGoalActorChanged")
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Start()
        .Find("call [*+0x*]; test al, al; jz 0x*")
        .Find("call [*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawn"), "mov rcx, [rcx+0x*]; test rcx, rcx; jnz 0x*; ret")
        .Get();

    StopPerformingNativeAction(this, ActionTag);
}

EFortMovementStyle::Type AFortPawn::GetCurrentMovementStyle() const
{
    static auto CurrentMovementStyle = StaticClass()->FindPropertyByName(FName(TEXT("CurrentMovementStyle")));

    return (EFortMovementStyle::Type)*CurrentMovementStyle->ContainerPtrToValuePtr<uint8>(this);
}

void AFortPawn::SetCurrentMovementStyle(EFortMovementStyle::Type NewMovementStyle)
{
    static auto SetCurrentMovementStyle = Anchor::VirtualFunction<void (*)(AFortPawn*, uint8)>(TEXT("AFortPawn::SetCurrentMovementStyle"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:SetCurrentMovementStyle"))
        .Find("sbb *, 0xffffffffffffffff")
        .Find("call [r*+0x*]")
        .Get();

    SetCurrentMovementStyle(this, (uint8)NewMovementStyle);
}

bool AFortPawn::GetIsDBNO() const
{
    static auto bIsDBNO = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsDBNO")));

    return bIsDBNO->GetPropertyValue_InContainer(this);
}

void AFortPawn::SetIsDBNO(bool bInIsDBNO)
{
    static auto bIsDBNO = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsDBNO")));
    static auto SetIsDBNO = Anchor::VirtualFunction<void (*)(AFortPawn*, bool)>(TEXT("AFortPawn::SetIsDBNO"))
        .FieldPattern("44 88 81 %b 41 F6 C0 %m", bIsDBNO)
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .FieldPattern("0A ? 88 ? %b F6 ? %m", bIsDBNO)
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .FieldPattern("0A ? F6 ? %m 88 ? %b", bIsDBNO)
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .FieldPattern("0A ? 88 ? %b 0F 8C", bIsDBNO)
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .FieldPattern("0A ? 88 ? %b 7D", bIsDBNO)
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .FieldPattern("08 ? 88 ? %b 84", bIsDBNO)
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Get();

    if (SetIsDBNO)
    {
        SetIsDBNO(this, bInIsDBNO);
        return;
    }

    bIsDBNO->SetPropertyValue_InContainer(this, bInIsDBNO);
}

bool AFortPawn::GetIsInvulnerable() const
{
    static auto bIsInvulnerable = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsInvulnerable")));

    return bIsInvulnerable->GetPropertyValue_InContainer(this);
}

void AFortPawn::SetIsInvulnerable(bool bInIsInvulnerable)
{
    static auto bIsInvulnerable = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsInvulnerable")));

    bIsInvulnerable->SetPropertyValue_InContainer(this, bInIsInvulnerable);
}

bool AFortPawn::GetIsInVortex() const
{
    static auto bIsInVortex = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsInVortex")));

    return bIsInVortex->GetPropertyValue_InContainer(this);
}

bool AFortPawn::GetWasDBNOOnDeath() const
{
    static auto bWasDBNOOnDeath = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bWasDBNOOnDeath")));

    return bWasDBNOOnDeath->GetPropertyValue_InContainer(this);
}

void AFortPawn::SetPlayedDying(bool bInPlayedDying)
{
    static auto bPlayedDying = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bPlayedDying")));

    bPlayedDying->SetPropertyValue_InContainer(this, bInPlayedDying);
}

void AFortPawn::SetMovingEmote(bool bInMovingEmote)
{
    static auto bMovingEmote = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bMovingEmote")));

    bMovingEmote->SetPropertyValue_InContainer(this, bInMovingEmote);
}

void AFortPawn::SetMovingEmoteForwardOnly(bool bInMovingEmoteForwardOnly)
{
    static auto bMovingEmoteForwardOnly = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bMovingEmoteForwardOnly")));

    bMovingEmoteForwardOnly->SetPropertyValue_InContainer(this, bInMovingEmoteForwardOnly);
}

void AFortPawn::SetMovingEmoteFollowingOnly(bool bInMovingEmoteFollowingOnly)
{
    static auto bMovingEmoteFollowingOnly = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bMovingEmoteFollowingOnly")));

    if (bMovingEmoteFollowingOnly)
        bMovingEmoteFollowingOnly->SetPropertyValue_InContainer(this, bInMovingEmoteFollowingOnly);
}

void AFortPawn::SetMovingEmoteSkipLandingFX(bool bInMovingEmoteSkipLandingFX)
{
    static auto bMovingEmoteSkipLandingFX = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bMovingEmoteSkipLandingFX")));

    if (bMovingEmoteSkipLandingFX)
        bMovingEmoteSkipLandingFX->SetPropertyValue_InContainer(this, bInMovingEmoteSkipLandingFX);
}

void AFortPawn::SetEmoteWalkSpeed(float InEmoteWalkSpeed)
{
    static auto EmoteWalkSpeed = GetClass()->FindPropertyByName(FName(TEXT("EmoteWalkSpeed")));

    *EmoteWalkSpeed->ContainerPtrToValuePtr<float>(this) = InEmoteWalkSpeed;
}

void AFortPawn::MovingEmoteStopped()
{
    SetMovingEmote(false);
    SetMovingEmoteForwardOnly(false);
    SetMovingEmoteFollowingOnly(false);
    SetMovingEmoteSkipLandingFX(false);
}

void AFortPawn::execMovingEmoteStopped(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(AFortPawn, execMovingEmoteStopped, Anchor::Hook()
        .If(AFortPawn::StaticClass()->FindPropertyByName(FName(TEXT("bMovingEmote"))))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:MovingEmoteStopped"))
        .Find("mov [*+0x20], *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Is("ret*")
        .Or()
        .If(AFortPawn::StaticClass()->FindPropertyByName(FName(TEXT("bMovingEmote"))))
        .StubExec(TEXT("/Script/FortniteGame.FortPawn:MovingEmoteStopped"))
        .Optional()
        .InExec(TEXT("/Script/FortniteGame.FortPawn:MovingEmoteStopped")));

    Stack.Code += !!Stack.Code;

    MovingEmoteStopped();
}

FMulticastScriptDelegate& AFortPawn::GetOnWeaponUnEquippedDelegate()
{
    static auto OnWeaponUnEquippedDelegate = GetClass()->FindPropertyByName(FName(TEXT("OnWeaponUnEquippedDelegate")));

    return *OnWeaponUnEquippedDelegate->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this);
}

UFortItemDefinition* AFortPawn::GetLastReplicatedEmoteExecuted() const
{
    static auto LastReplicatedEmoteExecuted = GetClass()->FindPropertyByName(FName(TEXT("LastReplicatedEmoteExecuted")));

    return LastReplicatedEmoteExecuted ? *LastReplicatedEmoteExecuted->ContainerPtrToValuePtr<UFortItemDefinition*>(this) : nullptr;
}

void AFortPawn::SetLastReplicatedEmoteExecuted(UFortItemDefinition* InLastReplicatedEmoteExecuted)
{
    static auto LastReplicatedEmoteExecuted = GetClass()->FindPropertyByName(FName(TEXT("LastReplicatedEmoteExecuted")));

    if (LastReplicatedEmoteExecuted)
        *LastReplicatedEmoteExecuted->ContainerPtrToValuePtr<UFortItemDefinition*>(this) = InLastReplicatedEmoteExecuted;
}

void AFortPawn::OnRep_LastReplicatedEmoteExecuted(const UFortItemDefinition* PreviousValue)
{
    static auto OnRepFunction = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPawn:OnRep_LastReplicatedEmoteExecuted"));
    static auto bTakesPreviousValue = OnRepFunction && OnRepFunction->FindPropertyByName(FName(TEXT("PreviousValue")));

    if (bTakesPreviousValue)
    {
        static auto OnRepWithPreviousValue = Anchor::VirtualFunction<void (*)(AFortPawn*, const UFortItemDefinition*)>(TEXT("AFortPawn::OnRep_LastReplicatedEmoteExecuted previous value"))
            .Exec(TEXT("/Script/FortniteGame.FortPawn:OnRep_LastReplicatedEmoteExecuted"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call [rax+0x*]")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortPawn:OnRep_LastReplicatedEmoteExecuted"))
            .Find("setnz *; add r*, r*")
            .Find("call [rax+0x*]")
            .Get();

        OnRepWithPreviousValue(this, PreviousValue);

        return;
    }

    static auto OnRep_LastReplicatedEmoteExecuted = Anchor::Optional<void (*)(AFortPawn*)>(TEXT("AFortPawn::OnRep_LastReplicatedEmoteExecuted"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:OnRep_LastReplicatedEmoteExecuted"))
        .Find("mov [*+0x20], *")
        .Is("mov [*+0x20], *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Get();

    if (OnRep_LastReplicatedEmoteExecuted)
        return OnRep_LastReplicatedEmoteExecuted(this);

    static auto VirtualOnRep_LastReplicatedEmoteExecuted = Anchor::VirtualFunction<void (*)(AFortPawn*)>(TEXT("AFortPawn::OnRep_LastReplicatedEmoteExecuted"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:OnRep_LastReplicatedEmoteExecuted"))
        .Find("mov [*+0x20], *")
        .Is("mov [*+0x20], *; mov rax, [rcx]; jmp [rax+0x*]")
        .Optional()
        .Find("jmp [rax+0x*]")
        .Get();

    VirtualOnRep_LastReplicatedEmoteExecuted(this);
}

UFortHealthSet* AFortPawn::GetHealthSet() const
{
    static auto HealthSet = GetClass()->FindPropertyByName(FName(TEXT("HealthSet")));

    return *HealthSet->ContainerPtrToValuePtr<UFortHealthSet*>(this);
}

float AFortPawn::GetHealth() const
{
    static auto GetHealth = Anchor::VirtualFunction<float (*)(const AFortPawn*)>(TEXT("AFortPawn::GetHealth"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:GetHealth"))
        .Find("call [*]")
        .Get();

    return GetHealth(this);
}

float AFortPawn::GetShield() const
{
    static auto GetShield = Anchor::VirtualFunction<float (*)(const AFortPawn*)>(TEXT("AFortPawn::GetShield"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:GetShield"))
        .Find("call [*]")
        .Get();

    return GetShield(this);
}

bool AFortPawn::IsDead() const
{
    static auto bIsDying = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsDying")));

    return GetHealth() <= 0.0f || bIsDying->GetPropertyValue_InContainer(this) || IsPendingKillPending();
}

FMulticastScriptDelegate& AFortPawn::GetOnPawnHealthChanged()
{
    static auto OnPawnHealthChanged = StaticClass()->FindPropertyByName(FName(TEXT("OnPawnHealthChanged")));

    return *OnPawnHealthChanged->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this);
}

void AFortPawn::SetHealth(float NewHealth)
{
    DETOUR(AFortPawn, SetHealth, Anchor::Hook()
        .String(TEXT("UFortPawnComponent_Convert::InternalConvertPawn"))
        .Start()
        .Find("call [rax+0x*]; mov rcx, *; movaps xmm1, xmm0; call 0x*")
        .Find("call 0x*")
        .Or()
        .String(TEXT("UFortPawnComponent_Convert::InternalConvertPawn"))
        .Start()
        .Find("call [rax+0x*]; movaps xmm1, xmm0; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Or()
        .String(TEXT("&UFortPawnComponent_Convert::OnConvertedPawnDied"))
        .Start()
        .Find("call [rax+0x*]; mov rcx, *; movaps xmm1, xmm0; call 0x*")
        .Find("call 0x*")
        .Or()
        .String(TEXT("&UFortPawnComponent_Convert::OnConvertedPawnDied"))
        .Start()
        .Find("call [rax+0x*]; movaps xmm1, xmm0; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Or()
        .FieldPattern("80 BF %b 00 79 ? 48 8B 07 48 89 F9 FF 90 ? ? ? ? 48 89 F9 0F 28 C8 E8", (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsDBNO"))))
        .Find("call 0x*")
        .IsCallTo(Anchor::Address().Native(TEXT("/Script/FortniteGame.FortPawn:SetHealth")).Get())
        .Or()
        .FieldPattern("80 B8 %b 00 79 ? 48 8B 7C 24 ? 48 8B 07 48 89 F9 FF 90 ? ? ? ? 48 89 F9 0F 28 C8 E8", (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsDBNO"))))
        .Find("call 0x*")
        .IsCallTo(Anchor::Address().Native(TEXT("/Script/FortniteGame.FortPawn:SetHealth")).Get())
        .Or()
        .FieldPattern("80 B8 %b 00 79 ? 48 8B BC 24 ? ? ? ? 48 8B 07 48 89 F9 FF 90 ? ? ? ? 48 89 F9 0F 28 C8 E8", (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bIsDBNO"))))
        .Find("call 0x*")
        .IsCallTo(Anchor::Address().Native(TEXT("/Script/FortniteGame.FortPawn:SetHealth")).Get())
        .Optional()
        .AtCall());

    if (auto PlayerPawn = Cast<AFortPlayerPawnAthena>(this); PlayerPawn && GetIsDBNO())
        PlayerPawn->ForceReviveFromDBNO(GetController());

    Original(NewHealth);
}

bool AFortPawn::DropLootOnDeath()
{
    DETOUR(AFortPawn, DropLootOnDeath, Anchor::Hook()
        .If(FAILootInfoRowEntry::StaticStruct() && FAILootInfoRowEntry::StaticStruct()->FindPropertyByName(FName(TEXT("OptionalCondition"))))
        .String(TEXT("AFortAthenaAIBotController::DropLootOnDeath"))
        .Start()
        .Find("cmp [rax+0x10], *; jz *; mov rcx, *; call 0x*; test *, *; jz *; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Or()
        .If(FAILootInfoRowEntry::StaticStruct() && FAILootInfoRowEntry::StaticStruct()->FindPropertyByName(FName(TEXT("OptionalCondition"))))
        .FieldPattern("38 ? %o", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("bShouldDropItemsOnDeath"))))
        .Start()
        .Find("cmp [r*+0x10], *; jz *; mov rcx, *; call 0x*; test *, *; jz *; mov rcx, *; call 0x*")
        .Find("call 0x*", 2)
        .Optional()
        .AtCall());

    const bool bIsPlayerPawn = Original();

    if (auto BotController = bIsPlayerPawn ? Cast<AFortAthenaAIBotController>(GetController()) : nullptr)
        BotController->DropLootInfoOnDeath(this);

    return bIsPlayerPawn;
}

UFortMovementSet* AFortPawn::GetMovementSet() const
{
    static auto MovementSet = GetClass()->FindPropertyByName(FName(TEXT("MovementSet")));

    return *MovementSet->ContainerPtrToValuePtr<UFortMovementSet*>(this);
}

void AFortPawn::SetCustomTimeDilation(float InCustomTimeDilation)
{
    static auto SetCustomTimeDilation = Anchor::Function<void (*)(AFortPawn*, float)>(TEXT("AFortPawn::SetCustomTimeDilation"))
        .Body(TEXT("/Script/FortniteGame.FortMovementSet:OnRep_SpeedMultiplier"))
        .Find("movaps xmm1, xmm0; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    SetCustomTimeDilation(this, InCustomTimeDilation);
}

void AFortPawn::LaunchCharacterJump(const FVector& LaunchVelocity, bool bXYOverride, bool bZOverride, bool bIgnoreFallDamage, bool bPlayFeedbackEvent)
{
    static auto LaunchCharacterJump = Anchor::Optional<void (*)(AFortPawn*, const TGameValue<FVector>&, bool, bool, bool, bool)>(TEXT("AFortPawn::LaunchCharacterJump"))
        .Native(TEXT("/Script/FortniteGame.FortPawn:LaunchCharacterJump"))
        .Get();
    static auto bVirtualAfterInlinedFinish = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:LaunchCharacterJump"))
        .Has("bt rax, 0x8")
        .Find("mov [*+0x20], *")
        .Find("setnz *; *; add r*, r*")
        .Find("call [*+0x*]")
        .Get();

    if (LaunchCharacterJump && !bVirtualAfterInlinedFinish)
        return LaunchCharacterJump(this, LaunchVelocity, bXYOverride, bZOverride, bIgnoreFallDamage, bPlayFeedbackEvent);

    static auto VirtualLaunchCharacterJump = Anchor::VirtualFunction<void (*)(AFortPawn*, const TGameValue<FVector>&, bool, bool, bool, bool)>(TEXT("AFortPawn::LaunchCharacterJump"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:LaunchCharacterJump"))
        .Has("call [rax+0x80]; test al, al")
        .Find("mov [*+0x20], *")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:LaunchCharacterJump"))
        .Has("bt rax, 0x8")
        .Find("mov [*+0x20], *")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:LaunchCharacterJump"))
        .Has("bt rax, 0x8")
        .Find("mov [*+0x20], *")
        .Find("setnz *; *; add r*, r*")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:LaunchCharacterJump"))
        .Find("mov [*+0x20], *")
        .Find("call [*+0x*]")
        .Get();

    VirtualLaunchCharacterJump(this, LaunchVelocity, bXYOverride, bZOverride, bIgnoreFallDamage, bPlayFeedbackEvent);
}

void AFortPawn::SetGravityMultiplier(float NewGravityVal)
{
    static auto VirtualSetGravityMultiplier = Anchor::VirtualFunction<void (*)(AFortPawn*, float)>(TEXT("AFortPawn::SetGravityMultiplier"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:SetGravityMultiplier"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call *")
        .Is("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:SetGravityMultiplier"))
        .Find("setnz *; add r*, r*")
        .Find("call *")
        .Is("call [rax+0x*]")
        .Optional()
        .Get();

    if (VirtualSetGravityMultiplier)
    {
        VirtualSetGravityMultiplier(this, NewGravityVal);

        return;
    }

    static auto SetGravityMultiplier = Anchor::Function<void (*)(AFortPawn*, float)>(TEXT("AFortPawn::SetGravityMultiplier"))
        .Native(TEXT("/Script/FortniteGame.FortPawn:SetGravityMultiplier"))
        .Get();

    SetGravityMultiplier(this, NewGravityVal);
}

void AFortPawn::Suicide()
{
    static auto Suicide = Anchor::VirtualFunction<void (*)(AFortPawn*)>(TEXT("AFortPawn::Suicide"))
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPawn"), "mov rax, [rcx]; mov rdx, rcx; jmp [rax+0x*]")
        .Or()
        .VirtualMatch(TEXT("/Script/FortniteGame.Default__FortPawn"), "mov rax, [rcx]; mov rax, [rax+0x*]; mov rdx, rcx; jmp rax")
        .Get();

    Suicide(this);
}

TArray<AFortWeapon*>& AFortPawn::GetCurrentWeaponList()
{
    static auto CurrentWeaponList = GetClass()->FindPropertyByName(FName(TEXT("CurrentWeaponList")));

    return *CurrentWeaponList->ContainerPtrToValuePtr<TArray<AFortWeapon*>>(this);
}

void AFortPawn::PossessedBy(AController* NewController)
{
    DETOUR(AFortPawn, PossessedBy, Anchor::Hook()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; mov rcx, *; and al, 0x3; mov [0x*], al")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "mov rcx, *; inc al; and al, 0x3; mov [0x*], al")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov rcx, *; mov [0x*], al")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .String("OnGoalActorChanged")
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .String("OnGoalActorChanged")
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Optional()
        .Inline());

    Original(NewController);

    if (auto AIDirector = AFortAIDirector::GetCurrent(this))
        AIDirector->RegisterPawn(this);
}

void AFortPawn::UnPossessed()
{
    DETOUR(AFortPawn, UnPossessed, Anchor::Hook()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; mov rcx, *; and al, 0x3; mov [0x*], al")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), 0x8)
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "mov rcx, *; inc al; and al, 0x3; mov [0x*], al")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), 0x8)
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .FieldUserIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), "mov *, [*+%x]", AFortPlayerPawnAthena::StaticClass()->FindPropertyByName(FName(TEXT("SafeZoneAppliedGE"))), "inc al; and al, 0x3; mov rcx, *; mov [0x*], al")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), 0x8)
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .String("OnGoalActorChanged")
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), 0x8)
        .Or()
        .If(UFortGameStateComponent_BattleRoyaleGamePhaseLogic::StaticClass())
        .String("OnGoalActorChanged")
        .Start()
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), 0x8)
        .Optional()
        .Inline());

    if (auto AIDirector = AFortAIDirector::GetCurrent(this))
        AIDirector->UnregisterPawn(this);

    Original();
}

void AFortPawn::UpdateCullDistance()
{
    static auto UpdateCullDistance = Anchor::VirtualFunction<void (*)(AFortPawn*)>(TEXT("AFortPawn::UpdateCullDistance"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:SetPawnVisibility"))
        .Has("call [rax+0x80]; test al, al")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:SetPawnVisibility"))
        .Has("bt rax, 0x8")
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:SetPawnVisibility"))
        .Find("add [*+0x20], *")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:SetPawnVisibility"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:SetPawnVisibility"))
        .Find("call [rax+0x*]")
        .Get(sizeof(void*));

    UpdateCullDistance(this);
}

bool AFortPawn::UpdateSharedReplication()
{
    static auto UpdateSharedReplication = Anchor::VirtualFunction<bool (*)(AFortPawn*)>(TEXT("AFortPawn::UpdateSharedReplication"))
        .Event(TEXT("FastSharedReplication"))
        .Caller()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortAIPawn"))
        .Or()
        .Event(TEXT("FastSharedReplication"))
        .Caller()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .Event(TEXT("FastSharedReplication"))
        .VirtualCaller(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .Event(TEXT("FastSharedReplication"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"))
        .Or()
        .Event(TEXT("FastSharedReplication"))
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortAIPawn"))
        .Get();

    return UpdateSharedReplication(this);
}

FGameplayEventData* AFortPawn::GetLandedEventData(FGameplayEventData* OutEventData, float FallDistance, const FHitResult& Hit)
{
    DETOUR(AFortPawn, GetLandedEventData, Anchor::Hook()
        .Exec(TEXT("/Script/Engine.Character:OnWalkingOffLedge"))
        .Find("call [rax+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), -0x8)
        .Find("cmp byte ptr [*+0x*], 0x1; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("call [rax+0x*]; lea rcx, [*]; mov rax, [rcx]; call [rax+0x10]; mov r*, rax; test rax, rax; jz 0x*; mov rcx, rax; call 0x*; test al, al; jz 0x*; mov r*, [r*]; mov r*, [r*+0x*]; call 0x*")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Or()
        .Exec(TEXT("/Script/Engine.Character:OnWalkingOffLedge"))
        .Find("call [rax+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), -0x8)
        .Find("call [rax+0x*]; lea rcx, [*]; mov rax, [r*+0x*]; call [rax+0x10]; test rax, rax; jz 0x*; mov r*, rax")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Optional()
        .Inline());

    const bool bIsLandedCall = Anchor::At(_ReturnAddress()).Is("lea rcx, [*]; mov rax, [*]; call [rax+0x10]");

    Original(OutEventData, FallDistance, Hit);

    if (auto OwnAbilitySystemComponent = bIsLandedCall && HasAuthority() ? GetAbilitySystemComponent() : nullptr)
        HandleFallingDamage(FallDistance, OwnAbilitySystemComponent, OutEventData, 1.0f);

    return OutEventData;
}

void AFortPawn::HandleFallingDamage(float FallDistance, UAbilitySystemComponent* InAbilitySystemComponent, const FGameplayEventData* EventData, float DamageMultiplier)
{
    static auto HandleFallingDamage = Anchor::VirtualFunction<void (*)(AFortPawn*, float, UAbilitySystemComponent*, const FGameplayEventData*, float)>(TEXT("AFortPawn::HandleFallingDamage"))
        .Exec(TEXT("/Script/Engine.Character:OnWalkingOffLedge"))
        .Find("call [rax+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), -0x8)
        .Find("cmp byte ptr [*+0x*], 0x1; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("call [rax+0x*]; lea rcx, [*]; mov rax, [rcx]; call [rax+0x10]")
        .Or()
        .Exec(TEXT("/Script/Engine.Character:OnWalkingOffLedge"))
        .Find("call [rax+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortPawn"), -0x8)
        .Find("call [rax+0x*]; lea rcx, [*]; mov rax, [r*+0x*]; call [rax+0x10]")
        .Get(sizeof(void*));

    HandleFallingDamage(this, FallDistance, InAbilitySystemComponent, EventData, DamageMultiplier);
}

void AFortPawn::ForceKillWithTags(const FGameplayTagContainer& DeathReasons, AController* KillerController, AActor* KillerActor)
{
    static auto ForceKillWithTags = Anchor::Function<void (*)(AFortPawn*, const FGameplayTagContainer&, AController*, AActor*)>(TEXT("AFortPawn::ForceKillWithTags"))
        .Native(TEXT("/Script/FortniteGame.FortPawn:ForceKillWithTags"))
        .Get();

    ForceKillWithTags(this, DeathReasons, KillerController, KillerActor);
}

bool AFortPawn::InternalEquipWeapon(AFortWeapon* Weapon)
{
    static auto InternalEquipWeapon = Anchor::VirtualFunction<bool (*)(AFortPawn*, AFortWeapon*)>(TEXT("AFortPawn::InternalEquipWeapon"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:ClientInternalEquipWeapon"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Is("mov rax, [rcx]; jmp [rax+0x*]")
        .Find("jmp [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:ClientInternalEquipWeapon"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPawn"))
        .Is("mov rax, [rcx]; mov rax, [rax+0x*]; jmp rax")
        .Find("mov rax, [rax+0x*]")
        .Get();

    return InternalEquipWeapon(this, Weapon);
}

void AFortPawn::ServerInternalEquipWeapon_Implementation(AFortWeapon* Weapon)
{
    DETOUR(AFortPawn, ServerInternalEquipWeapon_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:ServerInternalEquipWeapon"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]; test al, al")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawn"), "ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:ServerInternalEquipWeapon"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    InternalEquipWeapon(Weapon);
}

void AFortPawn::MulticastLinkAnimLayer(TSubclassOf<UAnimInstance> AnimLayer)
{
    static auto MulticastLinkAnimLayer = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPawn:MulticastLinkAnimLayer"));
    static auto MulticastLinkAnimLayer_Implementation = Anchor::VirtualFunction<void (*)(AFortPawn*, TSubclassOf<UAnimInstance>)>(TEXT("AFortPawn::MulticastLinkAnimLayer_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:MulticastLinkAnimLayer"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Get();
    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:MulticastLinkAnimLayer"))
        .Find("lea rdx, [rsp+0x*]; mov [rdx], rax; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Get();

    CallRemoteFunction(MulticastLinkAnimLayer, &AnimLayer, nullptr, nullptr);

    if (bClassByAddress)
        return MulticastLinkAnimLayer_Implementation.As<void (*)(AFortPawn*, const TSubclassOf<UAnimInstance>*)>()(this, &AnimLayer);

    MulticastLinkAnimLayer_Implementation(this, AnimLayer);
}

void AFortPawn::BroadcastLinkAnimLayer_Implementation(TSubclassOf<UAnimInstance> AnimLayer)
{
    DETOUR(AFortPawn, BroadcastLinkAnimLayer_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:BroadcastLinkAnimLayer"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:BroadcastLinkAnimLayer"))
        .Find("lea rdx, [rsp+0x*]; mov [rdx], rax; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Get();

    MulticastLinkAnimLayer(bClassByAddress ? **(UClass***)&AnimLayer : (UClass*)AnimLayer);
}

void AFortPawn::MulticastUnlinkAnimLayer(TSubclassOf<UAnimInstance> AnimLayer)
{
    static auto MulticastUnlinkAnimLayer = (UFunction*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPawn:MulticastUnlinkAnimLayer"));
    static auto MulticastUnlinkAnimLayer_Implementation = Anchor::VirtualFunction<void (*)(AFortPawn*, TSubclassOf<UAnimInstance>)>(TEXT("AFortPawn::MulticastUnlinkAnimLayer_Implementation"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:MulticastUnlinkAnimLayer"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .Get();
    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:MulticastUnlinkAnimLayer"))
        .Find("lea rdx, [rsp+0x*]; mov [rdx], rax; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Get();

    CallRemoteFunction(MulticastUnlinkAnimLayer, &AnimLayer, nullptr, nullptr);

    if (bClassByAddress)
        return MulticastUnlinkAnimLayer_Implementation.As<void (*)(AFortPawn*, const TSubclassOf<UAnimInstance>*)>()(this, &AnimLayer);

    MulticastUnlinkAnimLayer_Implementation(this, AnimLayer);
}

void AFortPawn::BroadcastUnlinkAnimLayer_Implementation(TSubclassOf<UAnimInstance> AnimLayer)
{
    DETOUR(AFortPawn, BroadcastUnlinkAnimLayer_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:BroadcastUnlinkAnimLayer"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:BroadcastUnlinkAnimLayer"))
        .Find("lea rdx, [rsp+0x*]; mov [rdx], rax; mov rax, [*]; mov rcx, *; call [rax+0x*]")
        .Get();

    MulticastUnlinkAnimLayer(bClassByAddress ? **(UClass***)&AnimLayer : (UClass*)AnimLayer);
}

void AFortPawn::ServerClearOverriddenItemWrap_Implementation(FGuid ItemGuid)
{
    DETOUR(AFortPawn, ServerClearOverriddenItemWrap_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:ServerClearOverriddenItemWrap"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto ClearOverriddenItemWrap = Anchor::Function<void (*)(AFortPawn*, const FGuid&)>(TEXT("AFortPawn::ClearOverriddenItemWrap"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:ClearOverriddenItemWrap"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; movups xmm0, [r*]")
        .Target()
        .Get();

    ClearOverriddenItemWrap(this, ItemGuid);
}

void AFortPawn::ServerClearOverrideWrapFromItems_Implementation(const TSoftObjectPtr<UAthenaItemWrapDefinition>& ItemWrap)
{
    DETOUR(AFortPawn, ServerClearOverrideWrapFromItems_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPawn:ServerClearOverrideWrapFromItems"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawn"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto ClearOverrideWrapFromItems = Anchor::Function<void (*)(AFortPawn*, const TSoftObjectPtr<UAthenaItemWrapDefinition>&)>(TEXT("AFortPawn::ClearOverrideWrapFromItems"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:ClearOverrideWrapFromItems"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call 0x*")
        .Target()
        .Get();

    ClearOverrideWrapFromItems(this, ItemWrap);
}
