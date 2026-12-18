#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Core/SJEconomy.h"
#include "SJGameState.generated.h"

USTRUCT(BlueprintType)
struct FSJCrewSnapshot
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly) int64 Credits = 0;
    UPROPERTY(BlueprintReadOnly) int32 VacuumTier = 1;
    UPROPERTY(BlueprintReadOnly) int32 CargoCount = 0;
    UPROPERTY(BlueprintReadOnly) int32 CargoValue = 0;
    UPROPERTY(BlueprintReadOnly) int32 CargoNetValue = 0;
    UPROPERTY(BlueprintReadOnly) int32 CargoRecoveryOffset = 0;
    UPROPERTY(BlueprintReadOnly) int32 RecoveryOutstanding = 0;
    UPROPERTY(BlueprintReadOnly) int32 SoldCount = 0;
    UPROPERTY(BlueprintReadOnly) bool bCampaign = false;
    UPROPERTY(BlueprintReadOnly) int32 CrewSize = 1;
    UPROPERTY(BlueprintReadOnly) int32 CargoCapacity = 6;
    UPROPERTY(BlueprintReadOnly) int32 WorldIndex = 0;
    UPROPERTY(BlueprintReadOnly) int32 UnlockedWorld = 0;
    UPROPERTY(BlueprintReadOnly) int32 RequiredSold = 12;
    UPROPERTY(BlueprintReadOnly) int32 KilledCount = 0;
    UPROPERTY(BlueprintReadOnly) int32 RequiredKills = 0;
    UPROPERTY(BlueprintReadOnly) int32 RepeatSold = 0;
    UPROPERTY(BlueprintReadOnly) int32 RepeatKilled = 0;
    UPROPERTY(BlueprintReadOnly) bool bRepeatJobUnlocked = false;
    UPROPERTY(BlueprintReadOnly) int32 Reserved = 0;
    UPROPERTY(BlueprintReadOnly) int64 Spendable = 0;
    UPROPERTY(BlueprintReadOnly) int32 VacuumPrice = 90;
    UPROPERTY(BlueprintReadOnly) int32 VacuumModules = 0;
    UPROPERTY(BlueprintReadOnly) int32 SuitModules = 0;
    UPROPERTY(BlueprintReadOnly) int32 ShipModules = 0;
    UPROPERTY(BlueprintReadOnly) int32 SuitTier = 1;
    UPROPERTY(BlueprintReadOnly) int32 ShipTier = 0;
    UPROPERTY(BlueprintReadOnly) bool bContractComplete = false;
    UPROPERTY(BlueprintReadOnly) bool bUltimate = false;
    UPROPERTY(BlueprintReadOnly) TArray<int64> CosmeticTokens;
};

UCLASS()
class SPACEJANITORS_API ASJGameState : public AGameStateBase
{
    GENERATED_BODY()
public:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    UPROPERTY(Replicated, BlueprintReadOnly) FSJCrewSnapshot Crew;
    bool DepositScrap(int32 Value, int32 WorldIndex = -1, int32 SourceId = -1, int64 Generation = 0);
    bool SellCargo();
    bool Upgrade();
    // Trusted authority entry points for authored lobby, NPCs, enemies and gates.
    // Not RPCs: callers must verify identity, proximity and world objective.
    bool StartCampaignEconomy(int32 CrewSize);
    bool CampaignKill(int32 WorldIndex, int32 SourceId, int64 Generation = 0);
    bool CanFightCampaignBoss(int32 WorldIndex, int64 Generation = 0) const;
    bool CampaignBoss(int32 WorldIndex, int64 Generation = 0);
    int64 CampaignReadyGeneration(int32 WorldIndex, SJ::Economy::SourceKind Kind, int32 SourceId) const;
    bool CampaignBuyGear(SJ::Economy::Gear Gear);
    bool CampaignBuyModule(SJ::Economy::Module Module, int32 WorldIndex = -1);
    bool CampaignClaimOptionalRoute(SJ::Economy::Route Route, bool bVerifiedObjective);
    bool CampaignUpgradeCompanion(SJ::Economy::Companion Role);
    bool CampaignFinishGate(bool bVerifiedObjective);
    bool CampaignTravel(int32 WorldIndex);
    bool CampaignClaimSide(bool bVerifiedObjective);
    bool CampaignBuySkin(int32 Seat, int32 WorldIndex, int32 SkinId);
    int32 CampaignOpenCapsule(int32 Seat, int32 WorldIndex);
private:
    SJ::Economy::Ledger Campaign{0};
    void SyncCampaign();
};
