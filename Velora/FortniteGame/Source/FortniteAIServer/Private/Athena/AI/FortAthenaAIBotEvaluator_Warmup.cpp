#include "pch.h"
#include "Athena/AI/FortAthenaAIBotEvaluator_Warmup.h"
#include "Athena/AI/FortAthenaAIBotWarmupDigestedSkillSet.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "HAL/IConsoleManager.h"
#include "Math/UnrealMathUtility.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortAthenaAIBotEvaluator_Warmup::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAIServer.FortAthenaAIBotEvaluator_Warmup"));

    return Class;
}

void UFortAthenaAIBotEvaluator_Warmup::OnInit(UBehaviorTreeComponent& OwnerComp)
{
    DETOUR(UFortAthenaAIBotEvaluator_Warmup, OnInit, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Warmup"), -0x10)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    UFortAthenaAIBotEvaluator::OnInit(OwnerComp);

    auto& KeyIDs = GetKeyIDs();

    if (KeyIDs.WarmupPlayEmoteExecutionStatusKeyID == 0xFFFF)
        KeyIDs.WarmupPlayEmoteExecutionStatusKeyID = GetExecutionStatusKeyID(OwnerComp, GetWarmupPlayEmoteExecutionStatusKeyName());

    if (KeyIDs.WarmupLootAndShootExecutionStatusKeyID == 0xFFFF)
        KeyIDs.WarmupLootAndShootExecutionStatusKeyID = GetExecutionStatusKeyID(OwnerComp, GetWarmupLootAndShootExecutionStatusKeyName());

    if (KeyIDs.WarmupIdleExecutionStatusKeyID == 0xFFFF)
        KeyIDs.WarmupIdleExecutionStatusKeyID = GetExecutionStatusKeyID(OwnerComp, GetWarmupIdleExecutionStatusKeyName());

    auto WarmupDigestedSkillSet = UFortAthenaAIBotWarmupDigestedSkillSet::Get(GetCachedBotController());
    auto& Weights = GetWeights();

    GetCacheWarmupDigestedSkillSet() = WarmupDigestedSkillSet;

    if (WarmupDigestedSkillSet)
    {
        Weights.PlayEmoteWeight = WarmupDigestedSkillSet->GetWarmupPlayEmoteBehaviorWeight();
        Weights.LootAndShootWeight = WarmupDigestedSkillSet->GetWarmupLootAndShootBehaviorWeight();
        Weights.IdleWeight = WarmupDigestedSkillSet->GetWarmupIdleBehaviorWeight();
    }

    Weights.TotalWeight = Weights.PlayEmoteWeight + Weights.LootAndShootWeight + Weights.IdleWeight;
}

void UFortAthenaAIBotEvaluator_Warmup::Evaluate(UBehaviorTreeComponent& OwnerComp, uint8 Reason, bool bOnSearchStart)
{
    DETOUR(UFortAthenaAIBotEvaluator_Warmup, Evaluate, Anchor::Hook()
        .If(StaticClass())
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAIServer.Default__FortAthenaAIBotEvaluator_Warmup"), 0x0)
        .Is("ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    static auto PhoebeEnableWarmupBehavior = IConsoleManager::Get().FindConsoleVariable(TEXT("Phoebe.PhoebeEnableWarmupBehavior"));

    auto BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!BlackboardComp || (!(Reason & 1) && !bOnSearchStart))
        return;

    auto& KeyIDs = GetKeyIDs();
    auto PlayEmoteStatus = EExecutionStatus::ExecutionDenied;
    auto LootAndShootStatus = EExecutionStatus::ExecutionDenied;
    auto IdleStatus = EExecutionStatus::ExecutionDenied;

    if (!PhoebeEnableWarmupBehavior || PhoebeEnableWarmupBehavior->GetInt())
    {
        if (GetExecutionStatus(BlackboardComp, KeyIDs.WarmupPlayEmoteExecutionStatusKeyID) > EExecutionStatus::ExecutionSuccess
            || GetExecutionStatus(BlackboardComp, KeyIDs.WarmupLootAndShootExecutionStatusKeyID) > EExecutionStatus::ExecutionSuccess
            || GetExecutionStatus(BlackboardComp, KeyIDs.WarmupIdleExecutionStatusKeyID) > EExecutionStatus::ExecutionSuccess)
            return;

        auto& Weights = GetWeights();
        const float RandomWeight = FMath::FRand() * Weights.TotalWeight;

        if (RandomWeight < Weights.PlayEmoteWeight)
            PlayEmoteStatus = EExecutionStatus::ExecutionAllowed;
        else if (RandomWeight < Weights.PlayEmoteWeight + Weights.LootAndShootWeight)
            LootAndShootStatus = EExecutionStatus::ExecutionAllowed;
        else
            IdleStatus = EExecutionStatus::ExecutionAllowed;
    }

    SetExecutionStatus(BlackboardComp, KeyIDs.WarmupPlayEmoteExecutionStatusKeyID, PlayEmoteStatus);
    SetExecutionStatus(BlackboardComp, KeyIDs.WarmupLootAndShootExecutionStatusKeyID, LootAndShootStatus);
    SetExecutionStatus(BlackboardComp, KeyIDs.WarmupIdleExecutionStatusKeyID, IdleStatus);
}

const FName& UFortAthenaAIBotEvaluator_Warmup::GetWarmupPlayEmoteExecutionStatusKeyName() const
{
    static auto WarmupPlayEmoteExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("WarmupPlayEmoteExecutionStatusKeyName")));

    return *WarmupPlayEmoteExecutionStatusKeyName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaAIBotEvaluator_Warmup::GetWarmupLootAndShootExecutionStatusKeyName() const
{
    static auto WarmupLootAndShootExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("WarmupLootAndShootExecutionStatusKeyName")));

    return *WarmupLootAndShootExecutionStatusKeyName->ContainerPtrToValuePtr<FName>(this);
}

const FName& UFortAthenaAIBotEvaluator_Warmup::GetWarmupIdleExecutionStatusKeyName() const
{
    static auto WarmupIdleExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("WarmupIdleExecutionStatusKeyName")));

    return *WarmupIdleExecutionStatusKeyName->ContainerPtrToValuePtr<FName>(this);
}

UFortAthenaAIBotWarmupDigestedSkillSet*& UFortAthenaAIBotEvaluator_Warmup::GetCacheWarmupDigestedSkillSet()
{
    static auto CacheWarmupDigestedSkillSet = StaticClass()->FindPropertyByName(FName(TEXT("CacheWarmupDigestedSkillSet")));

    return *CacheWarmupDigestedSkillSet->ContainerPtrToValuePtr<UFortAthenaAIBotWarmupDigestedSkillSet*>(this);
}

FFortAthenaAIBotEvaluator_WarmupKeyIDs& UFortAthenaAIBotEvaluator_Warmup::GetKeyIDs()
{
    static auto WarmupIdleExecutionStatusKeyName = StaticClass()->FindPropertyByName(FName(TEXT("WarmupIdleExecutionStatusKeyName")));

    return *(FFortAthenaAIBotEvaluator_WarmupKeyIDs*)((uint8*)WarmupIdleExecutionStatusKeyName->ContainerPtrToValuePtr<void>(this) + WarmupIdleExecutionStatusKeyName->GetSize());
}

FFortAthenaAIBotEvaluator_WarmupWeights& UFortAthenaAIBotEvaluator_Warmup::GetWeights()
{
    return *(FFortAthenaAIBotEvaluator_WarmupWeights*)(&GetCacheWarmupDigestedSkillSet() + 1);
}
