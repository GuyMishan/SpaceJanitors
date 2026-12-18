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
    DrawText(FString::Printf(TEXT("CREW: %lld credits   |   VACUUM: Tier %d"), static_cast<long long>(Crew.Credits), Crew.VacuumTier), FLinearColor::White, 24, 24, nullptr, 1.2f);
    if (Crew.bCampaign) {
        DrawText(FString::Printf(TEXT("CARGO: %d/%d | Gross: %d | Net sale: %d | Advance offset: %d"),
            Crew.CargoCount, Crew.CargoCapacity, Crew.CargoValue, Crew.CargoNetValue, Crew.CargoRecoveryOffset),
            FLinearColor::White, 24, 52);
    } else {
        DrawText(FString::Printf(TEXT("CARGO: %d/%d   |   Sale value: %d"),
            Crew.CargoCount, Crew.CargoCapacity, Crew.CargoValue), FLinearColor::White, 24, 52);
    }
    if (Crew.bCampaign) {
        DrawText(FString::Printf(TEXT("WORLD %d: Scrap %d/%d | Mobs %d/%d | %s"), Crew.WorldIndex+1,
            Crew.SoldCount, Crew.RequiredSold, Crew.KilledCount, Crew.RequiredKills,
            Crew.bContractComplete ? TEXT("COMPLETE") : TEXT("OPEN")), FLinearColor::Yellow, 24, 78);
        if (Crew.bRepeatJobUnlocked)
            DrawText(FString::Printf(TEXT("Repeat job: Scrap %d/%d | Mobs %d/%d"), Crew.RepeatSold,
                SJ::Economy::RepeatQuota(SJ::Economy::SourceCount(Crew.WorldIndex,Crew.CrewSize,false)),
                Crew.RepeatKilled, SJ::Economy::RepeatQuota(SJ::Economy::SourceCount(Crew.WorldIndex,Crew.CrewSize,true))),
                FLinearColor::Green,24,182);
        DrawText(FString::Printf(TEXT("Reserved: %d | Optional: %lld | Suit: %d | Ship: %d"),
            Crew.Reserved, static_cast<long long>(Crew.Spendable), Crew.SuitTier, Crew.ShipTier), FLinearColor::White, 24, 156);
    } else {
        DrawText(FString::Printf(TEXT("CONTRACT: Scrap recovery %d/%d   |   %s"),
            FMath::Min(Crew.SoldCount, Crew.RequiredSold), Crew.RequiredSold,
            Crew.bContractComplete ? TEXT("COMPLETE") : TEXT("100 bonus credits")), FLinearColor::Yellow, 24, 78);
    }
    const auto* Character = Cast<ASJCharacter>(GetOwningPawn());
    if (Character && IsValid(Character->HeldScrap)) {
        if (Crew.bCampaign) {
            const int32 Gross = SJ::Economy::HarvestValue(Character->HeldScrap->CampaignWorldIndex,
                Crew.CrewSize, false, Character->HeldScrap->CampaignSourceId, Character->HeldScrap->CampaignGeneration);
            const int32 RemainingAdvance = Character->HeldScrap->CampaignGeneration == 0 ? FMath::Max(0, Crew.RecoveryOutstanding - Crew.CargoRecoveryOffset) : 0;
            DrawText(FString::Printf(TEXT("Tethered scrap: %d gross | %d additional net"), Gross,
                Gross - FMath::Min(Gross, RemainingAdvance)), FLinearColor::Green, 24, 104);
        } else {
            DrawText(FString::Printf(TEXT("Tethered scrap: %d credits"), Character->HeldScrap->CreditValue),
                FLinearColor::Green, 24, 104);
        }
    }
    if (Character) {
        DrawText(FString::Printf(TEXT("SUIT: %d%% %s"), Character->SuitIntegrity, Character->IsDowned() ? TEXT("| DOWNED") : TEXT("")), Character->IsDowned() ? FLinearColor::Red : FLinearColor::White, 24, 130);
        const FString Message = Character->GetActionMessage();
        if (!Message.IsEmpty()) DrawText(Message, FLinearColor::Cyan, 24, Canvas->ClipY-83);
    }
    const FString UpgradeLabel = Crew.VacuumPrice > 0
        ? FString::Printf(TEXT("U Host vacuum/ability upgrade (%d)"), Crew.VacuumPrice)
        : TEXT("Vacuum upgrade unavailable here");
    DrawText(TEXT("LMB Vacuum | RMB Launch | E Deposit | F Sell | R Rescue"), FLinearColor::White, 24, Canvas->ClipY-52);
    DrawText(UpgradeLabel, FLinearColor::White, 24, Canvas->ClipY-28);
}
