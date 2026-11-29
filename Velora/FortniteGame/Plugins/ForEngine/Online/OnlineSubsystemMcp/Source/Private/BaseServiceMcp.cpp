#include "pch.h"
#include "BaseServiceMcp.h"
#include "CoreGlobals.h"
#include "Scanner.h"
#include "Detour.h"

FString FBaseServiceMcp::GetEOSAuth(const FUniqueNetId& UserId) const
{
    DETOUR(FBaseServiceMcp, GetEOSAuth, Anchor::Hook()
        .String(TEXT("Tried to set EOS auth header in %s but got empty token."))
        .Start()
        .Caller()
        .Find("call 0x*")
        .Target()
        .Has("call [rax+0x58]")
        .Optional()
        .Inline());

    auto EOSAuth = Original(UserId);

    if (!GIsServer || !EOSAuth.IsEmpty())
        return EOSAuth;

    static auto GetClientAuthTokenDelegate = Anchor::Optional<FString* (*)(const void*, FString*)>(TEXT("GetClientAuthTokenDelegate"))
        .String("UE::Online::FTextChatEOSInternal::DeleteConversation::<lambda_2>::operator ()")
        .Start()
        .Find("call 0x*", 2)
        .Target()
        .Has("call [rax+0x58]")
        .Is("mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; *; mov rdi, rdx; call 0x*")
        .Get();

    if (!GetClientAuthTokenDelegate)
    {
        auto HostUserId = GetHostUniqueId().GetUniqueNetId();

        return HostUserId && HostUserId != &UserId ? Original(*HostUserId) : EOSAuth;
    }

    FString ClientAuthToken;
    GetClientAuthTokenDelegate(nullptr, &ClientAuthToken);

    if (ClientAuthToken.IsEmpty())
        return EOSAuth;

    EOSAuth = TEXT("Bearer ");
    EOSAuth += ClientAuthToken;

    return EOSAuth;
}

FUniqueNetIdRepl& FBaseServiceMcp::GetHostUniqueId()
{
    static FUniqueNetIdRepl HostUniqueId;

    return HostUniqueId;
}
