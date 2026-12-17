#include "Core/SJCrewLedger.h"
#include <cassert>
#include <iostream>
#include <random>

using namespace SJ;

static bool Equal(const CrewLedger& a, const CrewLedger& b)
{
    return a.Credits == b.Credits && a.VacuumTier == b.VacuumTier
        && a.CargoCount == b.CargoCount && a.CargoValue == b.CargoValue
        && a.SoldCount == b.SoldCount;
}

int main()
{
    CrewLedger l;
    assert(ValidLedger(l));
    assert(!SellCargo(l) && !UpgradeCrew(l));
    assert(!Deposit(l, 0) && !Deposit(l, -1) && !Deposit(l, 10001));
    assert(Equal(l, CrewLedger{}));

    for (int i=0; i<CargoCapacity; ++i) assert(Deposit(l, 15));
    const auto full = l;
    assert(!Deposit(l, 35) && Equal(l, full));
    assert(l.Credits == 0 && l.CargoValue == 90 && l.SoldCount == 0);
    assert(SellCargo(l) && l.Credits == 90 && l.SoldCount == 6);
    const auto sold = l;
    assert(!SellCargo(l) && Equal(l, sold));
    assert(UpgradeCrew(l) && l.Credits == 0 && l.VacuumTier == 2);
    for (int i=0; i<CargoCapacity; ++i) assert(Deposit(l, 35));
    assert(SellCargo(l) && l.Credits == 310 && l.SoldCount == ContractQuota);
    assert(Deposit(l, 15) && SellCargo(l) && l.Credits == 325 && l.SoldCount == 13);

    // Valid aggregate sale over a single item's upper limit.
    l = {};
    for (int i=0; i<CargoCapacity; ++i) assert(Deposit(l, 10000));
    assert(SellCargo(l) && l.Credits == 60000);
    // Overflow failure must preserve the cargo and every counter.
    l = {std::numeric_limits<int>::max()-50, 1, 1, 15, ContractQuota-1};
    auto before = l;
    assert(!SellCargo(l) && Equal(l, before)); // bonus itself would overflow
    l = {0, 1, 1, 15, std::numeric_limits<int>::max()};
    before = l;
    assert(!SellCargo(l) && Equal(l, before));
    l = {1000, 257, 0, 0, 0};
    before = l;
    assert(!UpgradeCrew(l) && !Deposit(l, 15) && Equal(l, before));
    l = {1000, 1, 0, 15, 0}; // inconsistent aggregate
    before = l;
    assert(!SellCargo(l) && !Deposit(l, 10) && Equal(l, before));

    // Actual yard fixture, now using the game ledger rather than individual sales.
    l = {};
    for (int group=0; group<PrototypeScrapCount; ++group) {
        const auto scrap=PrototypeScrap(group);
        assert(CanPull(static_cast<Tier>(l.VacuumTier), scrap.MassGrams));
        for (int item=0; item<scrap.Count; ++item) {
            if (l.CargoCount == CargoCapacity) assert(SellCargo(l));
            assert(Deposit(l,scrap.CreditValue));
        }
        assert(SellCargo(l));
        assert(UpgradeCrew(l));
    }
    assert(l.VacuumTier == 4 && l.Credits == 160 && l.SoldCount == 21 && l.CargoCount == 0);

    // Fixed-seed randomized interleaving models serialized crew requests.
    // Independent conservation oracle checks every operation, including failed ones.
    l = {};
    std::mt19937 rng(20261217);
    long long acceptedValue=0, spent=0;
    int acceptedCount=0;
    for (int i=0; i<10000; ++i) {
        before=l;
        bool ok=false;
        switch (rng()%3) {
            case 0: {
                int value=int(rng()%10020)-10;
                ok=Deposit(l,value);
                if (ok) { acceptedValue+=value; ++acceptedCount; }
                break;
            }
            case 1: ok=SellCargo(l); break;
            case 2:
                ok=UpgradeCrew(l);
                if (ok) spent+=Spec(static_cast<Tier>(l.VacuumTier)).UpgradeCost;
                break;
        }
        if (!ok) assert(Equal(l,before));
        assert(ValidLedger(l));
        assert(l.SoldCount+l.CargoCount == acceptedCount);
        const long long reward=l.SoldCount>=ContractQuota?ContractReward:0;
        assert(l.Credits+l.CargoValue+spent == acceptedValue+reward);
    }
    std::cout << "Crew ledger tests passed (10,000 deterministic interleaved requests)\n";
}
