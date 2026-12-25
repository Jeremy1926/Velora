#include "pch.h"
#include "GameFramework/Actor.h"
#include "Engine/Engine.h"
#include "Engine/NetDriver.h"
#include "Engine/World.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* AActor::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.Actor"));

    return Class;
}

bool AActor::GetOnlyRelevantToOwner() const
{
    static auto bOnlyRelevantToOwner = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bOnlyRelevantToOwner")));

    return bOnlyRelevantToOwner->GetPropertyValue_InContainer(this);
}

bool AActor::GetTearOff() const
{
    static auto bTearOff = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bTearOff")));

    return bTearOff->GetPropertyValue_InContainer(this);
}

bool AActor::GetIsReplicated() const
{
    static auto bReplicates = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bReplicates")));

    return bReplicates->GetPropertyValue_InContainer(this);
}

bool AActor::GetAlwaysRelevant() const
{
    static auto bAlwaysRelevant = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bAlwaysRelevant")));

    return bAlwaysRelevant->GetPropertyValue_InContainer(this);
}

bool AActor::GetNetUseOwnerRelevancy() const
{
    static auto bNetUseOwnerRelevancy = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bNetUseOwnerRelevancy")));

    return bNetUseOwnerRelevancy->GetPropertyValue_InContainer(this);
}

bool AActor::IsReplicatingMovement() const
{
    static auto bReplicateMovement = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bReplicateMovement")));

    return bReplicateMovement->GetPropertyValue_InContainer(this);
}

void AActor::GetAttachedActors(TArray<AActor*>& OutActors, bool bResetArray, bool bRecursivelyIncludeAttachedActors) const
{
    static auto GetAttachedActors = Anchor::Function<void (*)(const AActor*, TArray<AActor*>&, bool, bool)>(TEXT("AActor::GetAttachedActors"))
        .Native(TEXT("/Script/Engine.Actor:GetAttachedActors"))
        .Get();

    GetAttachedActors(this, OutActors, bResetArray, bRecursivelyIncludeAttachedActors);
}

bool AActor::IsNetStartupActor() const
{
    static auto bNetStartup = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bNetStartup")));
    static auto bNetTemporary = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bNetTemporary")));

    if (!bNetStartup)
        return *((const uint8*)this + bNetTemporary->GetOffset_ForInternal() + bNetTemporary->GetByteOffset()) & (bNetTemporary->GetFieldMask() << 1);

    return bNetStartup->GetPropertyValue_InContainer(this);
}

ENetRole AActor::GetRemoteRole() const
{
    static auto RemoteRole = GetClass()->FindPropertyByName(FName(TEXT("RemoteRole")));

    return (ENetRole)*RemoteRole->ContainerPtrToValuePtr<uint8>(this);
}

ENetRole AActor::GetLocalRole() const
{
    static auto Role = GetClass()->FindPropertyByName(FName(TEXT("Role")));

    return (ENetRole)*Role->ContainerPtrToValuePtr<uint8>(this);
}

bool AActor::HasAuthority() const
{
    static auto Role = GetClass()->FindPropertyByName(FName(TEXT("Role")));

    return (ENetRole)*Role->ContainerPtrToValuePtr<uint8>(this) == ROLE_Authority;
}

bool AActor::CanBeDamaged() const
{
    static auto bCanBeDamaged = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bCanBeDamaged")));

    return bCanBeDamaged->GetPropertyValue_InContainer(this);
}

void AActor::SetCanBeDamaged(bool bInCanBeDamaged)
{
    static auto bCanBeDamaged = (UBoolProperty*)GetClass()->FindPropertyByName(FName(TEXT("bCanBeDamaged")));

    bCanBeDamaged->SetPropertyValue_InContainer(this, bInCanBeDamaged);
}

FVector AActor::GetActorForwardVector() const
{
    return GetActorRotation().Vector();
}

FVector AActor::GetActorUpVector() const
{
    return ActorToWorld().GetRotation().RotateVector(FVector(0.f, 0.f, 1.f));
}

FVector AActor::GetVelocity() const
{
    static auto GetVelocity = Anchor::VirtualFunction<TGameValue<FVector>* (*)(const AActor*, TGameValue<FVector>*)>(TEXT("AActor::GetVelocity"))
        .Exec(TEXT("/Script/Engine.Actor:GetVelocity"))
        .Find("call [*+0x*]")
        .Get();

    TGameValue<FVector> Result;
    GetVelocity(this, &Result);

    return Result.Get();
}

void AActor::SetLifeSpan(float InLifespan)
{
    static auto SetLifeSpan = Anchor::VirtualFunction<void (*)(AActor*, float)>(TEXT("AActor::SetLifeSpan"))
        .Exec(TEXT("/Script/Engine.Actor:SetLifeSpan"))
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:SetLifeSpan"))
        .Find("setnz *; add r*, r*")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:SetLifeSpan"))
        .Find("call [*+0x*]")
        .Get();

    SetLifeSpan(this, InLifespan);
}

bool AActor::TeleportTo(const FVector& DestLocation, const FRotator& DestRotation, bool bIsATest, bool bNoCheck)
{
    static auto TeleportTo = Anchor::VirtualFunction<bool (*)(AActor*, const TGameValue<FVector>&, const TGameValue<FRotator>&, bool, bool)>(TEXT("AActor::TeleportTo"))
        .Exec(TEXT("/Script/Engine.Actor:K2_TeleportTo"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_TeleportTo"))
        .Find("setnz *")
        .Find("call 0x*")
        .Target()
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_TeleportTo"))
        .Find("setnz *")
        .Find("mov [*+0x20], *")
        .Find("call *")
        .Is("call [*+0x*]")
        .Get();

    return TeleportTo(this, DestLocation, DestRotation, bIsATest, bNoCheck);
}

bool AActor::SetActorLocation(const FVector& NewLocation, bool bSweep, FHitResult* OutSweepHitResult, ETeleportType Teleport)
{
    static auto SetActorLocation = Anchor::Function<bool (*)(AActor*, const TGameValue<FVector>&, bool, FHitResult*, ETeleportType)>(TEXT("AActor::SetActorLocation"))
        .Native(TEXT("/Script/Engine.Actor:K2_SetActorLocation"))
        .Get();

    return SetActorLocation(this, NewLocation, bSweep, OutSweepHitResult, Teleport);
}

void AActor::K2_AttachToActor(AActor* ParentActor, FName SocketName, EAttachmentRule LocationRule, EAttachmentRule RotationRule, EAttachmentRule ScaleRule, bool bWeldSimulatedBodies)
{
    static auto AttachToActor = Anchor::Optional<bool (*)(AActor*, AActor*, const FAttachmentTransformRules*, FName)>(TEXT("AActor::AttachToActor"))
        .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Has("mov r10, [*+0x*]; mov rdx, rax; call r10")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Has("mov rdx, rax; call 0x*; mov rbx, [rsp+0x*]; mov rsi, [rsp+0x*]")
        .Get();

    if (AttachToActor)
    {
        const FAttachmentTransformRules AttachmentRules(LocationRule, RotationRule, ScaleRule, bWeldSimulatedBodies);

        AttachToActor(this, ParentActor, &AttachmentRules, SocketName);

        return;
    }

    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
        .Find("setnz *; add r*, r*")
        .Find("call [*+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
        .Find("call [rax+0x*]; test rax, rax; jz 0x*; mov rcx, [*+0x*]; mov r10, [rcx]")
        .Get();

    if (bInlined)
    {
        static auto GetDefaultAttachComponent = Anchor::VirtualFunction<USceneComponent* (*)(const AActor*)>(TEXT("AActor::GetDefaultAttachComponent"))
            .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call [*+0x*]")
            .Or()
            .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call 0x*")
            .Target()
            .Find("call [*+0x*]")
            .Or()
            .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
            .Find("setnz *; add r*, r*")
            .Find("call [*+0x*]")
            .Or()
            .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
            .Find("call [rax+0x*]; test rax, rax; jz 0x*; mov rcx, [*+0x*]; mov r10, [rcx]")
            .Get();

        static auto VirtualAttachToComponent = Anchor::VirtualFunction<bool (*)(USceneComponent*, USceneComponent*, const FAttachmentTransformRules*, FName)>(TEXT("USceneComponent::AttachToComponent"))
            .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
            .Find("call [rax+0x*]; test rax, rax; jz 0x*; mov rcx, [*+0x*]; mov r10, [rcx]")
            .Find("call [r10+0x*]")
            .Optional()
            .Get();

        if (VirtualAttachToComponent)
        {
            const FAttachmentTransformRules AttachmentRules(LocationRule, RotationRule, ScaleRule, bWeldSimulatedBodies);
            auto RootComponent = GetRootComponent();
            auto ParentDefaultAttachComponent = RootComponent && ParentActor ? GetDefaultAttachComponent(ParentActor) : nullptr;

            if (ParentDefaultAttachComponent)
                VirtualAttachToComponent(RootComponent, ParentDefaultAttachComponent, &AttachmentRules, SocketName);

            return;
        }

        static auto AttachToComponent = Anchor::Function<bool (*)(USceneComponent*, USceneComponent*, const FAttachmentTransformRules*, FName)>(TEXT("USceneComponent::AttachToComponent"))
            .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call [*+0x*]")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call 0x*")
            .Target()
            .Find("call [*+0x*]")
            .Find("jmp 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
            .Find("setnz *; add r*, r*")
            .Find("call [*+0x*]")
            .Find("call 0x*")
            .Target()
            .Get();

        const FAttachmentTransformRules AttachmentRules(LocationRule, RotationRule, ScaleRule, bWeldSimulatedBodies);
        auto RootComponent = GetRootComponent();

        if (RootComponent && ParentActor)
        {
            if (auto ParentDefaultAttachComponent = GetDefaultAttachComponent(ParentActor))
                AttachToComponent(RootComponent, ParentDefaultAttachComponent, &AttachmentRules, SocketName);
        }

        return;
    }

    static auto K2_AttachToActor = Anchor::Function<void (*)(AActor*, AActor*, FName, EAttachmentRule, EAttachmentRule, EAttachmentRule, bool)>(TEXT("AActor::K2_AttachToActor"))
        .Native(TEXT("/Script/Engine.Actor:K2_AttachToActor"))
        .Get();

    K2_AttachToActor(this, ParentActor, SocketName, LocationRule, RotationRule, ScaleRule, bWeldSimulatedBodies);
}

void AActor::K2_DetachFromActor(EDetachmentRule LocationRule, EDetachmentRule RotationRule, EDetachmentRule ScaleRule)
{
    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/Engine.Actor:K2_DetachFromActor"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_DetachFromActor"))
        .Find("setnz *; *; add r*, r*")
        .Get();

    if (bInlined)
    {
        static auto DetachFromComponent = Anchor::VirtualFunction<void (*)(USceneComponent*, const FDetachmentTransformRules*)>(TEXT("USceneComponent::DetachFromComponent"))
            .Exec(TEXT("/Script/Engine.Actor:K2_DetachFromActor"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call [*+0x*]")
            .Or()
            .Exec(TEXT("/Script/Engine.Actor:K2_DetachFromActor"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call 0x*")
            .Target()
            .Find("call [*+0x*]")
            .Or()
            .Exec(TEXT("/Script/Engine.Actor:K2_DetachFromActor"))
            .Find("setnz *; *; add r*, r*")
            .Find("call [*+0x*]")
            .Get();

        const FDetachmentTransformRules DetachmentRules(LocationRule, RotationRule, ScaleRule, true);

        if (auto RootComponent = GetRootComponent())
            DetachFromComponent(RootComponent, &DetachmentRules);

        return;
    }

    static auto K2_DetachFromActor = Anchor::Function<void (*)(AActor*, EDetachmentRule, EDetachmentRule, EDetachmentRule)>(TEXT("AActor::K2_DetachFromActor"))
        .Native(TEXT("/Script/Engine.Actor:K2_DetachFromActor"))
        .Get();

    K2_DetachFromActor(this, LocationRule, RotationRule, ScaleRule);
}

void AActor::SetActorEnableCollision(bool bNewActorEnableCollision)
{
    static auto SetActorEnableCollision = Anchor::Function<void (*)(AActor*, bool)>(TEXT("AActor::SetActorEnableCollision"))
        .Native(TEXT("/Script/Engine.Actor:SetActorEnableCollision"))
        .Get();

    SetActorEnableCollision(this, bNewActorEnableCollision);
}

ENetDormancy AActor::GetNetDormancy() const
{
    static auto NetDormancy = GetClass()->FindPropertyByName(FName(TEXT("NetDormancy")));

    return (ENetDormancy)*NetDormancy->ContainerPtrToValuePtr<uint8>(this);
}

float AActor::GetNetUpdateFrequency() const
{
    static auto NetUpdateFrequency = GetClass()->FindPropertyByName(FName(TEXT("NetUpdateFrequency")));

    return *NetUpdateFrequency->ContainerPtrToValuePtr<float>(this);
}

float AActor::GetNetCullDistanceSquared() const
{
    static auto NetCullDistanceSquared = GetClass()->FindPropertyByName(FName(TEXT("NetCullDistanceSquared")));

    return *NetCullDistanceSquared->ContainerPtrToValuePtr<float>(this);
}

float AActor::GetMinNetUpdateFrequency() const
{
    static auto MinNetUpdateFrequency = GetClass()->FindPropertyByName(FName(TEXT("MinNetUpdateFrequency")));

    return *MinNetUpdateFrequency->ContainerPtrToValuePtr<float>(this);
}

void AActor::SetMinNetUpdateFrequency(float InMinNetUpdateFrequency)
{
    static auto MinNetUpdateFrequency = GetClass()->FindPropertyByName(FName(TEXT("MinNetUpdateFrequency")));

    *MinNetUpdateFrequency->ContainerPtrToValuePtr<float>(this) = InMinNetUpdateFrequency;
}

int32 AActor::GetNetTag() const
{
    static auto NetTag = GetClass()->FindPropertyByName(FName(TEXT("NetTag")));

    return *NetTag->ContainerPtrToValuePtr<int32>(this);
}

void AActor::SetNetTag(int32 InNetTag)
{
    static auto NetTag = GetClass()->FindPropertyByName(FName(TEXT("NetTag")));

    *NetTag->ContainerPtrToValuePtr<int32>(this) = InNetTag;
}

FName AActor::GetNetDriverName() const
{
    static auto NetDriverName = GetClass()->FindPropertyByName(FName(TEXT("NetDriverName")));

    return NetDriverName->GetPropertyValue_InContainer<FName>(this);
}

UNetDriver* AActor::GetNetDriver() const
{
    auto World = GetWorld();

    if (GetNetDriverName() == NAME_GameNetDriver)
        return World ? World->GetNetDriver() : nullptr;

    return GEngine->FindNamedNetDriver(World, GetNetDriverName());
}

ENetMode AActor::InternalGetNetMode() const
{
    if (auto NetDriver = GetNetDriver())
        return NetDriver->GetNetMode();

    auto World = GetWorld();

    if (World && World->GetDemoNetDriver())
        return World->GetDemoNetDriver()->GetNetMode();

    return NM_Standalone;
}

bool AActor::IsNetMode(ENetMode Mode) const
{
    if (Mode == NM_DedicatedServer)
        return false;

    return InternalGetNetMode() == Mode;
}

USceneComponent* AActor::GetRootComponent() const
{
    static auto RootComponent = GetClass()->FindPropertyByName(FName(TEXT("RootComponent")));

    return *RootComponent->ContainerPtrToValuePtr<USceneComponent*>(this);
}

APawn* AActor::GetInstigator() const
{
    static auto Instigator = GetClass()->FindPropertyByName(FName(TEXT("Instigator")));

    return *Instigator->ContainerPtrToValuePtr<APawn*>(this);
}

bool AActor::IsPendingKillPending() const
{
    static auto bActorIsBeingDestroyed = (UBoolProperty*)StaticClass()->FindPropertyByName(FName(TEXT("bActorIsBeingDestroyed")));

    if (bActorIsBeingDestroyed)
        return bActorIsBeingDestroyed->GetPropertyValue_InContainer(this) || IsPendingKill();

    static auto SignedOffset = Anchor::Offset(TEXT("AActor::bActorIsBeingDestroyed"))
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Start()
        .Find("call 0x*")
        .Target()
        .Optional()
        .Find("xor al, al; cmp [*+0x*], al; jl *")
        .Find("cmp [*+0x*], al")
        .Or()
        .Pattern("32 C0 38 41 ? 7C ? F7 41 08 00 00 00 60 75 ? C3")
        .Find("cmp [*+0x*], al")
        .Disp();

    if (SignedOffset > 0)
        return *((const int8*)this + SignedOffset) < 0 || IsPendingKill();

    static auto Offset = Anchor::Offset(TEXT("AActor::bActorIsBeingDestroyed"))
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Find("test byte ptr [*], 0x*")
        .Or()
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Find("cmp byte ptr [*], 0x80")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_DestroyActor"))
        .Find("jmp [*+0x*]")
        .Entry(TEXT("/Script/Engine.Default__Actor"))
        .Find("jmp 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*; mov rbx, rcx; jnz *")
        .Or()
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Start()
        .Find("or byte ptr [*+0x*], 0x*")
        .Or()
        .Pattern("B0 01 84 41 ? 75 ? F7 41 08 00 00 00 60 75 ? 32 C0 C3")
        .Find("test [rcx+0x*], al")
        .Or()
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Start()
        .Find("call 0x*")
        .Target()
        .Find("test byte ptr [*+0x*], 0x*")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_DestroyActor"))
        .Find("jmp [*+0x*]")
        .Entry(TEXT("/Script/Engine.Default__Actor"))
        .Find("jmp 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*; mov rbx, rcx; jnz *")
        .Or()
        .Pattern("B0 01 84 41 ? 75 ? F7 41 08 00 00 00 60 75 ? 32 C0 C3")
        .Find("test [rcx+0x*], al")
        .Or()
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Start()
        .Find("call 0x*")
        .Target()
        .Is("mov dl, 0x1; test [rcx+0x*], dl")
        .Find("test [rcx+0x*], dl")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_DestroyActor"))
        .Find("jmp [*+0x*]")
        .Entry(TEXT("/Script/Engine.Default__Actor"))
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Disp();

    static auto Mask = Anchor::Offset(TEXT("AActor::bActorIsBeingDestroyed"))
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Find("test byte ptr [*], 0x*")
        .Or()
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Find("cmp byte ptr [*], 0x80")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_DestroyActor"))
        .Find("jmp [*+0x*]")
        .Entry(TEXT("/Script/Engine.Default__Actor"))
        .Find("jmp 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*; mov rbx, rcx; jnz *")
        .Or()
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Start()
        .Find("or byte ptr [*+0x*], 0x*")
        .Or()
        .Pattern("B0 01 84 41 ? 75 ? F7 41 08 00 00 00 60 75 ? 32 C0 C3")
        .Or()
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Start()
        .Find("call 0x*")
        .Target()
        .Find("test byte ptr [*+0x*], 0x*")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_DestroyActor"))
        .Find("jmp [*+0x*]")
        .Entry(TEXT("/Script/Engine.Default__Actor"))
        .Find("jmp 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*; mov rbx, rcx; jnz *")
        .Or()
        .Pattern("B0 01 84 41 ? 75 ? F7 41 08 00 00 00 60 75 ? 32 C0 C3")
        .Or()
        .String(TEXT("Destroying %s, which doesn't have a valid world pointer"))
        .Start()
        .Find("call 0x*")
        .Target()
        .Is("mov dl, 0x1; test [rcx+0x*], dl")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_DestroyActor"))
        .Find("jmp [*+0x*]")
        .Entry(TEXT("/Script/Engine.Default__Actor"))
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Value();

    return (*((uint8_t*)this + Offset) & Mask) || IsPendingKill();
}

bool AActor::IsActorInitialized() const
{
    static auto Offset = Anchor::Offset(TEXT("AActor::bActorInitialized"))
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("test *, eax; jnz *; test byte ptr [*], 0x*")
        .Find("test byte ptr [*], 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("bt *, 0x1e; jb *; test byte ptr [*], 0x*")
        .Find("test byte ptr [*], 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents. Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function."))
        .Start()
        .Find("test rcx, rcx; jz *; test byte ptr [rcx+0x*], 0x*; jnz *; mov rax, [rcx]; call [rax+0x*]")
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents. Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function."))
        .Start()
        .Find("test rcx, rcx; jz *; test [rcx+0x*], r13b; jnz *; mov rax, [rcx]; call [rax+0x*]")
        .Find("test [rcx+0x*], r13b")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents. Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function."))
        .Start()
        .Find("test rcx, rcx; jz *; test [rcx+0x*], sil; jnz *; mov rax, [rcx]; call [rax+0x*]")
        .Find("test [rcx+0x*], sil")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Last("test byte ptr [*], 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("test [*+0x8], *; jnz *; test byte ptr [*], 0x*")
        .Find("test byte ptr [*], 0x*")
        .Disp();

    static auto Mask = Anchor::Offset(TEXT("AActor::bActorInitialized"))
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("test *, eax; jnz *; test byte ptr [*], 0x*")
        .Find("test byte ptr [*], 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("bt *, 0x1e; jb *; test byte ptr [*], 0x*")
        .Find("test byte ptr [*], 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents. Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function."))
        .Start()
        .Find("test rcx, rcx; jz *; test byte ptr [rcx+0x*], 0x*; jnz *; mov rax, [rcx]; call [rax+0x*]")
        .Find("test byte ptr [rcx+0x*], 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents. Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function."))
        .Start()
        .Has("test rcx, rcx; jz *; test [rcx+0x*], r13b; jnz *; mov rax, [rcx]; call [rax+0x*]")
        .Find("mov r13d, 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents. Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function."))
        .Start()
        .Has("test rcx, rcx; jz *; test [rcx+0x*], sil; jnz *; mov rax, [rcx]; call [rax+0x*]")
        .Find("mov sil, 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Last("test byte ptr [*], 0x*")
        .Or()
        .String(TEXT("%s failed to route PostInitializeComponents.  Please call Super::PostInitializeComponents() in your <className>::PostInitializeComponents() function. "))
        .Start()
        .Find("test [*+0x8], *; jnz *; test byte ptr [*], 0x*")
        .Find("test byte ptr [*], 0x*")
        .Value();

    return *((uint8_t*)this + Offset) & Mask;
}

AActor* AActor::GetOwner() const
{
    static auto Owner = GetClass()->FindPropertyByName(FName(TEXT("Owner")));

    return *Owner->ContainerPtrToValuePtr<AActor*>(this);
}

FActorDestroyedSignature& AActor::GetOnDestroyed()
{
    static auto OnDestroyed = GetClass()->FindPropertyByName(FName(TEXT("OnDestroyed")));

    return *OnDestroyed->ContainerPtrToValuePtr<FActorDestroyedSignature>(this);
}

UActorComponent* AActor::AddComponentByClass(TSubclassOf<UActorComponent> Class, bool bManualAttachment, const FTransform& RelativeTransform, bool bDeferredFinish)
{
    static auto AddComponentByClass = Anchor::Function<UActorComponent* (*)(AActor*, const TSubclassOf<UActorComponent>*, bool, const TGameValue<FTransform>&, bool)>(TEXT("AActor::AddComponentByClass"))
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r9, rdi; mov [rsp+0x20], sil; mov r8b, r12b; lea rdx, [rbp-0x*]; mov rcx, r14; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r9, rsi; mov [rsp+0x20], dil; mov r8b, r14b; lea rdx, [rbp-0x*]; mov rcx, r15; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r8b, r*b; mov r9, r*; mov [rsp+0x20], *; lea rdx, [rbp-0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r8b, r*b; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r8b, r*b; mov rcx, r*; mov [rsp+0x20], *; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r8b, r*b; mov rcx, r*; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r8b, r*b; mov [rsp+0x20], *; mov rcx, r*; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r8b, r*b; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r9, r*; mov r8b, r*b; mov [rsp+0x20], *; lea rdx, [rbp-0x*]; mov rcx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov [rsp+0x20], ?il; *; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov [rsp+0x20], ?il; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov [rsp+0x20], ?il; *; *; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("lea rdx, [rsp+0x*]; mov [rdx], rcx; test *, *; setnz *; test r*, r*; lea r9, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Get();

    const TGameValue<FTransform> GameRelativeTransform(RelativeTransform);

    if (AddComponentByClass)
        return AddComponentByClass(this, &Class, bManualAttachment, GameRelativeTransform, bDeferredFinish);

    static auto AddComponentByClassByValue = Anchor::Function<UActorComponent* (*)(AActor*, UClass*, bool, const TGameValue<FTransform>&, bool)>(TEXT("AActor::AddComponentByClass"))
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov r9, rsi; mov rdx, [rbp-0x*]; mov r8b, r12b; setnz al; mov rcx, r14")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov rdx, [rsp+0x*]; test *, *; setnz *; test r*, r*; lea r9, [rsp+0x*]")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Get();

    if (AddComponentByClassByValue)
        return AddComponentByClassByValue(this, Class, bManualAttachment, GameRelativeTransform, bDeferredFinish);

    static auto NewComponentObject = Anchor::Function<UActorComponent* (*)(AActor*, UClass*, NAME_INDEX, EObjectFlags, UObject*)>(TEXT("NewObject<UActorComponent>"))
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov [rsp+0x20], rdi; xor r9d, r9d; and rdx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("sbb rdx, rdx; xor r9d, r9d; and rdx, rbx; call 0x*")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Get();

    static auto AddCreatedComponent = Anchor::Function<void (*)(AActor*, UActorComponent*)>(TEXT("AActor::AddComponentByClass created component"))
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov [rsp+0x20], rdi; xor r9d, r9d; and rdx, rbx; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("sbb rdx, rdx; xor r9d, r9d; and rdx, rbx; call 0x*")
        .Find("call 0x*", 2)
        .Target()
        .Optional()
        .Get();

    static auto FinishAddComponent = Anchor::Function<void (*)(AActor*, UActorComponent*, bool, const TGameValue<FTransform>*)>(TEXT("AActor::FinishAddComponent"))
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("mov [rsp+0x20], rdi; xor r9d, r9d; and rdx, rbx; call 0x*")
        .Find("test sil, sil; jnz 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:AddComponentByClass"))
        .Find("sbb rdx, rdx; xor r9d, r9d; and rdx, rbx; call 0x*")
        .Find("test sil, sil; jnz 0x*")
        .Find("call 0x*")
        .Target()
        .Optional()
        .Get();

    if (!NewComponentObject || !AddCreatedComponent || !FinishAddComponent || !Class)
        return nullptr;

    auto NewComponent = NewComponentObject(this, Class, NAME_None, RF_NoFlags, nullptr);

    if (!NewComponent)
        return nullptr;

    AddCreatedComponent(this, NewComponent);

    if (!bDeferredFinish)
        FinishAddComponent(this, NewComponent, bManualAttachment, &GameRelativeTransform);

    return NewComponent;
}

UActorComponent* AActor::FindComponentByClass(const TSubclassOf<UActorComponent> ComponentClass) const
{
    static auto FindComponentByClass = Anchor::VirtualFunction<UActorComponent* (*)(const AActor*, const TSubclassOf<UActorComponent>)>(TEXT("AActor::FindComponentByClass"))
        .Native(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("jmp [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("setnz *")
        .Find("add [*+0x20], *; mov rax, [r*]; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("mov rax, [r*]; lea rdx, [rsp+0x*]; mov rcx, r*; call [rax+0x*]; mov [r*], rax")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("mov rdx, [rsp+0x*]; mov rax, [r*]; mov rcx, r*; call [rax+0x*]; mov [r*], rax")
        .Find("call [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Find("mov *, [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("setnz *; add r*, r*")
        .Find("call [rax+0x*]")
        .Or()
        .Native(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("mov *, [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov rcx, *; lea rdx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov *, [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("lea rdx, [rsp+0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov *, [rax+0x*]")
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("add [*+0x20], *")
        .Find("lea rdx, [*]; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("add [*+0x20], *")
        .Find("mov rcx, *; lea rdx, [rsp+0x*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:GetComponentByClass"))
        .Find("mov rax, [r*]; lea rdx, [rsp+0x*]; mov rcx, r*; call [rax+0x*]; mov [r*], rax")
        .Get();

    if (bClassByAddress)
        return FindComponentByClass.As<UActorComponent* (*)(const AActor*, const TSubclassOf<UActorComponent>*)>()(this, &ComponentClass);

    return FindComponentByClass(this, ComponentClass);
}

UActorComponent* AActor::FindComponentByTag(const TSubclassOf<UActorComponent> ComponentClass, FName Tag) const
{
    static auto FindComponentByTag = Anchor::Function<UActorComponent* (*)(const AActor*, const TSubclassOf<UActorComponent>, FName)>(TEXT("AActor::FindComponentByTag"))
        .Native(TEXT("/Script/Engine.Actor:FindComponentByTag"))
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/Engine.Actor:FindComponentByTag"))
        .Find("add [*+0x20], *")
        .Find("lea rdx, [rsp+0x*]; call 0x*")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:FindComponentByTag"))
        .Find("add [*+0x20], *")
        .Find("lea rdx, [rsp+0x*]; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:FindComponentByTag"))
        .Find("add [*+0x20], *")
        .Find("lea rdx, [rsp+0x*]; mov [rdx], rax; mov rcx, *; call 0x*")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:FindComponentByTag"))
        .Find("add [*+0x20], *")
        .Find("lea rdx, [rsp+0x*]; mov r8d, *; mov rcx, *; call 0x*")
        .Get();

    if (bClassByAddress)
        return ((UActorComponent* (*)(const AActor*, const TSubclassOf<UActorComponent>*, FName))FindComponentByTag)(this, &ComponentClass, Tag);

    return FindComponentByTag(this, ComponentClass, Tag);
}

ULevel* AActor::GetLevel() const
{
    return (ULevel*)GetOuter();
}

FActorTickFunction& AActor::GetPrimaryActorTick()
{
    static auto PrimaryActorTick = StaticClass()->FindPropertyByName(FName(TEXT("PrimaryActorTick")));

    return *PrimaryActorTick->ContainerPtrToValuePtr<FActorTickFunction>(this);
}

const AActor* AActor::GetNetOwner() const
{
    static auto GetNetOwner = Anchor::VirtualFunction<const AActor* (*)(const AActor*)>(TEXT("AActor::GetNetOwner"))
        .FieldVirtual(TEXT("/Script/Engine.Default__Actor"), "mov rax, [rcx+%x]; ret", GetClass()->FindPropertyByName(FName(TEXT("Owner"))))
        .Get();

    return GetNetOwner(this);
}

bool AActor::IsRelevancyOwnerFor(const AActor* ReplicatedActor, const AActor* ActorOwner, const AActor* ConnectionActor) const
{
    static auto IsRelevancyOwnerFor = Anchor::VirtualFunction<bool (*)(const AActor*, const AActor*, const AActor*, const AActor*)>(TEXT("AActor::IsRelevancyOwnerFor"))
        .VirtualMatch(TEXT("/Script/Engine.Default__Actor"), "cmp r8, rcx; setz al; ret")
        .Get();

    return IsRelevancyOwnerFor(this, ReplicatedActor, ActorOwner, ConnectionActor);
}

float AActor::GetDistanceTo(const AActor* OtherActor) const
{
    static auto GetDistanceTo = Anchor::Function<float (*)(const AActor*, const AActor*)>(TEXT("AActor::GetDistanceTo"))
        .Native(TEXT("/Script/Engine.Actor:GetDistanceTo"))
        .Or()
        .Pattern("48 83 EC 58 48 85 D2 0F 84 ? ? ? ? 48 8B 81 98 01 00 00 F2 0F 10 15 ? ? ? ? 0F 10 1D ? ? ? ? 48 85 C0 74 ? 0F 10 80 60 02 00 00")
        .Has("sqrtpd xmm0, xmm4; cvtpd2ps xmm0, xmm0; add rsp, 0x58; ret")
        .Optional()
        .Get();

    if (GetDistanceTo)
        return GetDistanceTo(this, OtherActor);

    return OtherActor ? (GetActorLocation() - OtherActor->GetActorLocation()).Size() : 0.f;
}

void AActor::ForceNetUpdate()
{
    static auto ForceNetUpdate = Anchor::VirtualFunction<void (*)(AActor*)>(TEXT("AActor::ForceNetUpdate"))
        .Exec(TEXT("/Script/Engine.Actor:ForceNetUpdate"))
        .Find("jmp [*+0x*]")
        .Get();

    ForceNetUpdate(this);
}

UNetConnection* AActor::GetNetConnection() const
{
    static auto GetNetConnection = Anchor::VirtualFunction<UNetConnection* (*)(const AActor*)>(TEXT("AActor::GetNetConnection"))
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("call 0x*; mov r8, [rbp+0x*]; lea rax, [rbp-0x*]; mov [rsp+0x*], rax")
        .Find("call [rax+0x*]; test rax, rax")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("mov rdx, [rbp+0x*]; mov rcx, [rbp-0x*]; call 0x*; lea rax, [rbp-0x*]; mov r9, r*")
        .Find("call [rax+0x*]; test rax, rax")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("call 0x*; lea rax, [rbp-0x*]; mov r9, r*; mov [rsp+0x*], rax")
        .Find("call [rax+0x*]; test rax, rax")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("call [rax+0x*]; test rax, rax; jz *; lea rcx, [rsp+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("call [rax+0x*]; test rax, rax; jz *; mov cl, [rsp+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("mov rax, [r*]; mov rcx, r*; call [rax+0x*]; mov r9, rax; test rax, rax; jz *")
        .Find("call [rax+0x*]")
        .Or()
        .FieldVirtual(TEXT("/Script/Engine.Default__Actor"), "mov rax, [rcx+%x]; ret", GetClass()->FindPropertyByName(FName(TEXT("Owner"))))
        .SlotShift(TEXT("/Script/Engine.Default__Actor"), 0x18)
        .IsVirtual(TEXT("/Script/Engine.Default__Actor"), "mov rcx, [rcx+0x*]; test rcx, rcx; jnz 0x*; xor eax, eax; ret; mov rax, [rcx]; jmp [rax+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Last("mov rcx, r*; call [rax+0x*]; mov r*, rax; test rax, rax")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("call [rax+0x*]; test rax, rax; jz *; mov [rsp+0x*], *; mov rdx, r*; lea rcx, [rsp+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("call [rax+0x*]; test rax, rax; jz *; mov [rsp+0x*], *; lea rcx, [rsp+0x*]; mov r9, rax")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("mov rcx, r*; mov rax, [r*]; call [rax+0x*]; test rax, rax; jz *; mov rcx, [r*+0x*]; lea r8, [rbp-0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("mov rax, [r*]; mov rcx, r*; call [rax+0x*]; test rax, rax; jz *; mov edx, [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("mov rax, [r*]; mov rcx, r*; call [rax+0x*]; test rax, rax; jz *; mov r8, *; mov r9, *; mov edx, [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("mov rcx, r*; mov rax, [r*]; call [rax+0x*]; test rax, rax; jz *; mov edx, [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Last("mov rax, [r*]; mov rcx, r*; call [rax+0x*]; test rax, rax; jnz 0x*")
        .Find("call [rax+0x*]")
        .Or()
        .String(TEXT("UNetDriver::ProcessRemoteFunction: No owning connection for actor %s. Function %s will not be processed."))
        .Start()
        .Find("mov rax, [r*]; mov rcx, r*; call [rax+0x*]; test rax, rax; jz 0x*; mov r*, [r*+0x*]; mov edx, [rax+0x*]")
        .Find("call [rax+0x*]")
        .Or()
        .FieldVirtual(TEXT("/Script/Engine.Default__Actor"), "mov rax, [rcx+%x]; ret", GetClass()->FindPropertyByName(FName(TEXT("Owner"))))
        .SlotShift(TEXT("/Script/Engine.Default__Actor"), 0x18)
        .IsVirtual(TEXT("/Script/Engine.Default__Actor"), "mov rcx, [rcx+0x*]; xor eax, eax; test rcx, rcx; jnz 0x*; ret; mov rax, [rcx]; jmp [rax+0x*]")
        .Get();

    return GetNetConnection(this);
}

void AActor::FlushNetDormancy()
{
    static auto FlushNetDormancy = Anchor::Function<void (*)(AActor*)>(TEXT("AActor::FlushNetDormancy"))
        .Exec(TEXT("/Script/Engine.Actor:FlushNetDormancy"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    FlushNetDormancy(this);
}

bool AActor::Destroy(bool bNetForce, bool bShouldModifyLevel)
{
    static auto Destroy = Anchor::Function<bool (*)(AActor*, bool, bool)>(TEXT("AActor::Destroy"))
        .Exec(TEXT("/Script/Engine.Actor:K2_DestroyActor"))
        .Find("jmp [*+0x*]")
        .LogSlot(TEXT("AActor::K2_DestroyActor"))
        .Entry(TEXT("/Script/Engine.Default__Actor"))
        .Find("jmp 0x*")
        .Target()
        .Get();

    return Destroy(this, bNetForce, bShouldModifyLevel);
}

void AActor::GetActorBounds(bool bOnlyCollidingComponents, FVector& Origin, FVector& BoxExtent, bool bIncludeFromChildActors) const
{
    static auto GetActorBounds = Anchor::VirtualFunction<void (*)(const AActor*, bool, TGameValue<FVector>&, TGameValue<FVector>&, bool)>(TEXT("AActor::GetActorBounds"))
        .Exec(TEXT("/Script/Engine.Actor:GetActorBounds"))
        .Find("ret")
        .Last("call [r*+0x*]")
        .Get();

    TGameValue<FVector> GameOrigin;
    TGameValue<FVector> GameBoxExtent;
    GetActorBounds(this, bOnlyCollidingComponents, GameOrigin, GameBoxExtent, bIncludeFromChildActors);

    Origin = GameOrigin.Get();
    BoxExtent = GameBoxExtent.Get();
}
