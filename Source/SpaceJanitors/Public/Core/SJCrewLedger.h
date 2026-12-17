#pragma once

#include "Core/SJRules.h"

namespace SJ
{
    constexpr int CargoCapacity = 6;
    constexpr int ContractQuota = 12;
    constexpr int ContractReward = 100;

    // Authoritative shared ledger. All failed operations leave the ledger unchanged.
    // The first contract is automatically rewarded on the sale that crosses its quota.
    struct CrewLedger
    {
        int Credits = 0;
        int VacuumTier = 1;
        int CargoCount = 0;
        int CargoValue = 0;
        int SoldCount = 0;
    };

    constexpr bool ValidLedger(const CrewLedger& l)
    {
        return l.Credits >= 0 && l.VacuumTier >= 1 && l.VacuumTier <= 5
            && l.CargoCount >= 0 && l.CargoCount <= CargoCapacity
            && l.CargoValue >= l.CargoCount && l.CargoValue <= l.CargoCount * 10000
            && l.SoldCount >= 0;
    }

    inline bool Deposit(CrewLedger& l, int value)
    {
        if (!ValidLedger(l) || !ValidValue(value) || !CanStore(l.CargoCount, CargoCapacity)) return false;
        ++l.CargoCount;
        l.CargoValue += value;
        return true;
    }

    inline bool SellCargo(CrewLedger& l)
    {
        if (!ValidLedger(l) || l.CargoCount == 0) return false;
        if (l.SoldCount > std::numeric_limits<int>::max() - l.CargoCount) return false;
        const int newSold = l.SoldCount + l.CargoCount;
        const int reward = l.SoldCount < ContractQuota && newSold >= ContractQuota ? ContractReward : 0;
        const int income = l.CargoValue + reward; // bounded by capacity * max scrap value
        if (l.Credits > std::numeric_limits<int>::max() - income) return false;
        l.Credits += income;
        l.SoldCount = newSold;
        l.CargoCount = 0;
        l.CargoValue = 0;
        return true;
    }

    inline bool UpgradeCrew(CrewLedger& l)
    {
        if (!ValidLedger(l)) return false;
        auto tier = static_cast<Tier>(l.VacuumTier);
        if (!PurchaseNext(tier, l.Credits)) return false;
        l.VacuumTier = static_cast<int>(tier);
        return true;
    }
}
