#include "pch.h"
#include "BaseServiceMcp.h"
#include "CoreGlobals.h"
#include "HAL/IConsoleManager.h"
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

    auto QueryLockerOnClientWhenPlayerRegistered = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.Cosmetics.LoadoutSubsystem.QueryLockerOnClientWhenPlayerRegistered"));

    if (!QueryLockerOnClientWhenPlayerRegistered || !QueryLockerOnClientWhenPlayerRegistered->GetInt())
        return EOSAuth;

    static auto GetClientAuthTokenDelegate = Anchor::Function<FString* (*)(const void*, FString*)>(TEXT("GetClientAuthTokenDelegate"))
        .String("UE::Online::FTextChatEOSInternal::DeleteConversation::<lambda_2>::operator ()")
        .Start()
        .Find("call 0x*", 2)
        .Target()
        .Has("call [rax+0x58]")
        .Get();

    FString ClientAuthToken;
    GetClientAuthTokenDelegate(nullptr, &ClientAuthToken);

    if (ClientAuthToken.IsEmpty())
        return EOSAuth;

    EOSAuth = TEXT("Bearer ");
    EOSAuth += ClientAuthToken;

    return EOSAuth;
}
