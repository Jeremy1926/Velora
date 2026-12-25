#include "pch.h"
#include "Athena/AI/FortAthenaBTTask_Glide.h"
#include "AI/FortAthenaAIBotController.h"
#include "Athena/AI/FortAthenaAIBotMovementDigestedSkillSet.h"
#include "Athena/AI/FortAthenaAIEvaluator.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "HAL/IConsoleManager.h"
#include "Math/Quat.h"
#include "Math/Rotator.h"
#include "Math/UnrealMathUtility.h"
#include "Movement/FortMovementComp_Character.h"
#include "Pawns/FortPlayerPawn.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"
#include <cfloat>
#include <cmath>

UClass* UFortAthenaBTTask_Glide::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaBTTask_Glide"));

    return Class;
}

EBTNodeResult::Type UFortAthenaBTTask_Glide::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    DETOUR(UFortAthenaBTTask_Glide, ExecuteTask, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/AIModule.Default__BTTaskNode"), [](const ::Anchor::FCode& Entry) { return Entry.Has("xor bl, 0x1; movzx ebx, bl"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTTask_Glide"), -0x18)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTTask_Glide"), "mov eax, 0x1; ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    if (auto BlackboardComp = OwnerComp.GetBlackboardComponent())
    {
        if (GetGlideDestinationKeyID() == 0xFFFF)
            GetGlideDestinationKeyID() = BlackboardComp->GetKeyID(GetGlideDestinationKeyName());

        if (GetExecutionStatusKeyID() == 0xFFFF)
            GetExecutionStatusKeyID() = BlackboardComp->GetKeyID(GetExecutionStatusKeyName());
    }

    auto BotController = Cast<AFortAthenaAIBotController>(OwnerComp.GetOwner());
    auto Pawn = BotController ? BotController->GetPlayerBotPawn() : nullptr;

    if (!Pawn || !Pawn->GetWorld())
        return EBTNodeResult::Failed;

    auto MyMemory = (FFortAthenaBTTask_GlideMemory*)NodeMemory;
    auto MovementDigestedSkillSet = UFortAthenaAIBotMovementDigestedSkillSet::Get(BotController);

    if (!MyMemory || !MovementDigestedSkillSet)
        return EBTNodeResult::InProgress;

    const float BehaviorRadius = MovementDigestedSkillSet->GetRandomGliderBehaviorRadius();
    const float SpiralRadius = MovementDigestedSkillSet->GetRandomGliderSpiralRadius();
    const float SerpentineRadius = MovementDigestedSkillSet->GetRandomGliderSerpentineRadius();
    const float StopRotationDistance = MovementDigestedSkillSet->GetGliderStopRotationDistance();

    MyMemory->bIsBehaviorEnabled = MovementDigestedSkillSet->GetGliderBehaviorEnableFlag();
    MyMemory->bIsMovementTypeEnabled = MovementDigestedSkillSet->GetGliderMovementTypeEnableFlag();
    MyMemory->bEnableEvasiveManeuvers = MovementDigestedSkillSet->GetEnableGlideEvasiveManeuvers();
    MyMemory->NoiseElapsedTime = 0.0f;
    MyMemory->NoiseDelay = MovementDigestedSkillSet->GetRandomGliderNoiseDelay();
    MyMemory->BehaviorElapsedTime = 0.0f;
    MyMemory->BehaviorInterval = MovementDigestedSkillSet->GetRandomGliderBehaviorInterval();
    MyMemory->SpiralElapsedTime = 0.0f;
    MyMemory->SpiralInterval = MovementDigestedSkillSet->GetRandomGliderSpiralInterval();
    MyMemory->SerpentineElapsedTime = 0.0f;
    MyMemory->SerpentineInterval = MovementDigestedSkillSet->GetRandomGliderSerpentineInterval();
    MyMemory->RotationLerpDuration = MovementDigestedSkillSet->GetGliderRotationLerpDuration();
    MyMemory->BehaviorRadiusSquared = BehaviorRadius * BehaviorRadius;
    MyMemory->SpiralRadiusSquared = SpiralRadius * SpiralRadius;
    MyMemory->SpiralAngle = MovementDigestedSkillSet->GetRandomGliderSpiralAngle();
    MyMemory->SpiralDirection = FMath::RandRange(0, 1) ? 1.0f : -1.0f;
    MyMemory->SerpentineAngle = MovementDigestedSkillSet->GetRandomGliderSerpentineAngle();
    MyMemory->SerpentineRadiusSquared = SerpentineRadius * SerpentineRadius;
    MyMemory->SerpentinePeriod = MovementDigestedSkillSet->GetRandomGliderSerpentinePeriod();
    MyMemory->SwerveAlpha = MovementDigestedSkillSet->GetGliderSwerveAlpha();
    MyMemory->BackAndForthElapsedTime = 0.0f;
    MyMemory->BackAndForthInterval = MovementDigestedSkillSet->GetRandomGliderBackAndForthInterval();
    MyMemory->BackAndForthPeriod = MovementDigestedSkillSet->GetRandomGliderBackAndForthPeriod();
    MyMemory->BackAndForthMinInterval = MovementDigestedSkillSet->GetGliderBackAndForthMinInterval();
    MyMemory->BackAndForthMaxInterval = MovementDigestedSkillSet->GetGliderBackAndForthMaxInterval();
    MyMemory->BackAndForthMinPeriod = MovementDigestedSkillSet->GetGliderBackAndForthMinPeriod();
    MyMemory->BackAndForthMaxPeriod = MovementDigestedSkillSet->GetGliderBackAndForthMaxPeriod();
    MyMemory->ThreatOverlapRadiusSquared = MovementDigestedSkillSet->GetGliderEvasionThreatOverlapRadiusSq();
    MyMemory->ThreatMinDistanceSquared = MovementDigestedSkillSet->GetGliderEvasionThreatMinDistanceSq();
    MyMemory->ThreatMaxDistanceSquared = MovementDigestedSkillSet->GetGliderEvasionThreatMaxDistanceSq();
    MyMemory->AlignmentDotTolerance = MovementDigestedSkillSet->GetGliderEvasionAlignmentDotTolerance();
    MyMemory->StopRotationDistanceSquared = StopRotationDistance * StopRotationDistance;
    MyMemory->GlideDestinationNoise = FVector(ForceInitToZero);
    MyMemory->SurveyDirection = FVector(ForceInitToZero);
    MyMemory->Behavior = EGlideBehavior::GlideFocusOnDestination;
    MyMemory->MovementDigestedSkillSet = MovementDigestedSkillSet;

    SelectRandomMovementType(*MyMemory);

    MyMemory->bIsInVortex = Pawn->GetIsInVortex();

    if (MyMemory->bIsInVortex)
        MyMemory->VortexDirection = Pawn->GetActorForwardVector();

    return EBTNodeResult::InProgress;
}

void UFortAthenaBTTask_Glide::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    DETOUR(UFortAthenaBTTask_Glide, TickTask, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/AIModule.Default__BTTaskNode"), [](const ::Anchor::FCode& Entry) { return Entry.Has("xor bl, 0x1; movzx ebx, bl"); })
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTTask_Glide"), -0x8)
        .IsVirtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTTask_Glide"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto MovementCompClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortMovementComp_CharacterAthena"));

    auto BotController = Cast<AFortAthenaAIBotController>(OwnerComp.GetOwner());
    auto Pawn = BotController ? BotController->GetPlayerBotPawn() : nullptr;
    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!Pawn || !BlackboardComp)
    {
        FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
        return;
    }

    auto MovementComp = Pawn->GetCharacterMovement();
    const bool bIsMovementCompValid = MovementComp && MovementComp->IsA(MovementCompClass);

    if (bIsMovementCompValid && (MovementComp->GetMovementMode() != MOVE_Custom || (EFortCustomMovement)MovementComp->GetCustomMovementMode() != EFortCustomMovement::Parachuting))
    {
        UFortAthenaAIEvaluator::SetExecutionStatus(BlackboardComp, GetExecutionStatusKeyID(), EExecutionStatus::ExecutionSuccess);
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
        return;
    }

    if (!bIsMovementCompValid || !Pawn->GetWorld())
    {
        UFortAthenaAIEvaluator::SetExecutionStatus(BlackboardComp, GetExecutionStatusKeyID(), EExecutionStatus::ExecutionError);
        FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
        return;
    }

    auto& MyMemory = *(FFortAthenaBTTask_GlideMemory*)NodeMemory;
    const FVector PawnLocation = Pawn->GetActorLocation();
    FVector Destination = BlackboardComp->GetValue<UBlackboardKeyType_Vector>(GetGlideDestinationKeyID());

    if ((Destination.X == FLT_MAX && Destination.Y == FLT_MAX && Destination.Z == FLT_MAX) || !std::isfinite(Destination.X) || !std::isfinite(Destination.Y) || !std::isfinite(Destination.Z))
        Destination = PawnLocation - FVector(0.0f, 0.0f, 10000.0f);

    Destination = Destination + MyMemory.GlideDestinationNoise.Get();

    const FVector ToDestination = Destination - PawnLocation;
    const float DistanceSquared = ToDestination.SizeSquared2D();
    const bool bIsAboveDestination = UpdateGlideDestinationNoise(MyMemory, Pawn, DeltaSeconds, DistanceSquared);

    UpdateGlideBehavior(MyMemory, DeltaSeconds, DistanceSquared);
    UpdateGlideMovementType(MyMemory, BotController, Pawn, Destination, DeltaSeconds, DistanceSquared);

    const FVector Direction = MyMemory.bIsInVortex ? MyMemory.VortexDirection.Get() : ToDestination.GetSafeNormal2D();
    const bool bIsAlerted = BotController->GetAlertLevel() != EAlertLevel::Unaware;
    auto CurrentTarget = BotController->GetCurrentTarget();
    const FVector DirectionToTarget = CurrentTarget ? (CurrentTarget->GetActorLocation() - PawnLocation).GetSafeNormal() : Direction;
    auto MovementDigestedSkillSet = MyMemory.MovementDigestedSkillSet.Get();
    const float LandingDistance = MovementDigestedSkillSet ? MovementDigestedSkillSet->GetGliderLandingDistance() : 0.0f;
    const float LandingDistanceSquared = LandingDistance * LandingDistance;
    FVector MovementDirection = Direction;
    float ScaleValue = bIsAboveDestination ? 0.0f : 1.0f;

    if (!bIsAboveDestination && LandingDistanceSquared != 0.0f && DistanceSquared <= LandingDistanceSquared && MyMemory.MovementType != EGlideMovementType::GlideMovementSpiral)
        ScaleValue = DistanceSquared / LandingDistanceSquared;

    if (MyMemory.bIsMovementTypeEnabled)
    {
        switch (MyMemory.MovementType)
        {
        case EGlideMovementType::GlideMovementSpiral:
            if (DistanceSquared <= MyMemory.SpiralRadiusSquared)
                MovementDirection = Direction.RotateAngleAxis(MyMemory.SpiralAngle * MyMemory.SpiralDirection, Pawn->GetActorUpVector()).GetSafeNormal();

            break;
        case EGlideMovementType::GlideMovementSerpentine:
            if (bIsAlerted || DistanceSquared <= MyMemory.SerpentineRadiusSquared)
            {
                const float Phase = FMath::Abs(MyMemory.SerpentinePeriod) > 1.e-8f ? fmodf(MyMemory.SerpentineElapsedTime, MyMemory.SerpentinePeriod) / MyMemory.SerpentinePeriod : 0.0f;

                MovementDirection = Direction.RotateAngleAxis(MyMemory.SerpentineAngle * sinf(Phase * 6.2831855f), Pawn->GetActorUpVector()).GetSafeNormal();
            }

            break;
        case EGlideMovementType::GlideAroundThreat:
            if (CurrentTarget && DistanceSquared >= MyMemory.StopRotationDistanceSquared)
            {
                FVector SwerveDirection = (DirectionToTarget ^ FVector(0.0f, 0.0f, 1.0f)).GetSafeNormal();

                if ((Direction | SwerveDirection) < 0.0f)
                    SwerveDirection = SwerveDirection * -1.0f;

                MovementDirection = FQuat::Slerp(SwerveDirection.ToOrientationRotator().Quaternion(), Direction.ToOrientationRotator().Quaternion(), MyMemory.SwerveAlpha).RotateVector(FVector(1.0f, 0.0f, 0.0f));
            }

            break;
        case EGlideMovementType::GlideBackAndForth:
            if (DistanceSquared >= MyMemory.StopRotationDistanceSquared)
                ScaleValue = MyMemory.BackAndForthPeriod == 0.0f || MyMemory.BackAndForthElapsedTime > MyMemory.BackAndForthPeriod ? 1.0f : -1.0f;

            break;
        }
    }

    Pawn->AddMovementInput(MovementDirection, ScaleValue);

    if (!MyMemory.bIsInVortex)
    {
        const float StopRotationDistance = MovementDigestedSkillSet ? MovementDigestedSkillSet->GetGliderStopRotationDistance() : 0.0f;

        if (!MovementDigestedSkillSet || DistanceSquared < StopRotationDistance * StopRotationDistance)
            return;
    }

    const bool bIsSurveying = MyMemory.Behavior == EGlideBehavior::GlideSurveyArea;
    const float RotationElapsedTime = bIsSurveying ? MyMemory.BehaviorElapsedTime : MyMemory.NoiseElapsedTime;
    FVector LookDirection = bIsSurveying && MyMemory.bIsBehaviorEnabled ? MyMemory.SurveyDirection.Get() : Direction;

    if (bIsAlerted && CurrentTarget && MyMemory.bEnableEvasiveManeuvers)
        LookDirection = bIsSurveying ? DirectionToTarget : MovementDirection;

    const FRotator RotationToDirection = LookDirection.ToOrientationRotator();

    if (!std::isfinite(RotationToDirection.Pitch) || !std::isfinite(RotationToDirection.Yaw))
        return;

    if (RotationElapsedTime > MyMemory.RotationLerpDuration)
    {
        BotController->SetControlRotation(RotationToDirection);
        return;
    }

    const float Alpha = MyMemory.RotationLerpDuration != 0.0f ? RotationElapsedTime / MyMemory.RotationLerpDuration : 1.0f;

    BotController->SetControlRotation(FQuat::Slerp(BotController->GetControlRotation().Quaternion(), RotationToDirection.Quaternion(), Alpha).Rotator());
}

bool UFortAthenaBTTask_Glide::UpdateGlideDestinationNoise(FFortAthenaBTTask_GlideMemory& MyMemory, AFortPlayerPawn* Pawn, float DeltaSeconds, float DistanceSquared)
{
    static auto MinSpeed2DInVortexToKeepCurrentDirection = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.AI.Gliding.MinSpeed2DInVortexToKeepCurrentDirection"));

    auto MovementDigestedSkillSet = MyMemory.MovementDigestedSkillSet.Get();

    if (!MovementDigestedSkillSet)
        return false;

    const bool bIsInVortex = Pawn->GetIsInVortex();
    const float MinSpeed = MinSpeed2DInVortexToKeepCurrentDirection ? MinSpeed2DInVortexToKeepCurrentDirection->GetFloat() : 100.0f;

    if (!bIsInVortex || Pawn->GetVelocity().SizeSquared2D() <= MinSpeed * MinSpeed)
        MyMemory.NoiseElapsedTime += DeltaSeconds;

    const float NoiseDistanceTreshold = MovementDigestedSkillSet->GetGliderNoiseDistanceTreshold();
    const bool bIsAboveDestination = !MyMemory.bIsInVortex && DistanceSquared < NoiseDistanceTreshold * NoiseDistanceTreshold;
    const bool bIsDelayOver = MyMemory.NoiseElapsedTime >= MyMemory.NoiseDelay;

    if (!bIsDelayOver && !bIsAboveDestination)
        return false;

    const float Angle = FMath::FRandRange(0.0f, 6.2831855f);

    MyMemory.bIsInVortex = bIsInVortex;

    if (!bIsInVortex)
    {
        const float Distance = MovementDigestedSkillSet->GetRandomGliderNoiseDistance();

        MyMemory.GlideDestinationNoise = FVector(cosf(Angle) * Distance, sinf(Angle) * Distance, 0.0f);
    }
    else if (bIsDelayOver)
    {
        MyMemory.VortexDirection = FVector(cosf(Angle), sinf(Angle), 0.0f);
    }

    if (bIsDelayOver)
        MyMemory.NoiseDelay = MovementDigestedSkillSet->GetRandomGliderNoiseDelay();

    MyMemory.NoiseElapsedTime = 0.0f;

    return bIsAboveDestination;
}

void UFortAthenaBTTask_Glide::UpdateGlideBehavior(FFortAthenaBTTask_GlideMemory& MyMemory, float DeltaSeconds, float DistanceSquared)
{
    auto MovementDigestedSkillSet = MyMemory.MovementDigestedSkillSet.Get();

    if (!MovementDigestedSkillSet || DistanceSquared > MyMemory.BehaviorRadiusSquared)
        return;

    MyMemory.BehaviorElapsedTime += DeltaSeconds;

    if (MyMemory.BehaviorElapsedTime < MyMemory.BehaviorInterval)
        return;

    MyMemory.Behavior = FMath::FRand() <= MovementDigestedSkillSet->GetGliderBehaviorSurveyProbability() ? EGlideBehavior::GlideSurveyArea : EGlideBehavior::GlideFocusOnDestination;

    if (MyMemory.Behavior == EGlideBehavior::GlideSurveyArea)
        MyMemory.SurveyDirection = FMath::VRand().GetSafeNormal2D();

    MyMemory.BehaviorElapsedTime = 0.0f;
    MyMemory.BehaviorInterval = MovementDigestedSkillSet->GetRandomGliderBehaviorInterval();
}

void UFortAthenaBTTask_Glide::UpdateGlideMovementType(FFortAthenaBTTask_GlideMemory& MyMemory, AFortAthenaAIBotController* BotController, AFortPlayerPawn* Pawn, const FVector& Destination, float DeltaSeconds, float DistanceSquared)
{
    auto MovementDigestedSkillSet = MyMemory.MovementDigestedSkillSet.Get();

    if (!MovementDigestedSkillSet)
        return;

    const bool bIsAlerted = BotController->GetAlertLevel() != EAlertLevel::Unaware;

    if (!bIsAlerted || !MyMemory.bEnableEvasiveManeuvers || DistanceSquared <= MyMemory.StopRotationDistanceSquared)
    {
        if (MyMemory.MovementType == EGlideMovementType::GlideBackAndForth)
            SelectRandomMovementType(MyMemory);
    }
    else if (auto CurrentTarget = BotController->GetCurrentTarget())
    {
        const FVector PawnLocation = Pawn->GetActorLocation();
        const FVector ThreatToPawn = PawnLocation - CurrentTarget->GetActorLocation();
        const float ThreatDistanceSquared = ThreatToPawn.SizeSquared();
        const float AlignmentDot = (Destination - PawnLocation).GetSafeNormal() | ThreatToPawn.GetSafeNormal();
        const bool bIsMovingAway = AlignmentDot >= 0.0f && AlignmentDot >= MyMemory.AlignmentDotTolerance;
        const bool bIsMovingTowards = AlignmentDot < 0.0f && AlignmentDot <= -MyMemory.AlignmentDotTolerance;

        if (ThreatDistanceSquared >= MyMemory.ThreatMaxDistanceSquared)
            MyMemory.MovementType = bIsMovingAway || bIsMovingTowards ? EGlideMovementType::GlideMovementSerpentine : EGlideMovementType::GlideMovementLinear;
        else if (ThreatDistanceSquared < MyMemory.ThreatMinDistanceSquared)
            MyMemory.MovementType = EGlideMovementType::GlideMovementLinear;
        else if (bIsMovingTowards)
            MyMemory.MovementType = EGlideMovementType::GlideAroundThreat;
        else
            MyMemory.MovementType = AlignmentDot > 0.0f && AlignmentDot >= MyMemory.AlignmentDotTolerance ? EGlideMovementType::GlideMovementSerpentine : EGlideMovementType::GlideBackAndForth;
    }

    if (MyMemory.MovementType == EGlideMovementType::GlideBackAndForth)
    {
        MyMemory.BackAndForthElapsedTime += DeltaSeconds;

        if (MyMemory.BackAndForthElapsedTime >= MyMemory.BackAndForthInterval)
        {
            MyMemory.BackAndForthPeriod = MovementDigestedSkillSet->GetRandomGliderBackAndForthPeriod();
            MyMemory.BackAndForthElapsedTime = 0.0f;
            MyMemory.BackAndForthInterval = MovementDigestedSkillSet->GetRandomGliderBackAndForthInterval();
        }
    }
    else if (MyMemory.MovementType == EGlideMovementType::GlideMovementSerpentine && (bIsAlerted || DistanceSquared <= MyMemory.SerpentineRadiusSquared))
    {
        MyMemory.SerpentineElapsedTime += DeltaSeconds;

        if (MyMemory.SerpentineElapsedTime >= MyMemory.SerpentineInterval)
        {
            MyMemory.SerpentineAngle = MovementDigestedSkillSet->GetRandomGliderSerpentineAngle();
            MyMemory.SerpentinePeriod = MovementDigestedSkillSet->GetRandomGliderSerpentinePeriod();
            MyMemory.SerpentineElapsedTime = 0.0f;
            MyMemory.SerpentineInterval = MovementDigestedSkillSet->GetRandomGliderSerpentineInterval();
        }
    }
    else if (MyMemory.MovementType == EGlideMovementType::GlideMovementSpiral && DistanceSquared <= MyMemory.SpiralRadiusSquared)
    {
        MyMemory.SpiralElapsedTime += DeltaSeconds;

        if (MyMemory.SpiralElapsedTime >= MyMemory.SpiralInterval)
        {
            MyMemory.SpiralAngle = MovementDigestedSkillSet->GetRandomGliderSpiralAngle();
            MyMemory.SpiralElapsedTime = 0.0f;
            MyMemory.SpiralInterval = MovementDigestedSkillSet->GetRandomGliderSpiralInterval();
        }
    }
}

void UFortAthenaBTTask_Glide::SelectRandomMovementType(FFortAthenaBTTask_GlideMemory& MyMemory)
{
    auto MovementDigestedSkillSet = MyMemory.MovementDigestedSkillSet.Get();

    if (!MovementDigestedSkillSet)
        return;

    const float LinearWeight = MovementDigestedSkillSet->GetGliderLinearProbability();
    const float SpiralWeight = LinearWeight + MovementDigestedSkillSet->GetGliderSpiralProbability();
    const float SerpentineWeight = SpiralWeight + MovementDigestedSkillSet->GetGliderSerpentineProbability();
    const float RandomWeight = FMath::FRand() * SerpentineWeight;

    if (RandomWeight <= LinearWeight)
        MyMemory.MovementType = EGlideMovementType::GlideMovementLinear;
    else if (RandomWeight <= SpiralWeight)
        MyMemory.MovementType = EGlideMovementType::GlideMovementSpiral;
    else if (RandomWeight <= SerpentineWeight)
        MyMemory.MovementType = EGlideMovementType::GlideMovementSerpentine;
}

const FName& UFortAthenaBTTask_Glide::GetExecutionStatusKeyName() const
{
    static auto ExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("ExecutionStatusKeyName")));

    return *ExecutionStatusKeyName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaBTTask_Glide::GetGlideDestinationKeyName() const
{
    static auto GlideDestinationKeyName = StaticClass()->FindPropertyByName(FName(TEXT("GlideDestinationKeyName")));

    return *GlideDestinationKeyName->ContainerPtrToValuePtr<FName>(this);
}

uint16& UFortAthenaBTTask_Glide::GetExecutionStatusKeyID()
{
    static auto GlideDestinationKeyName = StaticClass()->FindPropertyByName(FName(TEXT("GlideDestinationKeyName")));

    return *(uint16*)((uint8*)GlideDestinationKeyName->ContainerPtrToValuePtr<void>(this) + GlideDestinationKeyName->GetSize());
}

uint16& UFortAthenaBTTask_Glide::GetGlideDestinationKeyID()
{
    return *(&GetExecutionStatusKeyID() + 1);
}
