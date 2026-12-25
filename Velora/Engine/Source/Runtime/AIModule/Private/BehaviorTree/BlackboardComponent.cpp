#include "pch.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UBlackboardComponent::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BlackboardComponent"));

    return Class;
}

template<>
bool UBlackboardComponent::GetValue<UBlackboardKeyType_Bool>(uint16 KeyID) const
{
    static auto GetValue = Anchor::Function<bool (*)(const UBlackboardComponent*, uint16)>(TEXT("UBlackboardComponent::GetValue<UBlackboardKeyType_Bool>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:GetValueAsBool"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return GetValue(this, KeyID);
}

template<>
uint8 UBlackboardComponent::GetValue<UBlackboardKeyType_Enum>(uint16 KeyID) const
{
    static auto GetValue = Anchor::Function<uint8 (*)(const UBlackboardComponent*, uint16)>(TEXT("UBlackboardComponent::GetValue<UBlackboardKeyType_Enum>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:GetValueAsEnum"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return GetValue(this, KeyID);
}

template<>
UObject* UBlackboardComponent::GetValue<UBlackboardKeyType_Object>(uint16 KeyID) const
{
    static auto GetValue = Anchor::Function<UObject* (*)(const UBlackboardComponent*, uint16)>(TEXT("UBlackboardComponent::GetValue<UBlackboardKeyType_Object>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:GetValueAsObject"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return GetValue(this, KeyID);
}

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Enum>(uint16 KeyID, uint8 Value)
{
    static auto SetValue = Anchor::Function<bool (*)(UBlackboardComponent*, uint16, uint8)>(TEXT("UBlackboardComponent::SetValue<UBlackboardKeyType_Enum>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsEnum"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return SetValue(this, KeyID, Value);
}

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Vector>(uint16 KeyID, FVector Value)
{
    static auto SetValue = Anchor::Function<bool (*)(UBlackboardComponent*, uint16, const TGameValue<FVector>&)>(TEXT("UBlackboardComponent::SetValue<UBlackboardKeyType_Vector>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsVector"))
        .Find("movzx edx, word ptr [r*]")
        .Find("call 0x*")
        .Target()
        .Get();

    return SetValue(this, KeyID, TGameValue<FVector>(Value));
}

void UBlackboardComponent::SetValueAsEnum(const FName& KeyName, uint8 EnumValue)
{
    static auto SetValueAsEnum = Anchor::Function<void (*)(UBlackboardComponent*, const FName&, uint8)>(TEXT("UBlackboardComponent::SetValueAsEnum"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsEnum"))
        .Get();

    SetValueAsEnum(this, KeyName, EnumValue);
}

uint16 UBlackboardComponent::GetKeyID(const FName& KeyName) const
{
    static auto BlackboardAsset = StaticClass()->FindPropertyByName(FName(TEXT("BlackboardAsset")));
    static auto GetKeyID = Anchor::Function<uint16* (*)(const UObject*, uint16*, const FName&, bool)>(TEXT("UBlackboardData::GetKeyID"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsEnum"))
        .Find("call 0x*; movzx edx, word ptr [r*]")
        .Target()
        .Get();

    uint16 KeyID = 0xFFFF;
    auto Asset = *BlackboardAsset->ContainerPtrToValuePtr<UObject*>(this);

    return Asset ? *GetKeyID(Asset, &KeyID, KeyName, false) : KeyID;
}

UBrainComponent* UBlackboardComponent::GetBrainComponent() const
{
    static auto BrainComp = StaticClass()->FindPropertyByName(FName(TEXT("BrainComp")));

    return *BrainComp->ContainerPtrToValuePtr<UBrainComponent*>(this);
}

FDelegateHandle UBlackboardComponent::RegisterObserver(uint16 KeyID, UObject* NotifyOwner, FOnBlackboardChangeNotification ObserverDelegate)
{
    static auto RegisterObserver = Anchor::Function<FDelegateHandle* (*)(UBlackboardComponent*, FDelegateHandle*, uint16, UObject*, FOnBlackboardChangeNotification&)>(TEXT("UBlackboardComponent::RegisterObserver"))
        .Virtual(TEXT("/Script/AIModule.Default__BTDecorator_Blackboard"), [](const Anchor::FCode& Entry) { return Entry.Is("mov rax, rcx; mov rcx, [rdx+0x*]; test rcx, rcx; jz 0x*; mov rdx, rax; jmp 0x*"); })
        .SlotShift(TEXT("/Script/AIModule.Default__BTDecorator_Blackboard"), -0x8)
        .Find("movzx ebx, word ptr [rcx+0x*]")
        .Find("call 0x*", 3)
        .Target()
        .Get();

    FDelegateHandle Handle;
    RegisterObserver(this, &Handle, KeyID, NotifyOwner, ObserverDelegate);

    return Handle;
}

void UBlackboardComponent::UnregisterObserversFrom(UObject* NotifyOwner)
{
    static auto UnregisterObserversFrom = Anchor::Function<int32 (*)(UBlackboardComponent*, UObject*)>(TEXT("UBlackboardComponent::UnregisterObserversFrom"))
        .Virtual(TEXT("/Script/AIModule.Default__BTDecorator_Blackboard"), [](const Anchor::FCode& Entry) { return Entry.Is("mov rax, rcx; mov rcx, [rdx+0x*]; test rcx, rcx; jz 0x*; mov rdx, rax; jmp 0x*"); })
        .Find("jmp 0x*")
        .Target()
        .Get();

    UnregisterObserversFrom(this, NotifyOwner);
}

UClass* UBlackboardKeyType_Enum::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BlackboardKeyType_Enum"));

    return Class;
}

UClass* UBlackboardKeyType_Float::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BlackboardKeyType_Float"));

    return Class;
}

UClass* UBlackboardKeyType_Vector::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BlackboardKeyType_Vector"));

    return Class;
}

UClass* UBlackboardKeyType_Object::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BlackboardKeyType_Object"));

    return Class;
}

UClass* UBlackboardKeyType_Bool::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.BlackboardKeyType_Bool"));

    return Class;
}

template<>
FVector UBlackboardComponent::GetValue<UBlackboardKeyType_Vector>(uint16 KeyID) const
{
    static auto GetValue = Anchor::Function<TGameValue<FVector>* (*)(const UBlackboardComponent*, TGameValue<FVector>*, uint16)>(TEXT("UBlackboardComponent::GetValue<UBlackboardKeyType_Vector>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:GetValueAsVector"))
        .Find("movzx *, word ptr [r*]")
        .Find("call 0x*")
        .Target()
        .Get();

    TGameValue<FVector> Value;

    return GetValue(this, &Value, KeyID)->Get();
}

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Bool>(uint16 KeyID, bool Value)
{
    static auto SetValue = Anchor::Function<bool (*)(UBlackboardComponent*, uint16, bool)>(TEXT("UBlackboardComponent::SetValue<UBlackboardKeyType_Bool>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsBool"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return SetValue(this, KeyID, Value);
}

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Float>(uint16 KeyID, float Value)
{
    static auto SetValue = Anchor::Function<bool (*)(UBlackboardComponent*, uint16, float)>(TEXT("UBlackboardComponent::SetValue<UBlackboardKeyType_Float>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsFloat"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return SetValue(this, KeyID, Value);
}

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Object>(uint16 KeyID, UObject* Value)
{
    static auto SetValue = Anchor::Function<bool (*)(UBlackboardComponent*, uint16, UObject*)>(TEXT("UBlackboardComponent::SetValue<UBlackboardKeyType_Object>"))
        .Native(TEXT("/Script/AIModule.BlackboardComponent:SetValueAsObject"))
        .Find("movzx edx, word ptr [r*]")
        .Find("jmp 0x*")
        .Target()
        .Get();

    return SetValue(this, KeyID, Value);
}

UClass* UBlackboardComponent::GetKeyType(uint16 KeyID) const
{
    static auto BlackboardAsset = StaticClass()->FindPropertyByName(FName(TEXT("BlackboardAsset")));
    static auto GetKeyType = Anchor::Function<UClass** (*)(const UObject*, UClass**, uint16)>(TEXT("UBlackboardData::GetKeyType"))
        .Virtual(TEXT("/Script/FortniteAIServer.Default__FortAthenaBTService_AIEvaluator"), [](const Anchor::FCode& Entry) { return Entry.Has("mov r8b, 0x1; mov r9b, 0x1; add rsp, 0x20"); })
        .FindEither("jmp [r*+0x*]", "mov r10, [r*+0x*]")
        .SlotShift(TEXT("/Script/FortniteAI.Default__FortAthenaAIEvaluator"), -0x10)
        .Find("mov [rsp+0x20], al")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*", 3)
        .Target()
        .Get();

    UClass* KeyType = nullptr;
    auto Asset = *BlackboardAsset->ContainerPtrToValuePtr<UObject*>(this);

    return Asset ? *GetKeyType(Asset, &KeyType, KeyID) : KeyType;
}
