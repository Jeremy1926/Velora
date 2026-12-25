#pragma once

#include "Components/ActorComponent.h"
#include "UObject/NameTypes.h"

class UBlackboardKeyType_Enum
{
public:
    typedef uint8 FDataType;
};

class UBlackboardComponent : public UActorComponent
{
public:
    template<class TDataClass>
    typename TDataClass::FDataType GetValue(uint16 KeyID) const;

    template<class TDataClass>
    bool SetValue(uint16 KeyID, typename TDataClass::FDataType Value);

    void SetValueAsEnum(const FName& KeyName, uint8 EnumValue);
};
