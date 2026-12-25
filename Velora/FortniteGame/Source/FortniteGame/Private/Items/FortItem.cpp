#include "pch.h"
#include "Items/FortItem.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UFortItemDefinition* UFortItem::GetItemDefinitionBP() const
{
    static auto VirtualGetItemDefinitionBP = Anchor::VirtualFunction<UFortItemDefinition* (*)(const UFortItem*)>(TEXT("UFortItem::GetItemDefinitionBP"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetItemDefinitionBP"))
        .Find("call [*]")
        .Optional()
        .Get();

    if (VirtualGetItemDefinitionBP)
        return VirtualGetItemDefinitionBP(this);

    static auto GetItemDefinitionBP = Anchor::Function<UFortItemDefinition* (*)(const UFortItem*)>(TEXT("UFortItem::GetItemDefinitionBP"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetItemDefinitionBP"))
        .Find("add [*+0x20], rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetItemDefinitionBP(this);
}

EFortItemType UFortItem::GetType() const
{
    static auto GetType = Anchor::VirtualFunction<EFortItemType (*)(const UFortItem*)>(TEXT("UFortItem::GetType"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetType"))
        .Find("call [*]")
        .Get();

    return GetType(this);
}

FGuid UFortItem::GetItemGuid() const
{
    static auto GetItemGuid = Anchor::VirtualFunction<FGuid* (*)(const UFortItem*, FGuid*)>(TEXT("UFortItem::GetItemGuid"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetItemGuid"))
        .Find("call [*]")
        .Get();

    FGuid Result;
    GetItemGuid(this, &Result);

    return Result;
}

FGuid UFortItem::GetTrackerGuid() const
{
    static auto bHasTrackerGuid = StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortItem:GetTrackerGuid")) != nullptr;

    if (!bHasTrackerGuid)
        return FGuid();

    static auto GetTrackerGuid = Anchor::VirtualFunction<FGuid* (*)(const UFortItem*, FGuid*)>(TEXT("UFortItem::GetTrackerGuid"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetTrackerGuid"))
        .Find("call [*]")
        .Get();

    FGuid Result;
    GetTrackerGuid(this, &Result);

    return Result;
}

bool UFortItem::CanBeDropped() const
{
    static auto CanBeDropped = Anchor::VirtualFunction<bool (*)(const UFortItem*)>(TEXT("UFortItem::CanBeDropped"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:CanBeDropped"))
        .Find("call [*]")
        .Get();

    return CanBeDropped(this);
}

int32 UFortItem::GetNumInStack() const
{
    static auto GetNumInStack = Anchor::VirtualFunction<int32 (*)(const UFortItem*)>(TEXT("UFortItem::GetNumInStack"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetNumInStack"))
        .Find("call [*]")
        .Get();

    return GetNumInStack(this);
}

int32 UFortItem::GetLevel() const
{
    static auto GetLevel = Anchor::VirtualFunction<int32 (*)(const UFortItem*)>(TEXT("UFortItem::GetLevel"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetLevel"))
        .Find("call [*]")
        .Get();

    return GetLevel(this);
}

int32 UFortItem::GetLoadedAmmo() const
{
    static auto GetLoadedAmmo = Anchor::VirtualFunction<int32 (*)(const UFortItem*)>(TEXT("UFortItem::GetLoadedAmmo"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetLoadedAmmo"))
        .Find("call [*]")
        .Get();

    return GetLoadedAmmo(this);
}

int32 UFortItem::GetRemainingAmmo() const
{
    static auto GetRemainingAmmo = Anchor::VirtualFunction<int32 (*)(const UFortItem*)>(TEXT("UFortItem::GetRemainingAmmo"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetRemainingAmmo"))
        .Find("call [*]")
        .Get();

    return GetRemainingAmmo(this);
}

float UFortItem::GetCustomItemDataValue(const FGameplayTag& DataTag, bool& bIsValid) const
{
    static auto GetCustomItemDataValue = Anchor::VirtualFunction<float (*)(const UFortItem*, const FGameplayTag&, bool&)>(TEXT("UFortItem::GetCustomItemDataValue"))
        .Exec(TEXT("/Script/FortniteGame.FortItem:GetCustomItemDataValue"))
        .Find("call [rax+0x*]")
        .Get();

    return GetCustomItemDataValue(this, DataTag, bIsValid);
}
