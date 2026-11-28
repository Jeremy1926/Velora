#pragma once

#include "Containers/Array.h"
#include "AnalyticsEventAttribute.h"

class IAnalyticsProvider
{
public:
    bool StartSession()
    {
        return StartSession(TArray<FAnalyticsEventAttribute>());
    }

    virtual bool StartSession(const TArray<FAnalyticsEventAttribute>& Attributes) = 0;

    virtual void EndSession() = 0;

    virtual FString GetSessionID() const = 0;

    virtual bool SetSessionID(const FString& InSessionID) = 0;
};
