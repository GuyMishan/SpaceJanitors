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
#include "UObject/Package.h"

ASJGameMode::ASJGameMode()
{
    DefaultPawnClass = ASJCharacter::StaticClass();
    GameStateClass = ASJGameState::StaticClass();
    HUDClass = ASJHUD::StaticClass();
}
APlayerController* ASJGameMode::Login(UPlayer* NewPlayer, ENetRole InRemoteRole,
    const FString& Portal, const FString& Options, const FUniqueNetIdRepl& UniqueId,
    FString& ErrorMessage)
{
    // Recheck capacity at login: more than one client may have passed PreLogin
    // before either acquired a controller. Include the listen host and any
    // spectator/split-screen controllers in the same four-seat prototype limit.
    constexpr int32 MaxCrewPlayers = 4;
    const int32 SeatLimit = bUseCampaignEconomy ? FMath::Clamp(CampaignCrewSize, 1, MaxCrewPlayers) : MaxCrewPlayers;
    if (GetWorld()->GetNumPlayerControllers() >= SeatLimit) {
        ErrorMessage = TEXT("Crew is full.");
        return nullptr;
    }
    return Super::Login(NewPlayer, InRemoteRole, Portal, Options, UniqueId, ErrorMessage);
}
void ASJGameMode::BeginPlay()
{
    Super::BeginPlay();
    auto* World = GetWorld();
    if (!HasAuthority() || !World) return;
    if (bUseCampaignEconomy) {
        if (auto* State = World->GetGameState<ASJGameState>())
            State->StartCampaignEconomy(FMath::Clamp(CampaignCrewSize, 1, 4));
        return;
    }
    if (!bSpawnPrototypeArena) return;

    // Match the complete package, not just its leaf name. PIE renames the
    // package with the world's streaming prefix (e.g. UEDPIE_0_).
    const FString MapPackage = World->GetOutermost()->GetName();
    const FString YardPackage = TEXT("/Game/Maps/PrototypeYard");
    const FString PrefixedYardPackage = FString(TEXT("/Game/Maps/")) +
        World->StreamingLevelsPrefix + TEXT("PrototypeYard");
    if (MapPackage != YardPackage && MapPackage != PrefixedYardPackage) return;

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
            Scrap->bRecoverOutsidePrototypeYard = true;
            Scrap->MassGrams = Spec.MassGrams;
            Scrap->CreditValue = Spec.CreditValue;
            Scrap->FinishSpawning(Transform);
        }
    }
}
