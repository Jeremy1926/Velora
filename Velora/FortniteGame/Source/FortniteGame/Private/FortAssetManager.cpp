#include "pch.h"
#include "FortAssetManager.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UFortAssetManager& UFortAssetManager::Get()
{
    static auto Get = Anchor::Function<UFortAssetManager& (*)()>(TEXT("UFortAssetManager::Get"))
        .Exec(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortGameData:GetPersonalXpBoost"))
        .Call()
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x10], rbx; push rdi; sub rsp, 0x70; mov rdi, [0x*]; test rdi, rdi; jz 0x*")
        .Pattern("4C 39 0C C8 75 ? 48 85 D2 0F 84 ? ? ? ? 48 8B C2 48 83 C4 70 5B C3 33 D2 EB")
        .Start()
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x18], rbx; mov [rsp+0x20], rsi; push rdi; sub rsp, 0x70; mov rdi, [0x*]; test rdi, rdi; jz 0x*")
        .Pattern("4C 39 0C C8 75 ? 48 85 D2 0F 84 ? ? ? ? 48 8B C2 48 83 C4 70 5B C3 33 D2 EB")
        .Start()
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Is("sub rsp, 0x*; mov rax, [0x*]; xor rax, rsp; mov [rsp+0x*], rax; call 0x*; test rax, rax; jnz 0x*")
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("add [*+0x20], *")
        .Find("call 0x*; mov rcx, [rax+0x*]; test rcx, rcx; j*z 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Call()
        .Get();

    return Get();
}

bool UFortAssetManager::HasInlinedGameDataGetters()
{
    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("add [*+0x20], *")
        .Find("call 0x*; mov rcx, [rax+0x*]; test rcx, rcx; j*z 0x*")
        .Get();

    return bInlined;
}

UObject* UFortAssetManager::LoadGameData(const UProperty* Handle)
{
    static auto LoadGameData = Anchor::Function<void (*)(UFortAssetManager*, UObject**)>(TEXT("UFortAssetManager::LoadGameData"))
        .Exec(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("add rdx, 0x*; mov rcx, rax; call 0x*; mov rcx, [r*+0x*]")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("add rdx, 0x*; mov rcx, r*; call 0x*; mov rcx, [r*+0x*]")
        .Call()
        .Get();

    auto GameData = Handle ? Handle->ContainerPtrToValuePtr<UObject*>(this) : nullptr;

    if (GameData && !*GameData)
        LoadGameData(this, GameData);

    return GameData ? *GameData : nullptr;
}

UFortGameData* UFortAssetManager::GetGameData()
{
    if (HasInlinedGameDataGetters())
    {
        static auto OverrideGameDataCommon = GetClass()->FindPropertyByName(FName(TEXT("OverrideGameDataCommon")));
        static auto GameDataCommon = GetClass()->FindPropertyByName(FName(TEXT("GameDataCommon")));

        if (auto GameData = OverrideGameDataCommon ? *OverrideGameDataCommon->ContainerPtrToValuePtr<UFortGameData*>(this) : nullptr)
            return GameData;

        return (UFortGameData*)LoadGameData(GameDataCommon);
    }

    static auto GetGameData = Anchor::Function<UFortGameData* (*)(UFortAssetManager*)>(TEXT("UFortAssetManager::GetGameData"))
        .Exec(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Find("mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortGameData:GetPersonalXpBoost"))
        .Call(2)
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Call(2)
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; sub rsp, 0x20; call 0x*; mov rsi, rax; lea rdi, [rax+0x*]")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x10], rbx; mov [rsp+0x18], rsi; push rdi; sub rsp, 0x20; call 0x*; mov rsi, rax; lea rdi, [rax+0x*]")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x10], rbx; mov [rsp+0x18], rsi; push rdi; sub rsp, 0x20; call 0x*; mov rdi, rax; test rax, rax; jz 0x*; lea rsi, [rdi+0x*]")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x10], rbx; push rdi; sub rsp, 0x70; mov rdi, [0x*]; test rdi, rdi; jz 0x*")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x18], rbx; mov [rsp+0x20], rsi; push rdi; sub rsp, 0x70; mov rdi, [0x*]; test rdi, rdi; jz 0x*")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; sub rsp, 0x20; call 0x*; mov rdi, rax; test rax, rax; jz 0x*; lea rsi, [rdi+0x*]")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; sub rsp, 0x20; call 0x*; test rax, rax; mov rdi, rax; jz 0x*; lea rsi, [rdi+0x*]")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x10], rbx; mov [rsp+0x18], rsi; push rdi; sub rsp, 0x20; call 0x*; lea rdi, [rax+0x*]; mov rsi, rax")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; sub rsp, 0x20; call 0x*; lea rdi, [rax+0x*]; mov rsi, rax")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("push rbx; sub rsp, 0x20; call 0x*; lea rbx, [rax+0x*]; cmp qword ptr [rbx], 0x0")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("push rbx; sub rsp, 0x20; call 0x*; test rax, rax; jz 0x*; lea rbx, [rax+0x*]; cmp qword ptr [rbx], 0x0")
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Call()
        .Is("mov [rsp+0x8], rbx; push rdi; sub rsp, 0x20; call 0x*; mov rdi, rax; mov rbx, [rax+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, rax; add rsp, 0x28; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortInventoryContext:GetResourceItemDefinition"))
        .Find("setnz *; add r*, r*")
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Find("mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetGameData(this);
}

UGameDataBR* UFortAssetManager::GetGameDataBR()
{
    if (HasInlinedGameDataGetters())
    {
        static auto GameDataBR = GetClass()->FindPropertyByName(FName(TEXT("GameDataBR")));

        return (UGameDataBR*)LoadGameData(GameDataBR);
    }

    static auto GetGameDataBR = Anchor::Function<UGameDataBR* (*)(UFortAssetManager*)>(TEXT("UFortAssetManager::GetGameDataBR"))
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; mov rcx, rax; call 0x*; lea rcx, [rax+0x*]")
        .Call(2)
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("test al, al; jz 0x*; call 0x*; mov dl, 0x1; lea rcx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("test al, al; jz 0x*; call 0x*; mov r8b, 0x1; mov dl, r8b; lea rcx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("test al, al; jz 0x*; call 0x*; lea rcx, [rax+0x*]; mov r8b, 0x1; mov dl, r8b")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Last("test al, al; jz 0x*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Call()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("InitializePlayerGameplayAbilities with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("test al, al; jz 0x*; call 0x*; lea rcx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s]  - with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("test al, al; jz 0x*; call 0x*; mov r8b, *; mov dl, 0x1; lea rcx, [rax+0x*]")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Or()
        .String(TEXT("[%s]  - with invalid PlayerStateOrProxy!"))
        .Start()
        .Find("test al, al; jz 0x*; call 0x*; mov *, [0x*]; mov r*, r*; lea rdx, [rax+0x*]; lea r*, [rdx+0x8]")
        .Find("call 0x*")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Get();

    return GetGameDataBR(this);
}

UGameDataCosmetics* UFortAssetManager::GetGameDataCosmetics()
{
    if (HasInlinedGameDataGetters())
    {
        static auto GameDataCosmetics = GetClass()->FindPropertyByName(FName(TEXT("GameDataCosmetics")));

        return (UGameDataCosmetics*)LoadGameData(GameDataCosmetics);
    }

    static auto GetGameDataCosmetics = Anchor::Function<UGameDataCosmetics* (*)(UFortAssetManager*)>(TEXT("UFortAssetManager::GetGameDataCosmetics"))
        .Native(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Call()
        .Find("jmp 0x*")
        .Target()
        .Has("mov *, [rcx+0x*]")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Call(2)
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Find("call 0x*; mov rcx, rax; add rsp, *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Has("mov *, [rcx+0x*]")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Call(2)
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Find("call 0x*; mov rcx, rax; add rsp, *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Has("lea rdi, [rcx+0x*]; mov rsi, rcx; cmp qword ptr [rdi], 0x0")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Find("call 0x*; mov rcx, rax; add rsp, *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Has("lea rbx, [rcx+0x*]; cmp qword ptr [rbx], 0x0")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Find("setnz *; add r*, r*")
        .Find("call 0x*; mov rcx, rax; call 0x*")
        .Call(2)
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Find("call 0x*; *; *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Has("lea rdi, [rcx+0x*]")
        .Has("cmp qword ptr [rdi], 0x0")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Is("push rbx; sub rsp, 0x20; call 0x*; lea rbx, [rax+0x*]; cmp qword ptr [rbx], 0x0")
        .Or()
        .Native(TEXT("/Script/FortniteGame.FortBannerUtilities:GetBannerColorCategoryName"))
        .Find("call 0x*; add rsp, *; mov rcx, rax; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Has("lea rbx, [rcx+0x*]; cmp qword ptr [rbx], 0x0")
        .Get();

    return GetGameDataCosmetics(this);
}

UObject* UFortAssetManager::GetAssetForPersistentName(const FString& PersistentName)
{
    static auto GetAssetForPersistentName = Anchor::Optional<UObject* (*)(UFortAssetManager*, const FString&)>(TEXT("UFortAssetManager::GetAssetForPersistentName"))
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("call 0x*; lea rdx, [rsp+0x*]; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (GetAssetForPersistentName)
        return GetAssetForPersistentName(this, PersistentName);

    struct FStringView
    {
        const TCHAR* DataPtr;
        int32 Size;
    };

    static auto GetAssetForPersistentNameView = Anchor::Function<UObject* (*)(UFortAssetManager*, const FStringView*)>(TEXT("UFortAssetManager::GetAssetForPersistentName(FStringView)"))
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; mov rcx, r8; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; *; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("mov rcx, rax; lea rdx, [rsp+0x*]; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; mov rcx, rax; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; *; *; mov rcx, rax; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; mov rcx, rax; *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; mov rcx, rax; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; mov rcx, rax; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("mov [rdx+0x8], ecx; mov rcx, rax; call 0x*; mov [r*], rax")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteUI.FortUIBlueprintFunctionLibrary:GetAssetFromTemplateId"))
        .Find("lea rdx, [rsp+0x*]; *; *; mov rcx, rax; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    const FStringView View{ *PersistentName, PersistentName.Len() };

    return GetAssetForPersistentNameView(this, &View);
}
