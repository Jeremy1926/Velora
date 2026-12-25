#include "pch.h"
#include "Athena/AI/FortAthenaAISpawnerData.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

UClass* UFortAthenaAISpawnerData::StaticClass()
{
    static auto Class = (UClass*)StaticFindObject(nullptr, nullptr, TEXT("/Script/FortniteGame.FortAthenaAISpawnerData"));

    return Class;
}

UFortAthenaAISpawnerDataComponentList* UFortAthenaAISpawnerData::CreateComponentListFromClass(UClass* AISpawnerDataClass, UObject* OuterObject)
{
    static auto bInlined = Anchor::Exists()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .If(!::Anchor::Exists().Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass")).Find("setnz *; add r*, r*; mov [*+0x20], r*; call 0x*").Get())
        .Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
        .Find("setnz *; add r*, r*")
        .Get();

    if (bInlined)
    {
        static auto CreateComponentList = Anchor::Function<UFortAthenaAISpawnerDataComponentList* (*)(UFortAthenaAISpawnerData*, UObject*)>(TEXT("UFortAthenaAISpawnerData::CreateComponentList"))
            .Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("mov rcx, rax; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("call 0x*")
            .Target()
            .Find("mov rcx, rax; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea rcx, [*+0x*]; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("mov rcx, rax; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
            .Find("setnz *; add r*, r*")
            .Find("mov rdx, *; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Native(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
            .Find("mov rdx, rdi; mov rcx, rax; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("lea rcx, [rsp+0x*]; mov rdx, *; call 0x*")
            .Find("call 0x*")
            .Target()
            .Find("mov rdx, rdi; mov rcx, rax; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Native(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
            .Find("mov rcx, rax; mov rdx, rdi; call 0x*")
            .Find("call 0x*")
            .Target()
            .Or()
            .Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
            .Find("setnz *")
            .Find("add [*+0x20], *")
            .Find("mov rcx, rax; mov rdx, r*; call 0x*")
            .Find("call 0x*")
            .Target()
            .Get();

        auto SpawnerData = AISpawnerDataClass ? (UFortAthenaAISpawnerData*)AISpawnerDataClass->GetDefaultObject() : nullptr;

        return SpawnerData ? CreateComponentList(SpawnerData, OuterObject) : nullptr;
    }

    static auto CreateComponentListFromClass = Anchor::Function<UFortAthenaAISpawnerDataComponentList* (*)(UClass*, UObject*)>(TEXT("UFortAthenaAISpawnerData::CreateComponentListFromClass"))
        .Native(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
        .Get();

    static auto bClassByAddress = Anchor::Exists()
        .Exec(TEXT("/Script/FortniteGame.FortAthenaAISpawnerData:CreateComponentListFromClass"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Find("lea rcx, [rsp+0x*]; mov [rcx], rax; call 0x*")
        .Get();

    if (bClassByAddress)
        return ((UFortAthenaAISpawnerDataComponentList* (*)(UClass* const*, UObject*))CreateComponentListFromClass)(&AISpawnerDataClass, OuterObject);

    return CreateComponentListFromClass(AISpawnerDataClass, OuterObject);
}

FGameplayTagContainer& UFortAthenaAISpawnerData::GetDescriptorTag()
{
    static auto DescriptorTag = GetClass()->FindPropertyByName(FName(TEXT("DescriptorTag")));

    return *DescriptorTag->ContainerPtrToValuePtr<FGameplayTagContainer>(this);
}
