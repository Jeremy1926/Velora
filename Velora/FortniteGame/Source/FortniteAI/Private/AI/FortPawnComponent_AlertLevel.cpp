#include "pch.h"
#include "AI/FortPawnComponent_AlertLevel.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UClass* UFortPawnComponent_AlertLevel::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortPawnComponent_AlertLevel"));

    return Class;
}

uint8 UFortPawnComponent_AlertLevel::GetCurrentAlertLevel() const
{
    static auto CurrentAlertLevel = StaticClass()->FindPropertyByName(FName(TEXT("CurrentAlertLevel")));

    return *CurrentAlertLevel->ContainerPtrToValuePtr<uint8>(this);
}

TMulticastDelegate<void, uint8, uint8>& UFortPawnComponent_AlertLevel::GetOnAlertLevelChangeEvent()
{
    static auto OnAlertLevelDynamicChangeEvent = StaticClass()->FindPropertyByName(FName(TEXT("OnAlertLevelDynamicChangeEvent")));

    return *(TMulticastDelegate<void, uint8, uint8>*)((uint8*)OnAlertLevelDynamicChangeEvent->ContainerPtrToValuePtr<void>(this) + OnAlertLevelDynamicChangeEvent->GetSize());
}

TMulticastDelegate<void, const TGameValue<FVector>&, uint8, float>& UFortPawnComponent_AlertLevel::GetOnLastKnownPositionChangeEvent()
{
    return *(TMulticastDelegate<void, const TGameValue<FVector>&, uint8, float>*)(&GetOnAlertLevelChangeEvent() + 1);
}
