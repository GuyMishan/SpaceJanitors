#include "SJHUD.h"
#include "SJGameState.h"
#include "SJCharacter.h"
#include "SJScrap.h"
#include "Core/SJCrewLedger.h"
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
    const auto& Crew = State->Crew;
    DrawText(FString::Printf(TEXT("CREW: %d credits   |   VACUUM: Tier %d"), Crew.Credits, Crew.VacuumTier), FLinearColor::White, 24, 24, nullptr, 1.2f);
    DrawText(FString::Printf(TEXT("CARGO: %d/%d   |   Sale value: %d"), Crew.CargoCount, SJ::CargoCapacity, Crew.CargoValue), FLinearColor::White, 24, 52);
    DrawText(FString::Printf(TEXT("CONTRACT: Scrap recovery %d/%d   |   %s"), FMath::Min(Crew.SoldCount, SJ::ContractQuota), SJ::ContractQuota,
        Crew.SoldCount >= SJ::ContractQuota ? TEXT("COMPLETE") : TEXT("100 bonus credits")), FLinearColor::Yellow, 24, 78);
    const auto* Character = Cast<ASJCharacter>(GetOwningPawn());
    if (Character && IsValid(Character->HeldScrap)) {
        DrawText(FString::Printf(TEXT("Tethered scrap: %d credits"), Character->HeldScrap->CreditValue), FLinearColor::Green, 24, 104);
    }
    if (Character) {
        DrawText(FString::Printf(TEXT("SUIT: %d%% %s"), Character->SuitIntegrity, Character->IsDowned() ? TEXT("| DOWNED") : TEXT("")), Character->IsDowned() ? FLinearColor::Red : FLinearColor::White, 24, 130);
        const FString Message = Character->GetActionMessage();
        if (!Message.IsEmpty()) DrawText(Message, FLinearColor::Cyan, 24, Canvas->ClipY-83);
    }
    const FString UpgradeLabel = Crew.VacuumTier < 5
        ? FString::Printf(TEXT("U Host upgrade (%d)"), SJ::Spec(static_cast<SJ::Tier>(Crew.VacuumTier+1)).UpgradeCost)
        : TEXT("Vacuum max tier");
    DrawText(TEXT("LMB Vacuum | RMB Launch | E Deposit | F Sell | R Rescue"), FLinearColor::White, 24, Canvas->ClipY-52);
    DrawText(UpgradeLabel, FLinearColor::White, 24, Canvas->ClipY-28);
}
