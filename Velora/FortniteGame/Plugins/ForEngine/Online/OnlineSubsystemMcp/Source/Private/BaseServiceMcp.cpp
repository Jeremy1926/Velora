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
        .Or()
        .String(TEXT("Tried to set EOS auth header in %s but got empty token."))
        .Start()
        .Reference("call 0x*; mov rcx, [rbx]; test rcx, rcx; jz 0x*; call 0x*; jmp 0x*")
        .Last("call 0x*")
        .Target()
        .Has("call [rax+0x30]; test al, al; jz 0x*; call 0x*")
        .Optional()
        .Inline());

    auto EOSAuth = Original(UserId);

    if (!GIsServer || !EOSAuth.IsEmpty())
        return EOSAuth;

    auto ClientAuthTokenDelegate = GetClientAuthTokenDelegate();

    if (!ClientAuthTokenDelegate)
        return GetHostEOSAuth();

    FString ClientAuthToken;
    ClientAuthTokenDelegate(nullptr, &ClientAuthToken);

    if (ClientAuthToken.IsEmpty())
        return EOSAuth;

    EOSAuth = TEXT("Bearer ");
    EOSAuth += ClientAuthToken;

    return EOSAuth;
}

void FBaseServiceMcp::CacheHostEOSAuth(const FUniqueNetIdRepl& HostUniqueId)
{
    auto HostUserId = HostUniqueId.GetUniqueNetId();
    auto GetEOSAuth = DetourAs<FString* (*)(const FBaseServiceMcp*, FString*, const FUniqueNetId*)>(DETOUR_ORIGINAL(FBaseServiceMcp, GetEOSAuth));

    if (!HostUserId || !GetEOSAuth || GetClientAuthTokenDelegate())
        return;

    GetEOSAuth(nullptr, &GetHostEOSAuth(), HostUserId);
}

FString& FBaseServiceMcp::GetHostEOSAuth()
{
    static FString HostEOSAuth;

    return HostEOSAuth;
}

FString* (*FBaseServiceMcp::GetClientAuthTokenDelegate())(const void*, FString*)
{
    static auto GetClientAuthTokenDelegate = Anchor::Optional<FString* (*)(const void*, FString*)>(TEXT("GetClientAuthTokenDelegate"))
        .String("UE::Online::FTextChatEOSInternal::DeleteConversation::<lambda_2>::operator ()")
        .Start()
        .Find("call 0x*", 2)
        .Target()
        .Has("call [rax+0x58]")
        .Is("mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; *; mov rdi, rdx; call 0x*")
        .Get();

    return GetClientAuthTokenDelegate;
}
