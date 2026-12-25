#pragma once

#include "UObject/Object.h"

namespace EPathFollowingResult
{
    enum Type : uint8
    {
        Success,
        Blocked,
        OffPath,
        Aborted,
        Skipped_DEPRECATED,
        Invalid,
    };
}

class UAITask_MoveTo : public UObject
{
public:
    EPathFollowingResult::Type GetMoveResult() const;

    bool WasMovePartial() const;

private:
    static int32 GetMoveResultOffset();
};
