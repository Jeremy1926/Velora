#include "pch.h"
#include "Components/FortOffhandComponent.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortOffhandComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortOffhandComponent"));

    return Class;
}

void UFortOffhandComponent::EquipOffhandWeapon(UFortWorldItem* Item)
{
    static auto EquipOffhandWeapon = Anchor::Function<void (*)(UFortOffhandComponent*, UFortWorldItem*)>(TEXT("UFortOffhandComponent::EquipOffhandWeapon"))
        .Event(TEXT("ClientEquipOffhandWeapon"))
        .Caller()
        .Get();

    EquipOffhandWeapon(this, Item);
}

AFortWeapon* UFortOffhandComponent::GetCurrentEquippedOffhandWeapon() const
{
    static auto CurrentEquippedOffhandWeapon = StaticClass()->FindPropertyByName(FName(TEXT("CurrentEquippedOffhandWeapon")));

    return *CurrentEquippedOffhandWeapon->ContainerPtrToValuePtr<AFortWeapon*>(this);
}
