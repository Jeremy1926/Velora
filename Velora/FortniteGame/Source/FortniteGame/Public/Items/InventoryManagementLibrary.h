#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "UObject/ScriptInterface.h"

class IFortInventoryOwnerInterface;
struct FFortItemEntry;
struct FFrame;
struct FGuid;

class UInventoryManagementLibrary : public UBlueprintFunctionLibrary
{
public:
    static bool GiveItemEntryToInventoryOwner(TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner, const FFortItemEntry& ItemInstance);

    void execGiveItemEntryToInventoryOwner(FFrame& Stack, void* const Z_Param__Result);

    static bool RemoveItem(TScriptInterface<IFortInventoryOwnerInterface> InventoryOwner, const FGuid& ItemGuid, int32 Count);

    void execRemoveItem(FFrame& Stack, void* const Z_Param__Result);
};
