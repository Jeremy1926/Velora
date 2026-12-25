#include "pch.h"
#include "Athena/AI/FortControllerComponent_AISprint.h"
#include "Scanner.h"

void UFortControllerComponent_AISprint::AddSprintRequester(UObject* Requester)
{
    auto& SprintRequesters = GetSprintRequesters();

    for (auto& SprintRequester : SprintRequesters)
    {
        if (SprintRequester.Get() == Requester)
            return;
    }

    SprintRequesters.Add(Requester);
    UpdateSprint();
}

void UFortControllerComponent_AISprint::RemoveSprintRequester(UObject* Requester)
{
    auto& SprintRequesters = GetSprintRequesters();

    for (int32 Index = SprintRequesters.Num() - 1; Index >= 0; Index--)
    {
        if (SprintRequesters[Index].Get() == Requester)
            SprintRequesters.RemoveAt(Index);
    }
}

void UFortControllerComponent_AISprint::UpdateSprint()
{
    static auto UpdateSprint = Anchor::Function<void (*)(UFortControllerComponent_AISprint*)>(TEXT("UFortControllerComponent_AISprint::UpdateSprint"))
        .Virtual(TEXT("/Script/FortniteAI.Default__FortControllerComponent_AISprint"), [](const Anchor::FCode& Entry) { return Entry.Has("mov dword ptr [r*+0x*], 0x0; mov rcx, r*; add rsp, 0x30; pop r*; jmp 0x*"); })
        .Find("mov rcx, r*; add rsp, 0x30; pop r*; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Get();

    UpdateSprint(this);
}

TArray<TWeakObjectPtr<UObject>>& UFortControllerComponent_AISprint::GetSprintRequesters()
{
    static auto SprintRequesters = Anchor::Offset(TEXT("UFortControllerComponent_AISprint::SprintRequesters"))
        .Exec(TEXT("/Script/FortniteGame.FortPawn:OnRep_MovingEmote"))
        .FindEither("jmp [r*+0x*]", "call [r*+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortPlayerPawn"))
        .Find("call 0x*")
        .Target()
        .Find("call 0x*; xor edi, edi; cmp eax, 0x3")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("mov r*, [rcx+0x*]")
        .Disp();

    return *(TArray<TWeakObjectPtr<UObject>>*)((uint8*)this + SprintRequesters);
}
