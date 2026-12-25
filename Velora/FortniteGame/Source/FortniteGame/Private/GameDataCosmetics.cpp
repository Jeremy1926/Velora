#include "pch.h"
#include "GameDataCosmetics.h"
#include "FortAssetManager.h"
#include "Athena/Cosmetics/AthenaPickaxeItemDefinition.h"
#include "UObject/UnrealType.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"

UGameDataCosmetics* UGameDataCosmetics::Get()
{
    return UFortAssetManager::Get().GetGameDataCosmetics();
}

const TAssetPtr<UClass>& UGameDataCosmetics::GetEmoteGameplayAbility() const
{
    static auto EmoteGameplayAbility = GetClass()->FindPropertyByName(FName(TEXT("EmoteGameplayAbility")));

    return *EmoteGameplayAbility->ContainerPtrToValuePtr<TAssetPtr<UClass>>(this);
}

const TAssetPtr<UClass>* UGameDataCosmetics::GetSprayGameplayAbility() const
{
    static auto SprayGameplayAbility = GetClass()->FindPropertyByName(FName(TEXT("SprayGameplayAbility")));

    return SprayGameplayAbility ? SprayGameplayAbility->ContainerPtrToValuePtr<TAssetPtr<UClass>>(this) : nullptr;
}

UAthenaPickaxeItemDefinition* UGameDataCosmetics::GetFallbackPickaxe()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.GameDataCosmetics"));
    static auto FallbackPickaxe = Class ? Class->FindPropertyByName(FName(TEXT("FallbackPickaxe"))) : nullptr;

    auto GameDataCosmetics = FallbackPickaxe ? Get() : nullptr;

    return GameDataCosmetics ? (UAthenaPickaxeItemDefinition*)FallbackPickaxe->ContainerPtrToValuePtr<TAssetPtr<UObject>>(GameDataCosmetics)->LoadSynchronous() : nullptr;
}
