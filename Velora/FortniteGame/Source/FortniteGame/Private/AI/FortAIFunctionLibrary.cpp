#include "pch.h"
#include "AI/FortAIFunctionLibrary.h"
#include "Perception/AISense_Hearing.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "Player/FortPlayerController.h"
#include "GameFramework/Actor.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

void UFortAIFunctionLibrary::MakeNoiseEventAtLocation(AActor* NoiseMaker, float MaxRange, const FVector& NoiseLocation)
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
        .Find("setnz *; add r*, r*")
        .Find("call 0x*; mov rax, [r*]; mov rcx, r*; call [rax+0x*]")
        .Get();

    if (bInlined)
    {
        if (!NoiseMaker)
            return;

        static auto GetSubGame = Anchor::Function<ESubGame (*)(const UObject*)>(TEXT("UFortGlobals::GetSubGame"))
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("mov rcx, r*; call 0x*; mov r*d, 0x1; cmp al, r*b")
            .Call()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("mov rcx, r*; call 0x*; cmp al, 0x1")
            .Call()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("mov rcx, r*; call 0x*; mov r*b, 0x1; cmp al, r*b")
            .Call()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("mov rcx, r*; call 0x*; movss xmm3, dword ptr [*]")
            .Call()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("mov rcx, r*; call 0x*; cmp al, r*b; jnz 0x*")
            .Call()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("mov rcx, r*; call 0x*; mov *, 0x1; cmp al, *; jnz 0x*")
            .Call()
            .Or()
            .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
            .Native(TEXT("/Script/FortniteGame.FortGlobals:GetCurrentSubGame"))
            .Get();

        static auto bEventBeforeSubGame = Anchor::Exists()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("mov rcx, r*; call 0x*; movss xmm3, dword ptr [*]")
            .Find("movss [rsp+0x20], xmm*; lea rcx, [rbp-0x*]; cmp al, 0x1; jnz *; call 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("mov rcx, r*; call 0x*; mov r8, r*; mov rdx, r*; movss xmm3, dword ptr [*]")
            .Find("movss [rsp+0x20], xmm*; cmp al, 0x1; lea rcx, [rbp-0x*]; jnz *; call 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("mov rcx, r*; call 0x*; movss xmm3, dword ptr [*]")
            .Find("cmp al, 0x1; mov r8, r*; movss [rsp+0x20], xmm*; mov rdx, r*; lea rcx, [rbp-0x*]; jnz *; call 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("movss [rsp+0x20], xmm*; lea rcx, [rbp-0x*]; jnz *; call 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("cmp al, 0x1; mov [rsp+0x28], e*; movss [rsp+0x20], xmm*; mov rdx, r*; lea rcx, [rbp-0x*]; jnz *; call 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("movss [rsp+0x20], xmm*; mov rdx, r*; lea rcx, [rbp-0x*]; jnz *; call 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("movss [rsp+0x20], xmm*; mov rdx, r*; cmp al, 0x1; lea rcx, [rbp-0x*]; jnz *; call 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("movss [rsp+0x20], xmm*; cmp al, 0x1; jnz *; call 0x*")
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("movss [rsp+0x20], xmm*; cmp al, 0x1; mov rdx, r*; lea rcx, [rbp-0x*]; jnz *; call 0x*")
            .Get();

        static auto OnAthenaNoiseEvent = Anchor::Function<void (*)(UWorld*, const FAINoiseEvent&)>(TEXT("UAIPerceptionSystem::OnEvent<FAINoiseEvent> (Athena.AI.NoiseMaker)"))
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("lea rdx, [rbp-0x*]; mov rcx, rax; call 0x*; jmp 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("mov rcx, rax; lea rdx, [rbp-0x*]; call 0x*")
            .Call()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("movss [rsp+0x20], xmm*")
            .Find("jnz 0x*")
            .Find("call 0x*", 3)
            .Target()
            .Get();

        static auto OnNoiseEvent = Anchor::Function<void (*)(UWorld*, const FAINoiseEvent&)>(TEXT("UAIPerceptionSystem::OnEvent<FAINoiseEvent>"))
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("mov rcx, rax; lea rdx, [rbp-0x*]; call 0x*", 2)
            .Call()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
            .Find("movss [rsp+0x20], xmm*")
            .Find("jnz 0x*")
            .Target()
            .Find("call 0x*", 3)
            .Target()
            .Get();

        if (GetSubGame(NoiseMaker) == ESubGame::Athena)
        {
            if (bEventBeforeSubGame)
            {
                OnAthenaNoiseEvent(NoiseMaker->GetWorld(), FAINoiseEvent(NoiseMaker, NoiseLocation, 1.0f, MaxRange, FName(NAME_None)));

                return;
            }

            static auto GameplayTagAssetInterface = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/GameplayTags.GameplayTagAssetInterface"));
            static auto NoiseMakerTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Athena.AI.NoiseMaker")), false);

            FGameplayTagContainer OwnedTags;

            auto AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(NoiseMaker);

            if (auto TagAssetInterface = AbilitySystemComponent ? (IGameplayTagAssetInterface*)AbilitySystemComponent->GetInterfaceAddress(GameplayTagAssetInterface) : nullptr)
                TagAssetInterface->GetOwnedGameplayTags(OwnedTags);

            if (NoiseMakerTag.IsValid() && OwnedTags.GetGameplayTagArray().Contains(NoiseMakerTag))
                OnAthenaNoiseEvent(NoiseMaker->GetWorld(), FAINoiseEvent(NoiseMaker, NoiseLocation, 1.0f, MaxRange, FName(NAME_None)));

            return;
        }

        OnNoiseEvent(NoiseMaker->GetWorld(), FAINoiseEvent(NoiseMaker, NoiseLocation, 1.0f, MaxRange, FName(NAME_None)));
        return;
    }

    static auto MakeNoiseEventAtLocation = Anchor::Function<void (*)(AActor*, float, const TGameValue<FVector>&, FName)>(TEXT("UFortAIFunctionLibrary::MakeNoiseEventAtLocation"))
        .Native(TEXT("/Script/FortniteGame.FortAIFunctionLibrary:MakeNoiseEventAtLocation"))
        .Get();

    MakeNoiseEventAtLocation(NoiseMaker, MaxRange, NoiseLocation, FName(NAME_None));
}
