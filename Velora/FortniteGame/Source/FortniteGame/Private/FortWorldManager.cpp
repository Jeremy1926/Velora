#include "pch.h"
#include "FortWorldManager.h"
#include "Scanner.h"

FReservedRandomValues& AFortWorldManager::GetFoundationBuildingActorsRRV()
{
    static auto FoundationBuildingActorsRRV = Anchor::Offset(TEXT("AFortWorldManager::FoundationBuildingActorsRRV"))
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("jmp 0x*")
        .Start()
        .CallSite()
        .Last("lea rcx, [rsi+0x*]; mov [rsp+0x*], rcx")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("jmp 0x*")
        .Start()
        .CallSite()
        .Last("lea rdx, [*+0x*]")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .CallSite()
        .Last("lea rdx, [*+0x*]")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Caller()
        .CallSite()
        .Last("lea rdx, [*+0x*]")
        .Or()
        .String(TEXT("ABuildingFoundation::SelectAndSetupMyBuildingLevel - Cannot get WorldManager!!"))
        .Start()
        .Caller()
        .Reference("jmp 0x*")
        .Start()
        .Reference("call 0x*; mov rcx, r1*; call 0x*")
        .Last("lea rdx, [*+0x*]")
        .Disp();

    return *(FReservedRandomValues*)((uint8_t*)this + FoundationBuildingActorsRRV);
}
