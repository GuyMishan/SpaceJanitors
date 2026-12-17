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
    std::cout << "All portable gameplay rules passed\n";
}
