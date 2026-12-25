#pragma once

#include "HAL/Platform.h"
#include "Containers/Array.h"
#include "Containers/Map.h"
#include "Containers/Set.h"
#include "Misc/NetworkGuid.h"
#include "Misc/EngineVersion.h"
#include "Math/Vector.h"
#include "Net/GuidReferences.h"

struct FFastArraySerializerItem
{
    FFastArraySerializerItem()
        : ReplicationID(-1)
        , ReplicationKey(-1)
        , MostRecentArrayReplicationKey(-1)
    {
    }

    int32 ReplicationID;
    int32 ReplicationKey;
    int32 MostRecentArrayReplicationKey;
};

struct FFastArraySerializerGuidReferences
{
    TSet<FNetworkGUID> UnmappedGUIDs;
    TSet<FNetworkGUID> MappedDynamicGUIDs;
    TArray<uint8> Buffer;
    int32 NumBufferBits;
};

struct FFastArraySerializer
{
    void MarkItemDirty(FFastArraySerializerItem& Item)
    {
        if (Item.ReplicationID == -1)
        {
            auto& IDCounter = GetIDCounter();
            Item.ReplicationID = ++IDCounter;

            if (IDCounter == -1)
                IDCounter++;
        }

        Item.ReplicationKey++;
        MarkArrayDirty();
    }

    void MarkArrayDirty()
    {
        ItemMap.Reset();
        IncrementArrayReplicationKey();

        auto& Version = FEngineVersion::Current();
        const int32 GuidReferencesMaps = Version.GetMajor() > 4 || Version.GetMinor() >= 23 ? 2 : 1;
        auto CachedNumItems = (int32*)((uint8*)(&GetArrayReplicationKey() + 1) + GuidReferencesMaps * TGameLayout<TMap<int32, FFastArraySerializerGuidReferences>>::Size());

        CachedNumItems[0] = -1;
        CachedNumItems[1] = -1;
    }

    void IncrementArrayReplicationKey()
    {
        auto& ArrayReplicationKey = GetArrayReplicationKey();
        ArrayReplicationKey++;

        if (ArrayReplicationKey == -1)
            ArrayReplicationKey++;
    }

    int32& GetIDCounter()
    {
        return *(int32*)((uint8*)this + TGameLayout<TMap<int32, int32>>::Size());
    }

    int32& GetArrayReplicationKey()
    {
        return *(&GetIDCounter() + 1);
    }

private:
    TMap<int32, int32> ItemMap;
};

struct FVector_NetQuantize : public FVector
{
};

struct FVector_NetQuantize10 : public FVector
{
};

struct FVector_NetQuantize100 : public FVector
{
};

struct FVector_NetQuantizeNormal : public FVector
{
};
