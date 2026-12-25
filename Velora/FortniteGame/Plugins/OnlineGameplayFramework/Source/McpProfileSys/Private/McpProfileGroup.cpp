#include "pch.h"
#include "McpProfile.h"
#include "Scanner.h"
#include "Detour.h"

PATCH(UMcpProfileGroup, SendRequestNow, Anchor::Patch()
    .String(TEXT("FATAL: Should not be possible to issue dedicated server commands without WITH_SERVER_CODE"))
    .Start()
    .Find("test *, *; jz 0x*; sub *, 0x1; jz 0x*")
    .Optional()
    .Find("jz 0x*", 2)
    .BranchToLast("jz 0x*"))

PATCH(UMcpProfileGroup, SendRequestNow, Anchor::Patch()
    .String(TEXT("FATAL: Should not be possible to issue dedicated server commands without WITH_SERVER_CODE"))
    .Start()
    .CallSite()
    .Is("call 0x*; lea rdx, [*]; jmp 0x*")
    .Optional()
    .Last("sub *, 0x1; jz 0x*; sub *, 0x1; jz 0x*")
    .Find("jz 0x*")
    .BranchToNext("jz 0x*", 2))

PATCH(UMcpProfileGroup, SendRequestNow, Anchor::Patch()
    .String(TEXT("FATAL: Should not be possible to issue dedicated server commands without WITH_SERVER_CODE"))
    .Start()
    .CallSite()
    .Start()
    .CallSite()
    .Is("call 0x*; jmp 0x*")
    .Optional()
    .Last("sub *, 0x1; jz 0x*; sub *, 0x1; jz 0x*")
    .Find("jz 0x*")
    .BranchToNext("jz 0x*", 2))

PATCH(UMcpProfileGroup, SendRequestNow, Anchor::Patch()
    .String(TEXT("FATAL: Should not be possible to issue dedicated server commands without WITH_SERVER_CODE"))
    .Start()
    .CallSite()
    .Is("call 0x*; jmp 0x*")
    .Optional()
    .Last("sub *, 0x1; jz 0x*; sub *, 0x1; jz 0x*")
    .Find("jz 0x*")
    .BranchToNext("jz 0x*", 2))

void UMcpProfileGroup::SendRequestNow(const void* Request, EContextCredentials Context)
{
    DETOUR(UMcpProfileGroup, SendRequestNow, Anchor::Hook()
        .String(TEXT("errors.com.epicgames.mcpprofilegroup"))
        .Start()
        .Has("mov dl, 0x13; call 0x*; cmp e*, 0x3; jnbe 0x*; lea rax, [0x*]; movsxd rcx, dword ptr [rax+r*4]; add rcx, rax; jmp rcx")
        .Or()
        .String(TEXT("server_context_access_denied"), "movups *, [0x*]")
        .Start()
        .Has("cmp e*, 0x3; jnbe 0x*; lea rax, [0x*]; movsxd rcx, dword ptr [rax+r*4]; add rcx, rax; jmp rcx")
        .Optional()
        .Inline());

    Original(Request, Context == EContextCredentials::DedicatedServer ? EContextCredentials::Client : Context);
}
