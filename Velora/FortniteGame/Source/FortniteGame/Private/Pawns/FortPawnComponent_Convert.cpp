#include "pch.h"
#include "Pawns/FortPawnComponent_Convert.h"
#include "Pawns/FortPawn.h"
#include "Player/FortPlayerState.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortPawnComponent_Convert::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPawnComponent_Convert"));

    return Class;
}

void UFortPawnComponent_Convert::ConvertPawn(AFortPawn* PawnToConvert)
{
    static auto bCanBeConverted = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bCanBeConverted")));
    static auto ConverterPlayerState = StaticClass()->FindPropertyByName(FName(TEXT("ConverterPlayerState")));
    static auto ConverterPlayerInfo = StaticClass()->FindPropertyByName(FName(TEXT("ConverterPlayerInfo")));
    static auto ConverterPlayerInfoState = ConverterPlayerInfo ? ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.ConverterPlayerInfo")))->FindPropertyByName(FName(TEXT("ConverterPlayerState"))) : nullptr;

    if (!PawnToConvert)
        return;

    auto ConvertedPawnConvertComponent = PawnToConvert->FindComponentByClass<UFortPawnComponent_Convert>();

    if (!ConvertedPawnConvertComponent || !bCanBeConverted->GetPropertyValue_InContainer(ConvertedPawnConvertComponent))
        return;

    auto PlayerState = ConverterPlayerState ? *ConverterPlayerState->ContainerPtrToValuePtr<AFortPlayerState*>(ConvertedPawnConvertComponent) : ConverterPlayerInfoState->ContainerPtrToValuePtr<TWeakObjectPtr<AFortPlayerState>>(ConverterPlayerInfo->ContainerPtrToValuePtr<void>(ConvertedPawnConvertComponent))->Get();

    if (PlayerState && PlayerState->GetCurrentPawn() && PlayerState->GetCurrentPawn() == GetOwner())
        return;

    InternalConvertPawn(PawnToConvert, ConvertedPawnConvertComponent);
}

void UFortPawnComponent_Convert::InternalConvertPawn(AFortPawn* PawnToConvert, UFortPawnComponent_Convert* ConvertedPawnConvertComponent)
{
    static auto InternalConvertPawn = Anchor::Function<void (*)(UFortPawnComponent_Convert*, AFortPawn*, UFortPawnComponent_Convert*, bool, bool)>(TEXT("UFortPawnComponent_Convert::InternalConvertPawn"))
        .String(TEXT("&UFortPawnComponent_Convert::OnConvertedPawnDied"))
        .Start()
        .Or()
        .String(TEXT("[%s] Pawn (%s) is being converted by Owner (%s)"))
        .Start()
        .Get();

    InternalConvertPawn(this, PawnToConvert, ConvertedPawnConvertComponent, true, false);
}

TArray<AFortPawn*> UFortPawnComponent_Convert::GetConvertedPawns(EConvertedType SpecificConvertedType) const
{
    static auto GetConvertedPawns = Anchor::Function<TArray<AFortPawn*>* (*)(const UFortPawnComponent_Convert*, TArray<AFortPawn*>*, EConvertedType)>(TEXT("UFortPawnComponent_Convert::GetConvertedPawns"))
        .Native(TEXT("/Script/FortniteGame.FortPawnComponent_Convert:GetConvertedPawns"))
        .Get();

    TArray<AFortPawn*> ConvertedPawns;
    GetConvertedPawns(this, &ConvertedPawns, SpecificConvertedType);

    return ConvertedPawns;
}

void UFortPawnComponent_Convert::ReleaseConvertedPawn(UFortPawnComponent_Convert* ConvertedPawnConvertComponent, EUnconvertReason UnconvertReason)
{
    static auto ReleaseConvertedPawn = Anchor::Function<void (*)(UFortPawnComponent_Convert*, UFortPawnComponent_Convert*, EUnconvertReason)>(TEXT("UFortPawnComponent_Convert::ReleaseConvertedPawn"))
        .Native(TEXT("/Script/FortniteGame.FortPawnComponent_Convert:TriggerUnconversion"))
        .Find("mov rcx, *; mov rdx, rax; mov r8d, *")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortPawnComponent_Convert:TriggerUnconversion"))
        .Find("mov rcx, *; mov rdx, rax; mov r8d, *")
        .Find("jmp 0x*")
        .Target()
        .Get();

    ReleaseConvertedPawn(this, ConvertedPawnConvertComponent, UnconvertReason);
}

void UFortPawnComponent_Convert::ReleaseAllConvertedPawns(EConvertedType SpecificConvertedType, EUnconvertReason UnconvertReason)
{
    static auto ReleaseAllConvertedPawns = Anchor::Function<void (*)(UFortPawnComponent_Convert*, EConvertedType, EUnconvertReason)>(TEXT("UFortPawnComponent_Convert::ReleaseAllConvertedPawns"))
        .Exec(TEXT("/Script/FortniteGame.FortPawnComponent_Convert:HandlePlayerDisconnecting"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call 0x*")
        .Target()
        .Get();

    static auto bReleasesEveryType = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortPawnComponent_Convert:HandlePlayerDisconnecting"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("mov rcx, *; mov dl, 0x1; call 0x*")
        .Get();

    if (!bReleasesEveryType)
        return ReleaseAllConvertedPawns(this, SpecificConvertedType, UnconvertReason);

    if (SpecificConvertedType == EConvertedType::All)
        return ((void (*)(UFortPawnComponent_Convert*, EUnconvertReason))ReleaseAllConvertedPawns)(this, UnconvertReason);

    for (auto ConvertedPawn : GetConvertedPawns(SpecificConvertedType))
    {
        if (auto ConvertedPawnConvertComponent = ConvertedPawn ? ConvertedPawn->FindComponentByClass<UFortPawnComponent_Convert>() : nullptr)
            ReleaseConvertedPawn(ConvertedPawnConvertComponent, UnconvertReason);
    }
}

void UFortPawnComponent_Convert::ServerRequestReleaseAllConvertedPawns_Implementation(EConvertedType SpecificConvertedType, EUnconvertReason UnconvertReason)
{
    DETOUR(UFortPawnComponent_Convert, ServerRequestReleaseAllConvertedPawns_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPawnComponent_Convert:ServerRequestReleaseAllConvertedPawns"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawnComponent_Convert"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    ReleaseAllConvertedPawns(SpecificConvertedType, UnconvertReason);
}

void UFortPawnComponent_Convert::ServerRequestReleaseLastConvertedPawns_Implementation(EConvertedType SpecificConvertedType, EUnconvertReason UnconvertReason)
{
    DETOUR(UFortPawnComponent_Convert, ServerRequestReleaseLastConvertedPawns_Implementation, Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortPawnComponent_Convert:ServerRequestReleaseLastConvertedPawns"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortPawnComponent_Convert"), "ret*")
        .Optional()
        .InChildVTables(StaticClass()));

    auto ConvertedPawns = GetConvertedPawns(EConvertedType::All);
    auto LastConvertedPawn = ConvertedPawns.Num() ? ConvertedPawns[ConvertedPawns.Num() - 1] : nullptr;

    if (auto ConvertedPawnConvertComponent = LastConvertedPawn ? LastConvertedPawn->FindComponentByClass<UFortPawnComponent_Convert>() : nullptr)
        ReleaseConvertedPawn(ConvertedPawnConvertComponent, UnconvertReason);
}
