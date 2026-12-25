#pragma once

#include "Components/ActorComponent.h"
#include "Delegates/Delegate.h"
#include "Math/Vector.h"
#include "UObject/NameTypes.h"

class UBlackboardComponent;
class UBrainComponent;

enum class EBlackboardNotificationResult : uint8
{
    RemoveObserver,
    ContinueObserving,
};

typedef TDelegate<EBlackboardNotificationResult(const UBlackboardComponent&, uint16)> FOnBlackboardChangeNotification;

class UBlackboardKeyType_Bool
{
public:
    typedef bool FDataType;

    static UClass* StaticClass();
};

class UBlackboardKeyType_Enum
{
public:
    typedef uint8 FDataType;

    static UClass* StaticClass();
};

class UBlackboardKeyType_Float
{
public:
    typedef float FDataType;

    static UClass* StaticClass();
};

class UBlackboardKeyType_Object
{
public:
    typedef UObject* FDataType;

    static UClass* StaticClass();
};

class UBlackboardKeyType_Vector
{
public:
    typedef FVector FDataType;

    static UClass* StaticClass();
};

class UBlackboardComponent : public UActorComponent
{
public:
    static UClass* StaticClass();

    template<class TDataClass>
    typename TDataClass::FDataType GetValue(uint16 KeyID) const;

    template<class TDataClass>
    bool SetValue(uint16 KeyID, typename TDataClass::FDataType Value);

    void SetValueAsEnum(const FName& KeyName, uint8 EnumValue);

    uint16 GetKeyID(const FName& KeyName) const;

    template<class TDataClass>
    uint16 GetKeyID(const FName& KeyName) const
    {
        const uint16 KeyID = GetKeyID(KeyName);

        return KeyID != 0xFFFF && GetKeyType(KeyID) == TDataClass::StaticClass() ? KeyID : 0xFFFF;
    }

    UClass* GetKeyType(uint16 KeyID) const;

    UBrainComponent* GetBrainComponent() const;

    FDelegateHandle RegisterObserver(uint16 KeyID, UObject* NotifyOwner, FOnBlackboardChangeNotification ObserverDelegate);

    void UnregisterObserversFrom(UObject* NotifyOwner);
};

template<>
bool UBlackboardComponent::GetValue<UBlackboardKeyType_Bool>(uint16 KeyID) const;

template<>
uint8 UBlackboardComponent::GetValue<UBlackboardKeyType_Enum>(uint16 KeyID) const;

template<>
UObject* UBlackboardComponent::GetValue<UBlackboardKeyType_Object>(uint16 KeyID) const;

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Enum>(uint16 KeyID, uint8 Value);

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Vector>(uint16 KeyID, FVector Value);

template<>
FVector UBlackboardComponent::GetValue<UBlackboardKeyType_Vector>(uint16 KeyID) const;

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Bool>(uint16 KeyID, bool Value);

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Float>(uint16 KeyID, float Value);

template<>
bool UBlackboardComponent::SetValue<UBlackboardKeyType_Object>(uint16 KeyID, UObject* Value);
