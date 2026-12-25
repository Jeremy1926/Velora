#include "pch.h"
#include "Athena/AI/AthenaAIServiceManager.h"
#include "Containers/Array.h"
#include "Scanner.h"
#include "Detour.h"

UAthenaAIService* UAthenaAIServiceManager::CreateAIService(UClass* ServiceSubClass)
{
    DETOUR(UAthenaAIServiceManager, CreateAIService, Anchor::Hook()
        .String(TEXT("Creating AI Service of class %s"))
        .Optional()
        .Start()
        .Inline());

    static auto bClassByAddress = Anchor::Exists()
        .String(TEXT("Creating AI Service of class %s"))
        .Start()
        .Find("mov *, [rdx]; *; mov *, rdx")
        .Or()
        .String(TEXT("Creating AI Service of class %s"))
        .Start()
        .Find("mov *, [rdx]; *; *; mov *, rdx")
        .Or()
        .String(TEXT("Creating AI Service of class %s"))
        .Start()
        .Find("mov *, [rdx]; mov *, rdx")
        .Or()
        .String(TEXT("Creating AI Service of class %s"))
        .Start()
        .Find("mov *, rdx; mov *, [rdx]")
        .Get();

    static auto bCreatesFromArray = Anchor::Exists()
        .String(TEXT("Creating AI Service of class %s"))
        .Start()
        .Has("movsxd rax, dword ptr [r*+0x8]; test rax, rax; jz 0x*; mov r*, [r*]; lea r*, [rax*8]")
        .Or()
        .String(TEXT("Creating AI Service of class %s"))
        .Start()
        .Has("movsxd rax, dword ptr [r*+0x8]; test rax, rax; jz 0x*; mov r*, [r*]; lea r*, [r*+rax*8]")
        .Get();

    if (bCreatesFromArray)
    {
        auto& ServiceClasses = *(TArray<UClass*>*)ServiceSubClass;

        for (int32 Index = ServiceClasses.Num() - 1; Index >= 0; Index--)
        {
            if (!ServiceClasses[Index])
                ServiceClasses.RemoveAt(Index, 1, false);
        }

        return Original(ServiceSubClass);
    }

    if (!ServiceSubClass || (bClassByAddress && !*(UClass**)ServiceSubClass))
        return nullptr;

    return Original(ServiceSubClass);
}
