#include "SJGameMode.h"
#include "SJCharacter.h"
#include "SJGameState.h"
#include "SJScrap.h"
#include "SJRecycler.h"
#include "SJHUD.h"
#include "Engine/World.h"

ASJGameMode::ASJGameMode()
{
    DefaultPawnClass = ASJCharacter::StaticClass();
    GameStateClass = ASJGameState::StaticClass();
    HUDClass = ASJHUD::StaticClass();
}
void ASJGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (!bSpawnPrototypeArena) return;
    auto* World = GetWorld();
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    World->SpawnActor<ASJRecycler>(FVector(400,-350,35), FRotator::ZeroRotator, Params);
    for (int i=0; i<16; ++i) {
        const FVector Position(350 + (i/4)*180, -60 + (i%4)*180, 90);
        const FTransform Transform(FRotator::ZeroRotator, Position);
        auto* Scrap = World->SpawnActorDeferred<ASJScrap>(ASJScrap::StaticClass(), Transform, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
        if (!Scrap) continue;
        Scrap->MassGrams = i<8 ? 2000 : i<12 ? 9000 : 25000;
        Scrap->CreditValue = i<8 ? 15 : i<12 ? 35 : 70;
        Scrap->FinishSpawning(Transform);
    }
}
