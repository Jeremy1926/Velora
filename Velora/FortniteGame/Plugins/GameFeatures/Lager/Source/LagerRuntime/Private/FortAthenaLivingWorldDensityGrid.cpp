#include "pch.h"
#include "FortAthenaLivingWorldDensityGrid.h"
#include "FortAthenaLivingWorldManager.h"
#include "GameFramework/Actor.h"
#include "Math/Box.h"
#include "Scanner.h"

int32 FFortAthenaLivingWorldDensityGrid::NextActorUpdateIndex = 0;

TArray<FFortAthenaLivingWorldDensityGrid::FActorDensityRange> FFortAthenaLivingWorldDensityGrid::ActorDensityRanges;

bool FFortAthenaLivingWorldDensityGrid::HasActorDensityValues()
{
    static auto bHasActorDensityValues = Anchor::Exists()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Optional()
        .Find("mov rcx, r14; mov rdx, [rdx+0x*]; movaps xmm2, xmm0; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rsi+0x*]; mov rdx, [rdx+0x*]; movaps xmm2, xmm0; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [r14+0x*]; mov rdx, [rdx+0x*]; movaps xmm2, xmm0; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, r12; mov rdx, [rdx+0x*]; movaps xmm2, xmm0; call 0x*")
        .Get();

    return bHasActorDensityValues;
}

const uint8* FFortAthenaLivingWorldDensityGrid::GetReplacePreRegistrationWithActor()
{
    static auto ReplacePreRegistrationWithActor = Anchor::Address()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rdi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("mov rdx, rdi; lea rcx, [r13+0x*]; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r8, [r14+0x*]; lea rcx, [r15+0x*]; mov rdx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r8, [r*+0x*]; lea rcx, [r13+0x*]; mov rdx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldDensityGridIDSelector")) != nullptr)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea r8, [r*+0x4c]")
        .Find("call 0x*")
        .Target()
        .Get();

    return ReplacePreRegistrationWithActor;
}

const uint8* FFortAthenaLivingWorldDensityGrid::GetAddActorWithDensityGridID()
{
    static auto AddActorWithDensityGridID = Anchor::Address()
        .At(GetReplacePreRegistrationWithActor())
        .Find("lea rdx, [rsp+0x*]")
        .Find("call 0x*", 3)
        .Target()
        .Has("shl rdx, 0x4; add rdx, [r*]; call 0x*")
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*", 4)
        .Target()
        .Has("shl rdx, 0x4; add rdx, [r*]; call 0x*")
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("jmp 0x*")
        .Target()
        .Has("shl rdx, 0x4; add rdx, [r*+0x*]; mov rcx, r*; call 0x*")
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("jmp 0x*")
        .Target()
        .Has("cvtpd2ps xmm1, xmm1")
        .Has("shl rdx, 0x4; add rdx, [rbx]; call 0x*")
        .Get();

    return AddActorWithDensityGridID;
}

bool FFortAthenaLivingWorldDensityGrid::HasVerticalCuts()
{
    static auto bHasVerticalCuts = Anchor::Exists()
        .At(GetReplacePreRegistrationWithActor())
        .Find("jmp 0x*")
        .Target()
        .Find("cvtpd2ps xmm1, xmm1")
        .Or()
        .At(GetAddActorWithDensityGridID())
        .Get();

    return bHasVerticalCuts;
}

const FFortAthenaLivingWorldDensityGrid::FEventRuntimeAnchors& FFortAthenaLivingWorldDensityGrid::GetEventRuntimeAnchors()
{
    static auto bInitialized = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::bInitialized"))
        .At(GetAddActorWithDensityGridID())
        .Find("test byte ptr [rcx+0x*], 0x1")
        .Or()
        .At(GetAddActorWithDensityGridID())
        .Find("test [rcx+0x*], r12b")
        .Disp();

    static auto ActorDataArray = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::ActorDataArray"))
        .At(GetAddActorWithDensityGridID())
        .Find("shl rdx, 0x4; add rdx, [r*+0x*]; mov rcx, r*; call 0x*")
        .Find("add rdx, [r*+0x*]")
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*")
        .Target()
        .Find("lea r11, [rcx+0x*]")
        .Disp();

    static auto GetGridCellMinAndMaxForBounds = Anchor::Optional<bool (*)(FFortAthenaLivingWorldDensityGrid*, const void*, int32*, int32*)>(TEXT("FFortSpatialGrid::GetGridCellMinAndMaxForBounds"))
        .At(GetAddActorWithDensityGridID())
        .Find("unpcklpd xmm*, xmm*; movsd [rbp-0x*], xmm*; movups [rbp-0x*], xmm*; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .At(GetAddActorWithDensityGridID())
        .Find("mov byte ptr [rdx+0x30], 0x1")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto GetVerticalCutIndex = Anchor::Optional<int32 (*)(FFortAthenaLivingWorldDensityGrid*, float)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetVerticalCutIndex"))
        .At(GetAddActorWithDensityGridID())
        .Find("cvtpd2ps xmm1, xmm1; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetAddActorWithDensityGridID())
        .Find("cvtpd2ps xmm1, xmm1; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto GetDensityGridID = Anchor::Optional<int32 (*)(FFortAthenaLivingWorldDensityGrid*, AActor*, const FVector3d*)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetDensityGridID"))
        .If(!GetVerticalCutIndex)
        .At(GetAddActorWithDensityGridID())
        .Find("mov [rsp+0x20], eax")
        .Last("call 0x*")
        .Target()
        .Has("cmp dword ptr [rcx+0x*], 0x0")
        .Get();

    static auto DensityGridCount = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::DensityGridCount"))
        .If(!GetVerticalCutIndex && !GetDensityGridID)
        .Optional()
        .At(GetAddActorWithDensityGridID())
        .Find("cmp dword ptr [r14+0x*], 0x0")
        .Or()
        .If(!GetVerticalCutIndex && !GetDensityGridID)
        .Optional()
        .At(GetAddActorWithDensityGridID())
        .Find("cmp dword ptr [rbx+0x*], 0x0")
        .Disp();

    static auto DensityGridIDSelector = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::DensityGridIDSelector"))
        .If(!GetVerticalCutIndex && !GetDensityGridID)
        .Optional()
        .At(GetAddActorWithDensityGridID())
        .Find("cmp dword ptr [r14+0x*], 0x0; jle 0x*; lea rcx, [r14+0x*]")
        .Find("lea rcx, [r14+0x*]")
        .Or()
        .If(!GetVerticalCutIndex && !GetDensityGridID)
        .Optional()
        .At(GetAddActorWithDensityGridID())
        .Find("cmp dword ptr [r14+0x*], 0x0")
        .Find("mov edx, [r14+0x*]; test edx, edx")
        .Or()
        .If(!GetVerticalCutIndex && !GetDensityGridID)
        .Optional()
        .At(GetAddActorWithDensityGridID())
        .Find("cmp dword ptr [rbx+0x*], 0x0; jle 0x*; lea rcx, [rbx+0x*]")
        .Find("lea rcx, [rbx+0x*]")
        .Or()
        .If(!GetVerticalCutIndex && !GetDensityGridID)
        .Optional()
        .At(GetAddActorWithDensityGridID())
        .Find("cmp dword ptr [rbx+0x*], 0x0")
        .Find("mov edx, [rbx+0x*]; test edx, edx")
        .Disp();

    static auto SelectDensityGridID = Anchor::Offset(TEXT("UFortAthenaLivingWorldDensityGridIDSelector::GetDensityGridID"))
        .If(!GetVerticalCutIndex && !GetDensityGridID)
        .Optional()
        .At(GetAddActorWithDensityGridID())
        .Find("cmp dword ptr [r14+0x*], 0x0")
        .Find("call [r*+0x*]")
        .Or()
        .If(!GetVerticalCutIndex && !GetDensityGridID)
        .Optional()
        .At(GetAddActorWithDensityGridID())
        .Find("cmp dword ptr [rbx+0x*], 0x0")
        .Find("call [r*+0x*]")
        .Disp();

    static auto AddUninitializedActorData = Anchor::Optional<void* (*)(void*, void*)>(TEXT("TSparseArray<FFortAthenaLivingWorldDensityData>::AddUninitialized"))
        .At(GetAddActorWithDensityGridID())
        .FindEither("mov rdx, rax; mov rcx, rbx; call 0x*", "mov rcx, rbx; mov rdx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetAddActorWithDensityGridID())
        .Find("shl rdx, 0x4; add rdx, [r*+0x*]; mov rcx, r*; call 0x*")
        .Last("call 0x*")
        .Target()
        .Or()
        .At(GetAddActorWithDensityGridID())
        .Find("mov [rsp+0x20], eax")
        .Find("call 0x*", 2)
        .Target()
        .Get();

    static auto AddActorDataToOccupiedCellIndex = Anchor::Optional<void (*)(FFortAthenaLivingWorldDensityGrid*, void*)>(TEXT("FFortAthenaLivingWorldDensityGrid::AddActorDataToOccupiedCellIndex"))
        .At(GetAddActorWithDensityGridID())
        .Find("shl rdx, 0x4; add rdx, [*]")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto GetPreRegistrationDensityValue = Anchor::Optional<float (*)(FFortAthenaLivingWorldDensityGrid*, int32*)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetPreRegistrationDensityValue"))
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*")
        .Target()
        .Has("movss xmm0, dword ptr [r*+0x24]")
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*")
        .Target()
        .Is("mov eax, [rdx]; mov edx, 0xffffffff; xorps xmm0, xmm0; cmp rax, rdx; jz 0x*; test byte ptr [rcx+0x*], 0x1")
        .Get();

    static auto GetPreRegistrationDensityRange = Anchor::Optional<float (*)(FFortAthenaLivingWorldDensityGrid*, int32*)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetPreRegistrationDensityRange"))
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*", 2)
        .Target()
        .Has("movss xmm0, dword ptr [r*+0x28]")
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*", 2)
        .Target()
        .Is("mov eax, [rdx]; mov edx, 0xffffffff; xorps xmm0, xmm0; cmp rax, rdx; jz 0x*; test byte ptr [rcx+0x*], 0x1")
        .Get();

    static auto RemoveRegistration = Anchor::Optional<void (*)(FFortAthenaLivingWorldDensityGrid*, int32*)>(TEXT("FFortAthenaLivingWorldDensityGrid::RemoveRegistration"))
        .At(GetReplacePreRegistrationWithActor())
        .Find("lea rdx, [rsp+0x*]")
        .Find("call 0x*", 2)
        .Target()
        .Has("or dword ptr [r*], 0xffffffff")
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("lea rdx, [rsp+0x*]")
        .Find("call 0x*", 2)
        .Target()
        .Has("mov dword ptr [r*], 0xffffffff")
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*", 3)
        .Target()
        .Has("or dword ptr [r*], 0xffffffff")
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*", 3)
        .Target()
        .Has("mov dword ptr [r*], 0xffffffff")
        .Get();

    static const FEventRuntimeAnchors Anchors
    {
        (int32)bInitialized,
        (int32)ActorDataArray,
        (int32)DensityGridCount,
        (int32)DensityGridIDSelector,
        (int32)SelectDensityGridID,
        GetGridCellMinAndMaxForBounds,
        GetVerticalCutIndex,
        GetDensityGridID,
        AddUninitializedActorData,
        AddActorDataToOccupiedCellIndex,
        GetPreRegistrationDensityValue,
        GetPreRegistrationDensityRange,
        RemoveRegistration
    };

    return Anchors;
}

bool FFortAthenaLivingWorldDensityGrid::HasEventRuntimeAnchors()
{
    static auto& Anchors = GetEventRuntimeAnchors();
    static auto bHasDensityGridID = Anchors.GetVerticalCutIndex || Anchors.GetDensityGridID || (Anchors.DensityGridCount > 0 && Anchors.DensityGridIDSelector > 0 && Anchors.SelectDensityGridID > 0);
    static auto bHasEventRuntimeAnchors = Anchors.Initialized > 0 && Anchors.ActorDataArray > 0 && Anchors.GetGridCellMinAndMaxForBounds && bHasDensityGridID && Anchors.AddUninitializedActorData && Anchors.AddActorDataToOccupiedCellIndex && Anchors.GetPreRegistrationDensityValue && Anchors.GetPreRegistrationDensityRange && Anchors.RemoveRegistration;

    return bHasEventRuntimeAnchors;
}

bool FFortAthenaLivingWorldDensityGrid::IsInitialized() const
{
    static auto Flags = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::bInitialized"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, rbp; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Disp();

    static auto Mask = (uint8)Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::bInitialized"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, rbp; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Imm();

    return Flags > 0 && (*((const uint8*)this + Flags) & Mask);
}

FIntVector FFortAthenaLivingWorldDensityGrid::GetCellCoordinates(const FVector& Location) const
{
    static auto GetCellCoordinates = Anchor::Function<FIntVector* (*)(const FFortAthenaLivingWorldDensityGrid*, FIntVector*, const TGameValue<FVector>*)>(TEXT("FFortSpatialGrid::GetCellCoordinates"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("movaps xmm2, xmm0; lea rdx, [rsp+0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("lea rcx, [rdi+0x*]; movaps xmm2, xmm0; lea rdx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Get();

    FIntVector Cell{ 0, 0, 0 };

    const TGameValue<FVector> GameLocation(Location);

    return *GetCellCoordinates(this, &Cell, &GameLocation);
}

bool FFortAthenaLivingWorldDensityGrid::AddActor(AActor* InActor, float DensityValue, float DensityRange)
{
    static auto NativeAddActor = Anchor::Optional<bool (*)(FFortAthenaLivingWorldDensityGrid*, AActor*, float, float)>(TEXT("FFortAthenaLivingWorldDensityGrid::AddActor"))
        .If(HasActorDensityValues())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov rdx, rax; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("sqrtss xmm3, [*+0x*]; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasActorDensityValues())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("sqrtss xmm3, [*+0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasActorDensityValues())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm3, dword ptr [0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movaps xmm3, xmm6; movaps xmm2, xmm7; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasActorDensityValues())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm3, dword ptr [0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movaps xmm3, xmm6; movaps xmm2, xmm7; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasActorDensityValues())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; lea rdx, [*]; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm3, dword ptr [0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movaps xmm3, xmm6; movaps xmm2, xmm7; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(HasActorDensityValues())
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; lea rdx, [*]; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm3, dword ptr [0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("movaps xmm3, xmm6; movaps xmm2, xmm7; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (HasActorDensityValues())
    {
        if (!InActor || !NativeAddActor || !NativeAddActor(this, InActor, DensityValue, DensityRange))
            return false;

        UpdateActorDensityValue(InActor, DensityValue);

        if (GetActorDataDensityRange(InActor))
            return true;

        FActorDensityRange ActorDensityRange;
        ActorDensityRange.Actor = InActor;
        ActorDensityRange.DensityRange = DensityRange;

        ActorDensityRanges.Add(ActorDensityRange);

        return true;
    }

    if (!InActor || !IsInitialized())
        return false;

    auto& ActorToDataIndexMap = GetActorToDataIndexMap();
    const FObjectKey ActorKey(InActor);

    if (ActorToDataIndexMap.Find(ActorKey))
        return false;

    const FIntVector Cell = GetCellCoordinates(InActor->GetActorLocation());
    auto ActorDataAllocation = GetActorDataArray().AddUninitialized();
    auto ActorData = new (ActorDataAllocation) FFortAthenaLivingWorldDensityData();

    ActorData->Actor = InActor;
    ActorData->OccupiedCells.Add(Cell);

    ActorToDataIndexMap.Add(ActorKey, ActorDataAllocation.Index);
    GetCellToActorDataIndices().FindOrAdd(Cell).Add(ActorDataAllocation.Index);

    return true;
}

void FFortAthenaLivingWorldDensityGrid::RemoveActor(AActor* InActor)
{
    static auto NativeRemoveActor = Anchor::Function<void (*)(FFortAthenaLivingWorldDensityGrid*, AActor*)>(TEXT("FFortAthenaLivingWorldDensityGrid::RemoveActor"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rdx, rdi; mov rcx, r14; movaps xmm6, xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rdx, rdi; mov rcx, rbx; movaps xmm6, xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rdx, r*; mov rcx, r12; movaps xmm*, xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    NativeRemoveActor(this, InActor);
}

float FFortAthenaLivingWorldDensityGrid::GetActorDensityValue(AActor* InActor)
{
    static auto GetActorDataIndex = Anchor::Optional<int32 (*)(FFortAthenaLivingWorldDensityGrid*, AActor*)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetActorDataIndex"))
        .At((const void*)UFortAthenaLivingWorldManager::GetRemovePreRegistrationFromDensityGridAndUpdateDensityReservoir())
        .Find("mov rcx, r*; mov rdx, r*; call 0x*; cmp eax, 0xffffffff; jz 0x*; mov eax, eax")
        .Find("call 0x*")
        .Target()
        .Get();

    if (GetActorDataIndex && HasEventRuntimeAnchors())
    {
        int32 ActorDataIndex = GetActorDataIndex(this, InActor);

        return GetEventRuntimeAnchors().GetPreRegistrationDensityValue(this, &ActorDataIndex);
    }

    static auto NativeGetActorDensityValue = Anchor::Function<float (*)(FFortAthenaLivingWorldDensityGrid*, AActor*)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetActorDensityValue"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, r14; mov rdi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, rbx; mov rdi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rbx, [rsi+0x*]; mov rdx, rdi; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea r12, [r*+0x*]; mov rdx, r*; mov rcx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x8]; xorps xmm1, xmm1; xor r8d, r8d; call 0x*; movaps xmm6, xmm0; lea rbx, [r*+0x*]; mov rdx, r*; mov rcx, rbx; call 0x*")
        .Find("lea rbx, [r*+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldDensityGridIDSelector")) != nullptr)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("movaps xmm6, xmm0; lea rbx, [r*+0x*]")
        .Find("call 0x*")
        .Target()
        .Has("movss xmm0, dword ptr [r*+0x24]")
        .Or()
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/LagerRuntime.FortAthenaLivingWorldDensityGridIDSelector")) != nullptr)
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("movaps xmm6, xmm0; mov rdx, r*; lea rbx, [r*+0x*]")
        .Find("call 0x*")
        .Target()
        .Has("movss xmm0, dword ptr [r*+0x24]")
        .Get();

    return NativeGetActorDensityValue(this, InActor);
}

void FFortAthenaLivingWorldDensityGrid::UpdateActorDensityValue(AActor* InActor, float DensityValue)
{
    static auto NativeUpdateActorDensityValue = Anchor::Function<void (*)(FFortAthenaLivingWorldDensityGrid*, AActor*, float)>(TEXT("FFortAthenaLivingWorldDensityGrid::UpdateActorDensityValue"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, r14; mov rdx, [rdx+0x*]; movaps xmm2, xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rsi+0x*]; mov rdx, [rdx+0x*]; movaps xmm2, xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [r14+0x*]; mov rdx, [rdx+0x*]; movaps xmm2, xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, r12; mov rdx, [rdx+0x*]; movaps xmm2, xmm0; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .If(UFortAthenaLivingWorldManager::HasPairLookups() || UFortAthenaLivingWorldManager::HasValueLookups())
        .At((const void*)UFortAthenaLivingWorldManager::GetRemovePreRegistrationFromDensityGridAndUpdateDensityReservoir())
        .Find("movaps xmm2, xmm*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    NativeUpdateActorDensityValue(this, InActor, DensityValue);
}

float* FFortAthenaLivingWorldDensityGrid::GetActorDataDensityRange(AActor* InActor)
{
    static auto ActorDataSize = Anchor::Offset(TEXT("sizeof(FFortAthenaLivingWorldDensityData)"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, rbx; mov rdi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("imul rcx, r10, 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, rbx; mov rdi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp eax, 0xffffffff; jz 0x*; cdqe; imul rdx, rax, 0x*")
        .Find("imul rdx, rax, 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rbx, [rsi+0x*]; mov rdx, rdi; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp eax, 0xffffffff; jz 0x*; cdqe; imul rdx, rax, 0x*")
        .Find("imul rdx, rax, 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea r12, [r*+0x*]; mov rdx, r*; mov rcx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp eax, 0xffffffff; jz 0x*; cdqe; imul rdx, rax, 0x*")
        .Find("imul rdx, rax, 0x*")
        .Optional()
        .Imm();

    static auto DensityRange = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityData::DensityRange"))
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("sqrtss xmm3, [*+0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rbp-0x*]; lea rbx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss [rbx+0x*], xmm1; mov byte ptr [rbx+0x*], 0x0")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm3, dword ptr [0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movaps xmm3, xmm6; movaps xmm2, xmm7; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rbp-0x*]; lea rbx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss [rbx+0x*], xmm1; mov byte ptr [rbx+0x*], 0x0")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; mov r8, *; mov rdx, rax; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm3, dword ptr [0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movaps xmm3, xmm6; movaps xmm2, xmm7; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rbp-0x*]; lea rbx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss [rbx+0x*], xmm1; mov byte ptr [rbx+0x*], 0x0")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; lea rdx, [*]; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm3, dword ptr [0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movaps xmm3, xmm6; movaps xmm2, xmm7; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rbp-0x*]; lea rbx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss [rbx+0x*], xmm1; mov byte ptr [rbx+0x*], 0x0")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; lea rdx, [*]; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm3, dword ptr [0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movaps xmm3, xmm6; movaps xmm2, xmm7; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rbp-0x*]; lea rbx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss [rdi+0x*], xmm1; mov byte ptr [rdi+0x*], 0x0")
        .Or()
        .Exec(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:StartEncounter"))
        .Find("mov r9, *; lea rdx, [*]; mov r8, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss xmm3, dword ptr [0x*]; xorps xmm2, xmm2; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("movaps xmm3, xmm6; movaps xmm2, xmm7; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rbp-0x*]; lea rbx, [rsi+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("movss [rdi+0x*], xmm1; mov byte ptr [rdi+0x*], 0x0")
        .Optional()
        .Disp();

    if (!InActor || ActorDataSize <= 0 || DensityRange <= 0)
        return nullptr;

    auto ActorDataIndex = GetActorToDataIndexMap().Find(FObjectKey(InActor));

    return ActorDataIndex ? (float*)(*(uint8**)&GetActorDataArray() + *ActorDataIndex * ActorDataSize + DensityRange) : nullptr;
}

void FFortAthenaLivingWorldDensityGrid::UpdateActor(AActor* InActor)
{
    if (UFortAthenaLivingWorldManager::HasEventRuntimes())
    {
        if (HasVerticalCuts())
            return;

        static auto bInitialized = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::bInitialized"))
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("test [rcx+0x*], r12b")
            .Or()
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("test [rcx+0x*], r12b")
            .Disp();

        static auto BuildAABB = Anchor::Function<void* (*)(void*, const FVector3d*, const FVector3d*)>(TEXT("FBox::BuildAABB"))
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("call 0x*; lea r9, [rbp-0x*]; mov rcx, rsi; lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*")
            .Target()
            .Or()
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("call 0x*; lea r9, [rbp-0x*]; mov rcx, rsi; lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*")
            .Target()
            .Get();

        static auto GetGridCellMinAndMaxForBounds = Anchor::Function<bool (*)(FFortAthenaLivingWorldDensityGrid*, const void*, int32*, int32*)>(TEXT("FFortSpatialGrid::GetGridCellMinAndMaxForBounds"))
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("lea r9, [rbp-0x*]; mov rcx, rsi; lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("lea r9, [rbp-0x*]; mov rcx, rsi; lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Get();

        static auto AddActorDataToOccupiedCellIndex = Anchor::Function<void (*)(FFortAthenaLivingWorldDensityGrid*, void*)>(TEXT("FFortAthenaLivingWorldDensityGrid::AddActorDataToOccupiedCellIndex"))
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("imul rdx, rax, 0x2c; add rdx, [rbx]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("imul rdx, rax, 0x2c; add rdx, [rbx]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Get();

        static auto RemoveActorDataFromOccupiedCellIndex = Anchor::Function<void (*)(FFortAthenaLivingWorldDensityGrid*, void*)>(TEXT("FFortAthenaLivingWorldDensityGrid::RemoveActorDataFromOccupiedCellIndex"))
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("call 0x*", 3)
            .Target()
            .Find("mov rdx, r11; mov rcx, rsi; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("call 0x*", 3)
            .Target()
            .Find("mov rdx, r11; mov rcx, rsi; call 0x*")
            .Find("call 0x*")
            .Target()
            .Get();

        static auto ActorDataArray = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::ActorDataArray"))
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("lea rbx, [rsi+0x*]; call 0x*; mov rdx, rax; mov rcx, rbx")
            .Or()
            .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
            .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("jmp 0x*")
            .Target()
            .Find("lea rbx, [rsi+0x*]; call 0x*; mov rdx, rax; mov rcx, rbx")
            .Disp();

        if (!InActor || !(*((uint8*)this + bInitialized) & 1))
            return;

        auto ActorDatas = (uint8*)this + ActorDataArray;
        auto AllocationFlags = *(uint32**)(ActorDatas + 0x20) ? *(uint32**)(ActorDatas + 0x20) : (uint32*)(ActorDatas + 0x10);
        const int32 NumBits = *(int32*)(ActorDatas + 0x28);
        const FWeakObjectPtr WeakActor(InActor);

        for (int32 Index = 0; Index < *(int32*)(ActorDatas + 0x8) && Index < NumBits; Index++)
        {
            auto ActorData = *(uint8**)ActorDatas + Index * 0x2C;

            if (!(AllocationFlags[Index / 32] & (1u << (Index % 32))) || !(*(FWeakObjectPtr*)(ActorData + 0x18) == WeakActor) || !WeakActor.IsValid())
                continue;

            const FVector3d Origin(InActor->GetActorLocation());
            const FVector3d Extent(FVector(*(float*)(ActorData + 0x24), *(float*)(ActorData + 0x24), *(float*)(ActorData + 0x24)));
            alignas(8) uint8 Bounds[0x38] = {};
            int32 MinCell[3] = {};
            int32 MaxCell[3] = {};

            BuildAABB(Bounds, &Origin, &Extent);

            if (!GetGridCellMinAndMaxForBounds(this, Bounds, MinCell, MaxCell))
                return;

            if (!memcmp(ActorData, MinCell, sizeof(MinCell)) && !memcmp(ActorData + 0xC, MaxCell, sizeof(MaxCell)))
                return;

            RemoveActorDataFromOccupiedCellIndex(this, ActorData);

            memcpy(ActorData, MinCell, sizeof(MinCell));
            memcpy(ActorData + 0xC, MaxCell, sizeof(MaxCell));

            AddActorDataToOccupiedCellIndex(this, ActorData);
            return;
        }

        return;
    }

    if (!InActor || !HasActorDensityValues())
        return;

    auto ActorDataDensityRange = GetActorDataDensityRange(InActor);
    float DensityRange = ActorDataDensityRange ? *ActorDataDensityRange : -1.0f;

    for (int32 Index = 0; !ActorDataDensityRange && Index < ActorDensityRanges.Num(); Index++)
    {
        if (ActorDensityRanges[Index].Actor.Get() != InActor)
            continue;

        DensityRange = ActorDensityRanges[Index].DensityRange;
        ActorDensityRanges.RemoveAtSwap(Index);
        break;
    }

    if (DensityRange < 0.0f)
        return;

    const float DensityValue = GetActorDensityValue(InActor);

    RemoveActor(InActor);
    AddActor(InActor, DensityValue, DensityRange);
}

void FFortAthenaLivingWorldDensityGrid::UpdateActors(int32 MaxActorUpdates)
{
    auto& ActorDataArray = GetActorDataArray();
    const int32 MaxIndex = ActorDataArray.GetMaxIndex();

    if (!IsInitialized() || !MaxIndex)
        return;

    for (int32 Count = 0; Count < MaxIndex && MaxActorUpdates > 0; Count++)
    {
        const int32 ActorDataIndex = NextActorUpdateIndex++ % MaxIndex;

        if (!ActorDataArray.IsAllocated(ActorDataIndex))
            continue;

        auto Actor = (AActor*)ActorDataArray[ActorDataIndex].Actor.Get();

        if (!Actor)
            continue;

        SetActorDataCell(ActorDataIndex, GetCellCoordinates(Actor->GetActorLocation()));
        MaxActorUpdates--;
    }
}

void FFortAthenaLivingWorldDensityGrid::SetActorDataCell(int32 ActorDataIndex, const FIntVector& Cell)
{
    auto& OccupiedCells = GetActorDataArray()[ActorDataIndex].OccupiedCells;

    if (OccupiedCells.Num() == 1 && OccupiedCells[0] == Cell)
        return;

    auto& CellToActorDataIndices = GetCellToActorDataIndices();

    for (auto& OccupiedCell : OccupiedCells)
    {
        auto ActorDataIndices = CellToActorDataIndices.Find(OccupiedCell);

        if (!ActorDataIndices)
            continue;

        ActorDataIndices->RemoveSingleSwap(ActorDataIndex);

        if (!ActorDataIndices->Num())
            CellToActorDataIndices.Remove(OccupiedCell);
    }

    OccupiedCells.Empty();
    OccupiedCells.Add(Cell);
    CellToActorDataIndices.FindOrAdd(Cell).Add(ActorDataIndex);
}

TMap<FIntVector, TArray<int32>>& FFortAthenaLivingWorldDensityGrid::GetCellToActorDataIndices()
{
    static auto CellToActorDataIndices = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::CellToActorDataIndices"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, rbp; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea *, [rbx+0x*]; mov r8, rdi; lea rdx, [rsp+0x*]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea *, [rbx+0x*]; mov r8, rdi; lea rdx, [rsp+0x*]")
        .Disp();

    return *(TMap<FIntVector, TArray<int32>>*)((uint8*)this + CellToActorDataIndices);
}

TMap<FObjectKey, int32>& FFortAthenaLivingWorldDensityGrid::GetActorToDataIndexMap()
{
    static auto ActorToDataIndexMap = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::ActorToDataIndexMap"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, rbp; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea *, [rbx+0x*]; mov rcx, *; mov [rsp+0x*], rax")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea *, [rbx+0x*]; mov rcx, *; mov [rsp+0x*], rax")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, rbx; mov rdi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rdi, [rcx+0x*]; lea rcx, [rsp+0x*]; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, rbx; mov rdi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rdi, [rcx+0x*]; and dword ptr [*], 0x0; lea rcx, [*]; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, rbx; mov rdi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp eax, 0xffffffff")
        .Target()
        .Find("lea rcx, [rbx+0x*]; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rbx, [rsi+0x*]; mov rdx, rdi; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp eax, 0xffffffff")
        .Target()
        .Find("lea rdi, [rcx+0x*]; and dword ptr [*], 0x0; lea rcx, [*]; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea r12, [r*+0x*]; mov rdx, r*; mov rcx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp eax, 0xffffffff")
        .Target()
        .Find("lea rdi, [rcx+0x*]; and dword ptr [*], 0x0; lea rcx, [*]; call 0x*")
        .Disp();

    return *(TMap<FObjectKey, int32>*)((uint8*)this + ActorToDataIndexMap);
}

TSparseArray<FFortAthenaLivingWorldDensityData>& FFortAthenaLivingWorldDensityGrid::GetActorDataArray()
{
    static auto ActorDataArray = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::ActorDataArray"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, rbp; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea *, [rbx+0x*]; mov rax, [*]; mov rdi, [rax+rcx*8+0x8]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rcx, [rbx+0x*]; mov rdx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea *, [rbx+0x*]; mov rax, [*]; mov rdi, [rax+rcx*8+0x8]")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, rbx; mov rdi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov edx, r10d; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("mov rcx, rbx; mov rdi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp eax, 0xffffffff")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov edx, r10d; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea rbx, [rsi+0x*]; mov rdx, rdi; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp eax, 0xffffffff")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov edx, r10d; call 0x*")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnSpawnedActorDestroy"))
        .Find("lea r12, [r*+0x*]; mov rdx, r*; mov rcx, r12; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; cmp eax, 0xffffffff")
        .Target()
        .Find("lea rcx, [rbx+0x*]; mov edx, r10d; call 0x*")
        .Disp();

    return *(TSparseArray<FFortAthenaLivingWorldDensityData>*)((uint8*)this + ActorDataArray);
}

int32 FFortAthenaLivingWorldDensityGrid::PreRegisterActor(const FVector& Location, float DensityRange, float DensityValue)
{
    if (GetAddActorWithDensityGridID())
    {
        auto& Anchors = GetEventRuntimeAnchors();

        struct FDensityData
        {
            int32 MinCell[3];
            int32 MaxCell[3];
            int32 ActorIndex;
            int32 ActorSerialNumber;
            int32 DensityGridID;
            float DensityValue;
            float DensityRange;
            bool bPreRegistration;
        };

        static_assert(sizeof(FDensityData) == 0x30);

        if (!HasEventRuntimeAnchors() || !(*((uint8*)this + Anchors.Initialized) & 1))
            return INDEX_NONE;

        const FVector3d Origin(Location);
        const FBox3d Bounds(FBox{ Location - FVector(DensityRange, DensityRange, DensityRange), Location + FVector(DensityRange, DensityRange, DensityRange), 1 });
        FDensityData Data{};

        if (!Anchors.GetGridCellMinAndMaxForBounds(this, &Bounds, Data.MinCell, Data.MaxCell))
            return INDEX_NONE;

        if (Anchors.GetVerticalCutIndex)
        {
            Data.DensityGridID = Anchors.GetVerticalCutIndex(this, (float)Location.Z);
        }
        else if (Anchors.GetDensityGridID)
        {
            Data.DensityGridID = Anchors.GetDensityGridID(this, nullptr, &Origin);
        }
        else
        {
            auto Selector = *(int32*)((uint8*)this + Anchors.DensityGridCount) > 0 ? ((FWeakObjectPtr*)((uint8*)this + Anchors.DensityGridIDSelector))->Get() : nullptr;
            TPair<int32, bool> DensityGridID{};

            if (Selector)
                Scanner::Virtual<void* (*)(UObject*, TPair<int32, bool>*, AActor*, const FVector3d*)>(Selector, Anchors.SelectDensityGridID)(Selector, &DensityGridID, nullptr, &Origin);

            Data.DensityGridID = DensityGridID.Value ? DensityGridID.Key : 0;
        }

        Data.DensityValue = DensityValue;
        Data.DensityRange = DensityRange;
        Data.bPreRegistration = true;

        struct
        {
            int32 Index;
            FDensityData* Data;
        } Allocation{ INDEX_NONE, nullptr };

        Anchors.AddUninitializedActorData((uint8*)this + Anchors.ActorDataArray, &Allocation);

        if (!Allocation.Data)
            return INDEX_NONE;

        *Allocation.Data = Data;

        Anchors.AddActorDataToOccupiedCellIndex(this, Allocation.Data);

        return Allocation.Index;
    }

    if (HasVerticalCuts())
    {
        static auto bVerticalInitialized = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::bInitialized"))
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("test byte ptr [rcx+0x*], 0x1")
            .Disp();

        static auto VerticalBuildAABB = Anchor::Function<void* (*)(void*, const FVector3d*, const FVector3d*)>(TEXT("FBox::BuildAABB"))
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("lea r8, [rsp+0x*]; call 0x*; test al, al")
            .Last("call 0x*")
            .Target()
            .Or()
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("cvtpd2ps xmm1, xmm1")
            .Last("lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
            .Last("call 0x*")
            .Target()
            .Get();

        static auto VerticalGetGridCellMinAndMaxForBounds = Anchor::Function<bool (*)(FFortAthenaLivingWorldDensityGrid*, const void*, int32*, int32*)>(TEXT("FFortSpatialGrid::GetGridCellMinAndMaxForBounds"))
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("lea r8, [rsp+0x*]; call 0x*; test al, al")
            .Find("call 0x*")
            .Target()
            .Or()
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("cvtpd2ps xmm1, xmm1")
            .Last("lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*; test al, al")
            .Find("call 0x*")
            .Target()
            .Get();

        static auto GetVerticalCutIndex = Anchor::Function<int32 (*)(FFortAthenaLivingWorldDensityGrid*, float)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetVerticalCutIndex"))
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("cvtpd2ps xmm1, xmm1")
            .Find("call 0x*")
            .Target()
            .Get();

        static auto ConstructActorData = Anchor::Function<void* (*)(void*, AActor*, const int32*, const int32*, int32, float, float)>(TEXT("FFortAthenaLivingWorldDensityData::FFortAthenaLivingWorldDensityData"))
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("cvtpd2ps xmm1, xmm1")
            .Find("call 0x*")
            .Find("mov [rsp+0x20], eax")
            .Find("call 0x*")
            .Target()
            .Get();

        static auto bPreRegistration = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityData::bPreRegistration"))
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("cvtpd2ps xmm1, xmm1")
            .Find("call 0x*")
            .Find("mov [rsp+0x20], eax")
            .Find("call 0x*")
            .Target()
            .Find("mov byte ptr [rdi+0x*], 0x0")
            .Disp();

        static auto VerticalActorDataArray = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::ActorDataArray"))
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("lea r14, [rsi+0x*]; mov rbx, rax")
            .Or()
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("lea r14, [rsi+0x*]; lea rdx, [rsp+0x*]; mov rbx, rax")
            .Or()
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("lea r14, [rsi+0x*]; mov rcx, r14; mov rbx, rax")
            .Disp();

        static auto AddUninitializedActorData = Anchor::Function<void* (*)(void*, void*)>(TEXT("TSparseArray<FFortAthenaLivingWorldDensityData>::AddUninitialized"))
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("lea r14, [rsi+0x*]; mov rbx, rax")
            .Find("call 0x*")
            .Target()
            .Or()
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("lea r14, [rsi+0x*]; lea rdx, [rsp+0x*]; mov rbx, rax")
            .Find("call 0x*")
            .Target()
            .Or()
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("lea r14, [rsi+0x*]; mov rcx, r14; mov rbx, rax")
            .Find("call 0x*")
            .Target()
            .Get();

        static auto VerticalAddActorDataToOccupiedCellIndex = Anchor::Function<void (*)(FFortAthenaLivingWorldDensityGrid*, void*)>(TEXT("FFortAthenaLivingWorldDensityGrid::AddActorDataToOccupiedCellIndex"))
            .At(GetReplacePreRegistrationWithActor())
            .Find("jmp 0x*")
            .Target()
            .Find("shl rdx, 0x4; add rdx, [r14]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Get();

        if (bVerticalInitialized <= 0 || bPreRegistration <= 0 || VerticalActorDataArray <= 0 || !(*((uint8*)this + bVerticalInitialized) & 1))
            return INDEX_NONE;

        const FVector3d Origin(Location);
        const FVector3d Extent(FVector(DensityRange, DensityRange, DensityRange));
        alignas(8) uint8 Bounds[0x38] = {};
        int32 MinCell[3] = {};
        int32 MaxCell[3] = {};

        VerticalBuildAABB(Bounds, &Origin, &Extent);

        if (!VerticalGetGridCellMinAndMaxForBounds(this, Bounds, MinCell, MaxCell))
            return INDEX_NONE;

        struct
        {
            int32 Index;
            uint8* Data;
        } Allocation{ INDEX_NONE, nullptr };

        AddUninitializedActorData((uint8*)this + VerticalActorDataArray, &Allocation);

        if (!Allocation.Data)
            return INDEX_NONE;

        ConstructActorData(Allocation.Data, nullptr, MinCell, MaxCell, GetVerticalCutIndex(this, (float)Location.Z), DensityValue, DensityRange);

        Allocation.Data[bPreRegistration] = 1;

        VerticalAddActorDataToOccupiedCellIndex(this, Allocation.Data);

        return Allocation.Index;
    }

    static auto bInitialized = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::bInitialized"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("test [rcx+0x*], r12b")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("test [rcx+0x*], r12b")
        .Disp();

    static auto BuildAABB = Anchor::Function<void* (*)(void*, const FVector3d*, const FVector3d*)>(TEXT("FBox::BuildAABB"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*; lea r9, [rbp-0x*]; mov rcx, rsi; lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*; lea r9, [rbp-0x*]; mov rcx, rsi; lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Target()
        .Get();

    static auto GetGridCellMinAndMaxForBounds = Anchor::Function<bool (*)(FFortAthenaLivingWorldDensityGrid*, const void*, int32*, int32*)>(TEXT("FFortSpatialGrid::GetGridCellMinAndMaxForBounds"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("lea r9, [rbp-0x*]; mov rcx, rsi; lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("lea r9, [rbp-0x*]; mov rcx, rsi; lea r8, [rsp+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto AddActorData = Anchor::Function<int32 (*)(void*, const void*)>(TEXT("TSparseArray<FFortAthenaLivingWorldDensityData>::Add"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("mov rdx, rax; mov rcx, rbx; call 0x*; mov [rbp-0x*], eax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("mov rdx, rax; mov rcx, rbx; call 0x*; mov [rbp-0x*], eax")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto AddActorDataToOccupiedCellIndex = Anchor::Function<void (*)(FFortAthenaLivingWorldDensityGrid*, void*)>(TEXT("FFortAthenaLivingWorldDensityGrid::AddActorDataToOccupiedCellIndex"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("imul rdx, rax, 0x2c; add rdx, [rbx]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("imul rdx, rax, 0x2c; add rdx, [rbx]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto ActorDataArray = Anchor::Offset(TEXT("FFortAthenaLivingWorldDensityGrid::ActorDataArray"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("lea rbx, [rsi+0x*]; call 0x*; mov rdx, rax; mov rcx, rbx")
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("lea rbx, [rsi+0x*]; call 0x*; mov rdx, rax; mov rcx, rbx")
        .Disp();

    struct FDensityData
    {
        int32 MinCell[3];
        int32 MaxCell[3];
        int32 ActorIndex;
        int32 ActorSerialNumber;
        float DensityValue;
        float DensityRange;
        bool bPreRegistration;
    };

    static_assert(sizeof(FDensityData) == 0x2C);

    if (!(*((uint8*)this + bInitialized) & 1))
        return INDEX_NONE;

    const FVector3d Origin(Location);
    const FVector3d Extent(FVector(DensityRange, DensityRange, DensityRange));
    alignas(8) uint8 Bounds[0x38] = {};
    FDensityData Data{};

    BuildAABB(Bounds, &Origin, &Extent);

    if (!GetGridCellMinAndMaxForBounds(this, Bounds, Data.MinCell, Data.MaxCell))
        return INDEX_NONE;

    Data.ActorIndex = INDEX_NONE;
    Data.DensityValue = DensityValue;
    Data.DensityRange = DensityRange;
    Data.bPreRegistration = true;

    const int32 Handle = AddActorData((uint8*)this + ActorDataArray, &Data);

    AddActorDataToOccupiedCellIndex(this, *(uint8**)((uint8*)this + ActorDataArray) + Handle * sizeof(FDensityData));

    return Handle;
}

int32 FFortAthenaLivingWorldDensityGrid::MovePreRegistration(int32 Handle, const FVector& Location)
{
    if (GetAddActorWithDensityGridID())
    {
        auto& Anchors = GetEventRuntimeAnchors();

        if (!HasEventRuntimeAnchors())
            return Handle;

        const float DensityValue = Anchors.GetPreRegistrationDensityValue(this, &Handle);
        const float DensityRange = Anchors.GetPreRegistrationDensityRange(this, &Handle);

        Anchors.RemoveRegistration(this, &Handle);

        return PreRegisterActor(Location, DensityRange, DensityValue);
    }

    static auto GetPreRegistrationDensityValue = Anchor::Function<float (*)(FFortAthenaLivingWorldDensityGrid*, int32*)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetPreRegistrationDensityValue"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*")
        .Target()
        .Get();

    static auto GetPreRegistrationDensityRange = Anchor::Function<float (*)(FFortAthenaLivingWorldDensityGrid*, int32*)>(TEXT("FFortAthenaLivingWorldDensityGrid::GetPreRegistrationDensityRange"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*", 2)
        .Target()
        .Get();

    static auto RemoveRegistration = Anchor::Function<void (*)(FFortAthenaLivingWorldDensityGrid*, int32*)>(TEXT("FFortAthenaLivingWorldDensityGrid::RemoveRegistration"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 3)
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 3)
        .Target()
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*", 3)
        .Target()
        .Get();

    const float DensityValue = GetPreRegistrationDensityValue(this, &Handle);
    const float DensityRange = GetPreRegistrationDensityRange(this, &Handle);

    RemoveRegistration(this, &Handle);

    return PreRegisterActor(Location, DensityRange, DensityValue);
}

void FFortAthenaLivingWorldDensityGrid::RemoveRegistration(int32& Handle)
{
    if (GetAddActorWithDensityGridID())
    {
        if (HasEventRuntimeAnchors())
            GetEventRuntimeAnchors().RemoveRegistration(this, &Handle);

        return;
    }

    static auto RemoveRegistration = Anchor::Function<void (*)(FFortAthenaLivingWorldDensityGrid*, int32*)>(TEXT("FFortAthenaLivingWorldDensityGrid::RemoveRegistration"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r14+0x*]; mov rdx, rdi; lea r8, [r15+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 3)
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:OnActorSpawned"))
        .Find("lea rcx, [r13+0x*]; mov rdx, rsi; lea r8, [r14+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 3)
        .Target()
        .Or()
        .At(GetReplacePreRegistrationWithActor())
        .Find("call 0x*", 3)
        .Target()
        .Get();

    RemoveRegistration(this, &Handle);
}
