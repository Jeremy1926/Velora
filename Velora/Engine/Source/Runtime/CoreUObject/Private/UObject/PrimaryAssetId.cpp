#include "pch.h"
#include "UObject/PrimaryAssetId.h"
#include "Scanner.h"

FPrimaryAssetId FPrimaryAssetId::ParseTypeAndName(const FString& TypeAndName)
{
    static auto ParseTypeAndName = Anchor::Optional<TGameValue<FPrimaryAssetId>* (*)(TGameValue<FPrimaryAssetId>*, const FString&)>(TEXT("FPrimaryAssetId::ParseTypeAndName"))
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("call 0x*; lea rdx, [rsp+0x*]; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Get();

    TGameValue<FPrimaryAssetId> Result;

    if (ParseTypeAndName)
    {
        ParseTypeAndName(&Result, TypeAndName);

        return Result.Get();
    }

    static auto ParseTypeAndNameView = Anchor::Function<TGameValue<FPrimaryAssetId>* (*)(TGameValue<FPrimaryAssetId>*, const TCHAR*, int32)>(TEXT("FPrimaryAssetId::ParseTypeAndName(FStringView)"))
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; mov rcx, r8; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; *; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("mov rcx, rax; lea rdx, [rsp+0x*]; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; mov rcx, rax; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; *; *; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; mov rcx, rax; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; mov rcx, rax; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("sbb r*, 0xffffffffffffffff; mov [r*+0x20], r*")
        .Find("call 0x*", 2)
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("66 83 38 3A 74 ? FF C7 48 83 C0 02 3B FE 72 ? 83 21 00 83 61 04 00")
        .Start()
        .Or()
        .Pattern("66 83 38 3A 74 ? FF C7 48 83 E8 FE 3B FE 72 ? 83 21 00 83 61 04 00")
        .Start()
        .Get();

    ParseTypeAndNameView(&Result, *TypeAndName, TypeAndName.Len());

    return Result.Get();
}
