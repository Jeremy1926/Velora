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
        .Pattern("40 53 48 83 EC 20 33 C0 48 8B D9 48 89 01 48 89 41 08 FF 15 ? ? ? ? 48 8B C3 48 83 C4 20 5B C3")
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
        .Or()
        .Pattern("56 48 83 EC 20 48 89 CE 0F 57 C0 0F 11 01 FF 15 ? ? ? ? 48 89 F0 48 83 C4 20 5E C3")
        .Get();

    FGuid Result;
    NewGuid(&Result);

    return Result;
}
