#include "pch.h"
#include "Misc/Guid.h"
#include "Scanner.h"

FGuid FGuid::NewGuid()
{
    static auto CreateGuid = Anchor::Data<long (**)(FGuid*)>(TEXT("FPlatformMisc::CreateGuid"))
        .String(TEXT("FIX GUID FOR: %s"))
        .Find("lea rcx, [rsp+0x*]; mov [rsp+0x*], *; mov [rsp+0x*], *; call [0x*]")
        .Find("call [0x*]")
        .Target()
        .Or()
        .Exec(TEXT("/Script/Engine.KismetGuidLibrary:NewGuid"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("mov rcx, r*; call [0x*]")
        .Find("call [0x*]")
        .Target()
        .Optional()
        .Get();

    if (CreateGuid)
    {
        FGuid Result;
        (*CreateGuid)(&Result);

        return Result;
    }

    static auto NewGuid = Anchor::Function<FGuid* (*)(FGuid*)>(TEXT("FGuid::NewGuid"))
        .String(TEXT("FIX GUID FOR: %s"))
        .Find("lea rcx, [r*]; call 0x*; movups xmm0, [rax]")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Setting up analytics"))
        .Find("mov rdi, [rax+0x18]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Has("mov [rcx+0x8], rax; call [0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.KismetGuidLibrary:NewGuid"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Find("call 0x*")
        .Target()
        .Has("call [0x*]")
        .Or()
        .String(TEXT("FIX GUID FOR: %s"))
        .Call(3)
        .Has("call [0x*]")
        .Get();

    FGuid Result;
    NewGuid(&Result);

    return Result;
}
