#include "Core/SJRules.h"
#include <cassert>
#include <iostream>
int main()
{
    using namespace SJ;
    assert(CanPull(Tier::Rusty, 5000));
    assert(!CanPull(Tier::Rusty, 5001));
    assert(!CanPull(Tier::Rusty, 0));
    assert(!CanPull(static_cast<Tier>(99), 1));
    for (int i=2; i<=5; ++i) {
        auto a=Spec(static_cast<Tier>(i-1)), b=Spec(static_cast<Tier>(i));
        assert(b.MaxMassGrams>a.MaxMassGrams && b.RangeCm>a.RangeCm && b.PullAccel>a.PullAccel);
    }
    assert(LaunchDamage(2000)==14 && LaunchDamage(9000)==28);
    assert(LaunchDamage(20000)==50 && LaunchDamage(-1)==0);
    assert(RemainingHealth(10, 20)==0 && RemainingHealth(20, -1)==20);
    assert(RemainingHealth(20, 7)==13);
    assert(CanStore(3,4) && !CanStore(4,4) && !CanStore(-1,4));
    Tier tier=Tier::Rusty;
    int credits=89;
    assert(!PurchaseNext(tier,credits) && credits==89 && tier==Tier::Rusty);
    assert(CreditSale(credits,1));
    assert(PurchaseNext(tier,credits) && credits==0 && tier==Tier::Magnetic);
    assert(!CreditSale(credits,-1) && credits==0);
    credits=std::numeric_limits<int>::max();
    assert(!CreditSale(credits,1));
    credits=1520;
    assert(PurchaseNext(tier,credits));
    assert(PurchaseNext(tier,credits));
    assert(PurchaseNext(tier,credits) && credits==0 && tier==Tier::BlackHole);
    assert(!PurchaseNext(tier,credits));
    // The real prototype fixture must fund the first three progression steps.
    // No respawns, bonuses or cosmetics are assumed.
    tier = Tier::Rusty;
    credits = 0;
    for (int i=0; i<PrototypeScrapCount; ++i) {
        auto scrap=PrototypeScrap(i);
        assert(CanPull(tier,scrap.MassGrams));
        for (int item=0; item<scrap.Count; ++item) assert(CreditSale(credits,scrap.CreditValue));
        assert(PurchaseNext(tier,credits));
    }
    assert(tier==Tier::Gravity && credits==60);
    std::cout << "All portable gameplay rules passed\n";
}
