#include "pch.h"
#include "Scanner.h"
#include "Detour.h"

PATCH(UFortCosmeticLoadoutSubsystem, HandlePlayerRegistered, Anchor::Patch()
    .String(TEXT("Fort.Cosmetics.LoadoutSubsystem.QueryLockerOnClientWhenPlayerRegistered"))
    .Optional()
    .Find("call [rax+0x*]", 2)
    .Find("mov [0x*], rax")
    .Target()
    .Reference("mov r*, [0x*]")
    .Find("cmp byte ptr [r*], 0x0; jnz 0x*")
    .Find("jnz 0x*")
    .Or()
    .String(TEXT("Fort.Cosmetics.LoadoutSubsystem.QueryLockerOnClientWhenPlayerRegistered"))
    .Find("call [rax+0x*]", 2)
    .Find("mov [0x*], rax")
    .Target()
    .Reference("mov r*, [0x*]")
    .Find("cmp [r*], r*b; jnz 0x*")
    .Find("jnz 0x*")
    .Jump())
