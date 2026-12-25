#include "pch.h"
#include "AI/FortNearbyActorsPerceptionComponent.h"
#include "AI/FortAIDirector.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"
#include "Detour.h"

UClass* UFortNearbyActorsPerceptionComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortNearbyActorsPerceptionComponent"));

    return Class;
}

void UFortNearbyActorsPerceptionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    DETOUR(UFortNearbyActorsPerceptionComponent, TickComponent, Anchor::Hook()
        .String(TEXT("%s: AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortNearbyActorsPerceptionComponent"))
        .Or()
        .String(TEXT("[%s] AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .SlotIn(TEXT("/Script/FortniteGame.Default__FortNearbyActorsPerceptionComponent"))
        .Or()
        .If(::Anchor::Exists().String(TEXT("%s: AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s")).Get())
        .InChildVTablesCounted(StaticClass()));

    static auto CachedAIDirector = Anchor::Offset(TEXT("UFortNearbyActorsPerceptionComponent::CachedAIDirector"))
        .String(TEXT("[%s] AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .Find("lea rcx, [r*+0x*]; call 0x*; mov r*, rax; test rax, rax; jnz 0x*; mov qword ptr [r*+0x*], 0x0")
        .Or()
        .String(TEXT("%s: AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .Find("test rax, rax; *; jnz 0x*; *; *; *; *; call 0x*")
        .Last("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("%s: AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .Find("test rax, rax; jnz 0x*; *; *; *; *; call 0x*")
        .Last("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("%s: AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .Find("test rax, rax; jnz 0x*; *; *; *; call 0x*")
        .Last("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("[%s] AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .Find("test rax, rax; jz 0x*")
        .Find("lea r*, [rdi+0x*]")
        .Or()
        .String(TEXT("%s: AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .Find("test r*, r*; jz 0x*; lea r*, [r*+0x*]")
        .Find("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("[%s] AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .Find("test rax, rax; jz 0x*; mov rcx, r*; call 0x*; lea r*, [r*+0x*]")
        .Find("lea r*, [r*+0x*]")
        .Or()
        .String(TEXT("[%s] AIDirector or AffiliationManager are nullptr, are you on the dedicated server side? AIDirector: %s, AffiliationManager: %s"))
        .Start()
        .Find("shl r*, 0x3; jmp 0x*; mov qword ptr [r*+0x*], 0x0")
        .Find("mov qword ptr [r*+0x*], 0x0")
        .Disp();

    auto AIDirector = CachedAIDirector ? (FWeakObjectPtr*)((uint8*)this + CachedAIDirector) : nullptr;

    if (auto Current = AIDirector && !AIDirector->Get() ? AFortAIDirector::GetCurrent(this) : nullptr)
        *AIDirector = Current;

    Original(DeltaTime, TickType, ThisTickFunction);
}
