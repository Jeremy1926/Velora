#pragma once

#include "Containers/UnrealString.h"
#include "UObject/NameTypes.h"

class UObject;

struct FSoftObjectPath
{
public:
    FSoftObjectPath();

    FSoftObjectPath(const FSoftObjectPath& Other);

    ~FSoftObjectPath();

    FSoftObjectPath& operator=(const FSoftObjectPath& Other);

    FORCEINLINE bool IsValid() const
    {
        return AssetPathName != NAME_None;
    }

    FString GetSubPathString() const;

    FName GetAssetFName() const;

    FString GetAssetPathString() const;

    FString ToString() const;

    FString GetLongPackageName() const;

    UObject* TryLoad() const;

    FORCEINLINE void Reset()
    {
        *this = FSoftObjectPath();
    }

    static FSoftObjectPath GetOrCreateIDForObject(const UObject* Object);

    static int32 GetCurrentTag();

private:
    static bool HasUtf8SubPath();

    static bool HasInlineSubPath();

    FORCEINLINE bool IsSubPathAllocated() const
    {
        return !HasInlineSubPath() || SubPathString[sizeof(SubPathString) - 1] >= 0x40;
    }

    void FreeSubPath();

    FName AssetPathName;
    alignas(void*) uint8 SubPathString[sizeof(FString)];
};
