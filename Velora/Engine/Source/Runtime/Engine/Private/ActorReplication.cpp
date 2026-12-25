#include "pch.h"
#include "GameFramework/Actor.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

bool AActor::IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const
{
    static auto IsNetRelevantFor = Anchor::VirtualFunction<bool (*)(const AActor*, const AActor*, const AActor*, const TGameValue<FVector>&)>(TEXT("AActor::IsNetRelevantFor"))
        .String(TEXT("Actor %s / %s has no root component in AActor::IsNetRelevantFor. (Make bAlwaysRelevant=true?)"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .Or()
        .String(TEXT("Actor %s / %s has no root component in AActor::IsNetRelevantFor. (Make bAlwaysRelevant=true?)"))
        .Start()
        .Find("call [*+0x*]")
        .Get();

    return IsNetRelevantFor(this, RealViewer, ViewTarget, SrcLocation);
}

float AActor::GetNetPriority(const FVector& ViewPos, const FVector& ViewDir, AActor* Viewer, AActor* ViewTarget, UActorChannel* InChannel, float Time, bool bLowBandwidth)
{
    static auto GetNetPriority = Anchor::VirtualFunction<float (*)(AActor*, const TGameValue<FVector>&, const TGameValue<FVector>&, AActor*, AActor*, UActorChannel*, float, bool)>(TEXT("AActor::GetNetPriority"))
        .VirtualMatch(TEXT("/Script/Engine.Default__Actor"), "add rsp, 0xffffffffffffff98; test byte ptr [rcx+0x*], 0x10; jz 0x*; mov r11, [rcx+0x*]; test r11, r11; jz 0x*; mov rax, [r11]; mov rcx, r11; mov r10, [rax+0x*]; add rsp, 0x68; jmp r10")
        .Or()
        .String(TEXT("Actor %s / %s has no root component in AActor::IsNetRelevantFor. (Make bAlwaysRelevant=true?)"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .LogSlot(TEXT("AActor::IsNetRelevantFor"))
        .SelfCallerBelow(TEXT("/Script/Engine.Default__Actor"))
        .Or()
        .String(TEXT("Actor %s / %s has no root component in AActor::IsNetRelevantFor. (Make bAlwaysRelevant=true?)"))
        .Start()
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AActor::IsNetRelevantFor"))
        .SelfCallerBelow(TEXT("/Script/Engine.Default__Actor"))
        .Get();

    return GetNetPriority(this, ViewPos, ViewDir, Viewer, ViewTarget, InChannel, Time, bLowBandwidth);
}

bool AActor::GetNetDormancy(const FVector& ViewPos, const FVector& ViewDir, AActor* Viewer, AActor* ViewTarget, UActorChannel* InChannel, float Time, bool bLowBandwidth)
{
    static auto GetNetDormancy = Anchor::VirtualFunction<bool (*)(AActor*, const TGameValue<FVector>&, const TGameValue<FVector>&, AActor*, AActor*, UActorChannel*, float, bool)>(TEXT("AActor::GetNetDormancy"))
        .VirtualMatch(TEXT("/Script/Engine.Default__Actor"), "add rsp, 0xffffffffffffff98; test byte ptr [rcx+0x*], 0x10; jz 0x*; mov r11, [rcx+0x*]; test r11, r11; jz 0x*; mov rax, [r11]; mov rcx, r11; mov r10, [rax+0x*]; add rsp, 0x68; jmp r10")
        .LogSlot(TEXT("AActor::GetNetPriority"))
        .SlotShift(TEXT("/Script/Engine.Default__Actor"), 2 * sizeof(void*))
        .SlotForwarded(TEXT("/Script/Engine.Default__Actor"))
        .Or()
        .String(TEXT("Actor %s / %s has no root component in AActor::IsNetRelevantFor. (Make bAlwaysRelevant=true?)"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__Actor"))
        .LogSlot(TEXT("AActor::IsNetRelevantFor"))
        .SelfCallerBelow(TEXT("/Script/Engine.Default__Actor"))
        .LogSlot(TEXT("AActor::GetNetPriority"))
        .SlotShift(TEXT("/Script/Engine.Default__Actor"), 2 * sizeof(void*))
        .SlotForwarded(TEXT("/Script/Engine.Default__Actor"))
        .Or()
        .String(TEXT("Actor %s / %s has no root component in AActor::IsNetRelevantFor. (Make bAlwaysRelevant=true?)"))
        .Start()
        .Find("call [*+0x*]")
        .LogSlot(TEXT("AActor::IsNetRelevantFor"))
        .SelfCallerBelow(TEXT("/Script/Engine.Default__Actor"))
        .LogSlot(TEXT("AActor::GetNetPriority"))
        .SlotShift(TEXT("/Script/Engine.Default__Actor"), 2 * sizeof(void*))
        .SlotForwarded(TEXT("/Script/Engine.Default__Actor"))
        .Get();

    return GetNetDormancy(this, ViewPos, ViewDir, Viewer, ViewTarget, InChannel, Time, bLowBandwidth);
}

void AActor::CallPreReplication(UNetDriver* NetDriver)
{
    static auto CallPreReplication = Anchor::Function<void (*)(AActor*, UNetDriver*)>(TEXT("AActor::CallPreReplication"))
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("add [*], *; mov rdx, rax; mov rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("test rdx, rdx; jz 0x*")
        .Or()
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("inc [*]; mov rdx, *; mov rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("test rdx, rdx; jz 0x*")
        .Or()
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("add [*], *; mov rcx, [*]; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("test rdx, rdx; jz 0x*")
        .Or()
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("inc [*]; cmp [*], *; jz 0x*; mov rdx, rcx; mov rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("test rdx, rdx; jz 0x*")
        .Or()
        .String(TEXT("Actor %s took more than 95%% of maximum desired recording time. Actor: %.3fms. Max: %.3fms."))
        .Is("lea *, [0x*]")
        .Last("xor r9d, r9d")
        .Last("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Actor %s took more than 95%% of maximum desired recording time. Actor: %.3fms. Max: %.3fms."))
        .Start()
        .Find("call 0x*; mov r8, [*]; xor r9d, r9d")
        .Target()
        .Or()
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("inc [*]; mov rdx, rcx; mov rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("inc [*]; mov rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("add [*], *; mov rdx, rcx; mov rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("inc [*]; mov rcx, [*]; mov rdx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("test rdx, rdx; jz 0x*")
        .Or()
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("add [*], *; mov rdx, *; mov rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("test rdx, rdx; jz 0x*")
        .Or()
        .String(TEXT("Attempt to replicate function '%s' on Actor '%s' while it is in the middle of variable replication!"))
        .Find("mov rdx, *; add [*], *; mov rcx, [*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Is("test rdx, rdx; jz 0x*")
        .Get();

    CallPreReplication(this, NetDriver);
}

void AActor::SwapRoles()
{
    static auto SwapRoles = Anchor::Function<void (*)(AActor*)>(TEXT("AActor::SwapRoles"))
        .Pattern("40 53 48 83 EC 20 48 89 11 48 8B D9 48 85 D2 74 ? 80 7A ? 03 75 ? 48 8B CA E8 ? ? ? ? EB ? 48 83 21 00 48 8B C3 48 83 C4 20 5B C3")
        .Find("call 0x*")
        .Target()
        .Get();

    SwapRoles(this);
}
