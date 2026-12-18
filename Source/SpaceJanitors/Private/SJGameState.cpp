#include "SJGameState.h"
#include "Core/SJCrewLedger.h"
#include "Net/UnrealNetwork.h"
#include "HAL/PlatformTime.h"

namespace
{
    int64 FarmNow() { return static_cast<int64>(FPlatformTime::Seconds() * 1000.0); }
    SJ::CrewLedger ReadLedger(const FSJCrewSnapshot& Crew)
    {
        return {static_cast<int32>(Crew.Credits), Crew.VacuumTier, Crew.CargoCount, Crew.CargoValue, Crew.SoldCount};
    }
    void WriteLedger(FSJCrewSnapshot& Crew, const SJ::CrewLedger& Ledger)
    {
        Crew.Credits = Ledger.Credits;
        Crew.VacuumTier = Ledger.VacuumTier;
        Crew.CargoCount = Ledger.CargoCount;
        Crew.CargoValue = Ledger.CargoValue;
        Crew.CargoNetValue = Ledger.CargoValue;
        Crew.CargoRecoveryOffset = 0;
        Crew.RecoveryOutstanding = 0;
        Crew.SoldCount = Ledger.SoldCount;
        Crew.bContractComplete = Ledger.SoldCount >= SJ::ContractQuota;
        Crew.VacuumPrice = Ledger.VacuumTier < 5 ? SJ::Spec(static_cast<SJ::Tier>(Ledger.VacuumTier+1)).UpgradeCost : 0;
    }
}

bool ASJGameState::DepositScrap(int32 Value, int32 WorldIndex, int32 SourceId, int64 Generation)
{
    if (!HasAuthority()) return false;
    if (Crew.bCampaign) {
        if (!Campaign.Deposit(WorldIndex, SourceId, Generation, FarmNow())) return false;
        SyncCampaign(); return true;
    }
    auto Ledger = ReadLedger(Crew);
    if (!SJ::Deposit(Ledger, Value)) return false;
    WriteLedger(Crew, Ledger);
    ForceNetUpdate();
    return true;
}
bool ASJGameState::SellCargo()
{
    if (!HasAuthority()) return false;
    if (Crew.bCampaign) {
        if (!Campaign.Sell()) return false;
        Campaign.ClaimContract();
        Campaign.ClaimRepeatContract();
        SyncCampaign(); return true;
    }
    auto Ledger = ReadLedger(Crew);
    if (!SJ::SellCargo(Ledger)) return false;
    WriteLedger(Crew, Ledger);
    ForceNetUpdate();
    return true;
}
bool ASJGameState::Upgrade()
{
    if (!HasAuthority()) return false;
    if (Crew.bCampaign) return CampaignBuyGear(SJ::Economy::Gear::Vacuum);
    auto Ledger = ReadLedger(Crew);
    if (!SJ::UpgradeCrew(Ledger)) return false;
    WriteLedger(Crew, Ledger);
    ForceNetUpdate();
    return true;
}
void ASJGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(ASJGameState, Crew);
}

bool ASJGameState::StartCampaignEconomy(int32 CrewSize)
{
    if (!HasAuthority() || Crew.bCampaign || !SJ::Economy::Scale(CrewSize) ||
        Crew.Credits || Crew.CargoCount || Crew.SoldCount || Crew.VacuumTier != 1) return false;
    Campaign = SJ::Economy::Ledger(CrewSize);
    SyncCampaign(); return true;
}
void ASJGameState::SyncCampaign()
{
    const int32 World = Campaign.World();
    const auto* P = Campaign.GetWorld(World);
    Crew.bCampaign = true;
    Crew.CrewSize = Campaign.CrewSize();
    Crew.Credits = Campaign.Balance();
    Crew.VacuumTier = Campaign.VacuumTier();
    Crew.CargoCount = Campaign.CargoItems();
    Crew.CargoCapacity = Campaign.Capacity();
    Crew.CargoValue = Campaign.PendingCredits();
    Crew.CargoNetValue = Campaign.PendingNetCredits();
    Crew.CargoRecoveryOffset = Campaign.PendingRecoveryOffset();
    Crew.RecoveryOutstanding = Campaign.RecoveryOutstanding();
    Crew.SoldCount = P->Sold;
    Crew.KilledCount = int32(P->Killed.count());
    Crew.RequiredSold = SJ::Economy::Quota(SJ::Economy::SourceCount(World, Crew.CrewSize, false));
    Crew.RequiredKills = SJ::Economy::Quota(SJ::Economy::SourceCount(World, Crew.CrewSize, true));
    Crew.RepeatSold = P->RepeatSold;
    Crew.RepeatKilled = P->RepeatKilled;
    Crew.bRepeatJobUnlocked = P->Gate;
    Crew.WorldIndex = World;
    Crew.UnlockedWorld = Campaign.UnlockedWorld();
    Crew.Reserved = Campaign.Reserved();
    Crew.Spendable = Campaign.Spendable();
    Crew.VacuumPrice = !P->GearBought[0] && World == Crew.UnlockedWorld && !Campaign.Complete()
        ? SJ::Economy::GearPrice(World, SJ::Economy::Gear::Vacuum) : 0;
    Crew.VacuumModules = Campaign.ModuleLevel(SJ::Economy::Module::Vacuum);
    Crew.SuitModules = Campaign.ModuleLevel(SJ::Economy::Module::Suit);
    Crew.ShipModules = Campaign.ModuleLevel(SJ::Economy::Module::Ship);
    Crew.SuitTier = Campaign.SuitTier();
    Crew.ShipTier = Campaign.ShipTier();
    Crew.bUltimate = Campaign.Ultimate();
    Crew.bContractComplete = P->Contract;
    Crew.CosmeticTokens.SetNum(Crew.CrewSize);
    for (int32 I = 0; I < Crew.CrewSize; ++I) Crew.CosmeticTokens[I] = Campaign.GetPlayer(I)->Tokens;
    ForceNetUpdate();
}
bool ASJGameState::CampaignKill(int32 WorldIndex, int32 SourceId, int64 Generation)
{
    if (!HasAuthority() || !Crew.bCampaign || !Campaign.Kill(WorldIndex, SourceId, Generation, FarmNow())) return false;
    Campaign.ClaimContract();
    Campaign.ClaimRepeatContract();
    SyncCampaign(); return true;
}
bool ASJGameState::CanFightCampaignBoss(int32 WorldIndex, int64 Generation) const
{
    return HasAuthority() && Crew.bCampaign && WorldIndex == Campaign.World() && Campaign.CanDefeatBoss(Generation, FarmNow());
}
bool ASJGameState::CampaignBoss(int32 WorldIndex, int64 Generation)
{
    if (!CanFightCampaignBoss(WorldIndex, Generation) || !Campaign.DefeatBoss(Generation, FarmNow())) return false;
    SyncCampaign(); return true;
}
bool ASJGameState::CampaignBuyGear(SJ::Economy::Gear Gear)
{
    if (!HasAuthority() || !Crew.bCampaign || !Campaign.BuyGear(Gear)) return false;
    SyncCampaign(); return true;
}
bool ASJGameState::CampaignBuyModule(SJ::Economy::Module Module, int32 WorldIndex)
{
    if (!HasAuthority() || !Crew.bCampaign || !Campaign.BuyModule(Module, WorldIndex)) return false;
    SyncCampaign(); return true;
}
bool ASJGameState::CampaignUpgradeCompanion(SJ::Economy::Companion Role)
{
    if (!HasAuthority() || !Crew.bCampaign || !Campaign.UpgradeCompanion(Role)) return false;
    SyncCampaign(); return true;
}
bool ASJGameState::CampaignFinishGate(bool bVerifiedObjective)
{
    if (!HasAuthority() || !Crew.bCampaign || !Campaign.FinishGate(bVerifiedObjective)) return false;
    SyncCampaign(); return true;
}
bool ASJGameState::CampaignTravel(int32 WorldIndex)
{
    if (!HasAuthority() || !Crew.bCampaign || !Campaign.Travel(WorldIndex)) return false;
    SyncCampaign(); return true;
}
bool ASJGameState::CampaignClaimSide(bool bVerifiedObjective)
{
    if (!HasAuthority() || !Crew.bCampaign || !Campaign.ClaimSide(bVerifiedObjective)) return false;
    SyncCampaign(); return true;
}
bool ASJGameState::CampaignBuySkin(int32 Seat, int32 WorldIndex, int32 SkinId)
{
    if (!HasAuthority() || !Crew.bCampaign || !Campaign.BuySkin(Seat, WorldIndex, SkinId)) return false;
    SyncCampaign(); return true;
}
int32 ASJGameState::CampaignOpenCapsule(int32 Seat, int32 WorldIndex)
{
    if (!HasAuthority() || !Crew.bCampaign) return -1;
    const int32 Missing = Campaign.MissingSkins(Seat, WorldIndex);
    if (Missing <= 0) return -1;
    const int32 Skin = Campaign.OpenCapsule(Seat, WorldIndex, FMath::RandRange(0, Missing - 1));
    if (Skin >= 0) SyncCampaign();
    return Skin;
}

bool ASJGameState::CampaignClaimOptionalRoute(SJ::Economy::Route Route, bool bVerifiedObjective)
{
    if (!HasAuthority() || !Crew.bCampaign || !Campaign.ClaimOptionalRoute(Route, bVerifiedObjective)) return false;
    SyncCampaign(); return true;
}

int64 ASJGameState::CampaignReadyGeneration(int32 WorldIndex, SJ::Economy::SourceKind Kind, int32 SourceId) const
{
    return HasAuthority() && Crew.bCampaign ? Campaign.ReadyGeneration(WorldIndex,Kind,SourceId,FarmNow()) : -1;
}
