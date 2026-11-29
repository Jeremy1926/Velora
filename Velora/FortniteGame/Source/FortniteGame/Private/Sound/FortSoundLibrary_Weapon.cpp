#include "pch.h"
#include "Scanner.h"
#include "Detour.h"

PATCH(UFortWeaponSoundLibraryComponent, BeginPlay, Anchor::Patch()
    .String(TEXT("Fort.Rollback.EnableWeaponMetaSoundParameterPack"))
    .Optional()
    .VirtualMatch(TEXT("/Script/Engine.Default__ActorComponent"), "mov [rsp+0x8], rbx; push rdi; sub rsp, 0x20; mov rax, [rcx+0x10]; mov rdi, rcx; mov ecx, [rax+0x*]; bt ecx, 0x12", "push rbx; sub rsp, 0x20; mov rax, [rcx+0x10]; mov rbx, rcx; mov ecx, [rax+0x*]; bt ecx, 0x12", "push rbx; sub rsp, 0x20; mov *, *; mov *, *; mov e*, [rax+0x*]; *; *; bt edx, 0x12", "push rbx; sub rsp, 0x20; mov rax, [rcx+0x10]; mov eax, [rax+0x*]; mov rbx, rcx; bt eax, 0x12", "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov rbx, rcx; mov eax, [rax+0x*]; bt eax, 0x12; jb 0x*; not eax", "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov eax, [rax+0x*]; mov rbx, rcx; bt eax, 0x12; jb 0x*; test al, al; js 0x*", "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov edx, [rax+0x*]; mov rbx, rcx; ror edx, 0x*; add edx, 0x*; bt edx, 0x12", "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov edx, [rax+0x*]; mov rbx, rcx; ror edx, 0x*; sub edx, 0x*; bt edx, 0x12", "push rbx; sub rsp, 0x20; mov rax, [rcx+0x*]; mov eax, [rax+0x*]; mov rbx, rcx; bt eax, 0x12; jb 0x*; not eax; test al, al; js 0x*; mov edx, [0x*]", "push rbx; sub rsp, 0x20; mov rbx, rcx; mov rax, [rcx+0x*]; mov eax, [rax+0x*]; not eax; bt eax, 0x12; jb 0x*; test al, al; js 0x*; mov edx, [0x*]")
    .LogSlot(TEXT("UActorComponent::BeginPlay"))
    .Entry(TEXT("/Script/FortniteGame.Default__FortWeaponSoundLibraryComponent"))
    .Find("cmp byte ptr [0x*], 0x1; jnz 0x*")
    .IsCallTo(Anchor::Address()
        .Exec(TEXT("/Script/FortniteGame.FortWeaponSoundLibraryComponent:IsUsingMetaSoundParameterPack"))
        .Find("cmp byte ptr [0x*], 0x1")
        .Target()
        .Get())
    .Find("jnz 0x*")
    .Jump())
