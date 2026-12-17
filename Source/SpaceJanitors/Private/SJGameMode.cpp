#include "SJGameMode.h"
#include "SJCharacter.h"
#include "SJGameState.h"
#include "SJScrap.h"
#include "SJRecycler.h"
#include "SJHUD.h"
#include "SJTarget.h"
#include "SJDrone.h"
#include "Core/SJRules.h"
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
    World->SpawnActor<ASJTarget>(FVector(800,-500,80), FRotator::ZeroRotator, Params);
    World->SpawnActor<ASJDrone>(FVector(-850,600,60), FRotator::ZeroRotator, Params);
    int32 Index = 0;
    for (int32 Group=0; Group<SJ::PrototypeScrapCount; ++Group) {
        const auto Spec = SJ::PrototypeScrap(Group);
        for (int32 i=0; i<Spec.Count; ++i, ++Index) {
            const FVector Position(350 + (Index/4)*180, -60 + (Index%4)*180, 90);
            const FTransform Transform(FRotator::ZeroRotator, Position);
            auto* Scrap = World->SpawnActorDeferred<ASJScrap>(ASJScrap::StaticClass(), Transform, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
            if (!Scrap) continue;
            Scrap->MassGrams = Spec.MassGrams;
            Scrap->CreditValue = Spec.CreditValue;
            Scrap->FinishSpawning(Transform);
        }
    }
}
