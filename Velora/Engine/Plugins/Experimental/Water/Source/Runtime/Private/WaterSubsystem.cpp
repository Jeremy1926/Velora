#include "pch.h"
#include "WaterSubsystem.h"
#include "Engine/World.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UWaterSubsystem* UWaterSubsystem::GetWaterSubsystem(const UWorld* InWorld)
{
    static auto bInlined = Anchor::Exists()
        .Native(TEXT("/Script/Water.BuoyancyManager:GetBuoyancyComponentManager"))
        .Find("test rax, rax; jz 0x*; add rax, 0x*; lea rdx, [0x*]; movsxd rcx, dword ptr [0x*]")
        .Find("call 0x*; test rax, rax; jz 0x*; mov rsi, [rax+0x*]")
        .Get();

    static auto WaterSubsystemClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Water.WaterSubsystem"));

    if (bInlined)
    {
        return InWorld ? (UWaterSubsystem*)InWorld->GetSubsystemBase(WaterSubsystemClass) : nullptr;
    }

    static auto GetWaterSubsystem = Anchor::Optional<UWaterSubsystem* (*)(const UWorld*)>(TEXT("UWaterSubsystem::GetWaterSubsystem"))
        .Exec(TEXT("/Script/Water.BuoyancyManager:GetBuoyancyComponentManager"))
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/Water.BuoyancyManager:GetBuoyancyComponentManager"))
        .Find("call 0x*; test rax, rax; jz 0x*; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Water.BuoyancyManager:GetBuoyancyComponentManager"))
        .Find("add [*+0x20], *")
        .Find("call 0x*; test rax, rax; jz 0x*; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (!GetWaterSubsystem)
        return InWorld ? (UWaterSubsystem*)InWorld->GetSubsystemBase(WaterSubsystemClass) : nullptr;

    return InWorld ? GetWaterSubsystem(InWorld) : nullptr;
}

float UWaterSubsystem::GetOceanFloodHeight() const
{
    static auto OceanFloodHeight = Anchor::Offset(TEXT("UWaterSubsystem::OceanFloodHeight"))
        .Exec(TEXT("/Script/Water.WaterSubsystem:GetOceanFloodHeight"))
        .Find("mov eax, [rcx+0x*]")
        .Or()
        .Exec(TEXT("/Script/Water.WaterSubsystem:GetOceanFloodHeight"))
        .Find("movss xmm0, dword ptr [rcx+0x*]")
        .Disp();

    return *(const float*)((const uint8*)this + OceanFloodHeight);
}
