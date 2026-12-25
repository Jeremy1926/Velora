#include "pch.h"
#include "Engine/NetDriver.h"
#include "Engine/ActorChannel.h"
#include "Engine/ControlChannel.h"
#include "Engine/Engine.h"
#include "Engine/Level.h"
#include "Engine/NetConnection.h"
#include "Engine/NetworkObjectList.h"
#include "Engine/PackageMapClient.h"
#include "Engine/ReplicationDriver.h"
#include "Engine/World.h"
#include "Containers/ArrayView.h"
#include "GameFramework/GameNetworkManager.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/WorldSettings.h"
#include "HAL/IConsoleManager.h"
#include "Math/UnrealMathUtility.h"
#include "Misc/CommandLine.h"
#include "Misc/EngineVersion.h"
#include "Misc/Parse.h"
#include "Net/RepLayout.h"
#include "Templates/Casts.h"
#include "Templates/Sorting.h"
#include "UObject/CoreNet.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "CoreGlobals.h"
#include "Scanner.h"
#include "Detour.h"

PATCH(UNetDriver, TickFlush, Anchor::Patch()
    .String("STAT_NetTickFlush")
    .Find("test byte ptr [rbx+0x*], 0x10; jz 0x*; mov rax, [rbx]; mov rcx, rbx; call [rax+0x*]; test al, al; jnz 0x*; cmp qword ptr [rbx+0x*], 0x0; jz 0x*; cmp qword ptr [rbx+0x*], 0x0; jz 0x*; movups xmm0, [0x*]")
    .Optional()
    .Find("jz 0x*")
    .BranchToNext("cmp qword ptr [rbx+0x*], 0x0", 2))

int32 UNetDriver::GetMaxInternetClientRate() const
{
    static auto MaxInternetClientRate = GetClass()->FindPropertyByName(FName(TEXT("MaxInternetClientRate")));

    return *MaxInternetClientRate->ContainerPtrToValuePtr<int32>(this);
}

int32 UNetDriver::GetMaxClientRate() const
{
    static auto MaxClientRate = GetClass()->FindPropertyByName(FName(TEXT("MaxClientRate")));

    return *MaxClientRate->ContainerPtrToValuePtr<int32>(this);
}

int32 UNetDriver::GetNetServerMaxTickRate() const
{
    static auto NetServerMaxTickRate = GetClass()->FindPropertyByName(FName(TEXT("NetServerMaxTickRate")));

    return *NetServerMaxTickRate->ContainerPtrToValuePtr<int32>(this);
}

void UNetDriver::SetNetServerMaxTickRate(int32 InNetServerMaxTickRate)
{
    static auto NetServerMaxTickRate = GetClass()->FindPropertyByName(FName(TEXT("NetServerMaxTickRate")));

    *NetServerMaxTickRate->ContainerPtrToValuePtr<int32>(this) = InNetServerMaxTickRate;
}

void UNetDriver::SetClampListenServerTickRate(bool bInClampListenServerTickRate)
{
    static auto bClampListenServerTickRate = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bClampListenServerTickRate")));

    if (bClampListenServerTickRate)
        bClampListenServerTickRate->SetPropertyValue_InContainer(this, bInClampListenServerTickRate);
}

void UNetDriver::SetMaxClientRate(int32 InMaxClientRate)
{
    static auto MaxClientRate = GetClass()->FindPropertyByName(FName(TEXT("MaxClientRate")));

    *MaxClientRate->ContainerPtrToValuePtr<int32>(this) = InMaxClientRate;
}

float UNetDriver::GetServerTravelPause() const
{
    static auto ServerTravelPause = GetClass()->FindPropertyByName(FName(TEXT("ServerTravelPause")));

    return *ServerTravelPause->ContainerPtrToValuePtr<float>(this);
}

TArray<UNetConnection*>& UNetDriver::GetClientConnections()
{
    static auto ClientConnections = GetClass()->FindPropertyByName(FName(TEXT("ClientConnections")));

    return *ClientConnections->ContainerPtrToValuePtr<TArray<UNetConnection*>>(this);
}

UReplicationDriver* UNetDriver::GetReplicationDriver() const
{
    static auto ReplicationDriver = GetClass()->FindPropertyByName(FName(TEXT("ReplicationDriver")));

    return ReplicationDriver ? *ReplicationDriver->ContainerPtrToValuePtr<UReplicationDriver*>(this) : nullptr;
}

void UNetDriver::SetReplicationDriver(UReplicationDriver* NewReplicationDriver)
{
    static auto SetReplicationDriver = Anchor::Function<void (*)(UNetDriver*, UReplicationDriver*)>(TEXT("UNetDriver::SetReplicationDriver"))
        .String(TEXT("ReplicationDriverClass is null! Not using ReplicationDriver."))
        .Start()
        .CallSite()
        .Find("mov rdx, rax; mov rcx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("ReplicationDriverClass is null! Not using ReplicationDriver."))
        .Start()
        .CallSite()
        .Find("mov rdx, rax; mov rcx, rdi; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("ReplicationDriverClass is null! Not using ReplicationDriver."))
        .Start()
        .CallSite()
        .Find("mov rdx, rax; mov rcx, r13; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    SetReplicationDriver(this, NewReplicationDriver);
}

FName UNetDriver::GetNetDriverName() const
{
    static auto NetDriverName = GetClass()->FindPropertyByName(FName(TEXT("NetDriverName")));

    return NetDriverName->GetPropertyValue_InContainer<FName>(this);
}

float UNetDriver::GetTime() const
{
    static auto Time = GetClass()->FindPropertyByName(FName(TEXT("Time")));

    return *Time->ContainerPtrToValuePtr<float>(this);
}

float UNetDriver::GetSpawnPrioritySeconds() const
{
    static auto SpawnPrioritySeconds = GetClass()->FindPropertyByName(FName(TEXT("SpawnPrioritySeconds")));

    return *SpawnPrioritySeconds->ContainerPtrToValuePtr<float>(this);
}

float UNetDriver::GetRelevantTimeout() const
{
    static auto RelevantTimeout = GetClass()->FindPropertyByName(FName(TEXT("RelevantTimeout")));

    return *RelevantTimeout->ContainerPtrToValuePtr<float>(this);
}

TSharedPtr<FNetGUIDCache>& UNetDriver::GetGuidCache()
{
    static auto GuidCache = Anchor::Offset(TEXT("UNetDriver::GuidCache"))
        .String(TEXT("ReadContentBlockHeader: Stably named sub-object not found.*"))
        .Last("mov rcx, [rcx+0x*]")
        .Disp();

    return *(TSharedPtr<FNetGUIDCache>*)((uint8_t*)this + GuidCache);
}

TSharedPtr<FClassNetCacheMgr>& UNetDriver::GetNetCache()
{
    static auto NetCache = Anchor::Offset(TEXT("UNetDriver::NetCache"))
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("mov rcx, [*+0x*]; test *, *; cmovz *")
        .Or()
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("test *, *; mov rcx, [*+0x*]; cmovz *")
        .Find("mov rcx, [*+0x*]")
        .Or()
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("mov rcx, [*+0x*]; test *, *; mov [rsp+0x*], *; mov [rsp+0x*], *; mov *, *; cmovnz *")
        .Disp();

    return *(TSharedPtr<FClassNetCacheMgr>*)((uint8_t*)this + NetCache);
}

UE::Net::FNetTokenStore* UNetDriver::GetNetTokenStore()
{
    static auto NetTokenStore = Anchor::Offset(TEXT("UNetDriver::NetTokenStore"))
        .String("BuildSharedSerializationForRPC")
        .Start()
        .CallSite()
        .Last("mov r8, [r*+0x*]")
        .Optional()
        .Disp();

    return NetTokenStore > 0 ? *(UE::Net::FNetTokenStore**)((uint8_t*)this + NetTokenStore) : nullptr;
}

TSharedPtr<FRepLayout, ESPMode::ThreadSafe> UNetDriver::GetFunctionRepLayout(UFunction* Function)
{
    static auto GetFunctionRepLayout = Anchor::Function<void (*)(UNetDriver*, TSharedPtr<FRepLayout, ESPMode::ThreadSafe>*, UFunction*)>(TEXT("UNetDriver::GetFunctionRepLayout"))
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("call 0x*; mov dword ptr [rsp+0x*], 0x0; mov eax, [r*+0x*]")
        .Target()
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("call [rax+0x*]; test al, al; jnz 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    TSharedPtr<FRepLayout, ESPMode::ThreadSafe> RepLayout;
    GetFunctionRepLayout(this, &RepLayout, Function);

    return RepLayout;
}

void UNetDriver::ProcessRemoteFunctionForChannelPrivate(UActorChannel* Ch, const FClassNetCache* ClassCache, const FFieldNetCache* FieldCache, UObject* TargetObj, UNetConnection* Connection, UFunction* Function, void* Parms, FOutParmRec* OutParms, FFrame* Stack, const bool bIsServer, const ERemoteFunctionSendPolicy SendPolicy, EProcessRemoteFunctionFlags& RemoteFunctionFlags)
{
    static auto ProcessRemoteFunctionForChannelPrivate = Anchor::Function<void (*)(UNetDriver*, UActorChannel*, const FClassNetCache*, const FFieldNetCache*, UObject*, UNetConnection*, UFunction*, void*, FOutParmRec*, FFrame*, bool, ERemoteFunctionSendPolicy, EProcessRemoteFunctionFlags&)>(TEXT("UNetDriver::ProcessRemoteFunctionForChannelPrivate"))
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("and dword ptr [rsp+0x*], 0x0")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("mov [rsp+0x58], r8d; mov r8, r*; mov [rsp+0x50], *")
        .Find("call 0x*")
        .Target()
        .Or()
        .String("ProcessRemoteFunctionForChannelPrivate")
        .Start()
        .Or()
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("mov dword ptr [rsp+0x58], 0x0; mov [rsp+0x50], al")
        .Find("call 0x*")
        .Target()
        .Get();

    ProcessRemoteFunctionForChannelPrivate(this,Ch, ClassCache, FieldCache, TargetObj, Connection, Function, Parms, OutParms, Stack, bIsServer, SendPolicy, RemoteFunctionFlags);
}

int32 UNetDriver::GetNetTag() const
{
    static auto NetTag = Anchor::Offset(TEXT("UNetDriver::NetTag"))
        .Pattern("C7 ? ? 10 27 00 00 C7 ? ? 98 3A 00 00")
        .Find("mov [*], e*; mov [*], *l; mov [*], r*; mov [*], r*; mov [*], r*; mov [*], r*")
        .Or()
        .Pattern("C7 ? ? ? 00 00 98 3A 00 00")
        .Find("mov qword ptr [*], 0x3f800000; mov [*], e*; mov [*], r*; mov [*], e*")
        .Find("mov [*], e*", 2)
        .Or()
        .Pattern("C7 ? ? 10 27 00 00 C7 ? ? 98 3A 00 00")
        .Find("mov qword ptr [*], 0x3f800000; mov [*], e*; mov [*], r*; mov [*], e*")
        .Find("mov [*], e*", 2)
        .Or()
        .Pattern("C7 ? ? ? 00 00 98 3A 00 00")
        .Find("mov qword ptr [*], 0x3f800000; mov [*], e*; lea rcx, [*]; mov [*], r*; mov [*], e*")
        .Find("mov [*], e*", 2)
        .Disp();

    return *(int32*)((uint8_t*)this + NetTag);
}

void UNetDriver::SetNetTag(int32 InNetTag)
{
    static auto NetTag = Anchor::Offset(TEXT("UNetDriver::NetTag"))
        .Pattern("C7 ? ? 10 27 00 00 C7 ? ? 98 3A 00 00")
        .Find("mov [*], e*; mov [*], *l; mov [*], r*; mov [*], r*; mov [*], r*; mov [*], r*")
        .Or()
        .Pattern("C7 ? ? ? 00 00 98 3A 00 00")
        .Find("mov qword ptr [*], 0x3f800000; mov [*], e*; mov [*], r*; mov [*], e*")
        .Find("mov [*], e*", 2)
        .Or()
        .Pattern("C7 ? ? 10 27 00 00 C7 ? ? 98 3A 00 00")
        .Find("mov qword ptr [*], 0x3f800000; mov [*], e*; mov [*], r*; mov [*], e*")
        .Find("mov [*], e*", 2)
        .Or()
        .Pattern("C7 ? ? ? 00 00 98 3A 00 00")
        .Find("mov qword ptr [*], 0x3f800000; mov [*], e*; lea rcx, [*]; mov [*], r*; mov [*], e*")
        .Find("mov [*], e*", 2)
        .Disp();

    *(int32*)((uint8_t*)this + NetTag) = InNetTag;
}

int32 FActorDestructionInfo::GetLevelSize()
{
    auto& Version = FEngineVersion::Current();

    return Version.GetMajor() > 4 || Version.GetMinor() >= 19 ? (int32)sizeof(TWeakObjectPtr<UObject>) : 0;
}

uint8* FActorDestructionInfo::GetFields()
{
    return (uint8*)this + GetLevelSize();
}

int32 FActorDestructionInfo::GetTypeSize()
{
    return GetLevelSize() + (UE::LWC::IsEnabled() ? (int32)sizeof(TFields<FVector3d>) : (int32)sizeof(TFields<FVector>));
}

TWeakObjectPtr<UObject>& FActorDestructionInfo::GetObjOuter()
{
    return *(TWeakObjectPtr<UObject>*)(GetFields() + offsetof(TFields<FVector>, ObjOuter));
}

FVector FActorDestructionInfo::GetDestroyedPosition()
{
    return TGameLayout<FVector>::Load(GetFields() + offsetof(TFields<FVector>, DestroyedPosition));
}

FNetworkGUID& FActorDestructionInfo::GetNetGUID()
{
    return *(FNetworkGUID*)(GetFields() + (UE::LWC::IsEnabled() ? offsetof(TFields<FVector3d>, NetGUID) : offsetof(TFields<FVector>, NetGUID)));
}

FString& FActorDestructionInfo::GetPathName()
{
    return *(FString*)(GetFields() + (UE::LWC::IsEnabled() ? offsetof(TFields<FVector3d>, PathName) : offsetof(TFields<FVector>, PathName)));
}

FName FActorDestructionInfo::GetStreamingLevelName()
{
    return TGameLayout<FName>::Load(GetFields() + (UE::LWC::IsEnabled() ? offsetof(TFields<FVector3d>, StreamingLevelName) : offsetof(TFields<FVector>, StreamingLevelName)));
}

TWeakObjectPtr<ULevel>& FActorDestructionInfo::GetLevel()
{
    return *(TWeakObjectPtr<ULevel>*)this;
}

EChannelCloseReason& FActorDestructionInfo::GetReason()
{
    return *(EChannelCloseReason*)(GetFields() + (UE::LWC::IsEnabled() ? offsetof(TFields<FVector3d>, StreamingLevelName) : offsetof(TFields<FVector>, StreamingLevelName)) + TGameLayout<FName>::Size());
}

bool& FActorDestructionInfo::GetIgnoreDistanceCulling()
{
    return *(bool*)(&GetReason() + 1);
}

int64 UNetDriver::SendDestructionInfo(UNetConnection* Connection, FActorDestructionInfo* DestructionInfo)
{
    static auto SendDestructionInfo = Anchor::Function<int64 (*)(UNetDriver*, UNetConnection*, FActorDestructionInfo*)>(TEXT("UNetDriver::SendDestructionInfo"))
        .String(TEXT("STAT_NetSendDestructionInfo"))
        .Start()
        .Or()
        .String("STAT_NetSendDestructionInfo")
        .Start()
        .Optional()
        .Get();

    if (SendDestructionInfo)
        return SendDestructionInfo(this, Connection, DestructionInfo);

    static auto NetControlChannelDestructionInfo = IConsoleManager::Get().FindConsoleVariable(TEXT("net.ControlChannelDestructionInfo"));

    int64 NumBits = 0;

    Connection->GetRepContextLevel() = (ULevel*)DestructionInfo->GetLevel().Get();

    if (NetControlChannelDestructionInfo->GetInt() != 0 && !Connection->IsReplay())
    {
        if (auto ControlChannel = Cast<UControlChannel>(Connection->GetChannels()[0]))
            NumBits = ControlChannel->SendDestructionInfo(DestructionInfo);
    }
    else if (auto Channel = (UActorChannel*)Connection->CreateChannelByName(FName(NAME_Actor), EChannelCreateFlags::OpenedLocally))
    {
        NumBits = Channel->SetChannelActorForDestroy(DestructionInfo);
    }

    Connection->GetRepContextActor() = nullptr;
    Connection->GetRepContextLevel() = nullptr;

    return NumBits;
}

TMap<FNetworkGUID, FActorDestructionInfo>& UNetDriver::GetDestroyedStartupOrDormantActors()
{
    static auto DestroyedStartupOrDormantActors = Anchor::Offset(TEXT("UNetDriver::DestroyedStartupOrDormantActors"))
        .String(TEXT("AddClientConnection: Added client connection: %s"))
        .Find("lea r*, [*+0x???]; xor r8d, r8d; lea rdx, [r*+0x10]")
        .Or()
        .String(TEXT("AddClientConnection: Added client connection: %s"))
        .Find("lea r*, [*+0x???]; lea rdx, [r*+0x10]; lea rcx, [rbp-0x*]")
        .Or()
        .String(TEXT("AddClientConnection: Added client connection: %s"))
        .Find("mov rcx, [*+0x*]; call 0x*; lea r*, [*+0x???]; mov [rsp+0x*], *; mov r10d, [r*+0x28]")
        .Find("lea r*, [*+0x???]")
        .Or()
        .String(TEXT("Adding actor NetGUID <%s> to new connection's destroy list"))
        .Last("lea r*, [*+0x???]; lea rdx, [r*+0x10]")
        .Or()
        .String(TEXT("Adding actor NetGUID <%s> to new connection's destroy list"))
        .Last("lea r*, [*+0x???]; lea rcx, [rsp+0x*]; lea rdx, [r*+0x10]")
        .Or()
        .String(TEXT("Adding actor NetGUID <%s> to new connection's destroy list"))
        .Last("lea r*, [*+0x???]; lea rcx, [rbp-0x*]; lea rdx, [r*+0x10]")
        .Or()
        .String(TEXT("AddClientConnection: Added client connection: %s"))
        .Find("lea r*, [*+0x???]")
        .Or()
        .String(TEXT("AddClientConnection: Added client connection: %s"))
        .Find("add r*, 0x???")
        .Get();

    return *(TMap<FNetworkGUID, FActorDestructionInfo>*)((uint8_t*)this + DestroyedStartupOrDormantActors);
}

uint32 UNetDriver::GetReplicationFrame() const
{
    static auto ReplicationFrame = Anchor::Offset(TEXT("UNetDriver::ReplicationFrame"))
        .String(TEXT("Actor %s took more than 95%% of maximum desired recording time. Actor: %.3fms. Max: %.3fms."))
        .Start()
        .Find("inc [*]; inc [*]")
        .Find("inc [*]")
        .Or()
        .String(TEXT("bPrioritizeActors and HasLevelStreamingFixes are both enabled*"))
        .Start()
        .Find("inc [*]; inc [*]")
        .Find("inc [*]")
        .Or()
        .String(TEXT("STAT_ReplayPrioritizeTime"))
        .Last("inc [*]; inc [*]")
        .Find("inc [*]")
        .Or()
        .String(TEXT("bPrioritizeActors and HasLevelStreamingFixes are both enabled*"))
        .Start()
        .Find("add [*], r*d; add [*], r*d")
        .Find("add [*], r*d")
        .Disp();

    return *(uint32*)((uint8_t*)this + ReplicationFrame);
}

void UNetDriver::SetReplicationFrame(uint32 InReplicationFrame)
{
    static auto ReplicationFrame = Anchor::Offset(TEXT("UNetDriver::ReplicationFrame"))
        .String(TEXT("Actor %s took more than 95%% of maximum desired recording time. Actor: %.3fms. Max: %.3fms."))
        .Start()
        .Find("inc [*]; inc [*]")
        .Find("inc [*]")
        .Or()
        .String(TEXT("bPrioritizeActors and HasLevelStreamingFixes are both enabled*"))
        .Start()
        .Find("inc [*]; inc [*]")
        .Find("inc [*]")
        .Or()
        .String(TEXT("STAT_ReplayPrioritizeTime"))
        .Last("inc [*]; inc [*]")
        .Find("inc [*]")
        .Or()
        .String(TEXT("bPrioritizeActors and HasLevelStreamingFixes are both enabled*"))
        .Start()
        .Find("add [*], r*d; add [*], r*d")
        .Find("add [*], r*d")
        .Disp();

    *(uint32*)((uint8_t*)this + ReplicationFrame) = InReplicationFrame;
}

FNetworkObjectList& UNetDriver::GetNetworkObjectList()
{
    static auto NetworkObjects = Anchor::Offset(TEXT("UNetDriver::NetworkObjects"))
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("xor edx, edx; mov rcx, *")
        .Last("call 0x*")
        .Call()
        .Find("mov rcx, [*]; call 0x*")
        .Disp();

    return **(TSharedPtr<FNetworkObjectList>*)((uint8_t*)this + NetworkObjects);
}

bool UNetDriver::InitListen(FNetworkNotify* InNotify, FURL& ListenURL, bool bReuseAddressAndPort, FString& Error)
{
    static auto InitListen = Anchor::VirtualFunction<bool (*)(UNetDriver*, FNetworkNotify*, FURL&, bool, FString&)>(TEXT("UNetDriver::InitListen"))
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("xor r9d, r9d; call [*+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Start()
        .Find("movsxd *, dword ptr [*+0x*]; test *, *; jz *; mov *, [*+0x*]; imul *, *, 0x*; cmp byte ptr [*], 0x0")
        .Find("xor r9d, r9d; call [*+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("xor r9d, r9d; mov rcx, *; lea rdx, [*]; lea r8, [*]; call [rax+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("xor r9d, r9d; mov [rsp+0x20], rcx; mov rcx, *; lea r8, [*]; call [rax+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("lea r8, [rbp-0x*]; call [rax+0x*]")
        .Find("call [*+0x*]")
        .Or()
        .String(TEXT("UNetDriver::InitListen"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .Get();

    return InitListen(this, InNotify, ListenURL, bReuseAddressAndPort, Error);
}

void UNetDriver::SetWorld(UWorld* InWorld)
{
    static auto SetWorld = Anchor::Optional<void (*)(UNetDriver*, UWorld*)>(TEXT("UNetDriver::SetWorld"))
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("xor edx, edx; mov rcx, *")
        .Last("call *")
        .Is("call 0x*")
        .Target()
        .Get();
    static auto bVirtualSetWorldCall = Anchor::Exists()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Start()
        .Find("call r8; mov rax, [r*]; mov rdx, r*; mov rcx, r*; call [rax+0x*]")
        .Get();

    if (SetWorld && !bVirtualSetWorldCall)
        return SetWorld(this, InWorld);

    static auto VirtualSetWorld = Anchor::VirtualFunction<void (*)(UNetDriver*, UWorld*)>(TEXT("UNetDriver::SetWorld"))
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Find("xor edx, edx; mov rcx, *")
        .Last("call *")
        .Is("call [*+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Start()
        .Find("movsxd *, dword ptr [*+0x*]; test *, *; jz *; mov *, [*+0x*]; imul *, *, 0x*; cmp byte ptr [*], 0x0")
        .Last("call [*+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Start()
        .Find("call r8; mov rax, [r*]; mov rdx, r*; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Start()
        .Find("call r8; mov rcx, r*; mov rax, [r*]; mov rdx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Start()
        .Find("call r8; mov rax, [r*]; mov rcx, r*; mov rdx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("RecordReplay: failed to create demo net driver!"))
        .Start()
        .Find("call r8; mov rdx, r*; mov rax, [r*]; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UNetDriver::GetSocketSubsystem"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), 0x8)
        .Get();

    VirtualSetWorld(this, InWorld);
}

void UNetDriver::TickFlush(float DeltaSeconds)
{
    DETOUR(UNetDriver, TickFlush, Anchor::Hook()
        .String(TEXT("STAT_NetTickFlush"))
        .Start()
        .Or()
        .String(TEXT("UDemoNetDriver::TickFlush: ReplayStreamer ERROR: %s"))
        .Last("call 0x*")
        .Target()
        .Or()
        .String("STAT_NetTickFlush")
        .Start()
        .Log(TEXT("UNetDriver::TickFlush"))
        .Or()
        .String(TEXT("UNetDriver::LowLevelSend"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), -0x10)
        .Inline());

    static auto FlushNetDormancy = THook(TEXT("UNetDriver::FlushActorDormancy"), &UNetDriver::FlushActorDormancy)
        .Exec(TEXT("/Script/Engine.Actor:FlushNetDormancy"))
        .Find("jmp 0x*")
        .Target()
        .Log(TEXT("AActor::FlushNetDormancy"))
        .Find("ret")
        .Last("call 0x*")
        .LastRepeatedCall()
        .IsTarget("ret*")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:FlushNetDormancy"))
        .Find("jmp 0x*")
        .Target()
        .Find("ret")
        .Last("call 0x*")
        .LastRepeatedCall()
        .IsTarget("jmp 0x*")
        .Optional()
        .AtCallPair();

    static auto SetNetDormancy = THook(TEXT("UNetDriver::FlushActorDormancy"), &UNetDriver::FlushActorDormancy)
        .Native(TEXT("/Script/Engine.Actor:SetNetDormancy"))
        .Find("ret")
        .Last("call 0x*")
        .LastRepeatedCall()
        .IsTarget("ret*")
        .Or()
        .Native(TEXT("/Script/Engine.Actor:SetNetDormancy"))
        .Find("ret")
        .Last("call 0x*")
        .LastRepeatedCall()
        .IsTarget("jmp 0x*")
        .Optional()
        .AtCallPair();

    static auto bIrisUpdateInlined = Anchor::Exists()
        .String("STAT_NetTickFlush")
        .Find("test byte ptr [rbx+0x*], 0x10; jz 0x*; mov rax, [rbx]; mov rcx, rbx; call [rax+0x*]; test al, al; jnz 0x*; cmp qword ptr [rbx+0x*], 0x0; jz 0x*; cmp qword ptr [rbx+0x*], 0x0; jz 0x*; movups xmm0, [0x*]")
        .Get();

    if (IsServer() && GetClientConnections().Num() > 0 && GetClientConnections()[0]->GetInternalAck() == false)
    {
        if (UReplicationSystem* ReplicationSystem = GetReplicationSystem())
        {
            if (!bIrisUpdateInlined)
                UpdateIrisReplicationViews();

            SendClientMoveAdjustments();

            if (!bIrisUpdateInlined)
                ReplicationSystem->PreSendUpdate(DeltaSeconds);
        }
        else
        {
            ServerReplicateActors(DeltaSeconds);
        }
    }

    Original(DeltaSeconds);
}

UReplicationSystem* UNetDriver::GetReplicationSystem() const
{
    static auto ReplicationSystem = Anchor::Offset(TEXT("UNetDriver::ReplicationSystem"))
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("mov rcx, [*+0x*]")
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jz 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("mov rcx, [*+0x*]")
        .Or()
        .String("STAT_NetTickFlush")
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("mov rcx, [*+0x*]")
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jz 0x*; mov rcx, *; call 0x*; lea rdx, [rsp+0x*]; mov rcx, [*+0x*]")
        .Find("mov rcx, [*+0x*]")
        .Or()
        .String("STAT_NetTickFlush")
        .Find("mov rcx, [*+0x*]; movapd xmm1, *; call 0x*; mov dword ptr [*+0x*], 0x0; cmp qword ptr [*+0x*], 0x0")
        .Or()
        .String(TEXT("UNetDriver::LowLevelSend"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), -0x10)
        .Find("test al, al; jnz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; movups xmm0, [0x*]")
        .Find("cmp qword ptr [r*+0x*], 0x0", 2)
        .Optional()
        .Disp();

    return ReplicationSystem ? *(UReplicationSystem* const*)((const uint8*)this + ReplicationSystem) : nullptr;
}

void UNetDriver::UpdateIrisReplicationViews() const
{
    static auto UpdateIrisReplicationViews = Anchor::Function<void (*)(const UNetDriver*)>(TEXT("UNetDriver::UpdateIrisReplicationViews"))
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jz 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .String("STAT_NetTickFlush")
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jz 0x*; mov rcx, *; call 0x*; lea rdx, [rsp+0x*]; mov rcx, [*+0x*]")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Get();

    if (UpdateIrisReplicationViews)
    {
        UpdateIrisReplicationViews(this);
        return;
    }

    struct FReplicationViewContext
    {
        const UE::Net::FReplicationView::FView* DefaultView;
        bool bIsServer;
    };

    static auto FillReplicationView = Anchor::Function<void (*)(const FReplicationViewContext&, const TArrayView<UNetConnection*>&, UE::Net::FReplicationView&)>(TEXT("UNetDriver::FillReplicationView"))
        .String(TEXT("UNetDriver::LowLevelSend"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), -0x10)
        .Find("test al, al; jnz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; movups xmm0, [0x*]")
        .Find("lea rcx, [rsp+0x*]; lea rdx, [rsp+0x*]; lea r*, [rsp+0x*]; mov r8, r*; call 0x*; mov *, [r*+0x*]; mov *, [*]; mov *, [*]")
        .Call()
        .Get();

    static auto ConnectionId = Anchor::Offset(TEXT("UNetConnection::ConnectionId"))
        .String(TEXT("UNetDriver::LowLevelSend"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), -0x10)
        .Find("test al, al; jnz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; movups xmm0, [0x*]")
        .Find("lea rcx, [rsp+0x*]; lea rdx, [rsp+0x*]; lea r*, [rsp+0x*]; mov r8, r*; call 0x*; mov *, [r*+0x*]; mov *, [*]; mov *, [*]")
        .Find("mov edx, [r*+0x*]")
        .Disp();

    static auto SetReplicationView = Anchor::Function<void (*)(void*, uint32, const UE::Net::FReplicationView&)>(TEXT("UReplicationSystem::SetReplicationView"))
        .String(TEXT("UNetDriver::LowLevelSend"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), -0x10)
        .Find("test al, al; jnz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; movups xmm0, [0x*]")
        .Find("lea rcx, [rsp+0x*]; lea rdx, [rsp+0x*]; lea r*, [rsp+0x*]; mov r8, r*; call 0x*; mov *, [r*+0x*]; mov *, [*]; mov *, [*]")
        .Find("mov edx, [r*+0x*]")
        .Call()
        .Get();

    static auto ReplicationSystemInternal = Anchor::Offset(TEXT("UReplicationSystem::ReplicationSystemInternal"))
        .String(TEXT("UNetDriver::LowLevelSend"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), -0x10)
        .Find("test al, al; jnz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; movups xmm0, [0x*]")
        .Find("lea rcx, [rsp+0x*]; lea rdx, [rsp+0x*]; lea r*, [rsp+0x*]; mov r8, r*; call 0x*; mov *, [r*+0x*]; mov *, [*]; mov *, [*]")
        .Find("mov edx, [r*+0x*]; mov rcx, [rax+0x*]; mov eax, 0x*; add rcx, rax")
        .Find("mov rcx, [rax+0x*]")
        .Optional()
        .Disp();

    static auto ReplicationConnections = Anchor::Offset(TEXT("FReplicationSystemInternal::Connections"))
        .String(TEXT("UNetDriver::LowLevelSend"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), -0x10)
        .Find("test al, al; jnz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; movups xmm0, [0x*]")
        .Find("lea rcx, [rsp+0x*]; lea rdx, [rsp+0x*]; lea r*, [rsp+0x*]; mov r8, r*; call 0x*; mov *, [r*+0x*]; mov *, [*]; mov *, [*]")
        .Find("mov edx, [r*+0x*]; mov rcx, [rax+0x*]; mov eax, 0x*; add rcx, rax")
        .Find("mov eax, 0x*")
        .Optional()
        .Imm();

    if (ConnectionId <= 0)
        return;

    static auto PlayerCameraManager = StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.Default__PlayerCameraManager"));
    static auto DefaultFOV = PlayerCameraManager->GetClass()->FindPropertyByName(FName(TEXT("DefaultFOV")));

    UE::Net::FReplicationView::FView DefaultView;
    DefaultView.FoVRadians = *DefaultFOV->ContainerPtrToValuePtr<float>(PlayerCameraManager) * 0.017453292f;

    const FReplicationViewContext Context = { &DefaultView, IsServer() };
    void* ReplicationSystem = GetReplicationSystem();

    if (ReplicationSystemInternal && ReplicationConnections)
        ReplicationSystem = *(uint8**)((uint8*)ReplicationSystem + ReplicationSystemInternal) + ReplicationConnections;

    for (UNetConnection* ClientConnection : const_cast<UNetDriver*>(this)->GetClientConnections())
    {
        TArray<UNetConnection*, TInlineAllocator<4>> Connections;
        Connections.Add(ClientConnection);

        for (UNetConnection* ChildConnection : ClientConnection->GetChildren())
            Connections.Add(ChildConnection);

        UE::Net::FReplicationView ReplicationView;
        ReplicationView.Views.Reserve(4);

        FillReplicationView(Context, TArrayView<UNetConnection*>(Connections.GetData(), Connections.Num()), ReplicationView);
        SetReplicationView(ReplicationSystem, *(uint32*)((uint8*)ClientConnection + ConnectionId), ReplicationView);
    }
}

void UNetDriver::SendClientMoveAdjustments()
{
    for (UNetConnection* Connection : GetClientConnections())
    {
        if (Connection == nullptr || Connection->GetViewTarget() == nullptr)
            continue;

        if (APlayerController* PC = Connection->GetPlayerController())
            PC->SendClientAdjustment();

        for (UNetConnection* ChildConnection : Connection->GetChildren())
        {
            if (ChildConnection == nullptr)
                continue;

            if (APlayerController* PC = ChildConnection->GetPlayerController())
                PC->SendClientAdjustment();
        }
    }
}

void UReplicationSystem::PreSendUpdate(float DeltaSeconds)
{
    static auto PreSendUpdateParams = Anchor::Optional<void (*)(UReplicationSystem*, const FSendUpdateParams&)>(TEXT("UReplicationSystem::PreSendUpdate"))
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]; lea rdx, [*]; *; mov dword ptr [*], 0x2; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jz 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]; lea rdx, [*]; *; mov dword ptr [*], 0x2; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jz 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]; *; lea rdx, [*]; mov dword ptr [*], 0x2; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jz 0x*; mov rcx, *; call 0x*; lea rdx, [rsp+0x*]; mov rcx, [*+0x*]")
        .Find("mov rcx, *; call 0x*")
        .Is("mov rcx, *; call 0x*; lea rdx, [*]; mov rcx, [*+0x*]; *; mov dword ptr [*], 0x2; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Get();

    if (PreSendUpdateParams)
        return PreSendUpdateParams(this, FSendUpdateParams { UE::Net::EReplicationSystemSendPass::TickFlush, DeltaSeconds });

    static auto PreSendUpdate = Anchor::Function<void (*)(UReplicationSystem*, float)>(TEXT("UReplicationSystem::PreSendUpdate"))
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]; movaps xmm1, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jz 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]; movaps xmm1, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jz 0x*; mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Find("mov rcx, *; call 0x*; mov rcx, [*+0x*]")
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .String("STAT_NetTickFlush")
        .Find("cmp [*+0x*], *; jz 0x*; cmp [*+0x*], *; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Is("mov rcx, *; call 0x*; mov rcx, [*+0x*]; movaps xmm1, *; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .String(TEXT("UNetDriver::LowLevelSend"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), -0x10)
        .Find("test al, al; jnz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; cmp qword ptr [r*+0x*], 0x0; jz 0x*; movups xmm0, [0x*]")
        .Find("mov rcx, [r*+0x*]; mova* xmm1, xmm*; call 0x*")
        .Call()
        .Get();

    PreSendUpdate(this, DeltaSeconds);
}

uint64 UReplicationSystem::CreateGroup(FName GroupName)
{
    static auto CreateGroup = Anchor::Function<uint64* (*)(UReplicationSystem*, uint64*, FName)>(TEXT("UReplicationSystem::CreateGroup"))
        .String(TEXT("Spectating_On_%s"))
        .Find("mov r8d, [rax]")
        .Find("call 0x*")
        .Target()
        .Get();

    uint64 GroupHandle = 0;

    CreateGroup(this, &GroupHandle, GroupName);

    return GroupHandle;
}

void UReplicationSystem::AddToGroup(uint64 GroupHandle, uint64 NetRefHandle)
{
    static auto AddToGroup = Anchor::Function<void (*)(UReplicationSystem*, uint64, uint64)>(TEXT("UReplicationSystem::AddToGroup"))
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortIrisHelper:OnPlayerControllerViewTargetChanged")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff").Get())
        .String(TEXT("Spectating_On_%s"))
        .Find("xor r9d, r9d")
        .Find("call 0x*", 2)
        .Target()
        .Get();

    AddToGroup(this, GroupHandle, NetRefHandle);
}

void UReplicationSystem::RemoveFromGroup(uint64 GroupHandle, uint64 NetRefHandle)
{
    static auto RemoveFromGroup = Anchor::Function<void (*)(UReplicationSystem*, uint64, uint64)>(TEXT("UReplicationSystem::RemoveFromGroup"))
        .String(TEXT("Spectating_On_%s"))
        .Last("cmp [r*+0x*], r*; jz 0x*; cmp [r*+0x*], r*; jz 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    RemoveFromGroup(this, GroupHandle, NetRefHandle);
}

bool UReplicationSystem::AddInclusionFilterGroup(uint64 GroupHandle)
{
    static auto AddInclusionFilterGroup = Anchor::Function<bool (*)(UReplicationSystem*, uint64)>(TEXT("UReplicationSystem::AddInclusionFilterGroup"))
        .String(TEXT("Spectating_On_%s"))
        .Find("mov r8d, [rax]")
        .Find("call 0x*", 2)
        .Target()
        .Get();

    return AddInclusionFilterGroup(this, GroupHandle);
}

bool UReplicationSystem::SetGroupFilterStatus(uint64 GroupHandle, uint32 ConnectionId, UE::Net::ENetFilterStatus ReplicationStatus)
{
    static auto SetGroupFilterStatus = Anchor::Function<bool (*)(UReplicationSystem*, uint64, uint32, UE::Net::ENetFilterStatus)>(TEXT("UReplicationSystem::SetGroupFilterStatus"))
        .String(TEXT("Spectating_On_%s"))
        .Find("mov r8d, [rax]")
        .Find("call 0x*", 3)
        .Target()
        .Get();

    return SetGroupFilterStatus(this, GroupHandle, ConnectionId, ReplicationStatus);
}

uint64 UObjectReplicationBridge::GetReplicatedRefHandle(const UObject* Instance)
{
    static auto GetReplicatedRefHandle = Anchor::Function<uint64* (*)(UObjectReplicationBridge*, uint64*, const UObject*, uint32)>(TEXT("UObjectReplicationBridge::GetReplicatedRefHandle"))
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortIrisHelper:OnPlayerControllerViewTargetChanged")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff").Get())
        .String(TEXT("Spectating_On_%s"))
        .Find("xor r9d, r9d")
        .Find("call 0x*")
        .Target()
        .Get();

    uint64 NetRefHandle = 0;

    GetReplicatedRefHandle(this, &NetRefHandle, Instance, 0);

    return NetRefHandle;
}

void UNetDriver::FlushActorDormancy(AActor* Actor, bool bWasDormInitial)
{
    static auto CVarSetNetDormancyEnabled = IConsoleManager::Get().FindTConsoleVariableDataInt(TEXT("net.DormancyEnable"));

    if (CVarSetNetDormancyEnabled && CVarSetNetDormancyEnabled->GetValueOnAnyThread() == 0)
        return;

    if (auto ReplicationDriver = GetReplicationDriver())
    {
        ReplicationDriver->FlushNetDormancy(Actor, bWasDormInitial);
    }
    else
    {
        for (int32 i = 0; i < GetClientConnections().Num(); ++i)
        {
            UNetConnection* NetConnection = GetClientConnections()[i];
            if (NetConnection != NULL)
            {
                NetConnection->FlushDormancy(Actor);
            }
        }
    }
}

bool UNetDriver::IsServer() const
{
    static auto IsServer = Anchor::VirtualFunction<bool (*)(const UNetDriver*)>(TEXT("UNetDriver::IsServer"))
        .String(TEXT("UNetDriver::GetSocketSubsystem"))
        .Start()
        .SlotIn(TEXT("/Script/Engine.Default__NetDriver"))
        .SlotShift(TEXT("/Script/Engine.Default__NetDriver"), -0x10)
        .Is("cmp qword ptr [rcx+0x*], 0x0; setz al; ret")
        .Or()
        .String(TEXT("STAT_NetTickFlush"))
        .Start()
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UDemoNetDriver::TickFlush: ReplayStreamer ERROR: %s"))
        .Last("call 0x*")
        .Target()
        .Find("call [rax+0x*]")
        .Or()
        .String("STAT_NetTickFlush")
        .Start()
        .Find("call [rax+0x*]")
        .Get();

    return IsServer(this);
}

ENetMode UNetDriver::GetNetMode() const
{
    return (IsServer() ? (GIsClient ? NM_ListenServer : NM_DedicatedServer) : NM_Client);
}

bool UNetDriver::IsLevelInitializedForActor(const AActor* InActor, const UNetConnection* InConnection) const
{
    static auto IsLevelInitializedForActor = Anchor::VirtualFunction<bool (*)(const UNetDriver*, const AActor*, const UNetConnection*)>(TEXT("UNetDriver::IsLevelInitializedForActor"))
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Last("call [*]; test al, al")
        .Or()
        .String(TEXT("Can't send function '%s' on actor '%s' because client hasn't loaded the level '%s' containing it"))
        .Start()
        .Find("call [*]; test al, al")
        .Get();

    return IsLevelInitializedForActor(this, InActor, InConnection);
}

bool UNetDriver::IsAdaptiveNetUpdateFrequencyEnabled()
{
    static auto CVarUseAdaptiveNetUpdateFrequency = IConsoleManager::Get().FindTConsoleVariableDataInt(TEXT("net.UseAdaptiveNetUpdateFrequency"));

    const bool bUseAdapativeNetFrequency = CVarUseAdaptiveNetUpdateFrequency->GetValueOnAnyThread() > 0;

    return bUseAdapativeNetFrequency;
}

FNetViewer::FNetViewer(UNetConnection* InConnection, float DeltaSeconds)
    : Connection(InConnection)
    , InViewer(InConnection->GetPlayerController() ? (AActor*)InConnection->GetPlayerController() : InConnection->GetOwningActor())
    , ViewTarget(InConnection->GetViewTarget())
{
    static auto ViewLocationProperty = StaticStruct()->FindPropertyByName(FName(TEXT("ViewLocation")));
    static auto ViewDirProperty = StaticStruct()->FindPropertyByName(FName(TEXT("ViewDir")));

    APlayerController* ViewingController = InConnection->GetPlayerController();

    FVector ViewLocation = ViewTarget->GetActorLocation();
    FVector ViewDir(ForceInit);

    if (ViewingController)
    {
        FRotator ViewRotation = ViewingController->GetControlRotation();
        ViewingController->GetPlayerViewPoint(ViewLocation, ViewRotation);
        ViewDir = ViewRotation.Vector();
    }

    ViewLocationProperty->SetPropertyValue_InContainer<FVector>(this, ViewLocation);
    ViewDirProperty->SetPropertyValue_InContainer<FVector>(this, ViewDir);
}

FActorPriority::FActorPriority(UNetConnection* InConnection, UActorChannel* InChannel, FNetworkObjectInfo* InActorInfo, const TArray<FNetViewer>& Viewers, bool bLowBandwidth)
    : ActorInfo(InActorInfo)
    , Channel(InChannel)
    , DestructionInfo(nullptr)
{
    float Time = Channel ? (InConnection->GetDriver()->GetTime() - Channel->GetLastUpdateTime()) : InConnection->GetDriver()->GetSpawnPrioritySeconds();

    Priority = 0;

    for (int32 i = 0; i < Viewers.Num(); i++)
    {
        Priority = FMath::Max<int32>(Priority, FMath::RoundToInt(65536.0f * ActorInfo->Actor->GetNetPriority(Viewers[i].GetViewLocation(), Viewers[i].GetViewDir(), Viewers[i].InViewer, Viewers[i].ViewTarget, InChannel, Time, bLowBandwidth)));
    }
}

FActorPriority::FActorPriority(UNetConnection* InConnection, FActorDestructionInfo* Info, const TArray<FNetViewer>& Viewers)
    : ActorInfo(nullptr)
    , Channel(nullptr)
    , DestructionInfo(Info)
{
    Priority = 0;

    for (int32 i = 0; i < Viewers.Num(); i++)
    {
        float Time = InConnection->GetDriver()->GetSpawnPrioritySeconds();

        FVector Dir = DestructionInfo->GetDestroyedPosition() - Viewers[i].GetViewLocation();
        float DistSq = Dir.SizeSquared();

        if ((Viewers[i].GetViewDir() | Dir) < 0.f)
        {
            if (DistSq > 2000.f * 2000.f)
                Time *= 0.2f;
            else if (DistSq > 500.f * 500.f)
                Time *= 0.4f;
        }
        else if (DistSq > 3162.f * 3162.f)
            Time *= 0.4f;

        Priority = FMath::Max<int32>(Priority, 65536.0f * Time);
    }
}

static FORCEINLINE bool IsActorRelevantToConnection(const AActor* Actor, const TArray<FNetViewer>& ConnectionViewers)
{
    for (int32 viewerIdx = 0; viewerIdx < ConnectionViewers.Num(); viewerIdx++)
    {
        if (Actor->IsNetRelevantFor(ConnectionViewers[viewerIdx].InViewer, ConnectionViewers[viewerIdx].ViewTarget, ConnectionViewers[viewerIdx].GetViewLocation()))
        {
            return true;
        }
    }

    return false;
}

static FORCEINLINE UNetConnection* IsActorOwnedByAndRelevantToConnection(const AActor* Actor, const TArray<FNetViewer>& ConnectionViewers, bool& bOutHasNullViewTarget)
{
    const AActor* ActorOwner = Actor->GetNetOwner();

    bOutHasNullViewTarget = false;

    for (int i = 0; i < ConnectionViewers.Num(); i++)
    {
        UNetConnection* ViewerConnection = ConnectionViewers[i].Connection;

        if (ViewerConnection->GetViewTarget() == nullptr)
        {
            bOutHasNullViewTarget = true;
        }

        if (ActorOwner == ViewerConnection->GetPlayerController() ||
            (ViewerConnection->GetPlayerController() && ActorOwner == ViewerConnection->GetPlayerController()->GetPawn()) ||
            (ViewerConnection->GetViewTarget() && ViewerConnection->GetViewTarget()->IsRelevancyOwnerFor(Actor, ActorOwner, ViewerConnection->GetOwningActor())))
        {
            return ViewerConnection;
        }
    }

    return nullptr;
}

static FORCEINLINE bool IsActorDormant(FNetworkObjectInfo* ActorInfo, const TWeakObjectPtr<UNetConnection>& Connection)
{
    return ActorInfo->GetDormantConnections().Contains(Connection);
}

static FORCEINLINE bool ShouldActorGoDormant(AActor* Actor, const TArray<FNetViewer>& ConnectionViewers, UActorChannel* Channel, const float Time, const bool bLowNetBandwidth)
{
    if (Actor->GetNetDormancy() <= DORM_Awake || !Channel || Channel->GetPendingDormancy() || Channel->GetDormant())
    {
        return false;
    }

    if (Actor->GetNetDormancy() == DORM_DormantPartial)
    {
        for (int32 viewerIdx = 0; viewerIdx < ConnectionViewers.Num(); viewerIdx++)
        {
            if (!Actor->GetNetDormancy(ConnectionViewers[viewerIdx].GetViewLocation(), ConnectionViewers[viewerIdx].GetViewDir(), ConnectionViewers[viewerIdx].InViewer, ConnectionViewers[viewerIdx].ViewTarget, Channel, Time, bLowNetBandwidth))
            {
                return false;
            }
        }
    }

    return true;
}

int32 UNetDriver::ServerReplicateActors_PrepConnections(const float DeltaSeconds)
{
    int32 NumClientsToTick = GetClientConnections().Num();

    static bool bForceClientTickingThrottle = FParse::Param(FCommandLine::Get(), TEXT("limitclientticks"));

    if (bForceClientTickingThrottle || GetNetMode() == NM_ListenServer)
    {
        static float DeltaTimeOverflow = 0.f;
        static bool LanPlay = FParse::Param(FCommandLine::Get(), TEXT("lanplay"));

        float ClientUpdatesThisFrame = GEngine->GetNetClientTicksPerSecond() * (DeltaSeconds + DeltaTimeOverflow) * (LanPlay ? 2.f : 1.f);
        NumClientsToTick = FMath::Min<int32>(NumClientsToTick, FMath::TruncToInt(ClientUpdatesThisFrame));

        if (NumClientsToTick == 0)
        {
            DeltaTimeOverflow += DeltaSeconds;
            return 0;
        }

        DeltaTimeOverflow = 0.f;
    }

    static auto MaxConnectionsToTickPerServerFrame = IConsoleManager::Get().FindConsoleVariable(TEXT("net.MaxConnectionsToTickPerServerFrame"));

    if (MaxConnectionsToTickPerServerFrame->GetInt() > 0)
    {
        NumClientsToTick = FMath::Min(GetClientConnections().Num(), MaxConnectionsToTickPerServerFrame->GetInt());
    }

    bool bFoundReadyConnection = false;

    for (int32 ConnIdx = 0; ConnIdx < GetClientConnections().Num(); ConnIdx++)
    {
        UNetConnection* Connection = GetClientConnections()[ConnIdx];

        AActor* OwningActor = Connection->GetOwningActor();

        if (OwningActor != nullptr && Connection->GetState() == USOCK_Open && (Connection->GetDriver()->GetTime() - Connection->GetLastReceiveTime() < 1.5f))
        {
            bFoundReadyConnection = true;

            AActor* DesiredViewTarget = OwningActor;

            if (Connection->GetPlayerController())
            {
                if (AActor* ViewTarget = Connection->GetPlayerController()->GetViewTarget())
                {
                    if (ViewTarget->GetWorld())
                    {
                        DesiredViewTarget = ViewTarget;
                    }
                }
            }

            Connection->SetViewTarget(DesiredViewTarget);

            for (int32 ChildIdx = 0; ChildIdx < Connection->GetChildren().Num(); ChildIdx++)
            {
                UNetConnection* Child = Connection->GetChildren()[ChildIdx];
                APlayerController* ChildPlayerController = Child->GetPlayerController();

                if (ChildPlayerController != nullptr)
                {
                    Child->SetViewTarget(ChildPlayerController->GetViewTarget());
                }
                else
                {
                    Child->SetViewTarget(nullptr);
                }
            }
        }
        else
        {
            Connection->SetViewTarget(nullptr);

            for (int32 ChildIdx = 0; ChildIdx < Connection->GetChildren().Num(); ChildIdx++)
            {
                Connection->GetChildren()[ChildIdx]->SetViewTarget(nullptr);
            }
        }
    }

    return bFoundReadyConnection ? NumClientsToTick : 0;
}

void UNetDriver::ServerReplicateActors_BuildConsiderList(TArray<FNetworkObjectInfo*>& OutConsiderList, const float ServerTickTime)
{
    int32 NumInitiallyDormant = 0;

    const bool bUseAdapativeNetFrequency = IsAdaptiveNetUpdateFrequencyEnabled();

    TArray<AActor*> ActorsToRemove;

    for (const TSharedPtr<FNetworkObjectInfo>& ObjectInfo : GetNetworkObjectList().GetActiveObjects())
    {
        FNetworkObjectInfo* ActorInfo = ObjectInfo.Get();

        if (!ActorInfo->GetPendingNetUpdate() && GetWorld()->GetTimeSeconds() <= ActorInfo->GetNextUpdateTime())
        {
            continue;
        }

        AActor* Actor = ActorInfo->Actor;

        if (Actor->IsPendingKillPending())
        {
            ActorsToRemove.Add(Actor);
            continue;
        }

        if (Actor->GetRemoteRole() == ROLE_None)
        {
            ActorsToRemove.Add(Actor);
            continue;
        }

        if (Actor->GetNetDriverName() != GetNetDriverName())
        {
            continue;
        }

        if (!Actor->IsActorInitialized())
        {
            continue;
        }

        ULevel* Level = Actor->GetLevel();

        if (Level->HasVisibilityChangeRequestPending() || Level->IsAssociatingLevel())
        {
            continue;
        }

        if (Actor->GetNetDormancy() == DORM_Initial && Actor->IsNetStartupActor())
        {
            NumInitiallyDormant++;
            ActorsToRemove.Add(Actor);
            continue;
        }

        if (ActorInfo->GetLastNetReplicateTime() == 0)
        {
            ActorInfo->GetLastNetReplicateTime() = GetWorld()->GetTimeSeconds();
            ActorInfo->GetOptimalNetUpdateDelta() = 1.0f / Actor->GetNetUpdateFrequency();
        }

        const float LastReplicateDelta = GetWorld()->GetTimeSeconds() - ActorInfo->GetLastNetReplicateTime();

        if (LastReplicateDelta > 2.0f)
        {
            if (Actor->GetMinNetUpdateFrequency() == 0.0f)
            {
                Actor->SetMinNetUpdateFrequency(2.0f);
            }

            const float MinOptimalDelta = 1.0f / Actor->GetNetUpdateFrequency();
            const float MaxOptimalDelta = FMath::Max(1.0f / Actor->GetMinNetUpdateFrequency(), MinOptimalDelta);

            const float Alpha = FMath::Clamp((LastReplicateDelta - 2.0f) / 5.0f, 0.0f, 1.0f);
            ActorInfo->GetOptimalNetUpdateDelta() = FMath::Lerp(MinOptimalDelta, MaxOptimalDelta, Alpha);
        }

        if (!ActorInfo->GetPendingNetUpdate())
        {
            const float NextUpdateDelta = bUseAdapativeNetFrequency ? ActorInfo->GetOptimalNetUpdateDelta() : 1.0f / Actor->GetNetUpdateFrequency();

            ActorInfo->GetNextUpdateTime() = GetWorld()->GetTimeSeconds() + FMath::SRand() * ServerTickTime + NextUpdateDelta;

            ActorInfo->GetLastNetUpdateTime() = GetTime();
        }

        ActorInfo->SetPendingNetUpdate(false);

        OutConsiderList.Add(ActorInfo);

        Actor->CallPreReplication(this);
    }

    for (AActor* Actor : ActorsToRemove)
    {
        GetNetworkObjectList().Remove(Actor);
    }
}

int32 UNetDriver::ServerReplicateActors_PrioritizeActors(UNetConnection* Connection, const TArray<FNetViewer>& ConnectionViewers, const TArray<FNetworkObjectInfo*> ConsiderList, const bool bCPUSaturated, FActorPriority*& OutPriorityList, FActorPriority**& OutPriorityActors)
{
    static auto CVarSetNetDormancyEnabled = IConsoleManager::Get().FindTConsoleVariableDataInt(TEXT("net.DormancyEnable"));

    SetNetTag(GetNetTag() + 1);
    Connection->SetTickCount(Connection->GetTickCount() + 1);

    for (int32 j = 0; j < Connection->GetSentTemporaries().Num(); j++)
    {
        Connection->GetSentTemporaries()[j]->SetNetTag(GetNetTag());
    }

    int32 FinalSortedCount = 0;
    int32 DeletedCount = 0;

    TWeakObjectPtr<UNetConnection> WeakConnection(Connection);

    const int32 MaxSortedActors = ConsiderList.Num() + GetDestroyedStartupOrDormantActors().Num();

    if (MaxSortedActors > 0)
    {
        OutPriorityList = new FActorPriority[MaxSortedActors];
        OutPriorityActors = new FActorPriority*[MaxSortedActors];

        AGameNetworkManager* const NetworkManager = GetWorld()->GetNetworkManager();
        const bool bLowNetBandwidth = NetworkManager ? NetworkManager->IsInLowBandwidthMode() : false;

        for (FNetworkObjectInfo* ActorInfo : ConsiderList)
        {
            AActor* Actor = ActorInfo->Actor;

            UActorChannel* Channel = Connection->GetActorChannels().FindRef(ActorInfo->GetWeakActor());

            if (!Channel)
            {
                if (!IsLevelInitializedForActor(Actor, Connection))
                {
                    continue;
                }

                if (!IsActorRelevantToConnection(Actor, ConnectionViewers))
                {
                    continue;
                }
            }

            UNetConnection* PriorityConnection = Connection;

            if (Actor->GetOnlyRelevantToOwner())
            {
                bool bHasNullViewTarget = false;

                PriorityConnection = IsActorOwnedByAndRelevantToConnection(Actor, ConnectionViewers, bHasNullViewTarget);

                if (PriorityConnection == nullptr)
                {
                    if (!bHasNullViewTarget && Channel != nullptr && GetTime() - Channel->GetRelevantTime() >= GetRelevantTimeout())
                    {
                        Channel->Close();
                    }

                    continue;
                }
            }
            else if (!CVarSetNetDormancyEnabled || CVarSetNetDormancyEnabled->GetValueOnGameThread() != 0)
            {
                if (IsActorDormant(ActorInfo, WeakConnection))
                {
                    continue;
                }

                if (ShouldActorGoDormant(Actor, ConnectionViewers, Channel, GetTime(), bLowNetBandwidth))
                {
                    Channel->StartBecomingDormant();
                }
            }

            if (Actor->GetNetTag() != GetNetTag())
            {
                Actor->SetNetTag(GetNetTag());

                OutPriorityList[FinalSortedCount] = FActorPriority(PriorityConnection, Channel, ActorInfo, ConnectionViewers, bLowNetBandwidth);
                OutPriorityActors[FinalSortedCount] = OutPriorityList + FinalSortedCount;

                FinalSortedCount++;
            }
        }

        for (const FNetworkGUID& NetGUID : Connection->GetDestroyedStartupOrDormantActors())
        {
            FActorDestructionInfo& DInfo = GetDestroyedStartupOrDormantActors().FindChecked(NetGUID);
            OutPriorityList[FinalSortedCount] = FActorPriority(Connection, &DInfo, ConnectionViewers);
            OutPriorityActors[FinalSortedCount] = OutPriorityList + FinalSortedCount;
            FinalSortedCount++;
            DeletedCount++;
        }

        Sort(OutPriorityActors, FinalSortedCount, FCompareFActorPriority());
    }

    return FinalSortedCount;
}

int32 UNetDriver::ServerReplicateActors_ProcessPrioritizedActors(UNetConnection* Connection, const TArray<FNetViewer>& ConnectionViewers, FActorPriority** PriorityActors, const int32 FinalSortedCount, int32& OutUpdated)
{
    int32 ActorUpdatesThisConnection = 0;
    int32 ActorUpdatesThisConnectionSent = 0;
    int32 FinalRelevantCount = 0;

    if (!Connection->IsNetReady(0))
    {
        return 0;
    }

    for (int32 j = 0; j < FinalSortedCount; j++)
    {
        FNetworkObjectInfo* ActorInfo = PriorityActors[j]->ActorInfo;

        if (ActorInfo == nullptr && PriorityActors[j]->DestructionInfo)
        {
            const FName StreamingLevelName = PriorityActors[j]->DestructionInfo->GetStreamingLevelName();

            if (StreamingLevelName != NAME_None)
            {
                auto& ClientVisibleLevelNames = Connection->GetClientVisibleLevelNames();

                if (!(FName::IsOutlineNumber() ? ((TSet<FNameEntryId>&)ClientVisibleLevelNames).Contains(StreamingLevelName.GetComparisonIndex()) : ClientVisibleLevelNames.Contains(StreamingLevelName)))
                {
                    continue;
                }
            }

            UActorChannel* Channel = (UActorChannel*)Connection->CreateChannel(CHTYPE_Actor, 1);

            if (Channel)
            {
                FinalRelevantCount++;

                Channel->SetChannelActorForDestroy(PriorityActors[j]->DestructionInfo);
                Connection->GetDestroyedStartupOrDormantActors().Remove(PriorityActors[j]->DestructionInfo->GetNetGUID());
            }

            continue;
        }

        UActorChannel* Channel = PriorityActors[j]->Channel;

        if (!Channel || Channel->GetActor())
        {
            AActor* Actor = ActorInfo->Actor;
            bool bIsRelevant = false;

            const bool bLevelInitializedForActor = IsLevelInitializedForActor(Actor, Connection);

            if (bLevelInitializedForActor)
            {
                if (!Actor->GetTearOff() && (!Channel || GetTime() - Channel->GetRelevantTime() > 1.f))
                {
                    if (IsActorRelevantToConnection(Actor, ConnectionViewers))
                    {
                        bIsRelevant = true;
                    }
                }
            }

            const bool bIsRecentlyRelevant = bIsRelevant || (Channel && GetTime() - Channel->GetRelevantTime() < GetRelevantTimeout()) || ActorInfo->GetForceRelevantNextUpdate();

            ActorInfo->SetForceRelevantNextUpdate(false);

            if (bIsRecentlyRelevant)
            {
                FinalRelevantCount++;

                if (Channel == nullptr && GetGuidCache()->SupportsObject(Actor->GetClass()) && GetGuidCache()->SupportsObject(Actor->IsNetStartupActor() ? Actor : Actor->GetArchetype()))
                {
                    if (bLevelInitializedForActor)
                    {
                        Channel = (UActorChannel*)Connection->CreateChannel(CHTYPE_Actor, 1);

                        if (Channel)
                        {
                            Channel->SetChannelActor(Actor);
                        }
                    }
                    else if (Actor->GetNetUpdateFrequency() < 1.0f)
                    {
                        ActorInfo->GetNextUpdateTime() = Actor->GetWorld()->GetTimeSeconds() + 0.2f * FMath::FRand();
                    }
                }

                if (Channel)
                {
                    if (bIsRelevant)
                    {
                        Channel->SetRelevantTime(GetTime() + 0.5f * FMath::SRand());
                    }

                    if (Channel->IsNetReady(0))
                    {
                        if (Channel->ReplicateActor())
                        {
                            ActorUpdatesThisConnectionSent++;

                            const float MinOptimalDelta = 1.0f / Actor->GetNetUpdateFrequency();
                            const float MaxOptimalDelta = FMath::Max(1.0f / Actor->GetMinNetUpdateFrequency(), MinOptimalDelta);
                            const float DeltaBetweenReplications = (GetWorld()->GetTimeSeconds() - ActorInfo->GetLastNetReplicateTime());

                            ActorInfo->GetOptimalNetUpdateDelta() = FMath::Clamp(DeltaBetweenReplications * 0.7f, MinOptimalDelta, MaxOptimalDelta);
                            ActorInfo->GetLastNetReplicateTime() = GetWorld()->GetTimeSeconds();
                        }

                        ActorUpdatesThisConnection++;
                        OutUpdated++;
                    }
                    else
                    {
                        Actor->ForceNetUpdate();
                    }

                    if (!Connection->IsNetReady(0))
                    {
                        return j;
                    }
                }
            }

            if ((!bIsRecentlyRelevant || Actor->GetTearOff()) && Channel != nullptr)
            {
                if (!bLevelInitializedForActor || !Actor->IsNetStartupActor())
                {
                    Channel->Close();
                }
            }
        }
    }

    return FinalSortedCount;
}

int32 UNetDriver::ServerReplicateActors(float DeltaSeconds)
{
    if (GetClientConnections().Num() == 0)
    {
        return 0;
    }

    if (auto ReplicationDriver = GetReplicationDriver())
    {
        return ReplicationDriver->ServerReplicateActors(DeltaSeconds);
    }

    int32 Updated = 0;

    SetReplicationFrame(GetReplicationFrame() + 1);

    const int32 NumClientsToTick = ServerReplicateActors_PrepConnections(DeltaSeconds);

    if (NumClientsToTick == 0)
    {
        return 0;
    }

    AWorldSettings* WorldSettings = GetWorld()->GetWorldSettings();

    bool bCPUSaturated = false;
    float ServerTickTime = GEngine->GetMaxTickRate(DeltaSeconds);

    if (ServerTickTime == 0.f)
    {
        ServerTickTime = DeltaSeconds;
    }
    else
    {
        ServerTickTime = 1.f / ServerTickTime;
        bCPUSaturated = DeltaSeconds > 1.2f * ServerTickTime;
    }

    TArray<FNetworkObjectInfo*> ConsiderList;
    ConsiderList.Reserve(GetNetworkObjectList().GetActiveObjects().Num());

    ServerReplicateActors_BuildConsiderList(ConsiderList, ServerTickTime);

    for (int32 i = 0; i < GetClientConnections().Num(); i++)
    {
        UNetConnection* Connection = GetClientConnections()[i];

        if (i >= NumClientsToTick)
        {
            for (int32 ConsiderIdx = 0; ConsiderIdx < ConsiderList.Num(); ConsiderIdx++)
            {
                AActor* Actor = ConsiderList[ConsiderIdx]->Actor;

                if (Actor != nullptr && !ConsiderList[ConsiderIdx]->GetPendingNetUpdate())
                {
                    UActorChannel* Channel = Connection->GetActorChannels().FindRef(ConsiderList[ConsiderIdx]->GetWeakActor());

                    if (Channel != nullptr && Channel->GetLastUpdateTime() < ConsiderList[ConsiderIdx]->GetLastNetUpdateTime())
                    {
                        ConsiderList[ConsiderIdx]->SetPendingNetUpdate(true);
                    }
                }
            }

            Connection->SetTimeSensitive(false);
        }
        else if (Connection->GetViewTarget())
        {
            TArray<FNetViewer>& ConnectionViewers = WorldSettings->GetReplicationViewers();

            ConnectionViewers.Reset();
            new(ConnectionViewers) FNetViewer(Connection, DeltaSeconds);

            for (int32 ViewerIndex = 0; ViewerIndex < Connection->GetChildren().Num(); ViewerIndex++)
            {
                if (Connection->GetChildren()[ViewerIndex]->GetViewTarget() != nullptr)
                {
                    new(ConnectionViewers) FNetViewer(Connection->GetChildren()[ViewerIndex], DeltaSeconds);
                }
            }

            if (Connection->GetPlayerController())
            {
                Connection->GetPlayerController()->SendClientAdjustment();
            }

            for (int32 ChildIdx = 0; ChildIdx < Connection->GetChildren().Num(); ChildIdx++)
            {
                if (Connection->GetChildren()[ChildIdx]->GetPlayerController() != nullptr)
                {
                    Connection->GetChildren()[ChildIdx]->GetPlayerController()->SendClientAdjustment();
                }
            }

            FActorPriority* PriorityList = nullptr;
            FActorPriority** PriorityActors = nullptr;

            const int32 FinalSortedCount = ServerReplicateActors_PrioritizeActors(Connection, ConnectionViewers, ConsiderList, bCPUSaturated, PriorityList, PriorityActors);

            const int32 LastProcessedActor = ServerReplicateActors_ProcessPrioritizedActors(Connection, ConnectionViewers, PriorityActors, FinalSortedCount, Updated);

            for (int32 k = LastProcessedActor; k < FinalSortedCount; k++)
            {
                if (!PriorityActors[k]->ActorInfo)
                {
                    continue;
                }

                AActor* Actor = PriorityActors[k]->ActorInfo->Actor;

                UActorChannel* Channel = PriorityActors[k]->Channel;

                if (Channel != nullptr && GetTime() - Channel->GetRelevantTime() <= 1.f)
                {
                    PriorityActors[k]->ActorInfo->SetPendingNetUpdate(true);
                }
                else if (IsActorRelevantToConnection(Actor, ConnectionViewers))
                {
                    PriorityActors[k]->ActorInfo->SetPendingNetUpdate(true);

                    if (Channel != nullptr)
                    {
                        Channel->SetRelevantTime(GetTime() + 0.5f * FMath::SRand());
                    }
                }
            }

            delete[] PriorityList;
            delete[] PriorityActors;

            ConnectionViewers.Reset();
        }
    }

    if (NumClientsToTick < GetClientConnections().Num())
    {
        int32 NumConnectionsToMove = NumClientsToTick;

        while (NumConnectionsToMove > 0)
        {
            UNetConnection* Connection = GetClientConnections()[0];
            GetClientConnections().RemoveAt(0, 1);
            GetClientConnections().Add(Connection);
            NumConnectionsToMove--;
        }
    }

    return Updated;
}
