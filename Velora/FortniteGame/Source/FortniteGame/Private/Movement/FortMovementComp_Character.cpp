#include "pch.h"
#include "Movement/FortMovementComp_Character.h"
#include "Abilities/FortMovementSet.h"
#include "Pawns/FortPawn.h"
#include "Containers/Map.h"
#include "HAL/IConsoleManager.h"
#include "Templates/SharedPointer.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/WeakObjectPtr.h"
#include "Scanner.h"
#include "Detour.h"

bool IFortMovement_ExternalZiplineProvider::ShouldUsePawnZiplineState() const
{
    static auto ShouldUsePawnZiplineState = Anchor::VirtualFunction<bool (*)(const IFortMovement_ExternalZiplineProvider*)>(TEXT("IFortMovement_ExternalZiplineProvider::ShouldUsePawnZiplineState"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:WantsToGoFromVehicleToZipline"))
        .Find("call [rax+0x*]; test al, al")
        .Optional()
        .Get();

    return ShouldUsePawnZiplineState && ShouldUsePawnZiplineState(this);
}

void IFortMovement_ExternalZiplineProvider::SetWantsToGoFromVehicleToZipline(bool bInWantsToGoFromVehicleToZipline)
{
    static auto SetWantsToGoFromVehicleToZipline = Anchor::VirtualFunction<void (*)(IFortMovement_ExternalZiplineProvider*, bool)>(TEXT("IFortMovement_ExternalZiplineProvider::SetWantsToGoFromVehicleToZipline"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:WantsToGoFromVehicleToZipline"))
        .Find("call [r*+0x*]; mov [*], al")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:WantsToGoFromVehicleToZipline"))
        .Find("call [rax+0x*]; jmp 0x*")
        .Get(sizeof(void*));

    SetWantsToGoFromVehicleToZipline(this, bInWantsToGoFromVehicleToZipline);
}

void IFortMovement_ExternalZiplineProvider::SetVehicleBeforeZipline(IFortVehicleInterface* InVehicle)
{
    static auto SetVehicleBeforeZipline = Anchor::VirtualFunction<void (*)(IFortMovement_ExternalZiplineProvider*, IFortVehicleInterface*)>(TEXT("IFortMovement_ExternalZiplineProvider::SetVehicleBeforeZipline"))
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:WantsToGoFromVehicleToZipline"))
        .Find("call [r*+0x*]; mov [*], al")
        .Or()
        .Exec(TEXT("/Script/FortniteGame.FortPlayerPawn:WantsToGoFromVehicleToZipline"))
        .Find("call [rax+0x*]; jmp 0x*")
        .Get(2 * sizeof(void*));

    SetVehicleBeforeZipline(this, InVehicle);
}

UClass* UFortMovementComp_Character::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortMovementComp_Character"));

    return Class;
}

float UFortMovementComp_Character::GetMaxSpeed() const
{
    DETOUR(UFortMovementComp_Character, GetMaxSpeed, Anchor::Hook()
        .If(!UFortMovementSet::StaticClass()->FindPropertyByName(FName(TEXT("FlySpeed"))))
        .Exec(TEXT("/Script/Engine.MovementComponent:GetMaxSpeed"))
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"))
        .Inline());

    if (GetMovementMode() == MOVE_Flying && GetCheatFlying())
        return GetMaxFlySpeed();

    return Original();
}

void UFortMovementComp_Character::MoveAutonomous(float ClientTimeStamp, float DeltaTime, uint8 CompressedFlags, const FVector& NewAccel)
{
    DETOUR(UFortMovementComp_Character, MoveAutonomous, Anchor::Hook()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("lea rdx, [rdi+0x*]; mov [rbx+0x*], eax; lea rcx, [rbx+0x*]; mov eax, [rdi+0x*]; mov [rbx+0x*], eax; mov al, [rdi+0x*]; mov [rbx+0x*], al; call 0x*; movsxd rax, dword ptr [rdi+0x*]; mov rsi, [rdi+0x*]; lea r15, [rsi+rax*8]"); })
        .Find("add rsp, 0x*; pop r15; pop r14; pop *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov [rsp+0x20], rcx; movaps xmm1, xmm*; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("lea r14, [rdi+0x*]; mov [rbx+0x*], eax; lea rcx, [rbx+0x*]; mov eax, [rdi+0x*]; mov rdx, r14; mov [rbx+0x*], eax; mov al, [rdi+0x*]; mov [rbx+0x*], al; call 0x*; cmp byte ptr [0x*], 0x1"); })
        .Find("add rsp, 0x*; pop r15; pop r14; pop *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov [rsp+0x20], rcx; movaps xmm1, xmm*; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("lea r14, [rdi+0x*]; mov rdx, r14; lea rcx, [rbx+0x*]; call 0x*; cmp byte ptr [0x*], 0x1; jnz 0x*; mov rsi, [r14]"); })
        .Find("add rsp, 0x*; pop r15; pop r14; pop *; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov [rsp+0x20], rcx; movaps xmm1, xmm*; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("lea r15, [r14+rax*8]; jmp 0x*; mov rcx, r14; call 0x*; cmp byte ptr [0x*], 0x0; mov [rsp+0x*], rax; jz 0x*; test rax, rax; jz 0x*; mov rcx, rax; call 0x*; movsxd rbp, dword ptr [rsi+0x8]; lea eax, [rbp+0x1]; mov [rsi+0x8], eax"); })
        .Find("add rsp, 0x*; pop r15; pop r14; pop r12; pop rdi; pop rsi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov [rsp+0x20], rcx; movaps xmm1, xmm*; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("lea rdx, [rbx+0x*]; mov [rdi+0x*], eax; lea rcx, [rdi+0x*]; mov eax, [rbx+0x*]; mov [rdi+0x*], eax; mov al, [rbx+0x*]; mov [rdi+0x*], al; call 0x*; movsxd rax, dword ptr [rbx+0x*]; mov rsi, [rbx+0x*]; lea r12, [rsi+rax*8]"); })
        .Find("add rsp, 0x*; pop r15; pop r14; pop r13; pop r12; pop rdi; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov [rsp+0x20], rcx; movaps xmm1, xmm*; mov rcx, r*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov [rsp+0x20], rcx; mov rcx, r15; movaps xmm1, xmm*; call [rax+0x*]") || Entry.Has("mov [rsp+0x20], rcx; movaps xmm2, xmm*; mov rcx, r15; movaps xmm1, xmm*; call [rax+0x*]"); })
        .FindEither("mov [rsp+0x20], rcx; mov rcx, r15; movaps xmm1, xmm*; call [rax+0x*]", "mov [rsp+0x20], rcx; movaps xmm2, xmm*; mov rcx, r15; movaps xmm1, xmm*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("movaps xmm2, xmm*; mov r9b, *; mov [rsp+0x20], rcx; mov rcx, r15; call [rax+0x*]") || Entry.Has("movaps xmm1, xmm*; mov [rsp+0x20], rcx; mov rcx, r15; call [rax+0x*]"); })
        .FindEither("movaps xmm2, xmm*; mov r9b, *; mov [rsp+0x20], rcx; mov rcx, r15; call [rax+0x*]", "movaps xmm1, xmm*; mov [rsp+0x20], rcx; mov rcx, r15; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("movaps xmm1, xmm*; mov r9b, *; mov [rsp+0x20], rcx; mov rcx, r15; call [rax+0x*]"); })
        .Find("movaps xmm1, xmm*; mov r9b, *; mov [rsp+0x20], rcx; mov rcx, r15; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("cmp byte ptr [0x*], 0x1; jnz 0x*; mov rbx, [rdi+0x*]; movsxd rax, dword ptr [rdi+0x*]; lea rsi, [rbx+rax*8]") && Entry.Has("pop r15; pop r14; pop r13; pop r12; pop rdi; pop rsi; pop rbp; jmp 0x*"); })
        .Find("pop r15; pop r14; pop r13; pop r12; pop rdi; pop rsi; pop rbp; jmp 0x*")
        .Find("jmp 0x*")
        .Target()
        .Find("mov [rsp+0x20], rcx; mov rcx, r15; movaps xmm1, xmm*; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const ::Anchor::FCode& Entry) { return Entry.Has("mov [rsp+0x20], rcx; movaps xmm1, xmm*; mov rcx, r15; call [rax+0x*]"); })
        .Find("mov [rsp+0x20], rcx; movaps xmm1, xmm*; mov rcx, r15; call [rax+0x*]")
        .Find("call [rax+0x*]")
        .Entry(TEXT("/Script/Engine.Default__CharacterMovementComponent"))
        .Or()
        .If(StaticClass()->FindPropertyByName(FName(TEXT("PushedMovementModeExtensionRuntimeData"))))
        .FieldUserIn(TEXT("/Script/Engine.Default__CharacterMovementComponent"), "movss [*+%x], xmm0", StaticClass()->FindPropertyByName(FName(TEXT("AnalogInputModifier"))), "mov dil, r9b")
        .Or()
        .If(StaticClass()->FindPropertyByName(FName(TEXT("PushedMovementModeExtensionRuntimeData"))))
        .FieldUserIn(TEXT("/Script/Engine.Default__CharacterMovementComponent"), "movss [*+%x], xmm0", StaticClass()->FindPropertyByName(FName(TEXT("AnalogInputModifier"))), "mov bl, r9b")
        .Or()
        .If(StaticClass()->FindPropertyByName(FName(TEXT("PushedMovementModeExtensionRuntimeData"))))
        .FieldUserIn(TEXT("/Script/Engine.Default__CharacterMovementComponent"), "movss [*+%x], xmm0", StaticClass()->FindPropertyByName(FName(TEXT("AnalogInputModifier"))), "mov ebx, r9d")
        .Optional()
        .Inline());

    if (IsA(UFortMovementComp_Character::StaticClass()))
        ServerUpdateReceivedPackMovementModeExtension();

    Original(ClientTimeStamp, DeltaTime, CompressedFlags, NewAccel);
}

void UFortMovementComp_Character::ServerUpdateReceivedPackMovementModeExtension()
{
    static auto RuntimeDataClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortMovementMode_BaseExtRuntimeData"));

    if (RuntimeDataClass && RuntimeDataClass->IsA(UClass::StaticClass()))
    {
        static auto PushedProperty = GetClass()->FindPropertyByName(FName(TEXT("PushedMovementModeExtensionRuntimeData")));
        static auto ReceivedPackProperty = GetClass()->FindPropertyByName(FName(TEXT("ReceivedPackMovementModeExtensionRuntimeData")));
        static auto OwnerProperty = GetClass()->FindPropertyByName(FName(TEXT("CharacterOwner")));
        static auto LogicID = RuntimeDataClass->FindPropertyByName(FName(TEXT("LogicID")));
        static auto RuntimeID = RuntimeDataClass->FindPropertyByName(FName(TEXT("RuntimeID")));
        static auto bForceManualEnd = RuntimeDataClass->FindPropertyByName(FName(TEXT("bForceManualEnd")));
        static auto bForceManualActivationNetworked = RuntimeDataClass->FindPropertyByName(FName(TEXT("bForceManualActivationNetworked")));
        static auto bForceManualEndNetworked = RuntimeDataClass->FindPropertyByName(FName(TEXT("bForceManualEndNetworked")));
        static auto EndMMEOnServerIfNoUpdateReceived = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.CharacterMovement.EndMMEOnServerIfNoUpdateReceived"));
        static auto EndOnServerIfNoUpdateReceived = EndMMEOnServerIfNoUpdateReceived ? EndMMEOnServerIfNoUpdateReceived : IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.Rollback.ForceEndMMEOnServerWhenNoUpdate"));
        static auto EndOnServerIfClientEnded = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.Rollback.EndMMEOnServerIfClientEnded"));

        static auto NewlyPushedExtensions = Anchor::Offset(TEXT("UFortMovementComp_Character::NewlyPushedMovementModeExtensions"))
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea r14, [rdi+0x*]; mov [rbx+0x*], eax; lea rcx, [rbx+0x*]; mov eax, [rdi+0x*]; mov rdx, r14; mov [rbx+0x*], eax; mov al, [rdi+0x*]; mov [rbx+0x*], al; call 0x*; cmp byte ptr [0x*], 0x1"); })
            .Find("cmp byte ptr [0x*], 0x1")
            .Find("lea r14, [rbx+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea r14, [rdi+0x*]; mov rdx, r14; lea rcx, [rbx+0x*]; call 0x*; cmp byte ptr [0x*], 0x1; jnz 0x*; mov rsi, [r14]"); })
            .Find("mov rsi, [r14]")
            .Find("lea r14, [rbx+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea r15, [r14+rax*8]; jmp 0x*; mov rcx, r14; call 0x*; cmp byte ptr [0x*], 0x0; mov [rsp+0x*], rax; jz 0x*; test rax, rax; jz 0x*; mov rcx, rax; call 0x*; movsxd rbp, dword ptr [rsi+0x8]; lea eax, [rbp+0x1]; mov [rsi+0x8], eax"); })
            .Find("lea r15, [r14+rax*8]; jmp 0x*; mov rcx, r14; call 0x*")
            .Find("cmp byte ptr [0x*], 0x1")
            .Find("lea r14, [rbx+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("mov rcx, r14; mov rbx, rax; call 0x*; mov r9b, [rbx+0x*]; lea rbx, [rdi+0x*]"); })
            .Find("mov rcx, r14; mov rbx, rax; call 0x*; mov r9b, [rbx+0x*]; lea rbx, [rdi+0x*]")
            .Find("lea rbx, [rdi+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("mov rbx, rax; mov rcx, r14; call 0x*; mov r9b, [rbx+0x*]; lea rbx, [rdi+0x*]"); })
            .Find("mov rbx, rax; mov rcx, r14; call 0x*; mov r9b, [rbx+0x*]; lea rbx, [rdi+0x*]")
            .Find("lea rbx, [rdi+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("cmp r8d, [rcx]; jnz 0x*; cmp [rcx+0x4], r9b"); })
            .Find("cmp r8d, [rcx]; jnz 0x*; cmp [rcx+0x4], r9b")
            .Last("lea r*, [r*+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("add rcx, r13; cmp rcx, rdx; jnz 0x*") && Entry.Has("mov [rbp+0x*], eax; mov al, [rsi+0x2c]"); })
            .Find("mov [rbp+0x*], eax; mov al, [rsi+0x2c]")
            .Last("lea rcx, [rbx+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("add rcx, r13; cmp rcx, rdx; jnz 0x*") && Entry.Has("mov [rbp+0x*], eax; lea rcx, [rbx+0x*]; mov al, [rsi+0x2c]"); })
            .Find("mov [rbp+0x*], eax; lea rcx, [rbx+0x*]; mov al, [rsi+0x2c]")
            .Find("lea rcx, [rbx+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("cmp eax, [rcx]; jz 0x*; *; cmp rcx, rdx; jnz 0x*; mov eax, [rsi+0x28]"); })
            .Find("cmp eax, [rcx]; jz 0x*; *; cmp rcx, rdx; jnz 0x*; mov eax, [rsi+0x28]")
            .Find("lea rcx, [rbx+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("cmp eax, [rcx]; jz 0x*; *; cmp rcx, rdx; jnz 0x*; *; mov eax, [rsi+0x28]"); })
            .Find("cmp eax, [rcx]; jz 0x*; *; cmp rcx, rdx; jnz 0x*; *; mov eax, [rsi+0x28]")
            .Find("lea rcx, [rbx+0x*]")
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea r9, [r*+0x*]; mov [rsp+0x28], rax; mov dword ptr [rsp+0x20], 0x0; mov ecx, 0x8; mov edx, 0x4; xor r8d, r8d; call 0x*; mov dword ptr [r*+0x*], 0x0"); })
            .Find("lea r9, [r*+0x*]; mov [rsp+0x28], rax; mov dword ptr [rsp+0x20], 0x0; mov ecx, 0x8; mov edx, 0x4; xor r8d, r8d; call 0x*; mov dword ptr [r*+0x*], 0x0")
            .Disp();

        static auto RuntimeIDFlags = Anchor::Data<const uint8*>(TEXT("UFortMovementMode_BaseExtRuntimeData::RuntimeIDFlags"))
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea r9, [r*+0x*]; mov [rsp+0x28], rax; mov dword ptr [rsp+0x20], 0x0; mov ecx, 0x8; mov edx, 0x4; xor r8d, r8d; call 0x*; mov dword ptr [r*+0x*], 0x0") && Entry.Has("movzx *, byte ptr [0x*]; not *"); })
            .Find("movzx *, byte ptr [0x*]; not *")
            .Target()
            .Optional()
            .Get();

        static auto NewlyEndedExtensions = Anchor::Offset(TEXT("UFortMovementComp_Character::NewlyEndedMovementModeExtensions"))
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea r9, [r*+0x*]; mov [rsp+0x28], rax; mov dword ptr [rsp+0x20], 0x0; mov ecx, 0x8; mov edx, 0x4; xor r8d, r8d; call 0x*; mov dword ptr [r*+0x*], 0x0"); })
            .Find("lea r9, [r*+0x*]; mov [rsp+0x28], rax; mov dword ptr [rsp+0x20], 0x0; mov ecx, 0x8; mov edx, 0x4; xor r8d, r8d; call 0x*; mov dword ptr [r*+0x*], 0x0")
            .Find("lea r9, [r*+0x*]; mov [rsp+0x28], rax; mov dword ptr [rsp+0x20], 0x0; mov ecx, 0x8; mov edx, 0x4; xor r8d, r8d; call 0x*")
            .Or()
            .If(EndOnServerIfClientEnded != nullptr)
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea r8, [r8-0x8]") && Entry.Has("jl 0x*; lea rdx, [r*+0x*]; lea rcx, [r*+0x*]; call 0x*"); })
            .Find("jl 0x*; lea rdx, [r*+0x*]; lea rcx, [r*+0x*]; call 0x*")
            .Find("lea rcx, [r*+0x*]")
            .Or()
            .If(EndOnServerIfClientEnded != nullptr)
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea r8, [r8-0x8]") && Entry.Has("jl 0x*; lea rcx, [r*+0x*]; lea rdx, [r*+0x*]; call 0x*"); })
            .Find("jl 0x*; lea rcx, [r*+0x*]; lea rdx, [r*+0x*]; call 0x*")
            .Find("lea rcx, [r*+0x*]")
            .Optional()
            .Disp();

        static auto CreateRuntimeData = Anchor::Optional<UObject* (*)(UFortMovementComp_Character*, const int32*, uint8)>(TEXT("UFortMovementComp_Character::CreateRuntimeDataForLogic"))
            .Pattern("33 DB 41 8A F0 4C 8B F2 48 8B F9 48 39 99 ? ? 00 00 74 ? E8")
            .Start()
            .Or()
            .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("and qword ptr [rbp-0x*], 0x0; mov r8d, [rax+0x8]; mov rdx, [rax]; lea rcx, [rbp-0x*]") && Entry.Has("movsxd rsi, dword ptr [rbx+0x8]; lea eax, [rsi+0x1]; mov [rbx+0x8], eax"); })
            .Find("movsxd rsi, dword ptr [rbx+0x8]; lea eax, [rsi+0x1]; mov [rbx+0x8], eax")
            .Last("call 0x*")
            .Target()
            .Find("lea rdx, [rax+0x*]")
            .Find("call 0x*")
            .Target()
            .Or()
            .Pattern("33 DB ? 8A F0 ? 39 99 ? ? 00 00 ? 8B F2 ? 8B F9 74 ? E8")
            .Start()
            .Or()
            .Pattern("33 DB ? 39 99 ? ? 00 00 ? 8A F0 ? 8B F2 ? 8B F9 74 ? E8")
            .Start()
            .Or()
            .Pattern("? 8B F2 33 DB ? 39 99 ? ? 00 00 ? 8A F0 ? 8B F9 74 ? E8")
            .Start()
            .Or()
            .Pattern("33 DB ? 8B F2 ? 8A F0 ? 39 99 ? ? 00 00 ? 8B F9 74 ? E8")
            .Start()
            .Or()
            .Pattern("? 8B F2 ? 8A F0 33 DB ? 39 99 ? ? 00 00 ? 8B F9 74 ? E8")
            .Start()
            .Or()
            .Pattern("33 DB ? 39 99 ? ? 00 00 ? 8B F2 ? 8A F0 ? 8B F9 74 ? E8")
            .Start()
            .Or()
            .Pattern("33 DB ? 8B F2 ? 39 99 ? ? 00 00 ? 8A F0 ? 8B F9 74 ? E8")
            .Start()
            .Or()
            .Pattern("? 8A F0 33 DB ? 8B F2 ? 39 99 ? ? 00 00 ? 8B F9 74 ? E8")
            .Start()
            .Or()
            .FieldPattern("83 B9 %o 00 ? 8A F8 ? 8B F2 74 ? E8", GetClass()->FindPropertyByName(FName(TEXT("PawnOwner"))))
            .Start()
            .Or()
            .FieldPattern("83 B9 %o 00 ? 8B D9 ? 8A F8 ? 8B F2 74 ? E8", GetClass()->FindPropertyByName(FName(TEXT("PawnOwner"))))
            .Start()
            .Or()
            .FieldPattern("83 B9 %o 00 ? 8A F8 ? 8B F2 ? 8B D9 74 ? E8", GetClass()->FindPropertyByName(FName(TEXT("PawnOwner"))))
            .Start()
            .Or()
            .FieldPattern("8B D9 ? 8A F8 ? 83 B9 %o 00 ? 8B F2 74 ? E8", GetClass()->FindPropertyByName(FName(TEXT("PawnOwner"))))
            .Start()
            .Or()
            .FieldPattern("8B F2 ? 83 B9 %o 00 ? 8A F8 ? 8B D9 74 ? E8", GetClass()->FindPropertyByName(FName(TEXT("PawnOwner"))))
            .Start()
            .Or()
            .FieldPattern("48 8B 89 %o 48 85 C9 74 ? 48 8B 41 ? 48 85 C0 74 ? 4C 63 0D", GetClass()->FindPropertyByName(FName(TEXT("PawnOwner"))))
            .Or()
            .FieldPattern("48 83 B9 %o 00 74 ? 44 89 C3 48 89 D6 48 89 CF E8", GetClass()->FindPropertyByName(FName(TEXT("PawnOwner"))))
            .Start()
            .Get();

        struct FMMERuntimeContext
        {
            float DeltaTime;
            float TimeDilation;
            FWeakObjectPtr RuntimeData;
        };

        static auto RuntimeAddedLastTickProperty = GetClass()->FindPropertyByName(FName(TEXT("MovementModeExtensionRuntimeAddedLastTick")));
        static auto LogicClass = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortMovementMode_BaseExtLogic"));
        static auto RegisteredLogicProperty = AFortPawn::StaticClass()->FindPropertyByName(FName(TEXT("RegisteredMovementModeExtensionLogic")));
        static auto OnExtensionPushed = Anchor::Optional<void (*)(UObject*, const FMMERuntimeContext&)>(TEXT("UFortMovementMode_BaseExtLogic::OnExtensionPushed"))
            .If(LogicClass && RegisteredLogicProperty && RuntimeAddedLastTickProperty)
            .FieldPattern("F3 0F 10 ? %o F3 0F 5D ? ? ? ? ? F3 0F 5F ? ? ? ? ? F3 0F 11 ? %o", LogicClass ? LogicClass->FindPropertyByName(FName(TEXT("MaxSpeedThresholdCombine"))) : nullptr)
            .Start()
            .Get();

        static int32 ObjectForceManualEndSlot = 0;
        static int32 ObjectCopyFromMoveDataSlot = 0;

        if (!PushedProperty || !ReceivedPackProperty || !OwnerProperty || !LogicID || !RuntimeID || !bForceManualEnd || !bForceManualActivationNetworked || !bForceManualEndNetworked || NewlyPushedExtensions <= 0 || !CreateRuntimeData)
            return;

        if (!ObjectForceManualEndSlot)
        {
            auto Image = Anchor::Base();
            auto Headers = (IMAGE_NT_HEADERS*)(Image + ((IMAGE_DOS_HEADER*)Image)->e_lfanew);
            auto VTable = *(const uint8***)RuntimeDataClass->GetDefaultObject(false);
            char ForceManualEnd[64];
            char CopyFromMoveData[192];
            char CopyFromMoveDataByte[192];
            char CopyFromClientData[64];
            char CopyFromClientDataLong[64];

            snprintf(ForceManualEnd, sizeof(ForceManualEnd), "mov byte ptr [rcx+0x%x], 0x1; ret", bForceManualEnd->GetOffset_ForInternal());
            snprintf(CopyFromMoveData, sizeof(CopyFromMoveData), "movzx eax, byte ptr [rdx+0x%x]; mov [rcx+0x%x], al; movzx eax, byte ptr [rdx+0x%x]; mov [rcx+0x%x], al; ret", bForceManualActivationNetworked->GetOffset_ForInternal(), bForceManualActivationNetworked->GetOffset_ForInternal(), bForceManualEndNetworked->GetOffset_ForInternal(), bForceManualEndNetworked->GetOffset_ForInternal());
            snprintf(CopyFromMoveDataByte, sizeof(CopyFromMoveDataByte), "mov al, [rdx+0x%x]; mov [rcx+0x%x], al; mov al, [rdx+0x%x]; mov [rcx+0x%x], al; ret", bForceManualActivationNetworked->GetOffset_ForInternal(), bForceManualActivationNetworked->GetOffset_ForInternal(), bForceManualEndNetworked->GetOffset_ForInternal(), bForceManualEndNetworked->GetOffset_ForInternal());

            for (int32 Slot = 0; !ObjectForceManualEndSlot && Slot < 0x600 && VTable[Slot / sizeof(void*)] > Image && VTable[Slot / sizeof(void*)] < Image + Headers->OptionalHeader.SizeOfImage; Slot += sizeof(void*))
            {
                if (!ObjectCopyFromMoveDataSlot && (Anchor::At(VTable[Slot / sizeof(void*)]).Is(CopyFromMoveData) || Anchor::At(VTable[Slot / sizeof(void*)]).Is(CopyFromMoveDataByte)))
                    ObjectCopyFromMoveDataSlot = Slot;
                else if (Anchor::At(VTable[Slot / sizeof(void*)]).Is(ForceManualEnd))
                    ObjectForceManualEndSlot = Slot;
            }

            snprintf(CopyFromClientData, sizeof(CopyFromClientData), "mov rax, [rcx]; jmp [rax+0x%x]", ObjectCopyFromMoveDataSlot);
            snprintf(CopyFromClientDataLong, sizeof(CopyFromClientDataLong), "mov rax, [rcx]; mov rax, [rax+0x%x]; jmp rax", ObjectCopyFromMoveDataSlot);

            for (int32 Slot = ObjectForceManualEndSlot; ObjectCopyFromMoveDataSlot && Slot < 0x600 && VTable[Slot / sizeof(void*)] > Image && VTable[Slot / sizeof(void*)] < Image + Headers->OptionalHeader.SizeOfImage; Slot += sizeof(void*))
            {
                if (Anchor::At(VTable[Slot / sizeof(void*)]).Is(CopyFromClientData) || Anchor::At(VTable[Slot / sizeof(void*)]).Is(CopyFromClientDataLong))
                {
                    ObjectCopyFromMoveDataSlot = Slot;
                    break;
                }
            }

            UE_LOG(LogVelora, Log, TEXT("UFortMovementMode_BaseExtRuntimeData ForceManualEnd slot 0x%X, CopyFromMoveData slot 0x%X"), ObjectForceManualEndSlot, ObjectCopyFromMoveDataSlot);
        }

        struct FNewlyPushedObjectExtension
        {
            int32 LogicID;
            uint8 RuntimeID;
        };

        auto& NewlyPushedObjects = *(TArray<FNewlyPushedObjectExtension>*)((uint8*)this + NewlyPushedExtensions);
        auto& ReceivedObjects = *ReceivedPackProperty->ContainerPtrToValuePtr<TArray<UObject*>>(this);
        auto& PushedObjects = *PushedProperty->ContainerPtrToValuePtr<TArray<UObject*>>(this);
        auto Owner = *OwnerProperty->ContainerPtrToValuePtr<AActor*>(this);
        const uint8 RuntimeIDMask = RuntimeIDFlags ? (uint8)~*RuntimeIDFlags : 0xFF;

        if (!Owner || Owner->GetLocalRole() != ROLE_Authority)
            return;

        {
            for (auto& NewExtension : NewlyPushedObjects)
            {
                auto RuntimeData = CreateRuntimeData(this, &NewExtension.LogicID, NewExtension.RuntimeID);

                if (!RuntimeData)
                    continue;

                PushedObjects.Add(RuntimeData);

                if (!OnExtensionPushed)
                    continue;

                for (auto ReceivedData : ReceivedObjects)
                {
                    if (ObjectCopyFromMoveDataSlot && ReceivedData && *LogicID->ContainerPtrToValuePtr<int32>(ReceivedData) == NewExtension.LogicID && !((*RuntimeID->ContainerPtrToValuePtr<uint8>(ReceivedData) ^ NewExtension.RuntimeID) & RuntimeIDMask))
                        Scanner::Virtual<void (*)(UObject*, const UObject*)>(RuntimeData, ObjectCopyFromMoveDataSlot)(RuntimeData, ReceivedData);
                }

                RuntimeAddedLastTickProperty->ContainerPtrToValuePtr<TArray<UObject*>>(this)->Add(RuntimeData);

                auto Logic = RegisteredLogicProperty->ContainerPtrToValuePtr<TMap<int32, UObject*>>(Owner)->Find(NewExtension.LogicID);

                UE_LOG(LogVelora, Log, TEXT("Pushing movement mode extension %s, runtime id %d, logic %s"), *RuntimeData->GetName(), NewExtension.RuntimeID, Logic && *Logic ? *(*Logic)->GetName() : TEXT("None"));

                if (Logic && *Logic)
                    OnExtensionPushed(*Logic, FMMERuntimeContext{ 0.0f, 1.0f, RuntimeData });
            }

            for (auto PushedData : PushedObjects)
            {
                if (!PushedData)
                    continue;

                bool bUpdateReceived = false;

                for (auto ReceivedData : ReceivedObjects)
                {
                    if (!ReceivedData || *LogicID->ContainerPtrToValuePtr<int32>(ReceivedData) != *LogicID->ContainerPtrToValuePtr<int32>(PushedData) || ((*RuntimeID->ContainerPtrToValuePtr<uint8>(ReceivedData) ^ *RuntimeID->ContainerPtrToValuePtr<uint8>(PushedData)) & RuntimeIDMask))
                        continue;

                    if (ObjectCopyFromMoveDataSlot)
                        Scanner::Virtual<void (*)(UObject*, const UObject*)>(PushedData, ObjectCopyFromMoveDataSlot)(PushedData, ReceivedData);

                    bUpdateReceived = true;
                }

                bool bEndedOnClient = false;

                if (NewlyEndedExtensions > 0 && (!EndOnServerIfClientEnded || EndOnServerIfClientEnded->GetInt() != 0))
                {
                    for (auto& EndedExtension : *(TArray<FNewlyPushedObjectExtension>*)((uint8*)this + NewlyEndedExtensions))
                        bEndedOnClient |= EndedExtension.LogicID == *LogicID->ContainerPtrToValuePtr<int32>(PushedData) && !((EndedExtension.RuntimeID ^ *RuntimeID->ContainerPtrToValuePtr<uint8>(PushedData)) & RuntimeIDMask);
                }

                if (ObjectForceManualEndSlot && (bEndedOnClient || (!bUpdateReceived && EndOnServerIfNoUpdateReceived && EndOnServerIfNoUpdateReceived->GetInt() != 0 && Owner->GetRemoteRole() == ROLE_AutonomousProxy)))
                {
                    UE_LOG(LogVelora, Log, TEXT("Ending movement mode extension %s, logic id %d, runtime id %d, ended on client %d, updates received %d"), *PushedData->GetName(), *LogicID->ContainerPtrToValuePtr<int32>(PushedData), *RuntimeID->ContainerPtrToValuePtr<uint8>(PushedData), bEndedOnClient, ReceivedObjects.Num());

                    for (auto ReceivedData : ReceivedObjects)
                    {
                        if (ReceivedData)
                            UE_LOG(LogVelora, Log, TEXT("Received logic id %d, runtime id %d"), *LogicID->ContainerPtrToValuePtr<int32>(ReceivedData), *RuntimeID->ContainerPtrToValuePtr<uint8>(ReceivedData));
                    }

                    Scanner::Virtual<void (*)(UObject*)>(PushedData, ObjectForceManualEndSlot)(PushedData);
                }
            }
        }

        NewlyPushedObjects.Reset();
        ReceivedObjects.Reset();

        if (NewlyEndedExtensions > 0)
            ((TArray<FNewlyPushedObjectExtension>*)((uint8*)this + NewlyEndedExtensions))->Reset();

        return;
    }

    static auto ReceivedPackRuntimeData = Anchor::Offset(TEXT("UFortMovementComp_Character::ReceivedPackMovementModeExtensionRuntimeData"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea rdx, [rdi+0x*]; mov [rbx+0x*], eax; lea rcx, [rbx+0x*]; mov eax, [rdi+0x*]; mov [rbx+0x*], eax; mov al, [rdi+0x*]; mov [rbx+0x*], al; call 0x*; movsxd rax, dword ptr [rdi+0x*]; mov rsi, [rdi+0x*]; lea r15, [rsi+rax*8]"); })
        .Find("lea rdx, [rdi+0x*]; mov [rbx+0x*], eax; lea rcx, [rbx+0x*]; mov eax, [rdi+0x*]")
        .Find("lea rcx, [rbx+0x*]")
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea rdx, [rbx+0x*]; mov [rdi+0x*], eax; lea rcx, [rdi+0x*]; mov eax, [rbx+0x*]; mov [rdi+0x*], eax; mov al, [rbx+0x*]; mov [rdi+0x*], al; call 0x*; movsxd rax, dword ptr [rbx+0x*]; mov rsi, [rbx+0x*]; lea r12, [rsi+rax*8]"); })
        .Find("lea rdx, [rbx+0x*]; mov [rdi+0x*], eax; lea rcx, [rdi+0x*]; mov eax, [rbx+0x*]")
        .Find("lea rcx, [rdi+0x*]")
        .Disp();

    static auto PushedRuntimeData = Anchor::Offset(TEXT("UFortMovementComp_Character::PushedMovementModeExtensionRuntimeData"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea rdx, [rdi+0x*]; mov [rbx+0x*], eax; lea rcx, [rbx+0x*]; mov eax, [rdi+0x*]; mov [rbx+0x*], eax; mov al, [rdi+0x*]; mov [rbx+0x*], al; call 0x*; movsxd rax, dword ptr [rdi+0x*]; mov rsi, [rdi+0x*]; lea r15, [rsi+rax*8]"); })
        .Find("lea rdx, [rdi+0x*]; mov [rbx+0x*], eax; lea rcx, [rbx+0x*]; mov eax, [rdi+0x*]")
        .Find("mov rax, [rbx+0x*]")
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea rdx, [rbx+0x*]; mov [rdi+0x*], eax; lea rcx, [rdi+0x*]; mov eax, [rbx+0x*]; mov [rdi+0x*], eax; mov al, [rbx+0x*]; mov [rdi+0x*], al; call 0x*; movsxd rax, dword ptr [rbx+0x*]; mov rsi, [rbx+0x*]; lea r12, [rsi+rax*8]"); })
        .Find("lea rdx, [rbx+0x*]; mov [rdi+0x*], eax; lea rcx, [rdi+0x*]; mov eax, [rbx+0x*]")
        .Find("mov rax, [rdi+0x*]")
        .Disp();

    static auto NewlyPushedRuntimeData = Anchor::Offset(TEXT("UFortMovementComp_Character::NewlyPushedMovementModeExtensions"))
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea rdx, [rdi+0x*]; mov [rbx+0x*], eax; lea rcx, [rbx+0x*]; mov eax, [rdi+0x*]; mov [rbx+0x*], eax; mov al, [rdi+0x*]; mov [rbx+0x*], al; call 0x*; movsxd rax, dword ptr [rdi+0x*]; mov rsi, [rdi+0x*]; lea r15, [rsi+rax*8]"); })
        .Find("lea rdx, [rdi+0x*]; mov [rbx+0x*], eax; lea rcx, [rbx+0x*]; mov eax, [rdi+0x*]")
        .Find("lea r14, [rbx+0x*]")
        .Or()
        .Virtual(TEXT("/Script/FortniteGame.Default__FortMovementComp_Character"), [](const Anchor::FCode& Entry) { return Entry.Has("lea rdx, [rbx+0x*]; mov [rdi+0x*], eax; lea rcx, [rdi+0x*]; mov eax, [rbx+0x*]; mov [rdi+0x*], eax; mov al, [rbx+0x*]; mov [rdi+0x*], al; call 0x*; movsxd rax, dword ptr [rbx+0x*]; mov rsi, [rbx+0x*]; lea r12, [rsi+rax*8]"); })
        .Find("lea rdx, [rbx+0x*]; mov [rdi+0x*], eax; lea rcx, [rdi+0x*]; mov eax, [rbx+0x*]")
        .Find("lea r15, [rdi+0x*]")
        .Disp();

    static auto CreateRuntimeDataForLogic = Anchor::Optional<void* (*)(AFortPawn*, TSharedPtr<FFortMovementMode_BaseExtRuntimeData, ESPMode::ThreadSafe>*, const int32*, uint8)>(TEXT("AFortPawn::CreateRuntimeDataForLogic"))
        .Pattern("45 8B 00 48 8B DA 48 8D 54 24 ? 41 8A F9 E8")
        .Start()
        .Get();

    static auto EndMMEOnServerIfNoUpdateReceived = IConsoleManager::Get().FindConsoleVariable(TEXT("Fort.CharacterMovement.EndMMEOnServerIfNoUpdateReceived"));
    static auto CharacterOwnerProperty = GetClass()->FindPropertyByName(FName(TEXT("CharacterOwner")));
    static auto BaseCopyFromMoveData = Anchor::Data<const uint8*>(TEXT("FFortMovementMode_BaseExtRuntimeData::CopyFromMoveData"))
        .Pattern("0F B6 42 0D 88 41 0D 0F B6 42 0E 88 41 0E C3")
        .Optional()
        .Get();

    static int32 ForceManualEndSlot = 0;
    static int32 CopyFromMoveDataSlot = -1;

    if (ReceivedPackRuntimeData <= 0 || PushedRuntimeData <= 0 || NewlyPushedRuntimeData <= 0 || !CreateRuntimeDataForLogic || !CharacterOwnerProperty)
        return;

    struct FNewlyPushedExtension
    {
        int32 LogicID;
        uint8 RuntimeID;
    };

    auto& NewlyPushed = *(TArray<FNewlyPushedExtension>*)((uint8*)this + NewlyPushedRuntimeData);
    auto& ReceivedPack = *(TArray<TSharedPtr<FFortMovementMode_BaseExtRuntimeData, ESPMode::ThreadSafe>>*)((uint8*)this + ReceivedPackRuntimeData);
    auto& Pushed = *(TArray<TSharedPtr<FFortMovementMode_BaseExtRuntimeData, ESPMode::ThreadSafe>>*)((uint8*)this + PushedRuntimeData);
    auto CharacterOwner = *CharacterOwnerProperty->ContainerPtrToValuePtr<AActor*>(this);

    if (!CharacterOwner || CharacterOwner->GetLocalRole() != ROLE_Authority)
        return;

    {
        auto Pawn = Cast<AFortPawn>(CharacterOwner);

        for (auto& NewExtension : NewlyPushed)
        {
            TSharedPtr<FFortMovementMode_BaseExtRuntimeData, ESPMode::ThreadSafe> RuntimeData;

            if (Pawn)
                CreateRuntimeDataForLogic(Pawn, &RuntimeData, &NewExtension.LogicID, NewExtension.RuntimeID);

            if (RuntimeData.IsValid())
                Pushed.Add(RuntimeData);
        }

        for (auto& PushedData : Pushed)
        {
            if (!PushedData.IsValid())
                continue;

            for (int32 Slot = 0; !ForceManualEndSlot && Slot < 0x80; Slot += sizeof(void*))
            {
                if (Anchor::At((const uint8*)PushedData->VTable[Slot / sizeof(void*)]).Is("mov byte ptr [rcx+0xe], 0x1; ret"))
                    ForceManualEndSlot = Slot;
            }

            if (ForceManualEndSlot && CopyFromMoveDataSlot < 0)
            {
                CopyFromMoveDataSlot = 0;

                auto Image = Anchor::Base();
                auto Headers = (IMAGE_NT_HEADERS*)(Image + ((IMAGE_DOS_HEADER*)Image)->e_lfanew);
                auto Sections = IMAGE_FIRST_SECTION(Headers);

                for (int32 Index = 0; BaseCopyFromMoveData && !CopyFromMoveDataSlot && Index < Headers->FileHeader.NumberOfSections; Index++)
                {
                    if ((Sections[Index].Characteristics & IMAGE_SCN_MEM_EXECUTE) || !(Sections[Index].Characteristics & IMAGE_SCN_CNT_INITIALIZED_DATA))
                        continue;

                    for (auto Entry = (const uint8**)(Image + Sections[Index].VirtualAddress); !CopyFromMoveDataSlot && (const uint8*)(Entry + 0x10) < Image + Sections[Index].VirtualAddress + Sections[Index].Misc.VirtualSize; Entry++)
                    {
                        if (Entry[0] != BaseCopyFromMoveData || Entry[1] == BaseCopyFromMoveData)
                            continue;

                        for (int32 Slot = 1; !CopyFromMoveDataSlot && Slot < 0x10; Slot++)
                        {
                            if (Entry[Slot] > Image && Entry[Slot] < Image + Headers->OptionalHeader.SizeOfImage && Anchor::At(Entry[Slot]).Is("mov byte ptr [rcx+0xe], 0x1; ret"))
                                CopyFromMoveDataSlot = ForceManualEndSlot - (Slot + 1) * (int32)sizeof(void*);
                        }
                    }
                }

                UE_LOG(LogVelora, Log, TEXT("FFortMovementMode_BaseExtRuntimeData ForceManualEnd slot 0x%X, CopyFromMoveData slot 0x%X"), ForceManualEndSlot, CopyFromMoveDataSlot);
            }

            bool bUpdateReceived = false;

            for (auto& ReceivedData : ReceivedPack)
            {
                if (!ReceivedData.IsValid() || ReceivedData->LogicID != PushedData->LogicID || ReceivedData->RuntimeID != PushedData->RuntimeID)
                    continue;

                if (CopyFromMoveDataSlot > 0)
                    ((void (*)(FFortMovementMode_BaseExtRuntimeData*, const FFortMovementMode_BaseExtRuntimeData*))PushedData->VTable[CopyFromMoveDataSlot / sizeof(void*)])(PushedData.Get(), ReceivedData.Get());

                bUpdateReceived = true;
            }

            if (!bUpdateReceived && ForceManualEndSlot && EndMMEOnServerIfNoUpdateReceived && EndMMEOnServerIfNoUpdateReceived->GetInt() != 0 && CharacterOwner->GetRemoteRole() == ROLE_AutonomousProxy)
                ((void (*)(FFortMovementMode_BaseExtRuntimeData*))PushedData->VTable[ForceManualEndSlot / sizeof(void*)])(PushedData.Get());
        }
    }

    NewlyPushed.Reset();
    ReceivedPack.Reset();
}
