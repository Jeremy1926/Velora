#include "pch.h"
#include "Logging/LogMacros.h"
#include "Scanner.h"

#pragma warning(disable: 4074)
#pragma init_seg(compiler)

static auto LogfWide = Anchor::Optional<void (*)(const ANSICHAR*, int32, const FName&, ELogVerbosity::Type, const TCHAR*, va_list)>(TEXT("FMsg::LogV"))
    .String(TEXT("AddClientConnection: Added client connection: %s"))
    .Find("lea rdx, [0x*]; mov r8, r*; call 0x*")
    .Find("call 0x*")
    .Target()
    .Is("sub rsp, 0x48; lea rax, [rsp+0x68]; mov [rax], r9")
    .Call()
    .Get();

static auto LogfNarrow = Anchor::Optional<void (*)(const ANSICHAR*, const void*, const ANSICHAR*, ELogVerbosity::Type, va_list, va_list)>(TEXT("FMsg::LogV"))
    .String(TEXT("AddClientConnection: Added client connection: %s"))
    .Find("lea r8, [rsp+0x*]; call 0x*")
    .Find("call 0x*")
    .Target()
    .Is("sub rsp, 0x38; lea rax, [rsp+0x58]; mov [rax], r9")
    .Call()
    .Get();

static void LogfWithArguments(const ANSICHAR* File, int32 Line, const FName& Category, ELogVerbosity::Type Verbosity, const TCHAR* Fmt, ...)
{
    va_list Arguments;
    va_start(Arguments, Fmt);

    if (LogfWide)
    {
        LogfWide(File, Line, Category, Verbosity, Fmt, Arguments);
        va_end(Arguments);

        return;
    }

    TCHAR Message[4096];
    _vsnwprintf_s(Message, _TRUNCATE, Fmt, Arguments);
    va_end(Arguments);

    struct
    {
        ELogVerbosity::Type Verbosity;
        bool DebugBreakOnLog;
        uint8 DefaultVerbosity;
        ELogVerbosity::Type CompileTimeVerbosity;
        NAME_INDEX CategoryName;
    } GameCategory { Verbosity, false, (uint8)Verbosity, Verbosity, *(const NAME_INDEX*)&Category };

    const TCHAR* Text[] = { Message };
    LogfNarrow("", &GameCategory, "%ls", Verbosity, (va_list)Text, (va_list)Text);
}

decltype(FMsg::Logf_Internal) FMsg::Logf_Internal = LogfWide || LogfNarrow ? &LogfWithArguments : Anchor::Function<decltype(FMsg::Logf_Internal)>(TEXT("FMsg::Logf_Internal"))
    .String(TEXT("AddClientConnection: Added client connection: %s"))
    .Call()
    .Is("sub rsp, *; mov rax, [r9]; lea r8, [0x*]")
    .Find("call 0x*")
    .Target()
    .Or()
    .String(TEXT("AddClientConnection: Added client connection: %s"))
    .Call()
    .Is("mov [rsp+0x10], rdx; mov [rsp+0x18], r8; mov [rsp+0x20], r9")
    .String(TEXT("Script Msg: %s"))
    .Find("call 0x*")
    .Target()
    .Or()
    .String(TEXT("AddClientConnection: Added client connection: %s"))
    .Call()
    .Is("mov rax, rsp; mov [rax+0x10], rdx; mov [rax+0x18], r8; mov [rax+0x20], r9")
    .String(TEXT("Script Msg: %s"))
    .Find("call 0x*")
    .Target()
    .Or()
    .String(TEXT("Script Msg: %s"))
    .Find("call 0x*")
    .Target()
    .Is("mov r11, rsp; *; lea rax, [r11+0x30]")
    .Or()
    .String(TEXT("AddClientConnection: Added client connection: %s"))
    .Call()
    .Get();
