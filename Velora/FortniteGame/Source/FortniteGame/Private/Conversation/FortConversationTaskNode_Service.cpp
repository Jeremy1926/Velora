#include "pch.h"
#include "Conversation/FortConversationTaskNode_Service.h"
#include "Conversation/FortConversationContextLibrary.h"
#include "FortKismetLibrary.h"
#include "Items/FortWorldItemDefinition.h"
#include "Player/FortPlayerController.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortConversationTaskNode_Service::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortConversationTaskNode_Service"));

    return Class;
}

UFortWorldItemDefinition* UFortConversationTaskNode_Service::GetResourceCurrency() const
{
    static auto ResourceCurrency = StaticClass()->FindPropertyByName(FName(TEXT("ResourceCurrency")));

    return *ResourceCurrency->ContainerPtrToValuePtr<UFortWorldItemDefinition*>(this);
}

const TArray<UCurveTable*>& UFortConversationTaskNode_Service::GetPricingTables() const
{
    static auto PricingTables = StaticClass()->FindPropertyByName(FName(TEXT("PricingTables")));

    return *PricingTables->ContainerPtrToValuePtr<TArray<UCurveTable*>>(this);
}

TOptional<int32> UFortConversationTaskNode_Service::FindServicePrice(const FConversationContext& Context, FName PricingRowKey, int32 PricingColumn) const
{
    static auto bTakesContext = Anchor::Exists()
        .String(TEXT("UFortConversationTaskNode_Service::FindBaseServicePrice"))
        .Start()
        .FindCall(Scanner::Native(TEXT("/Script/FortniteGame.FortConversationContextLibrary:GetParticipantComponentNPC")).Get())
        .Get();
    static auto FindServicePrice = Anchor::Function<TOptional<int32>* (*)(const UFortConversationTaskNode_Service*, TOptional<int32>*, FName, int32)>(TEXT("UFortConversationTaskNode_Service::FindServicePrice"))
        .String(TEXT("UFortConversationTaskNode_Service::FindServicePrice"))
        .Start()
        .Or()
        .String(TEXT("UFortConversationTaskNode_Service::FindBaseServicePrice"))
        .Start()
        .Get();

    TOptional<int32> Price;

    if (bTakesContext)
        ((TOptional<int32>* (*)(const UFortConversationTaskNode_Service*, TOptional<int32>*, const FConversationContext&, FName, int32))FindServicePrice)(this, &Price, Context, PricingRowKey, PricingColumn);
    else
        FindServicePrice(this, &Price, PricingRowKey, PricingColumn);

    static auto AdjustServicePrice = Anchor::VirtualFunction<int32 (*)(const UFortConversationTaskNode_Service*, const FConversationContext&, int32)>(TEXT("UFortConversationTaskNode_Service::AdjustServicePrice"))
        .Native(TEXT("/Script/FortniteGame.FortConversationTaskNode_DataDrivenService:GetServicePrice"))
        .Find("call [*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_Service"), "mov eax, r8d; ret*")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortConversationTaskNode_DataDrivenService:GetServicePrice"))
        .Find("setnz *; add [*+0x20], *")
        .Find("call [*+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_Service"), "mov eax, r8d; ret*")
        .Or()
        .String(TEXT("UFortConversationTaskNode_Service::FindBaseServicePrice"))
        .Start()
        .Reference("call 0x*; cmp byte ptr [rsp+0x*], 0x0; jz 0x*")
        .Find("mov r9, [r8+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_Service"), "mov eax, r8d; ret*")
        .Or()
        .String(TEXT("UFortConversationTaskNode_Service::FindBaseServicePrice"))
        .Start()
        .Reference("call 0x*; cmp byte ptr [rsp+0x*], 0x0; jz 0x*")
        .Find("call [rax+0x*]")
        .IsVirtual(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_Service"), "mov eax, r8d; ret*")
        .Optional()
        .Get();

    if (AdjustServicePrice && Price.IsSet())
        Price.Value = AdjustServicePrice(this, Context, Price.GetValue());

    return Price;
}

bool UFortConversationTaskNode_Service::CanPlayerAffordPrice(const FConversationContext& Context, const TOptional<int32>& Price) const
{
    static auto CanPlayerAffordPriceByValue = Anchor::Optional<bool (*)(const UFortConversationTaskNode_Service*, const FConversationContext&, TOptional<int32>)>(TEXT("UFortConversationTaskNode_Service::CanPlayerAffordPrice"))
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_UpgradeItem"), 0)
        .Find("mov r8, [*]; mov rcx, *; mov rdx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Get();

    if (CanPlayerAffordPriceByValue)
        return CanPlayerAffordPriceByValue(this, Context, Price);

    static auto CanPlayerAffordPrice = Anchor::Function<bool (*)(const UFortConversationTaskNode_Service*, const FConversationContext&, TOptional<int32>*)>(TEXT("UFortConversationTaskNode_Service::CanPlayerAffordPrice"))
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_UpgradeItem"), 0)
        .Find("lea r8, [rsp+0x*]; mov rdx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_DataDrivenService"), 0)
        .Find("call 0x*; test al, al; jnz 0x*; mov al, bl; jmp 0x*; mov rdx, rsi; mov rcx, rdi; call 0x*; test rax, rax")
        .Target()
        .Or()
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_DataDrivenService"), 0)
        .Find("call 0x*; test al, al; jnz 0x*; mov *, 0x1; jmp 0x*; mov rdx, *; mov rcx, *; call 0x*; test rax, rax")
        .Target()
        .Or()
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_DataDrivenService"), 0)
        .Find("call 0x*; test al, al; jnz 0x*; mov *, 0x1; jmp 0x*; mov rcx, *; mov rdx, *; call 0x*; test rax, rax")
        .Target()
        .Or()
        .Exec(TEXT("/Script/CommonDialogueRuntime.ConversationTaskNode:IsRequirementSatisfied"))
        .Find("call [*+0x*]")
        .SlotShift(TEXT("/Script/FortniteGame.Default__FortConversationTaskNode_UpgradeItem"), 0)
        .Find("lea r8, [rsp+0x*]; mov rcx, *; mov rdx, *; call 0x*; test al, al")
        .Find("call 0x*")
        .Target()
        .Get();

    TOptional<int32> InPrice = Price;

    return CanPlayerAffordPrice(this, Context, &InPrice);
}

bool UFortConversationTaskNode_Service::PayPrice(const FConversationContext& Context, const TOptional<int32>& Price) const
{
    if (!CanPlayerAffordPrice(Context, Price))
        return false;

    if (Price.GetValue() > 0)
        UFortKismetLibrary::K2_RemoveItemFromPlayer(UFortConversationContextLibrary::GetParticipantPlayerController(Context), GetResourceCurrency(), Price.GetValue(), true);

    return true;
}
