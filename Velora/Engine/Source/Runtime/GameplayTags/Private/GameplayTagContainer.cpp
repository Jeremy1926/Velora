#include "pch.h"
#include "GameplayTagContainer.h"
#include "GameplayTagsManager.h"
#include "Scanner.h"

FGameplayTag FGameplayTag::RequestGameplayTag(FName TagName, bool ErrorIfNotFound)
{
    return UGameplayTagsManager::Get().RequestGameplayTag(TagName, ErrorIfNotFound);
}

FString FGameplayTagContainer::ToStringSimple(bool bQuoted) const
{
    FString RetString;

    for (int i = 0; i < GameplayTags.Num(); ++i)
    {
        if (bQuoted)
        {
            RetString += TEXT("\"");
        }

        RetString += GameplayTags[i].ToString();

        if (bQuoted)
        {
            RetString += TEXT("\"");
        }

        if (i < GameplayTags.Num() - 1)
        {
            RetString += TEXT(", ");
        }
    }

    return RetString;
}

FString FGameplayTagContainer::ToString() const
{
    static auto ToString = Anchor::Optional<FString* (*)(const FGameplayTagContainer*, FString*)>(TEXT("FGameplayTagContainer::ToString"))
        .String(TEXT("ability tag: %s"))
        .Last("lea rcx, [r*+0x*]; lea rdx, [rsp+0x*]; call 0x*; cmp dword ptr [rax+0x8], 0x0")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortConversationTaskNode:GetDisplayAssetForChoice"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode"), 0x10)
        .Find("cmp [*+0x20], *; jle 0x*; lea rcx, [*+0x18]; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortConversationTaskNode:GetDisplayAssetForChoice"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode"), 0x10)
        .Find("cmp [*+0x*], *; jle 0x*; lea rcx, [*+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortConversationTaskNode:GetDisplayAssetForChoice"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode"), 0x10)
        .Find("cmp [*+0x*], *; jle 0x*; lea rdx, [rbp-0x*]; lea rcx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortConversationTaskNode:GetDisplayAssetForChoice"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode"), 0x10)
        .Find("xor r14d, r14d; mov r15d, 0x8; cmp [*+0x*], *; lea *, [*+0x*]; jle 0x*; lea rdx, [rbp-0x*]; lea rcx, [*+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortConversationTaskNode:GetDisplayAssetForChoice"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode"), 0x10)
        .Find("mov r15d, 0x8; xor r14d, r14d; cmp [*+0x*], *; lea *, [*+0x*]; jle 0x*; lea rcx, [*+0x*]; lea rdx, [rbp-0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    FString Result;

    if (ToString)
        ToString(this, &Result);

    return Result;
}

void FGameplayTagContainer::AppendTags(FGameplayTagContainer const& Other)
{
    for (const FGameplayTag& OtherTag : Other.GameplayTags)
    {
        if (!GameplayTags.Contains(OtherTag))
            GameplayTags.Add(OtherTag);
    }

    for (const FGameplayTag& OtherTag : Other.ParentTags)
    {
        if (!ParentTags.Contains(OtherTag))
            ParentTags.Add(OtherTag);
    }
}

void FGameplayTagContainer::AddTag(const FGameplayTag& TagToAdd)
{
    static auto AddTag = Anchor::Function<void (*)(FGameplayTagContainer*, const FGameplayTag&)>(TEXT("FGameplayTagContainer::AddTag"))
        .String(TEXT("STAT_FGameplayTagContainer_AddTag"), "lea rax, [0x*]; mov rdi, rcx")
        .Start()
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortProjectileBase:AddTagToDefaultTags"))
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:AddGameplayTag"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Or()
        .Pattern("48 89 5C 24 08 48 89 6C 24 18 48 89 74 24 20 57 48 83 EC 20 33 F6 48 8D 05 ? ? ? ? 8B DE 48 8B FA 38 1D ? ? ? ? 48 8B E9 48 0F 45 D8")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:AddGameplayTag"))
        .Call()
        .Get();

    AddTag(this, TagToAdd);
}

FGameplayTagQuery::FGameplayTagQuery()
    : TokenStreamVersion(EGameplayTagQueryStreamVersion::LatestVersion)
{
}

void FGameplayTagQuery::Build(FGameplayTagQueryExpression& RootQueryExpr, FString InUserDescription)
{
    TokenStreamVersion = EGameplayTagQueryStreamVersion::LatestVersion;
    UserDescription = InUserDescription;

    QueryTokenStream.Reset(128);
    TagDictionary.Reset();

    QueryTokenStream.Add(EGameplayTagQueryStreamVersion::LatestVersion);

    QueryTokenStream.Add(1);
    RootQueryExpr.EmitTokens(QueryTokenStream, TagDictionary);
}

FGameplayTagQuery FGameplayTagQuery::BuildQuery(FGameplayTagQueryExpression& RootQueryExpr, FString InDescription)
{
    FGameplayTagQuery Q;
    Q.Build(RootQueryExpr, InDescription);
    return Q;
}

bool FGameplayTagQuery::Matches(const FGameplayTagContainer& Tags) const
{
    static auto QueryMatches = Anchor::Optional<bool (*)(const FGameplayTagQuery*, const FGameplayTagContainer&)>(TEXT("FGameplayTagQuery::Matches"))
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; sub rsp, 0x*; mov [rax-0x*], rcx*")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; sub rsp, 0x*; xor ebx, ebx; mov rdi, rdx; mov r8, rcx; cmp [rcx+0x20], ebx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; add rsp, *; mov rdi, rdx; xor ebx, ebx; cmp [rcx+0x20], ebx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("sub rsp, 0x*; call 0x*; xor r8d, r8d; test al, al; jz 0x*; xor al, al; jmp 0x*; mov [rsp+0x20], rcx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; sub rsp, 0x*; xor ebx, ebx; mov r8, rcx; mov rdi, rdx; cmp [rcx+0x20], ebx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; add rsp, *; xor ebx, ebx; cmp [rcx+0x20], ebx; mov rdi, rdx; mov r8, rcx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; sub rsp, 0x*; xor ebx, ebx; mov rdi, rdx; cmp [rcx+0x20], ebx; mov r8, rcx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; sub rsp, 0x*; mov rdi, rdx; xor ebx, ebx; cmp [rcx+0x20], ebx; mov r8, rcx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; add rsp, *; mov rdi, rdx; xor ebx, ebx; mov r8, rcx; cmp [rcx+0x20], ebx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; sub rsp, 0x*; mov rdi, rdx; xor ebx, ebx; cmp [rcx+0x20], ebx; jz 0x*; mov [rax-0x*], rcx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; sub rsp, 0x*; xor ebx, ebx; cmp [rcx+0x20], ebx; mov rdi, rdx; jz 0x*; mov [rax-0x*], rcx")
        .Or()
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Is("mov rax, rsp; mov [rax+0x*], rbx; push rdi; *; xor ebx, ebx; mov rdi, rdx; cmp [rcx+0x20], ebx; jz 0x*; mov [rax-0x*], rcx")
        .Get();

    if (QueryMatches)
        return QueryMatches(this, Tags);

    struct FQueryEvaluator
    {
        const FGameplayTagQuery& Query;
        int32 CurStreamIdx = 0;
        int32 Version = 0;
        bool bReadError = false;
    };

    static auto Eval = Anchor::Optional<bool (*)(FQueryEvaluator*, const FGameplayTagContainer&)>(TEXT("FQueryEvaluator::Eval"))
        .Exec(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Find("mov [rcx], rdx; mov qword ptr [rcx+0x8], 0x0; mov byte ptr [rcx+0x10], 0x0; mov rdx, r*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    if (Eval)
    {
        if (IsEmpty())
            return false;

        FQueryEvaluator Evaluator{ *this };

        return Eval(&Evaluator, Tags);
    }

    static auto DoesContainerMatchTagQuery = Anchor::Function<bool (*)(const FGameplayTagContainer&, const FGameplayTagQuery&)>(TEXT("UBlueprintGameplayTagLibrary::DoesContainerMatchTagQuery"))
        .Native(TEXT("/Script/GameplayTags.BlueprintGameplayTagLibrary:DoesContainerMatchTagQuery"))
        .Get();

    return DoesContainerMatchTagQuery(Tags, *this);
}

FGameplayTagQuery FGameplayTagQuery::MakeQuery_MatchTag(FGameplayTag const& InTag)
{
    return FGameplayTagQuery::BuildQuery
    (
        FGameplayTagQueryExpression()
        .AllTagsMatch()
        .AddTag(InTag)
    );
}

void FGameplayTagQueryExpression::EmitTokens(TArray<uint8>& TokenStream, TArray<FGameplayTag>& TagDictionary) const
{
    TokenStream.Add(ExprType);

    switch (ExprType)
    {
    case EGameplayTagQueryExprType::AnyTagsMatch:
    case EGameplayTagQueryExprType::AllTagsMatch:
    case EGameplayTagQueryExprType::NoTagsMatch:
    {
        uint8 NumTags = (uint8)TagSet.Num();
        TokenStream.Add(NumTags);

        for (const FGameplayTag& Tag : TagSet)
        {
            int32 TagIdx = TagDictionary.AddUnique(Tag);
            TokenStream.Add((uint8)TagIdx);
        }
    }
    break;

    case EGameplayTagQueryExprType::AnyExprMatch:
    case EGameplayTagQueryExprType::AllExprMatch:
    case EGameplayTagQueryExprType::NoExprMatch:
    {
        uint8 NumExprs = (uint8)ExprSet.Num();
        TokenStream.Add(NumExprs);

        for (auto& E : ExprSet)
        {
            E.EmitTokens(TokenStream, TagDictionary);
        }
    }
    break;
    default:
        break;
    }
}
