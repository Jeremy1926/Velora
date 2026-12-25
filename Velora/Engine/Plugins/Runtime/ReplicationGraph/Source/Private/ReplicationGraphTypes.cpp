#include "pch.h"
#include "ReplicationGraphTypes.h"
#include "Engine/NetDriver.h"
#include "Engine/Level.h"
#include "GameFramework/Actor.h"
#include "Templates/Casts.h"
#include "GameFramework/WorldSettings.h"
#include "HAL/UnrealMemory.h"
#include "Scanner.h"

const uint8* FGlobalActorReplicationInfo::GetSettings() const
{
    return (const uint8*)this + (UE::LWC::IsEnabled() ? offsetof(TGlobalActorReplicationInfoLayout<FVector3d>, Settings) : offsetof(TGlobalActorReplicationInfoLayout<FVector>, Settings));
}

uint16 FGlobalActorReplicationInfo::GetReplicationPeriodFrame() const
{
    return *(const uint16*)(GetSettings() + offsetof(TClassReplicationInfoLayout<FName>, ReplicationPeriodFrame));
}

uint16 FGlobalActorReplicationInfo::GetFastPathReplicationPeriodFrame() const
{
    return *(const uint16*)(GetSettings() + offsetof(TClassReplicationInfoLayout<FName>, FastPath_ReplicationPeriodFrame));
}

float FGlobalActorReplicationInfo::GetCullDistanceSquared() const
{
    return *(const float*)(GetSettings() + (FName::IsOutlineNumber() ? offsetof(TClassReplicationInfoLayout<NAME_INDEX>, CullDistanceSquared) : offsetof(TClassReplicationInfoLayout<FName>, CullDistanceSquared)));
}

FVector FGlobalActorReplicationInfo::GetWorldLocation() const
{
    return TGameLayout<FVector>::Load((const uint8*)this + (UE::LWC::IsEnabled() ? offsetof(TGlobalActorReplicationInfoLayout<FVector3d>, WorldLocation) : offsetof(TGlobalActorReplicationInfoLayout<FVector>, WorldLocation)));
}

void FGlobalActorReplicationInfo::SetWorldLocation(const FVector& InWorldLocation)
{
    TGameLayout<FVector>::Store((uint8*)this + (UE::LWC::IsEnabled() ? offsetof(TGlobalActorReplicationInfoLayout<FVector3d>, WorldLocation) : offsetof(TGlobalActorReplicationInfoLayout<FVector>, WorldLocation)), InWorldLocation);
}

float FGlobalActorReplicationInfo::GetCullDistance() const
{
    return *(const float*)(GetSettings() + (FName::IsOutlineNumber() ? offsetof(TClassReplicationInfoLayout<NAME_INDEX>, CullDistance) : offsetof(TClassReplicationInfoLayout<FName>, CullDistance)));
}

uint32& FGlobalActorReplicationInfo::GetLastPreReplicationFrame()
{
    return *(uint32*)((uint8*)this + offsetof(TGlobalActorReplicationInfoLayout<FVector>, LastPreReplicationFrame));
}

uint32 FGlobalActorReplicationInfo::GetForceNetUpdateFrame() const
{
    return *(const uint32*)((const uint8*)this + offsetof(TGlobalActorReplicationInfoLayout<FVector>, ForceNetUpdateFrame));
}

bool FGlobalActorReplicationInfo::GetWantsToBeDormant() const
{
    return (*((const uint8*)this + (UE::LWC::IsEnabled() ? offsetof(TGlobalActorReplicationInfoLayout<FVector3d>, bWantsToBeDormant) : offsetof(TGlobalActorReplicationInfoLayout<FVector>, bWantsToBeDormant))) & 1) != 0;
}

bool FGlobalActorReplicationInfo::GetSwapRolesOnReplicate() const
{
    static auto bSwapRolesBit = Anchor::Exists()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), 0x28)
        .Has("and e*, 0xfffffffd")
        .Or()
        .String(TEXT("UReplicationGraph_NotifyActorRenamed"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), 0x8)
        .Has("and e*, 0xfffffffd")
        .Get();

    if (bSwapRolesBit)
        return (*((const uint8*)this + (UE::LWC::IsEnabled() ? offsetof(TGlobalActorReplicationInfoLayout<FVector3d>, bWantsToBeDormant) : offsetof(TGlobalActorReplicationInfoLayout<FVector>, bWantsToBeDormant))) & 2) != 0;

    return *((const uint8*)this + (UE::LWC::IsEnabled() ? offsetof(TGlobalActorReplicationInfoLayout<FVector3d>, bSwapRolesOnReplicate) : offsetof(TGlobalActorReplicationInfoLayout<FVector>, bSwapRolesOnReplicate))) != 0;
}

float FGlobalActorReplicationInfo::GetDistancePriorityScale() const
{
    return *(const float*)(GetSettings() + offsetof(TClassReplicationInfoLayout<FName>, DistancePriorityScale));
}

float FGlobalActorReplicationInfo::GetStarvationPriorityScale() const
{
    return *(const float*)(GetSettings() + offsetof(TClassReplicationInfoLayout<FName>, StarvationPriorityScale));
}

float FGlobalActorReplicationInfo::GetAccumulatedNetPriorityBias() const
{
    return *(const float*)(GetSettings() + offsetof(TClassReplicationInfoLayout<FName>, AccumulatedNetPriorityBias));
}

uint16 FGlobalActorReplicationInfo::GetActorChannelFrameTimeout() const
{
    return *(const uint16*)(GetSettings() + offsetof(TClassReplicationInfoLayout<FName>, ActorChannelFrameTimeout));
}

TArray<AActor*>& FGlobalActorReplicationInfo::GetDependentActorList()
{
    static auto DependentActorList = Anchor::Offset(TEXT("FGlobalActorReplicationInfo::DependentActorList"))
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call 0x*", 3)
        .Target()
        .Find("lea r14, [rdi+0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call 0x*", 3)
        .Target()
        .Find("lea r15, [rdi+0x*]; mov rsi, [r15]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call 0x*", 3)
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea r13, [r15+0x*]; mov rdx, r13")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call 0x*", 3)
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rsi, [r13+0x*]; mov rdx, rsi")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call 0x*", 3)
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea r*, [r*+0x*]; mov rdx, r*; lea rcx, [rbp-0x*]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [r*+0x*]; lea rdx, [rbp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea r*, [r*+0x*]; mov rdx, r*; lea rcx, [rbp-0x*]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("test r8, r8; jz 0x*; mov rdx, *; lea rcx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea r*, [r8+0x*]; mov [rsp+0x*], ecx; cmp [r*+0x8], ecx")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rdx, [rbp+0x*]; lea rcx, [r*+0x*]; call 0x*; test r14b, r14b")
        .Find("call 0x*")
        .Target()
        .Find("test r8, r8; jz 0x*; mov rcx, rbx; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea r*, [r*+0x*]; mov rdx, r*; lea rcx, [rbp-0x*]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [r*+0x*]; lea rdx, [rbp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rcx, [rbp-0x*]; lea r*, [r*+0x*]; mov rdx, r*; call 0x*")
        .Find("lea r*, [r*+0x*]")
        .Disp();

    return *(TArray<AActor*>*)((uint8*)this + DependentActorList);
}

TArray<AActor*>& FGlobalActorReplicationInfo::GetParentActorList()
{
    static auto ParentActorList = Anchor::Offset(TEXT("FGlobalActorReplicationInfo::ParentActorList"))
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call 0x*", 3)
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Find("mov r*, [r15+0x*]; movsxd rax, dword ptr [r15+0x*]; lea r*, [r*+rax*8]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call 0x*", 3)
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Find("lea r14, [r15+0x*]; mov rdi, [r14]; movsxd rax, dword ptr [r14+0x8]; lea rbp, [rdi+rax*8]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call 0x*", 3)
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rbx, [r13+0x*]; mov rdi, [rbx]; movsxd rax, dword ptr [rbx+0x8]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call 0x*", 3)
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rbx, [r*+0x*]; mov rdi, [rbx]; movsxd rax, dword ptr [rbx+0x8]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [r*+0x*]; lea rdx, [rbp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("test r8, r8; jz 0x*; mov rdx, *; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rbx, [r*+0x*]; mov rdi, [rbx]; movsxd rax, dword ptr [rbx+0x8]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("test r8, r8; jz 0x*; mov rdx, *; lea rcx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea r14, [r13+0x*]; mov [rsp+0x*], *; mov rdi, [r14]; movsxd rax, dword ptr [r14+0x8]")
        .Optional()
        .Disp();

    if (ParentActorList > 0)
        return *(TArray<AActor*>*)((uint8*)this + ParentActorList);

    return *(&GetDependentActorList() + 1);
}

uint8* FGlobalActorReplicationInfo::GetFastSharedReplicationFunc()
{
    return (uint8*)GetSettings() + offsetof(TClassReplicationInfoLayout<FName>, FastSharedReplicationFunc);
}

void FGlobalActorReplicationInfo::SetCullDistanceSquared(float InCullDistanceSquared)
{
    auto Settings = (uint8*)GetSettings();

    *(float*)(Settings + (FName::IsOutlineNumber() ? offsetof(TClassReplicationInfoLayout<NAME_INDEX>, CullDistanceSquared) : offsetof(TClassReplicationInfoLayout<FName>, CullDistanceSquared))) = InCullDistanceSquared;
    *(float*)(Settings + (FName::IsOutlineNumber() ? offsetof(TClassReplicationInfoLayout<NAME_INDEX>, CullDistance) : offsetof(TClassReplicationInfoLayout<FName>, CullDistance))) = FMath::Sqrt(InCullDistanceSquared);
}

void FGlobalActorReplicationInfo::SetReplicationPeriodFrame(uint16 InReplicationPeriodFrame)
{
    *(uint16*)(GetSettings() + offsetof(TClassReplicationInfoLayout<FName>, ReplicationPeriodFrame)) = InReplicationPeriodFrame;
}

FGlobalActorReplicationEvents& FGlobalActorReplicationInfo::GetEvents()
{
    static auto DormancyFlush = Anchor::Offset(TEXT("FGlobalActorReplicationEvents::DormancyFlush"))
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("movdqa xmm0, [0x*]; lea rdx, [rbx+0x*]")
        .Find("lea rdx, [rbx+0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("call [rax+0x*]; lea rdx, [rbx+0x*]; lea rcx, [rbp-0x*]; call 0x*")
        .Find("lea rdx, [rbx+0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("call [rax+0x*]; lea rdx, [rdi+0x*]; lea rcx, [rsp+0x*]; call 0x*")
        .Find("lea rdx, [rdi+0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("lea rdx, [rbx+0x*]; movdqa xmm0, [0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("call [rax+0x*]; movdqa xmm0, [0x*]; lea rax, [rbp-0x*]; mov [rbp-0x*], r*; lea rdx, [rbx+0x*]")
        .Find("lea rdx, [rbx+0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("movdqa xmm0, [0x*]; lea rdx, [r*+0x*]")
        .Find("lea rdx, [r*+0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("movdqa xmm0, [0x*]; mov [rsp+0x*], r*; lea rdx, [r*+0x*]")
        .Find("lea rdx, [r*+0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("movdqa xmm0, [0x*]; lea rax, [rsp+0x*]; mov [rsp+0x*], r*; lea rdx, [r*+0x*]")
        .Find("lea rdx, [r*+0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("movdqa xmm0, [0x*]; lea rax, [rsp+0x*]; lea rdx, [r*+0x*]")
        .Find("lea rdx, [r*+0x*]")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .Find("movdqa xmm0, [0x*]; mov [rsp+0x*], r*; lea rax, [rsp+0x*]; lea rdx, [r*+0x*]")
        .Find("lea rdx, [r*+0x*]")
        .Disp();

    return *(FGlobalActorReplicationEvents*)((uint8*)this + DormancyFlush - offsetof(FGlobalActorReplicationEvents, DormancyFlush));
}

FName FGlobalActorReplicationInfo::GetFastSharedReplicationFuncName() const
{
    return TGameLayout<FName>::Load(GetSettings() + (FName::IsOutlineNumber() ? offsetof(TClassReplicationInfoLayout<NAME_INDEX>, FastSharedReplicationFuncName) : offsetof(TClassReplicationInfoLayout<FName>, FastSharedReplicationFuncName)));
}

FFastSharedReplicationInfo*& FGlobalActorReplicationInfo::GetFastSharedReplicationInfo()
{
    static auto FastSharedReplicationInfo = Anchor::Offset(TEXT("FGlobalActorReplicationInfo::FastSharedReplicationInfo"))
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r8*8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov rdi, [rbx+0x*]; test rdi, rdi; jz 0x*; lea rcx, [rdi+0x8]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov edx, [r11]; mov rcx, r9; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("add rcx, r10; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov rdi, [rbx+0x*]; test rdi, rdi; jz 0x*; lea rcx, [rdi+0x8]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r9*8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [r*+0x*]; test r*, r*; jz 0x*; lea rcx, [r*+0x8]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r8*8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [r*+0x*]; test r*, r*; jz 0x*; lea rcx, [r*+0x8]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [r*+0x*]; test r*, r*; jz 0x*; lea rcx, [r*+0x8]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("mov rdx, *; lea rcx, [*+0x*]; call 0x*; cmp [0x*], *")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, [r*+r*+0x8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [r*+0x*]; test r*, r*; jz 0x*; lea rcx, [r*+0x8]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rdx, [rbp+0x*]; lea rcx, [r*+0x*]; call 0x*; test r14b, r14b")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [r*+0x*]; test r*, r*; jz 0x*; lea rcx, [r*+0x8]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("sub rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [r*+0x*]; test r*, r*; jz 0x*; lea rcx, [r*+0x8]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("call [rax+0x*]; lea rcx, [*+0x*]; lea rdx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [r*+0x*]; test r*, r*; jz 0x*; lea rcx, [r*+0x8]; call 0x*")
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("add rcx, *; lea rdx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [r*+0x*]; test r*, r*; jz 0x*; lea rcx, [r*+0x8]; call 0x*")
        .Disp();

    return *(FFastSharedReplicationInfo**)((uint8*)this + FastSharedReplicationInfo);
}

void FGlobalActorReplicationInfoMap::AddDependentActor(AActor* Parent, AActor* Child)
{
    if (!Parent || !IsActorValidForReplication(Parent) || !Child || !IsActorValidForReplication(Child))
        return;

    if (auto ParentInfo = Find(Parent))
    {
        if (!ParentInfo->GetDependentActorList().Contains(Child) && IsActorValidForReplicationGather(Child))
            ParentInfo->GetDependentActorList().Add(Child);
    }

    if (auto ChildInfo = Find(Child))
    {
        if (!ChildInfo->GetParentActorList().Contains(Parent) && IsActorValidForReplicationGather(Parent))
            ChildInfo->GetParentActorList().Add(Parent);
    }
}

void FGlobalActorReplicationInfoMap::RemoveDependentActor(AActor* Parent, AActor* Child)
{
    if (!Parent || !Child)
        return;

    if (auto ParentInfo = Find(Parent))
        ParentInfo->GetDependentActorList().RemoveSingleSwap(Child);

    if (auto ChildInfo = Find(Child))
        ChildInfo->GetParentActorList().RemoveSingleSwap(Parent);
}

void FClassReplicationInfo::SetFastSharedReplicationFuncName(const FName& InFastSharedReplicationFuncName)
{
    TGameLayout<FName>::Store((uint8*)this + (FName::IsOutlineNumber() ? offsetof(TClassReplicationInfoLayout<NAME_INDEX>, FastSharedReplicationFuncName) : offsetof(TClassReplicationInfoLayout<FName>, FastSharedReplicationFuncName)), InFastSharedReplicationFuncName);
}

void FClassReplicationInfo::SetCullDistanceSquared(float InCullDistanceSquared)
{
    *(float*)((uint8*)this + (FName::IsOutlineNumber() ? offsetof(TClassReplicationInfoLayout<NAME_INDEX>, CullDistanceSquared) : offsetof(TClassReplicationInfoLayout<FName>, CullDistanceSquared))) = InCullDistanceSquared;
    *(float*)((uint8*)this + (FName::IsOutlineNumber() ? offsetof(TClassReplicationInfoLayout<NAME_INDEX>, CullDistance) : offsetof(TClassReplicationInfoLayout<FName>, CullDistance))) = FMath::Sqrt(InCullDistanceSquared);
}

void FGlobalActorReplicationInfoMap::SetInitClassInfoFunc(TFunction<bool(UClass*, FClassReplicationInfo&)> Func)
{
    GetClassMap().InitNewElement = MoveTemp(Func);
}

void FGlobalActorReplicationInfoMap::SetClassInfo(UClass* InClass, const FClassReplicationInfo& Info)
{
    GetClassMap().Set(InClass, Info);
}

FGlobalActorReplicationInfo* FGlobalActorReplicationInfoMap::Find(AActor* const& Actor)
{
    auto InfoPtr = ActorMap.Find(Actor);

    return InfoPtr ? *InfoPtr : nullptr;
}

FGlobalActorReplicationInfo& FGlobalActorReplicationInfoMap::Get(AActor* const& Actor)
{
    static auto Get = Anchor::Function<FGlobalActorReplicationInfo& (*)(FGlobalActorReplicationInfoMap*, AActor* const&)>(TEXT("FGlobalActorReplicationInfoMap::Get"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortReplicationGraphNode_AlwaysRelevantForSquad"), [](const Anchor::FCode& Entry) { return Entry.Has("mov ecx, 0x30; call 0x*; mov *, rax; test rax, rax; jz 0x*; mov rcx, [*+0x*]"); })
        .Find("mov ecx, 0x30; call 0x*")
        .Find("mov rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortReplicationGraphNode_AlwaysRelevantForSquad"), [](const Anchor::FCode& Entry) { return Entry.Has("mov edx, 0x10; lea ecx, [rdx+0x20]; call 0x*; mov *, rax; test rax, rax; jz 0x*; mov rcx, [*+0x*]"); })
        .Find("mov edx, 0x10; lea ecx, [rdx+0x20]; call 0x*")
        .Find("mov rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return Get(this, Actor);
}

void FGlobalActorReplicationInfoMap::ResetActorMap()
{
    static auto DestructItem = Anchor::Function<void (*)(void*)>(TEXT("TPair<FActorRepListType, TUniquePtr<FGlobalActorReplicationInfo>>::~TPair"))
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r8*8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov edx, [r11]; mov rcx, r9; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("add rcx, r10; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [*+0x*]; lea rdx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r9*8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rdx, [rbp+0x*]; lea rcx, [r*+0x*]; call 0x*; test r14b, r14b")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r8*8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("mov rcx, [rsp+0x*]; lea rdx, [*+0x*]; sub rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r8*8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("mov rcx, [rsp+0x*]; add rcx, 0x*; lea rdx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r8*8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("lea rcx, [*+0x*]; lea rdx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("lea rcx, [rax+r8*8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Get();
    static auto DeleteInfo = DestructItem ? nullptr : Anchor::Function<void (*)(void*, FGlobalActorReplicationInfo*)>(TEXT("TDefaultDelete<FGlobalActorReplicationInfo>::operator()"))
        .String(TEXT("UReplicationGraph::FlushNetDormancy %s. WantsToBeDormant is changing*"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraph"), -0x10)
        .Find("mov rdx, *; lea rcx, [*+0x*]; call 0x*; cmp [0x*], *")
        .Find("call 0x*")
        .Target()
        .Find("mov rdx, [r*+r*+0x8]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (!ActorMap.Num())
        return;

    for (auto& Pair : ActorMap)
    {
        if (DestructItem)
            DestructItem((void*)&Pair);
        else
            DeleteInfo((void*)&Pair.Value, Pair.Value);
    }

    ActorMap.Reset();
}

FConnectionReplicationActorInfo* FPerConnectionActorInfoMap::Find(AActor* const& Actor)
{
    auto ValuePtr = ActorMap.Find(Actor);

    return ValuePtr ? ValuePtr->Get() : nullptr;
}

FConnectionReplicationActorInfo& FPerConnectionActorInfoMap::FindOrAdd(AActor* const& Actor)
{
    static auto ReferenceControllerVTable = Anchor::Data<void*>(TEXT("SharedPointerInternals::TReferenceControllerWithDeleter<FConnectionReplicationActorInfo>::vftable"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortReplicationGraphNode_AlwaysRelevantForSquad"), [](const Anchor::FCode& Entry) { return Entry.Has("mov ecx, 0x30; call 0x*; mov *, rax; test rax, rax; jz 0x*; mov rcx, [*+0x*]"); })
        .Find("mov ecx, 0x30; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortReplicationGraphNode_AlwaysRelevantForSquad"), [](const Anchor::FCode& Entry) { return Entry.Has("mov edx, 0x10; lea ecx, [rdx+0x20]; call 0x*; mov *, rax; test rax, rax; jz 0x*; mov rcx, [*+0x*]"); })
        .Find("mov edx, 0x10; lea ecx, [rdx+0x20]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortReplicationGraphNode_AlwaysRelevantForSquad"), [](const Anchor::FCode& Entry) { return Entry.Has("mov edx, 0x10; lea ecx, [rdx+0x20]; call 0x*; mov *, rax; test rax, rax; jz 0x*; mov rcx, [*+0x*]"); })
        .Find("mov edx, 0x10; mov [rsp+0x*], *; lea ecx, [rdx+0x8]; call 0x*")
        .Find("mov [rax], r13")
        .Last("lea r13, [0x*]")
        .Target()
        .Get();

    if (auto ValuePtr = ActorMap.Find(Actor))
        return *ValuePtr->Get();

    struct FReferenceController
    {
        void* VTable;
        int32 SharedReferenceCount;
        int32 WeakReferenceCount;
        FConnectionReplicationActorInfo* Object;
    };

    auto NewInfo = new(FMemory::Realloc(nullptr, sizeof(FConnectionReplicationActorInfo))) FConnectionReplicationActorInfo(GetGlobalMap()->Get(Actor));
    auto ReferenceController = new(FMemory::Realloc(nullptr, sizeof(FReferenceController), 0x10)) FReferenceController{ ReferenceControllerVTable, 1, 1, NewInfo };

    ActorMap.Add(Actor, TSharedPtr<FConnectionReplicationActorInfo, ESPMode::ThreadSafe>(NewInfo, (SharedPointerInternals::FReferenceControllerBase*)ReferenceController));

    return *NewInfo;
}

void FPerConnectionActorInfoMap::AddChannel(AActor* const& Actor, UActorChannel* Channel)
{
    if (auto ValuePtr = ActorMap.Find(Actor))
        GetChannelMap().Add(Channel, *ValuePtr);
}

void FPerConnectionActorInfoMap::RemoveChannel(UActorChannel* Channel)
{
    GetChannelMap().Remove(Channel);
}

FCachedDestructInfo::FCachedDestructInfo(FActorDestructionInfo* InDestructionInfo)
    : DestructionInfo(InDestructionInfo)
{
    TGameLayout<FVector>::Store(this + 1, InDestructionInfo->GetDestroyedPosition());
}

TArray<FNetViewer, TInlineAllocator<4>>::TArray()
{
    GetSecondaryData() = nullptr;
    GetArrayNum() = 0;
    GetArrayMax() = 4;
}

TArray<FNetViewer, TInlineAllocator<4>>::~TArray()
{
    if (GetSecondaryData())
        FMemory::Free(GetSecondaryData());
}

int32 TArray<FNetViewer, TInlineAllocator<4>>::Num() const
{
    return GetArrayNum();
}

FNetViewer& TArray<FNetViewer, TInlineAllocator<4>>::operator[](int32 Index) const
{
    return *(FNetViewer*)(GetData() + Index * FNetViewer::GetTypeSize());
}

TRuntimeSizedArray<FNetViewer>::TIterator TArray<FNetViewer, TInlineAllocator<4>>::begin() const
{
    return TRuntimeSizedArray<FNetViewer>::TIterator(GetData());
}

TRuntimeSizedArray<FNetViewer>::TIterator TArray<FNetViewer, TInlineAllocator<4>>::end() const
{
    return TRuntimeSizedArray<FNetViewer>::TIterator(GetData() + GetArrayNum() * FNetViewer::GetTypeSize());
}

FNetViewer& TArray<FNetViewer, TInlineAllocator<4>>::Emplace(UNetConnection* InConnection, float DeltaSeconds)
{
    const int32 Index = GetArrayNum();

    if (Index + 1 > GetArrayMax())
    {
        const int32 NewMax = DefaultCalculateSlackGrow(Index + 1, GetArrayMax(), FNetViewer::GetTypeSize(), true);
        const bool bWasInline = GetSecondaryData() == nullptr;

        GetSecondaryData() = (uint8*)FMemory::Realloc(GetSecondaryData(), NewMax * FNetViewer::GetTypeSize());

        if (bWasInline)
            memcpy(GetSecondaryData(), Storage, Index * FNetViewer::GetTypeSize());

        GetArrayMax() = NewMax;
    }

    GetArrayNum() = Index + 1;

    return *new(GetData() + Index * FNetViewer::GetTypeSize()) FNetViewer(InConnection, DeltaSeconds);
}

uint8*& TArray<FNetViewer, TInlineAllocator<4>>::GetSecondaryData() const
{
    return *(uint8**)((uint8*)Storage + 4 * FNetViewer::GetTypeSize());
}

int32& TArray<FNetViewer, TInlineAllocator<4>>::GetArrayNum() const
{
    return *(int32*)((uint8*)Storage + 4 * FNetViewer::GetTypeSize() + sizeof(uint8*));
}

int32& TArray<FNetViewer, TInlineAllocator<4>>::GetArrayMax() const
{
    return *(int32*)((uint8*)Storage + 4 * FNetViewer::GetTypeSize() + sizeof(uint8*) + sizeof(int32));
}

uint8* TArray<FNetViewer, TInlineAllocator<4>>::GetData() const
{
    return GetSecondaryData() ? GetSecondaryData() : (uint8*)Storage;
}

bool FActorRepListRefView::ConditionalAdd(AActor* NewElement)
{
    if (IsActorValidForReplicationGather(NewElement))
    {
        RepList.Add(NewElement);

        return true;
    }

    return false;
}

bool IsActorValidForReplication(const AActor* In)
{
    return !In->IsPendingKillPending() && !(In->GetFlags() & 0x60000000) && !GUObjectArray.IndexToObject((int32)In->GetUniqueID())->IsUnreachable();
}

bool IsActorValidForReplicationGather(const AActor* In)
{
    return In && IsActorValidForReplication(In) && In->GetIsReplicated() && !In->GetTearOff() && !(In->GetNetDormancy() == DORM_Initial && In->IsNetStartupActor());
}

FConnectionGatherActorListParameters::FConnectionGatherActorListParameters(FNetViewerArray& InViewers, UNetReplicationGraphConnection& InConnectionManager, TSet<FName>& InClientVisibleLevelNamesRef, uint32 InReplicationFrameNum, FGatheredReplicationActorLists& InOutGatheredReplicationLists)
{
    const int32 ViewerSize = FNetViewer::GetTypeSize();
    const int32 NumViewers = InViewers.Num();
    auto Header = Storage + 4 * ViewerSize;
    auto& SecondaryData = *(uint8**)Header;

    SecondaryData = NumViewers > 4 ? (uint8*)FMemory::Realloc(nullptr, NumViewers * ViewerSize) : nullptr;
    *(int32*)(Header + sizeof(void*)) = NumViewers;
    *(int32*)(Header + sizeof(void*) + sizeof(int32)) = NumViewers > 4 ? NumViewers : 4;

    if (NumViewers > 0)
        memcpy(SecondaryData ? SecondaryData : Storage, &InViewers[0], NumViewers * ViewerSize);

    *(UNetReplicationGraphConnection**)(Header + sizeof(void*) + 2 * sizeof(int32)) = &InConnectionManager;
    *(uint32*)(Header + sizeof(void*) + 2 * sizeof(int32) + sizeof(void*)) = InReplicationFrameNum;
    *(FGatheredReplicationActorLists**)(Header + sizeof(void*) + 2 * sizeof(int32) + 2 * sizeof(void*)) = &InOutGatheredReplicationLists;
    *(TSet<FName>**)(Header + sizeof(void*) + 2 * sizeof(int32) + 3 * sizeof(void*)) = &InClientVisibleLevelNamesRef;

    TGameLayout<FName>::Store(Header + sizeof(void*) + 2 * sizeof(int32) + 4 * sizeof(void*), FName(NAME_None));
}

FConnectionGatherActorListParameters::~FConnectionGatherActorListParameters()
{
    auto SecondaryData = *(uint8**)(Storage + 4 * FNetViewer::GetTypeSize());

    if (SecondaryData)
        FMemory::Free(SecondaryData);
}

int32 FConnectionGatherActorListParameters::GetNumViewers() const
{
    return *(const int32*)((const uint8*)this + 4 * FNetViewer::GetTypeSize() + sizeof(void*));
}

const FNetViewer& FConnectionGatherActorListParameters::GetViewer(int32 Index) const
{
    auto SecondaryData = *(const uint8* const*)((const uint8*)this + 4 * FNetViewer::GetTypeSize());

    return *(const FNetViewer*)((SecondaryData ? SecondaryData : (const uint8*)this) + Index * FNetViewer::GetTypeSize());
}

const FNetViewerArray& FConnectionGatherActorListParameters::GetViewers() const
{
    return *(const FNetViewerArray*)this;
}

UNetReplicationGraphConnection* FConnectionGatherActorListParameters::GetConnectionManager() const
{
    return *(UNetReplicationGraphConnection* const*)((const uint8*)this + 4 * FNetViewer::GetTypeSize() + sizeof(void*) + 2 * sizeof(int32));
}

uint32 FConnectionGatherActorListParameters::GetReplicationFrameNum() const
{
    return *(const uint32*)((const uint8*)this + 4 * FNetViewer::GetTypeSize() + sizeof(void*) + 2 * sizeof(int32) + sizeof(void*));
}

FGatheredReplicationActorLists* FConnectionGatherActorListParameters::GetOutGatheredReplicationLists() const
{
    return *(FGatheredReplicationActorLists* const*)((const uint8*)this + 4 * FNetViewer::GetTypeSize() + sizeof(void*) + 2 * sizeof(int32) + 2 * sizeof(void*));
}

bool FConnectionGatherActorListParameters::CheckClientVisibilityForLevel(const FName& StreamingLevelName) const
{
    static auto bInlined = Anchor::Exists()
        .String(TEXT("Child: %s"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraphNode_ActorList"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraphNode_ActorList"), -0x18)
        .Find("call 0x*", 2)
        .Target()
        .Find("mov eax, [r*]; cmp eax, [r*+0x*]; jz 0x*; mov r*, [r*+0x*]; mov r8d, eax; shr r8d, 0x10")
        .Get();

    if (bInlined)
    {
        auto Header = (const uint8*)this + 4 * FNetViewer::GetTypeSize() + sizeof(void*) + 2 * sizeof(int32) + 3 * sizeof(void*);
        auto& ClientVisibleLevelNames = **(TSet<FName>* const*)Header;
        auto LastCheckedVisibleLevelName = (uint8*)Header + sizeof(void*);
        const FName LevelName = TGameLayout<FName>::Load(&StreamingLevelName);

        if (TGameLayout<FName>::Load(LastCheckedVisibleLevelName) == LevelName)
            return true;

        const bool bVisible = FName::IsOutlineNumber() ? ((TSet<FNameEntryId>&)ClientVisibleLevelNames).Contains(LevelName.GetComparisonIndex()) : ClientVisibleLevelNames.Contains(LevelName);

        if (bVisible)
            TGameLayout<FName>::Store(LastCheckedVisibleLevelName, LevelName);

        return bVisible;
    }

    static auto CheckClientVisibilityForLevel =Anchor::Function<bool (*)(const FConnectionGatherActorListParameters*, const FName&)>(TEXT("FConnectionGatherActorListParameters::CheckClientVisibilityForLevel"))
        .String(TEXT("Child: %s"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraphNode_ActorList"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraphNode_ActorList"), -0x18)
        .Find("call 0x*", 2)
        .Target()
        .Find("call 0x*")
        .Target()
        .Get();

    return CheckClientVisibilityForLevel(this, StreamingLevelName);
}

void FStreamingLevelActorListCollection::Gather(const FConnectionGatherActorListParameters& Params)
{
    static auto Gather = Anchor::Function<void (*)(FStreamingLevelActorListCollection*, const FConnectionGatherActorListParameters&)>(TEXT("FStreamingLevelActorListCollection::Gather"))
        .String(TEXT("Child: %s"))
        .Start()
        .SlotIn(TEXT("/Script/ReplicationGraph.Default__ReplicationGraphNode_ActorList"))
        .SlotShift(TEXT("/Script/ReplicationGraph.Default__ReplicationGraphNode_ActorList"), -0x18)
        .Find("call 0x*", 2)
        .Target()
        .Get();

    Gather(this, Params);
}

void FStreamingLevelActorListCollection::DeepCopyFrom(const FStreamingLevelActorListCollection& Source)
{
    StreamingLevelLists.Reset();

    for (const auto& StreamingLevel : Source.StreamingLevelLists)
    {
        if (StreamingLevel.ReplicationActorList.RepList.Num() > 0)
        {
            auto NewStreamingLevel = new(StreamingLevelLists) FStreamingLevelActors(TGameLayout<FName>::Load(&StreamingLevel.StreamingLevelName));
            NewStreamingLevel->ReplicationActorList.RepList = StreamingLevel.ReplicationActorList.RepList;
        }
    }
}

FNewReplicatedActorInfo::FNewReplicatedActorInfo(AActor* InActor)
    : Actor(InActor)
    , StreamingLevelName(NAME_None)
    , Class(InActor->GetClass())
{
    TGameLayout<FName>::Store(&StreamingLevelName, GetStreamingLevelNameOfActor(InActor));
}

FName FNewReplicatedActorInfo::GetStreamingLevelNameOfActor(const AActor* Actor)
{
    ULevel* Level = Actor ? Cast<ULevel>(Actor->GetOuter()) : nullptr;

    return (Level && !Level->IsPersistentLevel()) ? Level->GetOutermost()->GetFName() : FName(NAME_None);
}
