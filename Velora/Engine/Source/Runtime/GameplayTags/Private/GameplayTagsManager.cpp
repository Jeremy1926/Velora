#include "pch.h"
#include "GameplayTagsManager.h"
#include "Scanner.h"

UGameplayTagsManager& UGameplayTagsManager::Get()
{
    static auto SingletonManager = Anchor::Data<UGameplayTagsManager**>(TEXT("UGameplayTagsManager::SingletonManager"))
        .String(TEXT("Gameplay.Effect.InstantDeath.Silent"))
        .Start()
        .Find("mov *, [0x*]; test *")
        .Target()
        .Or()
        .String("Gameplay.Effect.InstantDeath.Silent")
        .Start()
        .Find("mov *, [0x*]; test *")
        .Target()
        .Or()
        .String(TEXT("UGameplayTagsManager::InitializeManager"))
        .Start()
        .Find("mov [0x*], rax")
        .Target()
        .Get();

    if (*SingletonManager == nullptr)
    {
        InitializeManager();
    }

    return **SingletonManager;
}

void UGameplayTagsManager::InitializeManager()
{
    static auto InitializeManager = Anchor::Function<void (*)()>(TEXT("UGameplayTagsManager::InitializeManager"))
        .String(TEXT("UGameplayTagsManager::InitializeManager"))
        .Start()
        .Or()
        .String(TEXT("Gameplay.Effect.InstantDeath.Silent"))
        .Start()
        .Find("mov *, [0x*]; test *")
        .Call()
        .Or()
        .String("Gameplay.Effect.InstantDeath.Silent")
        .Start()
        .Find("mov *, [0x*]; test *")
        .Call()
        .Get();

    InitializeManager();
}

FGameplayTag UGameplayTagsManager::RequestGameplayTag(FName TagName, bool ErrorIfNotFound) const
{
    static auto RequestGameplayTag = Anchor::Function<FGameplayTag* (*)(const UGameplayTagsManager*, FGameplayTag*, FName, bool)>(TEXT("UGameplayTagsManager::RequestGameplayTag"))
        .String(TEXT("GameplayCue.Athena.Ostrich.SelfDestructPrime"))
        .Find("mov r9b, 0x1; lea rdx, *; mov rcx, *; mov r8d, [rax]; call 0x*")
        .Call()
        .Or()
        .String(TEXT("Gameplay tag not found (marking incompatible): %s"))
        .Last("xor r9d, r9d")
        .Call()
        .Or()
        .String(TEXT("Gameplay tag not found (marking incompatible): %s"))
        .Start()
        .Find("xor r9d, r9d; lea rdx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("Gameplay tag not found (marking incompatible): %s"))
        .Start()
        .Find("xor r9d, r9d; call 0x*")
        .Call()
        .Or()
        .String(TEXT("GameplayCue.Athena.Ostrich.SelfDestructPrime"))
        .Find("mov r8d, [rsp+0x*]; lea rdx, *; mov r9b, 0x1; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("GameplayCue.Athena.Ostrich.SelfDestructPrime"))
        .Find("mov r9b, 0x1; lea rdx, *; mov r8d, *; mov rcx, *; call 0x*")
        .Call()
        .Or()
        .String(TEXT("GameplayCue.Athena.Ostrich.SelfDestructPrime"))
        .Find("mov r8d, [rsp+0x*]; lea rdx, *; mov rcx, *; mov r9b, 0x1; call 0x*")
        .Call()
        .Get();

    FGameplayTag Result;

    return *RequestGameplayTag(this, &Result, TagName, ErrorIfNotFound);
}
