#include "pch.h"
#include "FortniteGame.h"
#include "Scanner.h"

FLogCategoryBase& LogFort = *Anchor::Data<FLogCategoryBase*>(TEXT("LogFort"))
    .String(TEXT("SpawnDefaultPawnFor: Failed due to no world"))
    .Start()
    .Find("cmp byte ptr [0x*], *")
    .Target()
    .Or()
    .String(TEXT("FortGameModeAthena:%hs: Failed due to no start spot."))
    .Start()
    .Find("cmp byte ptr [0x*], *")
    .Target()
    .Or()
    .String(TEXT("[%s] FortGameModeAthena:: Failed due to no start spot."))
    .Start()
    .Find("cmp byte ptr [0x*], *")
    .Target()
    .Get();

FLogCategoryBase& LogFortBuilding = *Anchor::Data<FLogCategoryBase*>(TEXT("LogFortBuilding"))
    .String(TEXT("LogFortBuilding"), "lea rdx, [0x*]; mov r8b, *; mov r9b, *; call 0x*; lea rcx, [0x*]; call 0x*")
    .Last("lea rcx, [0x*]")
    .Target()
    .Or()
    .String(TEXT("LogFortBuilding"))
    .Last("lea rcx, [0x*]; lea rdx, [0x*]")
    .Target()
    .Or()
    .String(TEXT("LogFortBuilding"))
    .Find("lea rcx, [0x*]")
    .Target()
    .Get();

FLogCategoryBase& LogFortLoot = *Anchor::Data<FLogCategoryBase*>(TEXT("LogFortLoot"))
    .String(TEXT("LogFortLoot"), "lea rdx, [0x*]; mov r8b, *; mov r9b, *; call 0x*; lea rcx, [0x*]; call 0x*")
    .Last("lea rcx, [0x*]")
    .Target()
    .Or()
    .String(TEXT("LogFortLoot"))
    .Last("lea rcx, [0x*]; lea rdx, [0x*]")
    .Target()
    .Or()
    .String(TEXT("LogFortLoot"))
    .Find("lea rcx, [0x*]")
    .Target()
    .Get();
