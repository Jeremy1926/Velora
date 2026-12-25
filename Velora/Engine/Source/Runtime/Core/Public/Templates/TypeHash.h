#pragma once

#include "HAL/Platform.h"
#include "Misc/EngineVersion.h"
#include <type_traits>

inline uint32 HashCombine(uint32 A, uint32 C)
{
    uint32 B = 0x9e3779b9;
    A += B;

    A -= B; A -= C; A ^= (C >> 13);
    B -= C; B -= A; B ^= (A << 8);
    C -= A; C -= B; C ^= (B >> 13);
    A -= B; A -= C; A ^= (C >> 12);
    B -= C; B -= A; B ^= (A << 16);
    C -= A; C -= B; C ^= (B >> 5);
    A -= B; A -= C; A ^= (C >> 3);
    B -= C; B -= A; B ^= (A << 10);
    C -= A; C -= B; C ^= (B >> 15);

    return C;
}

inline uint32 MurmurFinalize32(uint32 Hash)
{
    Hash ^= Hash >> 16;
    Hash *= 0x85ebca6b;
    Hash ^= Hash >> 13;
    Hash *= 0xc2b2ae35;
    Hash ^= Hash >> 16;

    return Hash;
}

inline uint64 MurmurFinalize64(uint64 Hash)
{
    Hash ^= Hash >> 33;
    Hash *= 0xff51afd7ed558ccd;
    Hash ^= Hash >> 33;
    Hash *= 0xc4ceb9fe1a85ec53;
    Hash ^= Hash >> 33;

    return Hash;
}

bool UsesPointerHash64();

inline uint32 PointerHash(const void* Key)
{
    if (UsesPointerHash64())
        return (uint32)MurmurFinalize64(reinterpret_cast<UPTRINT>(Key));

    static auto& Version = FEngineVersion::Current();

    auto PtrInt = (uint32)(reinterpret_cast<UPTRINT>(Key) >> 4);

    if (Version.GetMajor() > 5 || (Version.GetMajor() == 5 && Version.GetMinor() >= 1))
        return MurmurFinalize32(PtrInt);

    return HashCombine(PtrInt, 0);
}

inline uint32 GetTypeHash(const int32 A)
{
    return A;
}

template<typename EnumType> requires std::is_enum_v<EnumType>
inline uint32 GetTypeHash(EnumType E)
{
    return GetTypeHash((int32)(std::underlying_type_t<EnumType>)E);
}

inline uint32 GetTypeHash(const void* A)
{
    return PointerHash(A);
}
