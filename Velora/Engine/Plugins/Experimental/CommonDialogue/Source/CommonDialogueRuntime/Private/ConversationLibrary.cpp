#include "pch.h"
#include "ConversationLibrary.h"
#include "ConversationContext.h"
#include "ConversationInstance.h"
#include "Conversation/FortNonPlayerConversationParticipantComponent.h"
#include "GameFramework/Actor.h"
#include "UObject/Class.h"
#include "UObject/SoftObjectPtr.h"
#include "UObject/Stack.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"
#include "Detour.h"

UConversationInstance* UConversationLibrary::StartConversation(FGameplayTag ConversationEntryTag, AActor* Instigator, FGameplayTag InstigatorTag, AActor* Target, FGameplayTag TargetTag)
{
    DETOUR(UConversationLibrary, StartConversation, Anchor::Hook()
        .FieldPattern("48 8B 89 %o 48 89 44 24 20 E8", UFortNonPlayerConversationParticipantComponent::StaticClass() ? UFortNonPlayerConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("ConversationEntryTag"))) : nullptr)
        .Find("call 0x*")
        .IsCallTo(Scanner::Native(TEXT("/Script/CommonDialogueRuntime.ConversationLibrary:StartConversation")).Get())
        .Optional()
        .AtCall(), Anchor::Hook()
        .FieldPattern("48 8B D6 48 89 4C 24 20 48 8B 8F %o E8", UFortNonPlayerConversationParticipantComponent::StaticClass() ? UFortNonPlayerConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("ConversationEntryTag"))) : nullptr)
        .Find("call 0x*")
        .IsCallTo(Scanner::Native(TEXT("/Script/CommonDialogueRuntime.ConversationLibrary:StartConversation")).Get())
        .Optional()
        .AtCall());

    if (!Instigator || !Target || !UConversationInstance::HasServerLayout())
        return nullptr;

    UWorld* World = Instigator->GetWorld();

    if (!World)
        return nullptr;

    static auto ConversationInstanceClass = ((UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CommonDialogueRuntime.ConversationSettings")))->FindPropertyByName(FName(TEXT("ConversationInstanceClass")));

    auto Settings = StaticFindObject(nullptr, nullptr, TEXT("/Script/CommonDialogueRuntime.Default__ConversationSettings"));
    UClass* InstanceClass = Settings ? ConversationInstanceClass->ContainerPtrToValuePtr<TSoftClassPtr<UObject>>(Settings)->LoadSynchronous() : nullptr;

    if (!InstanceClass)
        InstanceClass = UConversationInstance::StaticClass();

    auto ConversationInstance = NewObject<UConversationInstance>((UObject*)World, InstanceClass);

    if (ConversationInstance)
    {
        FConversationContext Context = FConversationContext::CreateServerContext(ConversationInstance, nullptr);

        UConversationContextHelpers::MakeConversationParticipant(Context, Target, TargetTag);
        UConversationContextHelpers::MakeConversationParticipant(Context, Instigator, InstigatorTag);

        ConversationInstance->ServerStartConversation(ConversationEntryTag);
    }

    return ConversationInstance;
}

bool UConversationLibrary::TryStartPawnConversation(AActor* Pawn, AActor* PlayerController, UFortNonPlayerConversationParticipantComponent*& ParticipantComponent)
{
    DETOUR(UConversationLibrary, TryStartPawnConversation, Anchor::Hook()
        .If(UConversationInstance::HasServerLayout())
        .If(StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortPlayerPawn:RequestForceAnimTickDuration")))
        .Exec(TEXT("/Script/FortniteGame.FortInteractInterface:ServerOnAttemptInteract"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), TEXT("/Script/FortniteGame.FortInteractInterface"))
        .Find("call 0x*; test al, al; jz 0x*; mov rcx, *; call 0x*; test rax, rax; jz 0x*; *; *; mov [rsp+0x28], rax; call 0x*")
        .Optional()
        .AtCall());

    if (!DetourAs<DetourType>(DETOUR_ORIGINAL(UConversationLibrary, TryStartPawnConversation))(Pawn, PlayerController, ParticipantComponent))
        return false;

    ParticipantComponent->InitializeServices();
    StartConversation(ParticipantComponent->GetConversationEntryTag(), PlayerController, ParticipantComponent->GetInteractorParticipantTag(), Pawn, ParticipantComponent->GetSelfParticipantTag());

    return true;
}

const uint8* UConversationLibrary::GetStrippedStartConversation()
{
    static auto StrippedStartConversation = Anchor::Address()
        .If(UConversationInstance::HasServerLayout())
        .Native(TEXT("/Script/FortniteGame.FortNonPlayerConversationParticipantComponent:StartConversation"))
        .FieldHas("add *, %x", UFortNonPlayerConversationParticipantComponent::StaticClass() ? UFortNonPlayerConversationParticipantComponent::StaticClass()->FindPropertyByName(FName(TEXT("InteractorParticipantTag"))) : nullptr)
        .Find("call 0x*; test rax, rax; jz 0x*; cmp byte ptr [rax+0x*], 0x0")
        .Target()
        .Get();

    return StrippedStartConversation;
}

UConversationInstance* UConversationLibrary::StartConversationByReference(const void* ConversationEntryTag, AActor* Instigator, const void* InstigatorTag, AActor* Target, const void* TargetTag, UClass* const* ConversationInstanceClass)
{
    DETOUR(UConversationLibrary, StartConversationByReference, Anchor::Hook()
        .Native(TEXT("/Script/FortniteGame.FortNonPlayerConversationParticipantComponent:StartConversation"))
        .AtCallsTo(GetStrippedStartConversation()), Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortInteractInterface:ServerOnAttemptInteract"))
        .Find("setnz *; add [*+0x20], *")
        .Find("call [*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawnAthena"), TEXT("/Script/FortniteGame.FortInteractInterface"))
        .AtCallsTo(GetStrippedStartConversation()), Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortInteractInterface:ServerOnAttemptInteract"))
        .Find("setnz *; add [*+0x20], *")
        .Find("call [*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__BuildingGameplayActorConversationCompatible"), TEXT("/Script/FortniteGame.FortInteractInterface"))
        .AtCallsTo(GetStrippedStartConversation()), Anchor::Hook()
        .Exec(TEXT("/Script/FortniteGame.FortInteractInterface:ServerOnAttemptInteract"))
        .Find("setnz *; add [*+0x20], *")
        .Find("call [*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__BuildingProp_ConversationCompatible"), TEXT("/Script/FortniteGame.FortInteractInterface"))
        .AtCallsTo(GetStrippedStartConversation()));

    if (auto ParticipantComponent = Target ? Target->FindComponentByClass<UFortNonPlayerConversationParticipantComponent>() : nullptr)
        ParticipantComponent->InitializeServices();

    return StartConversation(TGameLayout<FGameplayTag>::Load(ConversationEntryTag), Instigator, TGameLayout<FGameplayTag>::Load(InstigatorTag), Target, TGameLayout<FGameplayTag>::Load(TargetTag));
}

void UConversationLibrary::execStartConversation(FFrame& Stack, void* const Z_Param__Result)
{
    DETOUR(UConversationLibrary, execStartConversation, Anchor::Hook()
        .If(UConversationInstance::HasServerLayout())
        .InExec(TEXT("/Script/CommonDialogueRuntime.ConversationLibrary:StartConversation")));

    FGameplayTag ConversationEntryTag;
    AActor* Instigator = nullptr;
    FGameplayTag InstigatorTag;
    AActor* Target = nullptr;
    FGameplayTag TargetTag;
    UClass* ConversationInstanceClass = nullptr;

    static auto ConversationInstanceClassParam = ((UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CommonDialogueRuntime.ConversationLibrary:StartConversation")))->FindPropertyByName(FName(TEXT("ConversationInstanceClass")));

    Stack.StepCompiledIn(&ConversationEntryTag);
    Stack.StepCompiledIn(&Instigator);
    Stack.StepCompiledIn(&InstigatorTag);
    Stack.StepCompiledIn(&Target);
    Stack.StepCompiledIn(&TargetTag);

    if (ConversationInstanceClassParam)
        Stack.StepCompiledIn(&ConversationInstanceClass);

    Stack.Code += !!Stack.Code;

    *(UConversationInstance**)Z_Param__Result = StartConversation(ConversationEntryTag, Instigator, InstigatorTag, Target, TargetTag);
}
