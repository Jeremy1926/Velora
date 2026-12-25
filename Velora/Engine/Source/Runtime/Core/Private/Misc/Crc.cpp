#include "pch.h"
#include "Misc/Crc.h"
#include "Scanner.h"

uint32 FCrc::Strihash_DEPRECATED(const TCHAR* Data)
{
    static auto Strihash_DEPRECATED = Anchor::Optional<const void*>(TEXT("FCrc::Strihash_DEPRECATED"))
        .String(TEXT("match.option.warmupRequiredPlayerCount"))
        .Call(2)
        .Call()
        .CallUntil("shr *, 0x8")
        .Or()
        .Pattern("4C 8B D2 85 C9 7E ? 48 89 1C 24 48 8D 1D ? ? ? ? 44 8B D9")
        .Start()
        .Or()
        .String(TEXT("match.option.customKey"))
        .Call(2)
        .Call()
        .CallUntil("shr *, 0x8")
        .Or()
        .Pattern("4C 8B D2 85 C9 7E ? 48 89 1C 24 48 8D 1D ? ? ? ? 44 8B D9")
        .Start()
        .Or()
        .Pattern("4C 8B D2 85 C9 7F ? 48 83 C4 08 C3 48 89 1C 24 48 8D 1D ? ? ? ? 44 8B D9")
        .Start()
        .Or()
        .Pattern("4C 8B D2 85 C9 7E ? 48 89 1C 24 ? 8D 1D ? ? ? ? ? 8B D9")
        .Start()
        .Or()
        .Pattern("85 C9 4C 8B D2 7E ? 48 89 1C 24 ? 8D 1D ? ? ? ? ? 8B D9")
        .Start()
        .Or()
        .Pattern("? 8B D2 85 C9 7E ? ? 89 1C 24 ? 8D 1D ? ? ? ? 0F 1F 44 00 00 ? 8B D9 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("? 8B D2 85 C9 7E ? ? 89 1C 24 ? 8B D9 ? 8D 1D ? ? ? ? 0F 1F 44 00 00 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("? 8B D2 33 C0 85 C9 7E ? ? 89 1C 24 ? 8D 1D ? ? ? ? 0F 1F 44 00 00 ? 8B D9 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("? 8B D2 33 C0 85 C9 7E ? ? 89 1C 24 ? 8D 1D ? ? ? ? ? 8B D9 0F 1F 44 00 00 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("85 C9 4C 8B D2 7E ? 48 89 1C 24 ? 8B D9 ? 8D 1D ? ? ? ? 0F 1F")
        .Start()
        .Or()
        .Pattern("? 83 C4 F8 33 C0 85 C9 ? 8B D2 7E ? ? 89 1C 24 0F 1F 44 00 00 ? 8D 1D ? ? ? ? ? 8B D9 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("85 C9 ? 8B D2 7E ? 48 89 1C 24 0F 1F 44 00 00 ? 8D 1D ? ? ? ? ? 8B D9")
        .Start()
        .Or()
        .Pattern("? 8B D2 33 C0 85 C9 7E ? ? 89 1C 24 ? 8B D9 ? 8D 1D ? ? ? ? 0F 1F 44 00 00 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("33 C0 85 C9 ? 8B D2 7E ? ? 89 1C 24 ? 8B D9 ? 8D 1D ? ? ? ? 0F 1F 44 00 00")
        .Start()
        .Or()
        .Pattern("33 C0 ? 8B D2 85 C9 7E ? ? 89 1C 24 ? 8D 1D ? ? ? ? ? 8B D9 0F 1F 44 00 00 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("? 83 EC 08 33 C0 85 C9 ? 8B D2 7E ? ? 89 1C 24 ? 8D 1D ? ? ? ? 0F 1F 44 00 00 ? 8B D9 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("? 83 C4 F8 33 C0 85 C9 ? 8B D2 7E ? ? 89 1C 24 ? 8D 1D ? ? ? ? 0F 1F 44 00 00 ? 8B D9 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("? 83 C4 F8 33 C0 ? 8B D2 85 C9 7E ? ? 89 1C 24 0F 1F 44 00 00 ? 8D 1D ? ? ? ? ? 8B D9 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("33 C0 85 C9 ? 8B D2 7E ? ? 89 1C 24 ? 8D 1D ? ? ? ? ? 8B D9 0F 1F 44 00 00 ? 0F B7 02")
        .Start()
        .Or()
        .Pattern("33 C0 ? 8B D2 85 C9 7E ? ? 89 1C 24 0F 1F 44 00 00 ? 8D 1D ? ? ? ? ? 8B D9 ? 0F B7 02")
        .Start()
        .Get();

    if (!Strihash_DEPRECATED)
    {
        uint32 Hash = 0;

        for (; *Data; Data++)
        {
            const TCHAR Char = *Data >= TEXT('a') && *Data <= TEXT('z') ? *Data - 0x20 : *Data;

            for (uint32 Byte : { (uint32)Char & 0xFF, (uint32)Char >> 8 })
            {
                uint32 Entry = ((Hash ^ Byte) & 0xFF) << 24;

                for (int32 Bit = 0; Bit < 8; Bit++)
                    Entry = (Entry << 1) ^ (Entry & 0x80000000 ? 0x04c11db7 : 0);

                Hash = (Hash >> 8) ^ Entry;
            }
        }

        return Hash;
    }

    static auto bLength = Anchor::Exists()
        .At(Strihash_DEPRECATED)
        .Has("test ecx, ecx; j*le 0x*")
        .Or()
        .At(Strihash_DEPRECATED)
        .Has("test ecx, ecx; mov r10, rdx; j*le 0x*")
        .Get();

    if (bLength)
        return ((uint32 (*)(const int32, const TCHAR*))Strihash_DEPRECATED)((int32)wcslen(Data), Data);

    return ((uint32 (*)(const TCHAR*))Strihash_DEPRECATED)(Data);
}

uint32 FCrc::MemCrc32(const void* Data, int32 Length, uint32 CRC)
{
    static auto MemCrc32 = Anchor::Optional<uint32 (*)(const void*, int32, uint32)>(TEXT("FCrc::MemCrc32"))
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("movaps xmm2, xmm0; lea rdx, [rsp+0x*]; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("lea rax, [0x*]")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/LagerRuntime.FortAthenaLivingWorldManager:QueryEventBudget"))
        .Find("lea rcx, [rdi+0x*]; movaps xmm2, xmm0; lea rdx, [rsp+0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("lea rax, [0x*]")
        .Target()
        .Find("jmp 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Find("call 0x*")
        .Target()
        .Get();

    if (!MemCrc32)
    {
        CRC = ~CRC;

        for (int32 Index = 0; Index < Length; Index++)
        {
            CRC ^= (uint32)((const uint8*)Data)[Index] << 24;

            for (int32 Bit = 0; Bit < 8; Bit++)
                CRC = (CRC << 1) ^ (CRC & 0x80000000 ? 0x04c11db7 : 0);
        }

        return ~CRC;
    }

    return MemCrc32(Data, Length, CRC);
}
