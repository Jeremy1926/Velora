#include "pch.h"
#include "Net/DataBunch.h"
#include "HAL/UnrealMemory.h"
#include "UObject/CoreNet.h"
#include "Scanner.h"

int32 FOutBunch::GetTypeSize()
{
    static auto BunchSize = (int32)Anchor::Offset(TEXT("sizeof(FOutBunch)"))
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("mov ecx, 0x*; call 0x*; test rax, rax")
        .Or()
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("mov ecx, 0x*; inc [*]; call 0x*; test rax, rax")
        .Or()
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("mov ecx, 0x*; mov [*], eax; inc [*]; call 0x*; test rax, rax")
        .Or()
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("mov ecx, 0x*; call 0x*; xor *, *; test rax, rax")
        .Value();

    return BunchSize;
}

void* FOutBunch::operator new(size_t Size)
{
    static auto New = Anchor::Function<void* (*)(size_t, uint32)>(TEXT("operator new"))
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("mov ecx, 0x*; call 0x*; test rax, rax")
        .Call()
        .Or()
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("mov ecx, 0x*; inc [*]; call 0x*; test rax, rax")
        .Call()
        .Or()
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("mov ecx, 0x*; mov [*], eax; inc [*]; call 0x*; test rax, rax")
        .Call()
        .Or()
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("mov ecx, 0x*; call 0x*; xor *, *; test rax, rax")
        .Call()
        .Get();

    return New(GetTypeSize(), 0);
}

void FOutBunch::operator delete(void* Ptr)
{
    FMemory::Free(Ptr);
}

FOutBunch::FOutBunch()
{
    static auto Constructor = Anchor::Function<FOutBunch* (*)(FOutBunch*)>(TEXT("FOutBunch::FOutBunch"))
        .Pattern("40 53 48 83 EC 20 48 8B D9 E8 ? ? ? ? 48 8D 05 ? ? ? ? 48 89 03 33 C0 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 8B C3 48 83 C4 20 5B C3")
        .Or()
        .Pattern("40 53 48 83 EC 20 33 D2 48 8B D9 E8 ? ? ? ? 48 8D 05 ? ? ? ? 48 89 03 33 C0 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 8B C3 48 83 C4 20 5B C3")
        .Or()
        .Pattern("40 53 48 83 EC 20 48 8B D9 E8 ? ? ? ? 48 8D 05 ? ? ? ? 48 89 03 33 C0 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 48 89 83 ? ? ? ? 89 83 ? ? ? ? 48 8B C3 C7 83 ? ? ? ? 04 00 00 00 48 83 C4 20 5B C3")
        .Optional()
        .Get();

    if (Constructor)
    {
        Constructor(this);
        return;
    }

    static auto PackageMapConstructor = Anchor::Function<FOutBunch* (*)(FOutBunch*, UPackageMap*, int64)>(TEXT("FOutBunch::FOutBunch(UPackageMap*, int64)"))
        .Pattern("48 89 5C 24 08 57 48 83 EC 20 49 8B C0 48 8B DA 48 8B D0 41 B0 01 48 8B F9 E8 ? ? ? ? 48 8D 05 ? ? ? ? 48 89 9F ? ? ? ? 48 8B 5C 24 30 48 89 07 33 C0")
        .Get();

    PackageMapConstructor(this, nullptr, 0);
}

FOutBunch::FOutBunch(UChannel* InChannel, bool bInClose)
{
    static auto Constructor = Anchor::Function<FOutBunch* (*)(FOutBunch*, UChannel*, bool)>(TEXT("FOutBunch::FOutBunch"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Get();

    Constructor(this, InChannel, bInClose);
}

FOutBunch::~FOutBunch()
{
    (**(void (***)(FOutBunch*, uint32))this)(this, 0);
}

int64 FOutBunch::GetNumBits() const
{
    static auto Num = Anchor::Offset(TEXT("FBitWriter::Num"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Call()
        .Call()
        .Find("mov [rdi+0x*], rax")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Call()
        .Call()
        .Find("mov [r*+0x*], rcx; mov [r*+0x*], cl")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Call()
        .Find("mov [rdi+0x*], rax; mov [rdi+0x*], al")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Call()
        .Call()
        .Find("mov [r*+0x*], rcx; mov edx, ebx; mov [r*+0x*], cl")
        .Disp();

    return *(const int64*)((const uint8_t*)this + Num);
}

void FOutBunch::Reset()
{
    static auto Reset = Anchor::VirtualFunction<void (*)(FOutBunch*)>(TEXT("FBitWriter::Reset"))
        .VirtualStartHas(*(const void* const* const*)this, "movsxd r8, dword ptr [rdi+0x*]; xor edx, edx; mov rcx, [rdi+0x*]; and qword ptr [rdi+0x*], 0x0")
        .Or()
        .VirtualStartHas(*(const void* const* const*)this, "movsxd r8, dword ptr [r14+0x*]; xor edi, edi; mov rcx, [r14+0x*]; xor edx, edx; mov [r14+0x*], rdi")
        .Get();

    Reset(this);
}

void FOutBunch::Serialize(void* V, int64 Length)
{
    static auto Serialize = Anchor::VirtualFunction<void (*)(FOutBunch*, void*, int64)>(TEXT("FBitWriter::Serialize"))
        .VirtualStartHas(*(const void* const* const*)this, "mov rbx, rcx; lea rdi, [r8*8]; mov rcx, [rcx+0x*]")
        .Get();

    Serialize(this, V, Length);
}

void FOutBunch::SetPackageMap(UPackageMap* InPackageMap)
{
    *(UPackageMap**)((uint8_t*)this + FNetBitWriter::GetTypeSize() - sizeof(UPackageMap*)) = InPackageMap;
}

void FOutBunch::SetNext(FOutBunch* InNext)
{
    static auto Next = Anchor::Offset(TEXT("FOutBunch::Next"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov [rsi+0x*], rbx; mov [rsi+0x*], rcx")
        .Find("mov [rsi+0x*], rcx")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov [r14+0x*], rbx; mov [r14+0x*], rcx")
        .Find("mov [r14+0x*], rcx")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov [rsi+0x*], rbx; xor ecx, ecx")
        .Find("mov [rsi+0x*], rcx")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov [rsi+0x*], rbx; lea rax, [0x*]; xor ecx, ecx")
        .Find("mov [rsi+0x*], rcx")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("xor ecx, ecx; mov [rsi+0x*], rbx; lea rax, [0x*]; mov [rsi+0x*], rcx")
        .Find("mov [rsi+0x*], rcx")
        .Disp();

    *(FOutBunch**)((uint8_t*)this + Next) = InNext;
}

void FOutBunch::SetChannel(UChannel* InChannel)
{
    static auto Channel = Anchor::Offset(TEXT("FOutBunch::Channel"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov [rsi+0x*], rbx; mov [rsi+0x*], rcx")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov [r14], rax; mov [r14+0x*], rsi")
        .Find("mov [r14+0x*], rsi")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov [rsi+0x*], rbx; xor ecx, ecx")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov [rsi+0x*], rbx; lea rax, [0x*]; xor ecx, ecx")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("xor ecx, ecx; mov [rsi+0x*], rbx; lea rax, [0x*]; mov [rsi+0x*], rcx")
        .Find("mov [rsi+0x*], rbx")
        .Disp();

    *(UChannel**)((uint8_t*)this + Channel) = InChannel;
}

void FOutBunch::SetChIndex(int32 InChIndex)
{
    static auto ChIndex = Anchor::Offset(TEXT("FOutBunch::ChIndex"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov eax, [rbx+0x*]; mov [rsi+0x*], eax")
        .Find("mov [rsi+0x*], eax")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov eax, [rsi+0x*]; mov [r14+0x*], eax")
        .Find("mov [r14+0x*], eax")
        .Disp();

    *(int32*)((uint8_t*)this + ChIndex) = InChIndex;
}

void FOutBunch::SetChName(const FName& InChName)
{
    static auto ChName = Anchor::Offset(TEXT("FOutBunch::ChName"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov eax, [rbx+0x*]; mov [rsi+0x*], eax")
        .Find("mov *, [rbx+0x*]")
        .Find("mov [rsi+0x*], *ax")
        .Or()
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Call()
        .Find("mov eax, [rsi+0x*]; mov [r14+0x*], eax")
        .Find("mov *, [rsi+0x*]")
        .Find("mov [r14+0x*], *ax")
        .Disp();

    TGameLayout<FName>::Store((uint8_t*)this + ChName, InChName);
}

void FOutBunch::SetReliable(bool bInReliable)
{
    static auto bReliable = Anchor::Offset(TEXT("FOutBunch::bReliable"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Origin("lea rcx, [rsp+0x*]")
        .Find("mov byte ptr [rsp+0x*], 0x1")
        .Optional()
        .Disp();

    if (bReliable)
    {
        auto& Flags = *((uint8_t*)this + bReliable);

        Flags = (Flags & ~1) | (bInReliable ? 1 : 0);
        return;
    }

    static auto CloseFlags = Anchor::Offset(TEXT("FOutBunch::bClose"))
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("test byte ptr [*+0x*], 0x4; jz *; cmp byte ptr [*+0x*], 0x1")
        .Or()
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("test byte ptr [*+0x*], 0x4; jz *; cmp [*+0x*], *")
        .Or()
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("test byte ptr [*+0x*], 0x4; mov [rsp+0x*], *; mov [rsp+0x*], *; jz *; cmp byte ptr [*+0x*], 0x1")
        .Or()
        .String(TEXT("SendBunch: Reliable partial bunch overflows reliable buffer! %s"))
        .Start()
        .Find("test byte ptr [*+0x*], 0x4; jz *; mov al, 0x1; cmp byte ptr [*+0x*], 0x1")
        .Optional()
        .Disp();

    static auto ReliableMask = (uint8_t)Anchor::Offset(TEXT("FOutBunch::bReliable"))
        .If(CloseFlags > 0)
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Find("or byte ptr [*+0x*], 0x*")
        .Optional()
        .Value();

    if (CloseFlags > 0 && ReliableMask)
    {
        auto& Flags = *((uint8_t*)this + CloseFlags);

        Flags = (Flags & ~ReliableMask) | (bInReliable ? ReliableMask : 0);
        return;
    }

    static auto Offset = Anchor::Offset(TEXT("FOutBunch::bReliable"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Origin("lea rcx, [rsp+0x*]")
        .Find("movzx *, byte ptr [rsp+0x*]")
        .Disp();

    static auto Bit = Anchor::Offset(TEXT("FOutBunch::bReliable"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Find("movzx *, byte ptr [rsp+0x*]")
        .Find("or cl, 0x*")
        .Value();

    static auto Shift = Anchor::Offset(TEXT("FOutBunch::bReliable"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Find("movzx *, byte ptr [rsp+0x*]")
        .Find("shl cl, 0x*")
        .Value();

    auto Mask = (uint8_t)(Bit << Shift);
    auto& Flags = *((uint8_t*)this + Offset);

    Flags = (Flags & ~Mask) | (bInReliable ? Mask : 0);
}

void FOutBunch::SetDormant(bool bInDormant)
{
    static auto bReliable = Anchor::Offset(TEXT("FOutBunch::bReliable"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Find("mov byte ptr [rsp+0x*], 0x1")
        .Optional()
        .Value();

    if (bReliable)
    {
        static auto bDormant = Anchor::Offset(TEXT("FOutBunch::bDormant"))
            .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
            .Start()
            .Find("mov r8b, 0x1")
            .Origin("lea rcx, [rsp+0x*]")
            .Find("mov byte ptr [rsp+0x*], 0x1")
            .Find("mov [rsp+0x*], al")
            .Disp();

        auto& Flags = *((uint8_t*)this + bDormant);

        Flags = (Flags & ~1) | (bInDormant ? 1 : 0);
        return;
    }

    static auto Offset = Anchor::Offset(TEXT("FOutBunch::bReliable"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Origin("lea rcx, [rsp+0x*]")
        .Find("movzx *, byte ptr [rsp+0x*]")
        .Optional()
        .Disp();

    static auto Mask = (uint8_t)Anchor::Offset(TEXT("FOutBunch::bDormant"))
        .String(TEXT("UChannel::Close: Sending CloseBunch. ChIndex == 0. Name: %s"))
        .Start()
        .Find("mov r8b, 0x1")
        .Find("movzx *, byte ptr [rsp+0x*]")
        .Find("and al, 0x*")
        .Optional()
        .Mask();

    if (Offset <= 0 || !Mask)
        return;

    auto& Flags = *((uint8_t*)this + Offset);

    Flags = (Flags & ~Mask) | (bInDormant ? Mask : 0);
}
