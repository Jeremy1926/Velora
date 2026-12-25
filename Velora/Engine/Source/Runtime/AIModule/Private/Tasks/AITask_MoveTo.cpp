#include "pch.h"
#include "Tasks/AITask_MoveTo.h"
#include "Scanner.h"

EPathFollowingResult::Type UAITask_MoveTo::GetMoveResult() const
{
    return *(const EPathFollowingResult::Type*)((const uint8*)this + GetMoveResultOffset());
}

bool UAITask_MoveTo::WasMovePartial() const
{
    static auto bIsPartial = Anchor::Offset(TEXT("FNavigationPath::bIsPartial"))
        .Exec(TEXT("/Script/NavigationSystem.NavigationPath:IsPartial"))
        .Find("mov al, [rax+0x*]; shr al, 0x2; and al, 0x1")
        .Disp();

    auto Path = *(const uint8* const*)((const uint8*)this + GetMoveResultOffset() - 2 * sizeof(void*));

    return Path && Path[bIsPartial] >> 2 & 1;
}

int32 UAITask_MoveTo::GetMoveResultOffset()
{
    static auto MoveResult = Anchor::Offset(TEXT("UAITask_MoveTo::MoveResult"))
        .Virtual(TEXT("/Script/AIModule.Default__BTTask_MoveTo"), [](const Anchor::FCode& Entry) { return Entry.Has("mov qword ptr [r8+0x*], 0x0; test byte ptr [rcx+0x*], 0x2"); })
        .SlotShift(TEXT("/Script/AIModule.Default__BTTask_MoveTo"), 0x8)
        .Find("cmp byte ptr [r14+0x*], 0x0")
        .Disp();

    return MoveResult;
}
