#include "pch.h"
#include "Components/FortPhysicsObjectComponent.h"
#include "GameFramework/Actor.h"
#include "UObject/Class.h"
#include "Scanner.h"

TMulticastDelegate<void, UFortPhysicsObjectComponent*>& UFortPhysicsObjectComponent::GetNotifyPhysicsObjectComponentActivated()
{
    static auto NotifyPhysicsObjectComponentActivated = Anchor::Data<TMulticastDelegate<void, UFortPhysicsObjectComponent*>*>(TEXT("UFortPhysicsObjectComponent::NotifyPhysicsObjectComponentActivated"))
        .String(TEXT("STAT_FortPhysicsObjectComponent_Activate"))
        .Find("mov rdx, *; lea rcx, [0x*]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("STAT_FortPhysicsObjectComponent_Activate"))
        .Find("lea rcx, [0x*]; mov rdx, *; call 0x*; or byte ptr [*+0x*], 0x10")
        .Target()
        .Or()
        .String(TEXT("STAT_FortPhysicsObjectComponent_Activate"))
        .Find("j* 0x*; xor edx, edx; lea rcx, [0x*]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .String(TEXT("STAT_FortPhysicsObjectComponent_Activate"))
        .Find("j* 0x*; lea rcx, [0x*]; xor edx, edx; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Get();

    return *NotifyPhysicsObjectComponentActivated;
}

TMulticastDelegate<void, UFortPhysicsObjectComponent*>& UFortPhysicsObjectComponent::GetNotifyPhysicsObjectComponentDeactivated()
{
    static auto NotifyPhysicsObjectComponentDeactivated = Anchor::Data<TMulticastDelegate<void, UFortPhysicsObjectComponent*>*>(TEXT("UFortPhysicsObjectComponent::NotifyPhysicsObjectComponentDeactivated"))
        .Exec(TEXT("/Script/Engine.ActorComponent:Deactivate"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPhysicsObjectComponent"))
        .Find("mov rdx, *; lea rcx, [0x*]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.ActorComponent:Deactivate"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPhysicsObjectComponent"))
        .Find("test byte ptr [*+0x*], 0x20; jnz 0x*")
        .Find("jnz 0x*")
        .Target()
        .Find("mov rdx, *; lea rcx, [0x*]; call 0x*")
        .Find("lea rcx, [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.ActorComponent:Deactivate"))
        .Find("jmp [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPhysicsObjectComponent"))
        .Find("lea rcx, [0x*]; mov rdx, *; call 0x*")
        .Target()
        .Get();

    return *NotifyPhysicsObjectComponentDeactivated;
}

float UFortPhysicsObjectComponent::GetInactivateStateNetUpdateFrequency() const
{
    auto Owner = GetOwner();
    auto Class = Owner ? Owner->GetClass() : nullptr;
    auto DefaultActor = Class ? (AActor*)Class->GetDefaultObject() : nullptr;

    return DefaultActor ? DefaultActor->GetNetUpdateFrequency() : 1.f;
}
