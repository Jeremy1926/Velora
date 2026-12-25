#include "pch.h"
#include "Athena/AI/FortAthenaAIBotMovementDigestedSkillSet.h"
#include "Math/UnrealMathUtility.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UClass* UFortAthenaAIBotMovementDigestedSkillSet::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotMovementDigestedSkillSet"));

    return Class;
}

UFortAthenaAIBotMovementDigestedSkillSet* UFortAthenaAIBotMovementDigestedSkillSet::Get(AFortAthenaAIBotController* BotController)
{
    static auto MovementSkillSetClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortAthenaAIBotMovementSkillSet"));

    return (UFortAthenaAIBotMovementDigestedSkillSet*)GetSkillSet(BotController, MovementSkillSetClass, StaticClass());
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomJumpOffAngle() const
{
    static auto JumpOffMinAngle = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffMinAngle")));
    static auto JumpOffMaxAngle = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffMaxAngle")));

    return FMath::FRandRange(*JumpOffMinAngle->ContainerPtrToValuePtr<float>(this), *JumpOffMaxAngle->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetRandomJumpOffTimeOffset() const
{
    static auto JumpOffTimeOffsetMin = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffTimeOffsetMin")));
    static auto JumpOffTimeOffsetMax = StaticClass()->FindPropertyByName(FName(TEXT("JumpOffTimeOffsetMax")));

    return FMath::FRandRange(*JumpOffTimeOffsetMin->ContainerPtrToValuePtr<float>(this), *JumpOffTimeOffsetMax->ContainerPtrToValuePtr<float>(this));
}

float UFortAthenaAIBotMovementDigestedSkillSet::GetSlidingAllowResumeFocusOnTargetTriggerChance() const
{
    static auto SlidingAllowResumeFocusOnTargetTriggerChance = StaticClass()->FindPropertyByName(FName(TEXT("SlidingAllowResumeFocusOnTargetTriggerChance")));

    return *SlidingAllowResumeFocusOnTargetTriggerChance->ContainerPtrToValuePtr<float>(this);
}
