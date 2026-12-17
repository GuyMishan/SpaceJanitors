#include "SJHUD.h"
#include "SJGameState.h"
#include "SJCharacter.h"
#include "SJScrap.h"
#include "Core/SJRules.h"
#include "Engine/Canvas.h"
#include "Engine/World.h"

void ASJHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas) return;
    const float X = Canvas->ClipX/2.f, Y = Canvas->ClipY/2.f;
    DrawLine(X-6,Y,X+6,Y,FLinearColor::White,2);
    DrawLine(X,Y-6,X,Y+6,FLinearColor::White,2);
    const auto* State = GetWorld()->GetGameState<ASJGameState>();
    if (!State) return;
    DrawText(FString::Printf(TEXT("CREW: %d credits   |   VACUUM: Tier %d"), State->CrewCredits, State->VacuumTier), FLinearColor::White, 24, 24, nullptr, 1.2f);
    const auto* Character = Cast<ASJCharacter>(GetOwningPawn());
    if (Character && IsValid(Character->HeldScrap)) {
        DrawText(FString::Printf(TEXT("Tethered scrap: %d credits"), Character->HeldScrap->CreditValue), FLinearColor::Green, 24, 60);
    }
    const int32 NextCost = State->VacuumTier < 5 ? SJ::Spec(static_cast<SJ::Tier>(State->VacuumTier+1)).UpgradeCost : 0;
    DrawText(FString::Printf(TEXT("LMB Hold vacuum | RMB Launch | E Recycle | U Host upgrade (%d)"), NextCost), FLinearColor::White, 24, Canvas->ClipY-45);
}
