#include "pch.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "EnvironmentQuery/EnvQueryInstanceBlueprintWrapper.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "Templates/Casts.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

int32 FEnvQueryRequest::Execute(EEnvQueryRunMode::Type RunMode, const FQueryFinishedSignature& FinishDelegate)
{
    static auto Execute = Anchor::Function<int32 (*)(FEnvQueryRequest*, EEnvQueryRunMode::Type, const FQueryFinishedSignature*)>(TEXT("FEnvQueryRequest::Execute"))
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*; lea rcx, [*]; call 0x*")
        .Target()
        .Find("lea r8, [*]; mov edx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; *; mov edx, *")
        .Find("call 0x*")
        .Target()
        .Find("lea r8, [*]; mov edx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("lea r8, [*]; mov edx, *")
        .Find("call 0x*")
        .Target()
        .Find("lea r8, [*]; mov edx, *; mov rcx, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *; add r*, r*")
        .Find("lea r8, [*]; *; mov edx, *; mov rcx, *")
        .Find("call 0x*")
        .Target()
        .Find("lea r8, [*]; mov edx, *; mov rcx, *; *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .String(TEXT("Unknown owner of request: %s"))
        .Start()
        .Or()
        .Native(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("movzx edx, *")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, r8; mov r8, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Find("mov rcx, *; mov edx, *; mov r8, *; call 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return Execute(this, RunMode, &FinishDelegate);
}

UEnvQueryManager* UEnvQueryManager::GetCurrent(UObject* WorldContextObject)
{
    static auto GetCurrent = Anchor::Function<UEnvQueryManager* (*)(UObject*)>(TEXT("UEnvQueryManager::GetCurrent"))
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .IsTarget("sub rsp, 0x28; mov eax, [rcx+0xc]; cmp eax, [0x*]; jnl 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .IsTarget("sub rsp, 0x28; mov r8d, [0x*]; mov r9, [0x*]; cmp [rcx+0xc], r8d; jnl 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .IsTarget("mov [rsp+0x10], rbx; mov [rsp+0x18], rbp; mov [rsp+0x20], rsi; push rdi; push r12; push r13; push r14; push r15; sub rsp, 0x20; mov r8d, [0x*]; mov r9, [0x*]; cmp [rcx+0xc], r8d; jnl 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Has("mov edx, *; lea r8, [*]; call 0x*")
        .Call()
        .Or()
        .Native(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("test r8, r8; jz 0x*; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .IsTarget("mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; sub rsp, 0x30; lea rcx, [0x*]; mov rsi, rdx; call 0x*")
        .Find("call 0x*")
        .Target()
        .NotBarrier()
        .Or()
        .Native(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Has("lea r8, [*]; mov edx, *; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .IsTarget("mov [rsp+0x8], rbx; mov [rsp+0x10], rsi; push rdi; sub rsp, 0x30; mov rsi, rdx; lea rcx, [0x*]; call 0x*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .NotBarrier()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *; add r*, r*")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Has("mov edx, *; lea r8, [*]; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .Native(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Has("mov edx, *; mov rcx, *; lea r8, [*]; call 0x*")
        .Call()
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("mov rcx, [*]; call 0x*; mov r*, rax; test rax, rax; jz 0x*")
        .Find("call 0x*")
        .Target()
        .Get();

    return GetCurrent(WorldContextObject);
}

UEnvQueryInstanceBlueprintWrapper* UEnvQueryManager::RunEQSQuery(UObject* WorldContextObject, UEnvQuery* QueryTemplate, UObject* Querier, TEnumAsByte<EEnvQueryRunMode::Type> RunMode, TSubclassOf<UEnvQueryInstanceBlueprintWrapper> WrapperClass)
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("setnz *; add r*, r*")
        .Find("lea r8, [*]; *; mov edx, *")
        .Or()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("mov rcx, r*; mov edx, e*; mov r8, r*; call 0x*")
        .Get();

    if (bInlined)
    {
        if (!QueryTemplate || !Querier)
            return nullptr;

        auto EQSManager = GetCurrent(WorldContextObject);
        UEnvQueryInstanceBlueprintWrapper* QueryInstanceWrapper = nullptr;

        if (EQSManager)
        {
            static auto bAllowControllersAsEQSQuerier = ((UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.AISystem")))->FindPropertyByName(FName(TEXT("bAllowControllersAsEQSQuerier")));

            auto AISystem = StaticFindObject(nullptr, nullptr, TEXT("/Script/AIModule.Default__AISystem"));
            bool bValidQuerier = true;

            if (AISystem && !*bAllowControllersAsEQSQuerier->ContainerPtrToValuePtr<bool>(AISystem))
            {
                if (auto Controller = Cast<AController>(Querier))
                {
                    if (Controller->GetPawn())
                        Querier = Controller->GetPawn();
                    else
                        bValidQuerier = false;
                }
            }

            if (bValidQuerier)
            {
                QueryInstanceWrapper = NewObject<UEnvQueryInstanceBlueprintWrapper>(EQSManager, *WrapperClass ? *WrapperClass : UEnvQueryInstanceBlueprintWrapper::StaticClass());

                if (QueryInstanceWrapper)
                {
                    FEnvQueryRequest QueryRequest(QueryTemplate, Querier);

                    QueryInstanceWrapper->RunQuery(RunMode, QueryRequest);
                }
            }
        }

        return QueryInstanceWrapper;
    }

    static auto RunEQSQuery = Anchor::Function<UEnvQueryInstanceBlueprintWrapper* (*)(UObject*, UEnvQuery*, UObject*, TEnumAsByte<EEnvQueryRunMode::Type>, TSubclassOf<UEnvQueryInstanceBlueprintWrapper>)>(TEXT("UEnvQueryManager::RunEQSQuery"))
        .Native(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Get();

    static auto bRunModeByValue = Anchor::Exists()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("mov r9b, *")
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/AIModule.EnvQueryManager:RunEQSQuery"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("lea *, [rsp+0x*]; mov [*], rax; mov r9b, *")
        .Get();

    if (bClassByAddress)
        return ((UEnvQueryInstanceBlueprintWrapper* (*)(UObject*, UEnvQuery*, UObject*, EEnvQueryRunMode::Type, const TSubclassOf<UEnvQueryInstanceBlueprintWrapper>*))RunEQSQuery)(WorldContextObject, QueryTemplate, Querier, RunMode, &WrapperClass);

    if (bRunModeByValue)
        return ((UEnvQueryInstanceBlueprintWrapper* (*)(UObject*, UEnvQuery*, UObject*, EEnvQueryRunMode::Type, TSubclassOf<UEnvQueryInstanceBlueprintWrapper>))RunEQSQuery)(WorldContextObject, QueryTemplate, Querier, RunMode, WrapperClass);

    return RunEQSQuery(WorldContextObject, QueryTemplate, Querier, RunMode, WrapperClass);
}
