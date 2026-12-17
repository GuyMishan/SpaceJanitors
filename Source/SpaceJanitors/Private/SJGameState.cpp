#include "SJGameState.h"
#include "Core/SJCrewLedger.h"
#include "Net/UnrealNetwork.h"

namespace
{
    SJ::CrewLedger ReadLedger(const FSJCrewSnapshot& Crew)
    {
        return {Crew.Credits, Crew.VacuumTier, Crew.CargoCount, Crew.CargoValue, Crew.SoldCount};
    }
    void WriteLedger(FSJCrewSnapshot& Crew, const SJ::CrewLedger& Ledger)
    {
        Crew.Credits = Ledger.Credits;
        Crew.VacuumTier = Ledger.VacuumTier;
        Crew.CargoCount = Ledger.CargoCount;
        Crew.CargoValue = Ledger.CargoValue;
        Crew.SoldCount = Ledger.SoldCount;
    }
}

bool ASJGameState::DepositScrap(int32 Value)
{
    if (!HasAuthority()) return false;
    auto Ledger = ReadLedger(Crew);
    if (!SJ::Deposit(Ledger, Value)) return false;
    WriteLedger(Crew, Ledger);
    ForceNetUpdate();
    return true;
}
bool ASJGameState::SellCargo()
{
    if (!HasAuthority()) return false;
    auto Ledger = ReadLedger(Crew);
    if (!SJ::SellCargo(Ledger)) return false;
    WriteLedger(Crew, Ledger);
    ForceNetUpdate();
    return true;
}
bool ASJGameState::Upgrade()
{
    if (!HasAuthority()) return false;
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
