#include "pch.h"
#include "Athena/AI/FortBotTargetHandler.h"
#include "Containers/Array.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UScriptStruct* FFortBotTargetInfo::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortBotTargetInfo"));

    return Struct;
}

AActor* FFortBotTargetInfo::GetSourceActor() const
{
    static auto SourceActor = StaticStruct()->FindPropertyByName(FName(TEXT("SourceActor")));

    return *SourceActor->ContainerPtrToValuePtr<AActor*>(this);
}

EPerceptionState FFortBotTargetInfo::GetPerceptionState() const
{
    static auto PerceptionState = Anchor::Offset(TEXT("FFortBotTargetInfo::PerceptionState"))
        .Virtual(TEXT("/Script/FortniteAI.Default__FortAthenaAIBotController"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov dword ptr [r*+0x*], 0x0; lea r8, [r*+0x*]; mov rcx, r*; movaps xmm1, xmm*; call 0x*"); })
        .Find("movzx *, byte ptr [r*+0x*]; cmp *, 0x6")
        .Disp();

    return *(const EPerceptionState*)((const uint8*)this + PerceptionState);
}

float FFortBotTargetInfo::GetSightAlpha(float CurrentTime, const float* SightRates) const
{
    static auto GetSightAlpha = Anchor::Function<float (*)(const FFortBotTargetInfo*, float, const float*)>(TEXT("FFortBotTargetInfo::GetSightAlpha"))
        .Virtual(TEXT("/Script/FortniteAI.Default__FortAthenaAIBotController"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov dword ptr [r*+0x*], 0x0; lea r8, [r*+0x*]; mov rcx, r*; movaps xmm1, xmm*; call 0x*"); })
        .Find("mov dword ptr [r*+0x*], 0x0; lea r8, [r*+0x*]; mov rcx, r*; movaps xmm1, xmm*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetSightAlpha(this, CurrentTime, SightRates);
}

UScriptStruct* FFortBotTargetHandler::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteAI.FortBotTargetHandler"));

    return Struct;
}

FFortBotTargetInfo* FFortBotTargetHandler::FindTargetInfo(const AActor* TargetActor)
{
    static auto TargetsProperty = StaticStruct()->FindPropertyByName(FName(TEXT("Targets")));
    static auto ElementSize = ((UArrayProperty*)TargetsProperty)->GetInner()->GetElementSize();

    auto& Targets = *TargetsProperty->ContainerPtrToValuePtr<TArray<uint8>>(this);

    for (int32 Index = 0; Index < Targets.Num(); Index++)
    {
        auto TargetInfo = (FFortBotTargetInfo*)(Targets.GetData() + Index * ElementSize);

        if (TargetInfo->GetSourceActor() == TargetActor)
            return TargetInfo;
    }

    return nullptr;
}
