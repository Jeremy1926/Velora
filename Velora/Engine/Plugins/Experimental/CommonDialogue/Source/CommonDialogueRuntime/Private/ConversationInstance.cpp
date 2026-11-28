#include "pch.h"
#include "ConversationInstance.h"
#include "ConversationParticipantComponent.h"
#include "ConversationRegistry.h"
#include "ConversationTaskNode.h"
#include "Kismet/KismetTextLibrary.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"

UClass* UConversationInstance::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CommonDialogueRuntime.ConversationInstance"));

    return Class;
}

UConversationInstance::FCheckpoint::FCheckpoint()
{
    new(&GetScopeStack()) TArray<FConversationChoiceReference>();
}

UConversationInstance::FCheckpoint::FCheckpoint(const FCheckpoint& Other)
    : ClientBranchPoint(Other.ClientBranchPoint)
{
    new(&GetScopeStack()) TArray<FConversationChoiceReference>(Other.GetScopeStack());
}

UConversationInstance::FCheckpoint::~FCheckpoint()
{
    GetScopeStack().~TArray();
}

UConversationInstance::FCheckpoint& UConversationInstance::FCheckpoint::operator=(const FCheckpoint& Other)
{
    ClientBranchPoint = Other.ClientBranchPoint;
    GetScopeStack() = Other.GetScopeStack();

    return *this;
}

int32 UConversationInstance::FCheckpoint::GetTypeSize()
{
    return FConversationBranchPoint::GetTypeSize() + sizeof(TArray<FConversationChoiceReference>);
}

TArray<FConversationChoiceReference>& UConversationInstance::FCheckpoint::GetScopeStack() const
{
    return *(TArray<FConversationChoiceReference>*)((uint8*)this + FConversationBranchPoint::GetTypeSize());
}

bool UConversationInstance::HasServerLayout()
{
    auto Class = StaticClass();
    auto DefaultObject = Class && Class->FindPropertyByName(FName(TEXT("Participants"))) && FConversationBranchPoint::StaticStruct() ? (const UConversationInstance*)Class->GetDefaultObject() : nullptr;

    return DefaultObject && Class->GetPropertiesSize() == (int32)(((uintptr_t)&DefaultObject->GetbConversationStarted() - (uintptr_t)DefaultObject + sizeof(bool) + alignof(void*) - 1) & ~(uintptr_t)(alignof(void*) - 1));
}

void UConversationInstance::ServerRemoveParticipant(FGameplayTag ParticipantID)
{
    for (int32 Index = 0; Index < GetParticipants().List.Num(); Index++)
    {
        if (!(GetParticipants().List[Index].ParticipantID == ParticipantID))
            continue;

        if (auto OldParticipant = GetParticipants().List[Index].GetParticipantComponent())
        {
            if (GetbConversationStarted())
                OldParticipant->ServerNotifyConversationEnded(this);
        }

        GetParticipants().List.RemoveAt(Index);
        break;
    }
}

void UConversationInstance::ServerAssignParticipant(FGameplayTag ParticipantID, AActor* ParticipantActor)
{
    if (!ParticipantID.IsValid() || !ParticipantActor)
        return;

    ServerRemoveParticipant(ParticipantID);

    FConversationParticipantEntry NewEntry;
    NewEntry.ParticipantID = ParticipantID;
    NewEntry.Actor = ParticipantActor;
    GetParticipants().List.Add(NewEntry);

    if (GetbConversationStarted())
    {
        if (auto ParticipantComponent = NewEntry.GetParticipantComponent())
            ParticipantComponent->ServerNotifyConversationStarted(this, ParticipantID);
    }
}

void UConversationInstance::ServerStartConversation(FGameplayTag EntryPoint)
{
    ResetConversationProgress();
    GetStartingEntryGameplayTag() = EntryPoint;

    auto ConversationRegistry = UConversationRegistry::GetFromWorld(GetWorld());

    TArray<FGuid> PotentialStartingPoints = ConversationRegistry ? ConversationRegistry->GetOutputLinkGUIDs(EntryPoint) : TArray<FGuid>();

    if (PotentialStartingPoints.Num() == 0)
    {
        ServerAbortConversation();
        return;
    }

    TArray<FGuid> LegalStartingPoints = DetermineBranches(PotentialStartingPoints, EConversationRequirementResult::FailedButVisible);

    if (LegalStartingPoints.Num() == 0)
    {
        ServerAbortConversation();
        return;
    }

    const int32 StartingIndex = GetConversationRNG().RandRange(0, LegalStartingPoints.Num() - 1);

    FConversationBranchPoint StartingPoint;
    StartingPoint.ClientChoice.GetChoiceReference() = FConversationChoiceReference(LegalStartingPoints[StartingIndex]);

    GetStartingBranchPoint() = StartingPoint;
    GetCurrentBranchPoint() = StartingPoint;

    const TArray<FConversationParticipantEntry> ParticipantList = GetParticipants().List;

    for (const FConversationParticipantEntry& ParticipantEntry : ParticipantList)
    {
        if (auto ParticipantComponent = ParticipantEntry.GetParticipantComponent())
            ParticipantComponent->ServerNotifyConversationStarted(this, ParticipantEntry.ParticipantID);
    }

    GetbConversationStarted() = true;

    TryStartingConversation();
}

void UConversationInstance::TryStartingConversation()
{
    if (!GetbConversationStarted())
        return;

    OnCurrentConversationNodeModified();
}

void UConversationInstance::ServerAdvanceConversation(const FAdvanceConversationRequest& InChoicePicked)
{
    if (!GetbConversationStarted() || !GetCurrentChoiceReference().IsValid())
        return;

    TArray<FConversationBranchPoint> CandidateDestinations;

    if (!(InChoicePicked.Choice == FConversationChoiceReference()))
    {
        const FConversationBranchPoint* BranchPoint = FindBranchPointFromClientChoice(InChoicePicked.Choice);

        if (!BranchPoint)
        {
            ServerAbortConversation();
            return;
        }

        CandidateDestinations.Add(*BranchPoint);
    }
    else
    {
        if (GetCurrentBranchPoints().Num() == 0 && GetScopeStack().Num() > 0)
        {
            const FConversationChoiceReference ScopeTop = GetScopeStack()[GetScopeStack().Num() - 1];
            ModifyCurrentConversationNode(ScopeTop);
            return;
        }

        for (const FConversationBranchPoint& BranchPoint : GetCurrentBranchPoints())
        {
            if (BranchPoint.ClientChoice.IsChoiceAvailable())
                CandidateDestinations.Add(BranchPoint);
        }
    }

    TArray<FConversationBranchPoint> ValidDestinations;
    FConversationContext Context = FConversationContext::CreateServerContext(this, nullptr);

    for (const FConversationBranchPoint& BranchPoint : CandidateDestinations)
    {
        auto TaskNode = Cast<UConversationTaskNode>(BranchPoint.ClientChoice.GetChoiceReference().NodeReference.TryToResolve(Context));

        if (!TaskNode || TaskNode->CheckRequirements(Context) == EConversationRequirementResult::Passed)
            ValidDestinations.Add(BranchPoint);
    }

    if (ValidDestinations.Num() == 0)
    {
        ServerAbortConversation();
        return;
    }

    const int32 StartingIndex = GetConversationRNG().RandRange(0, ValidDestinations.Num() - 1);
    const FConversationBranchPoint TargetChoice = ValidDestinations[StartingIndex];

    ModifyCurrentConversationNode(TargetChoice);
}

void UConversationInstance::ServerAbortConversation()
{
    if (GetbConversationStarted())
    {
        const TArray<FConversationParticipantEntry> ListCopy = GetParticipants().List;

        for (const FConversationParticipantEntry& ParticipantEntry : ListCopy)
            ServerRemoveParticipant(ParticipantEntry.ParticipantID);
    }

    ResetConversationProgress();

    GetbConversationStarted() = false;
}

void UConversationInstance::PauseConversationAndSendClientChoices(const FConversationContext& Context, const FClientConversationMessage& ClientMessage)
{
    FClientConversationMessagePayload LastMessage;
    LastMessage.GetMessage() = ClientMessage;
    LastMessage.GetOptions() = GetCurrentUserChoices();
    LastMessage.GetCurrentNode() = Context.GetCurrentNodeHandle();
    LastMessage.GetParticipants() = GetParticipantsCopy();

    FCheckpoint Checkpoint;
    Checkpoint.ClientBranchPoint = GetCurrentBranchPoint();
    Checkpoint.GetScopeStack() = GetScopeStack();
    GetClientBranchPoints().Add(Checkpoint);

    for (const FConversationParticipantEntry& ParticipantEntry : LastMessage.GetParticipants().List)
    {
        if (auto ParticipantComponent = ParticipantEntry.GetParticipantComponent())
            ParticipantComponent->SendClientConversationMessage(Context, LastMessage);
    }
}

void UConversationInstance::ReturnToLastClientChoice(const FConversationContext& Context)
{
    if (GetClientBranchPoints().Num() > 1)
    {
        GetClientBranchPoints().RemoveAt(GetClientBranchPoints().Num() - 1);

        const FCheckpoint Checkpoint = GetClientBranchPoints()[GetClientBranchPoints().Num() - 1];
        GetScopeStack() = Checkpoint.GetScopeStack();
        ModifyCurrentConversationNode(Checkpoint.ClientBranchPoint);
    }
}

void UConversationInstance::ReturnToCurrentClientChoice(const FConversationContext& Context)
{
    if (GetClientBranchPoints().Num() > 0)
    {
        const FCheckpoint Checkpoint = GetClientBranchPoints()[GetClientBranchPoints().Num() - 1];

        GetClientBranchPoints().RemoveAt(GetClientBranchPoints().Num() - 1);

        GetScopeStack() = Checkpoint.GetScopeStack();
        ModifyCurrentConversationNode(Checkpoint.ClientBranchPoint);
    }
}

void UConversationInstance::ReturnToStart(const FConversationContext& Context)
{
    const FGameplayTag EntryStartPointGameplayTagCache = GetStartingEntryGameplayTag();
    const FConversationBranchPoint StartingBranchPointCache = GetStartingBranchPoint();

    ResetConversationProgress();

    GetStartingEntryGameplayTag() = EntryStartPointGameplayTagCache;
    GetStartingBranchPoint() = StartingBranchPointCache;

    ModifyCurrentConversationNode(StartingBranchPointCache);
}

void UConversationInstance::ModifyCurrentConversationNode(const FConversationChoiceReference& NewChoice)
{
    FConversationBranchPoint BranchPoint;
    BranchPoint.ClientChoice.GetChoiceReference() = NewChoice;

    ModifyCurrentConversationNode(BranchPoint);
}

void UConversationInstance::ModifyCurrentConversationNode(const FConversationBranchPoint& NewBranchPoint)
{
    GetCurrentBranchPoint() = NewBranchPoint;

    for (const FConversationNodeHandle& ReturnScope : NewBranchPoint.ReturnScopeStack)
        GetScopeStack().Add(FConversationChoiceReference(ReturnScope));

    OnCurrentConversationNodeModified();
}

void UConversationInstance::ResetConversationProgress()
{
    GetStartingEntryGameplayTag() = FGameplayTag();
    GetStartingBranchPoint() = FConversationBranchPoint();
    GetCurrentBranchPoint() = FConversationBranchPoint();
    GetCurrentBranchPoints().Reset();
    GetClientBranchPoints().Reset();
    GetCurrentUserChoices().Reset();
}

void UConversationInstance::UpdateNextChoices(const FConversationContext& Context)
{
    TArray<FConversationBranchPoint> AllChoices;

    if (auto TaskNode = Cast<UConversationTaskNode>(GetCurrentChoiceReference().NodeReference.TryToResolve(Context)))
    {
        FConversationContext ChoiceContext = Context.CreateChildContext(TaskNode);

        TArray<FGuid> SourceGUIDs;
        SourceGUIDs.Add(GetCurrentChoiceReference().NodeReference.NodeGUID);

        const TArray<FGuid> CandidateDestinations = ChoiceContext.ConversationRegistry ? ChoiceContext.ConversationRegistry->GetOutputLinkGUIDs(SourceGUIDs) : TArray<FGuid>();

        FConversationBranchPointBuilder BranchBuilder;
        UConversationTaskNode::GenerateChoicesForDestinations(BranchBuilder, ChoiceContext, CandidateDestinations);
        AllChoices = BranchBuilder.BranchPoints;
    }

    SetNextChoices(AllChoices);
}

void UConversationInstance::SetNextChoices(const TArray<FConversationBranchPoint>& InAllChoices)
{
    GetCurrentUserChoices().Reset();
    GetCurrentBranchPoints() = InAllChoices;

    for (const FConversationBranchPoint& UserBranchPoint : GetCurrentBranchPoints())
    {
        if (UserBranchPoint.ClientChoice.GetChoiceType() != EConversationChoiceType::ServerOnly)
            GetCurrentUserChoices().Add(UserBranchPoint.ClientChoice);
    }

    if ((GetCurrentBranchPoints().Num() > 0 || GetScopeStack().Num() > 0) && GetCurrentUserChoices().Num() == 0)
    {
        FClientConversationOptionEntry DefaultChoice;
        DefaultChoice.GetChoiceText() = UKismetTextLibrary::Conv_StringToText(FString(TEXT("Continue")));
        DefaultChoice.GetChoiceType() = EConversationChoiceType::UserChoiceAvailable;
        GetCurrentUserChoices().Add(DefaultChoice);
    }
}

const FConversationBranchPoint* UConversationInstance::FindBranchPointFromClientChoice(const FConversationChoiceReference& InChoice) const
{
    for (const FConversationBranchPoint& BranchPoint : GetCurrentBranchPoints())
    {
        if (BranchPoint.ClientChoice.GetChoiceType() != EConversationChoiceType::ServerOnly && BranchPoint.ClientChoice == InChoice)
            return &BranchPoint;
    }

    return nullptr;
}

TArray<FGuid> UConversationInstance::DetermineBranches(const TArray<FGuid>& SourceList, EConversationRequirementResult MaximumRequirementResult)
{
    FConversationContext Context = FConversationContext::CreateServerContext(this, nullptr);

    TArray<FGuid> EnabledPaths;

    for (const FGuid& TestGUID : SourceList)
    {
        auto TaskNode = Context.ConversationRegistry ? Cast<UConversationTaskNode>(Context.ConversationRegistry->GetRuntimeNodeFromGUID(TestGUID, GetActiveConversationGraph())) : nullptr;

        if (TaskNode && (int64)TaskNode->CheckRequirements(Context) <= (int64)MaximumRequirementResult)
            EnabledPaths.Add(TestGUID);
    }

    return EnabledPaths;
}

void UConversationInstance::OnCurrentConversationNodeModified()
{
    FConversationContext AnonContext = FConversationContext::CreateServerContext(this, nullptr);
    auto TaskNode = Cast<UConversationTaskNode>(GetCurrentChoiceReference().NodeReference.TryToResolve(AnonContext));

    if (!TaskNode)
    {
        ServerAbortConversation();
        return;
    }

    FConversationContext Context = AnonContext.CreateChildContext(TaskNode);

    const FConversationTaskResult TaskResult = TaskNode->ExecuteTaskNodeWithSideEffects(Context);

    if (GetScopeStack().Num() > 0 && GetScopeStack()[GetScopeStack().Num() - 1].NodeReference.NodeGUID == TaskNode->GetNodeGuid())
        GetScopeStack().RemoveAt(GetScopeStack().Num() - 1);

    UpdateNextChoices(Context);

    switch (TaskResult.Type)
    {
    case EConversationTaskResultType::AbortConversation:
        ServerAbortConversation();
        break;
    case EConversationTaskResultType::AdvanceConversation:
        ServerAdvanceConversation(FAdvanceConversationRequest());
        break;
    case EConversationTaskResultType::AdvanceConversationWithChoice:
        ModifyCurrentConversationNode(TaskResult.AdvanceToChoice.Choice);
        break;
    case EConversationTaskResultType::PauseConversationAndSendClientChoices:
        PauseConversationAndSendClientChoices(Context, TaskResult.Message);
        break;
    case EConversationTaskResultType::ReturnToLastClientChoice:
        ReturnToLastClientChoice(Context);
        break;
    case EConversationTaskResultType::ReturnToCurrentClientChoice:
        ReturnToCurrentClientChoice(Context);
        break;
    case EConversationTaskResultType::ReturnToConversationStart:
        ReturnToStart(Context);
        break;
    default:
        break;
    }
}

FConversationParticipants& UConversationInstance::GetParticipants() const
{
    static auto Participants = StaticClass()->FindPropertyByName(FName(TEXT("Participants")));

    return *Participants->ContainerPtrToValuePtr<FConversationParticipants>((void*)this);
}

const UConversationDatabase* UConversationInstance::GetActiveConversationGraph() const
{
    static auto ActiveConversationGraph = StaticClass()->FindPropertyByName(FName(TEXT("ActiveConversationGraph")));

    return ActiveConversationGraph ? *ActiveConversationGraph->ContainerPtrToValuePtr<const UConversationDatabase*>((void*)this) : nullptr;
}

FGameplayTag& UConversationInstance::GetStartingEntryGameplayTag() const
{
    static auto Participants = StaticClass()->FindPropertyByName(FName(TEXT("Participants")));
    static auto ActiveConversationGraph = StaticClass()->FindPropertyByName(FName(TEXT("ActiveConversationGraph")));
    static auto LastProperty = ActiveConversationGraph ? ActiveConversationGraph : Participants;

    return *(FGameplayTag*)(LastProperty->ContainerPtrToValuePtr<uint8>((void*)this) + LastProperty->GetSize());
}

FConversationBranchPoint& UConversationInstance::GetStartingBranchPoint() const
{
    return *(FConversationBranchPoint*)(((uintptr_t)&GetStartingEntryGameplayTag() + FGameplayTag::GetTypeSize() + alignof(void*) - 1) & ~(uintptr_t)(alignof(void*) - 1));
}

FConversationBranchPoint& UConversationInstance::GetCurrentBranchPoint() const
{
    return *(FConversationBranchPoint*)((uint8*)&GetStartingBranchPoint() + FConversationBranchPoint::GetTypeSize());
}

TRuntimeSizedArray<UConversationInstance::FCheckpoint>& UConversationInstance::GetClientBranchPoints() const
{
    return *(TRuntimeSizedArray<FCheckpoint>*)((uint8*)&GetCurrentBranchPoint() + FConversationBranchPoint::GetTypeSize());
}

TArray<FConversationBranchPoint>& UConversationInstance::GetCurrentBranchPoints() const
{
    return *(TArray<FConversationBranchPoint>*)(&GetClientBranchPoints() + 1);
}

TArray<FClientConversationOptionEntry>& UConversationInstance::GetCurrentUserChoices() const
{
    static auto Participants = StaticClass()->FindPropertyByName(FName(TEXT("Participants")));

    if (Participants->GetOffset_ForInternal() == sizeof(UObject))
        return *(TArray<FClientConversationOptionEntry>*)(&GetCurrentBranchPoints() + 1);

    return *((TArray<FClientConversationOptionEntry>*)Participants->ContainerPtrToValuePtr<void>((void*)this) - 1);
}

TArray<FConversationChoiceReference>& UConversationInstance::GetScopeStack() const
{
    static auto Participants = StaticClass()->FindPropertyByName(FName(TEXT("Participants")));

    if (Participants->GetOffset_ForInternal() == sizeof(UObject))
        return *(TArray<FConversationChoiceReference>*)(&GetCurrentUserChoices() + 1);

    return *(TArray<FConversationChoiceReference>*)(&GetCurrentBranchPoints() + 1);
}

FRandomStream& UConversationInstance::GetConversationRNG() const
{
    return *(FRandomStream*)(&GetScopeStack() + 1);
}

bool& UConversationInstance::GetbConversationStarted() const
{
    return *(bool*)(&GetConversationRNG() + 1);
}
