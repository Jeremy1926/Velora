#include "pch.h"
#include "GameFramework/OnlineReplStructs.h"
#include "HAL/UnrealMemory.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

FUniqueNetIdRepl::FUniqueNetIdRepl()
{
    FMemory::Memzero(this, sizeof(FUniqueNetIdRepl));

    StaticStruct()->InitializeStruct(this);
}

FUniqueNetIdRepl::~FUniqueNetIdRepl()
{
    StaticStruct()->DestroyStruct(this);
}

FUniqueNetIdRepl& FUniqueNetIdRepl::operator=(const FUniqueNetIdRepl& Other)
{
    static auto CopyAssign = Anchor::Function<FUniqueNetIdRepl& (*)(FUniqueNetIdRepl*, const FUniqueNetIdRepl&)>(TEXT("FUniqueNetIdRepl::operator=(const FUniqueNetIdRepl&)"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerState:GetUniqueID"))
        .Find("xorps xmm0, xmm0; movups [*], xmm0")
        .Find("mov rcx, *; mov rdx, *; call 0x*")
        .Call()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerState:GetUniqueID"))
        .Call(2)
        .Get();

    return CopyAssign(this, Other);
}

bool FUniqueNetIdRepl::operator==(const FUniqueNetIdRepl& Other) const
{
    auto UniqueNetId = GetUniqueNetId();
    auto OtherUniqueNetId = Other.GetUniqueNetId();

    if (UniqueNetId && OtherUniqueNetId)
        return (**(bool (***)(const FUniqueNetId*, const FUniqueNetId*))UniqueNetId)(UniqueNetId, OtherUniqueNetId);

    return Data[0x18] && Data[0x18] == Other.Data[0x18] && *(const uint32*)(Data + 0x8) == *(const uint32*)(Other.Data + 0x8);
}

const FUniqueNetId* FUniqueNetIdRepl::GetUniqueNetId() const
{
    return Data[0x18] == 0 ? *(const FUniqueNetId* const*)(Data + 0x8) : nullptr;
}

UScriptStruct* FUniqueNetIdRepl::StaticStruct()
{
    static auto Struct = (UScriptStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.UniqueNetIdRepl"));

    return Struct;
}
