#include "pch.h"
#include "GameDataBR.h"
#include "FortAssetManager.h"
#include "Items/FortLootPackage.h"
#include "UObject/UnrealType.h"
#include "UObject/Class.h"
#include "UObject/SoftObjectPtr.h"
#include "Abilities/FortAbilitySet.h"
#include "Templates/Casts.h"
#include "Scanner.h"

UGameDataBR* UGameDataBR::Get()
{
    return UFortAssetManager::Get().GetGameDataBR();
}

UFortAbilitySet* UGameDataBR::GetPlayerAbilitySetBR() const
{
    static auto bInlined = Anchor::Exists()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; lea rcx, [rax+0x*]; mov r8b, 0x1; movzx edx, r8b; call 0x*")
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; lea rcx, [rax+0x*]; mov r8b, 0x1; mov dl, r8b; call 0x*")
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; lea rcx, [rax+0x*]; mov r8b, *; mov dl, 0x1; call 0x*")
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; mov r8b, *; lea rcx, [rax+0x*]; mov dl, 0x1; call 0x*")
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; mov r8b, *; mov dl, 0x1; lea rcx, [rax+0x*]; call 0x*")
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; mov dl, 0x1; mov r8b, *; lea rcx, [rax+0x*]; call 0x*")
        .Get();

    static auto GetPlayerAbilitySetBR =Anchor::Optional<UFortAbilitySet* (*)(const UGameDataBR*)>(TEXT("UGameDataBR::GetPlayerAbilitySetBR"))
        .If(!Anchor::String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!")).Start().Find("call 0x*; mov rcx, rax; call 0x*; lea rcx, [rax+0x*]").Get() && !Anchor::String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!")).Start().Find("call 0x*; mov dl, 0x1; lea rcx, [rax+0x*]").Get() && !Anchor::String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!")).Start().Find("call 0x*; mov r8b, 0x1; mov dl, r8b; lea rcx, [rax+0x*]").Get())
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Call(2)
        .Get();

    if (GetPlayerAbilitySetBR && !bInlined)
        return GetPlayerAbilitySetBR(this);

    static auto PlayerAbilitySetBR = GetClass()->FindPropertyByName(FName(TEXT("PlayerAbilitySetBR")));

    return PlayerAbilitySetBR ? PlayerAbilitySetBR->ContainerPtrToValuePtr<TSoftObjectPtr<UFortAbilitySet>>(this)->LoadSynchronous() : nullptr;
}

UObject* UGameDataBR::GetFortWeaponPickupSpawnAmmoData() const
{
    static auto FortWeaponPickupSpawnAmmoData = GetClass()->FindPropertyByName(FName(TEXT("FortWeaponPickupSpawnAmmoData")));

    return FortWeaponPickupSpawnAmmoData ? FortWeaponPickupSpawnAmmoData->ContainerPtrToValuePtr<TSoftObjectPtr<UObject>>(this)->LoadSynchronous() : nullptr;
}

UFortLootGroupWeightedRollingData* UGameDataBR::GetDefaultLootGroupData() const
{
    static auto DefaultLootGroupData = GetClass()->FindPropertyByName(FName(TEXT("DefaultLootGroupData")));

    return DefaultLootGroupData ? DefaultLootGroupData->ContainerPtrToValuePtr<TSoftObjectPtr<UFortLootGroupWeightedRollingData>>(this)->LoadSynchronous() : nullptr;
}

const TArray<TAssetPtr<UDataTable>>& UGameDataBR::GetLootTierDataTablesBR() const
{
    static auto LootTierDataTablesBR = GetClass()->FindPropertyByName(FName(TEXT("LootTierDataTablesBR")));
    static const TArray<TAssetPtr<UDataTable>> NoTables;

    return LootTierDataTablesBR ? *LootTierDataTablesBR->ContainerPtrToValuePtr<TArray<TAssetPtr<UDataTable>>>(this) : NoTables;
}

const TArray<TAssetPtr<UDataTable>>& UGameDataBR::GetLootPackageDataTablesBR() const
{
    static auto LootPackageDataTablesBR = GetClass()->FindPropertyByName(FName(TEXT("LootPackageDataTablesBR")));
    static const TArray<TAssetPtr<UDataTable>> NoTables;

    return LootPackageDataTablesBR ? *LootPackageDataTablesBR->ContainerPtrToValuePtr<TArray<TAssetPtr<UDataTable>>>(this) : NoTables;
}

const TAssetPtr<UClass>* UGameDataBR::GetAIDirectorBR() const
{
    static auto AIDirectorBR = GetClass()->FindPropertyByName(FName(TEXT("AIDirectorBR")));

    return AIDirectorBR && !AIDirectorBR->ContainerPtrToValuePtr<TAssetPtr<UClass>>(this)->IsNull() ? AIDirectorBR->ContainerPtrToValuePtr<TAssetPtr<UClass>>(this) : nullptr;
}
