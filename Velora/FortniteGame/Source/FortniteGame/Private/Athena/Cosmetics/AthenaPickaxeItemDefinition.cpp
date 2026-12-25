#include "pch.h"
#include "Athena/Cosmetics/AthenaPickaxeItemDefinition.h"
#include "UObject/Class.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/UnrealType.h"

UFortWeaponMeleeItemDefinition* UAthenaPickaxeItemDefinition::GetWeaponDefinition() const
{
    static auto WeaponDefinition = GetClass()->FindPropertyByName(FName(TEXT("WeaponDefinition")));

    if (WeaponDefinition->GetSize() == sizeof(UFortWeaponMeleeItemDefinition*))
        return *WeaponDefinition->ContainerPtrToValuePtr<UFortWeaponMeleeItemDefinition*>(this);

    return WeaponDefinition->ContainerPtrToValuePtr<TSoftObjectPtr<UFortWeaponMeleeItemDefinition>>(this)->LoadSynchronous();
}
