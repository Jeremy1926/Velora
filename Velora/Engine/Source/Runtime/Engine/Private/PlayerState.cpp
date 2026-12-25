#include "pch.h"
#include "GameFramework/PlayerState.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"

const FUniqueNetIdRepl& APlayerState::GetUniqueId() const
{
    static auto UniqueId = GetClass()->FindPropertyByName(FName(TEXT("UniqueId")));

    return *UniqueId->ContainerPtrToValuePtr<FUniqueNetIdRepl>(this);
}

bool APlayerState::IsABot() const
{
    static auto bIsABot = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsABot")));

    return bIsABot->GetPropertyValue_InContainer(this);
}

bool APlayerState::IsSpectator() const
{
    static auto bIsSpectator = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bIsSpectator")));

    return bIsSpectator->GetPropertyValue_InContainer(this);
}
