#pragma once

#include "Containers/Array.h"

class UScriptStruct;
class FUniqueNetId;

struct alignas(8) FUniqueNetIdRepl
{
    FUniqueNetIdRepl();

    FUniqueNetIdRepl(const FUniqueNetIdRepl&) = delete;

    ~FUniqueNetIdRepl();

    FUniqueNetIdRepl& operator=(const FUniqueNetIdRepl& Other);

    bool operator==(const FUniqueNetIdRepl& Other) const;

    const FUniqueNetId* GetUniqueNetId() const;

    static UScriptStruct* StaticStruct();

private:
    uint8 Data[0x30];
};
