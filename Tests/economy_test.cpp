#include "Core/SJEconomy.h"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
using namespace SJ::Economy;

static void Collect(Ledger& l, int w, int count, bool reverse = false) {
    const int n=SourceCount(w,l.CrewSize(),false);
    for (int i=0; i<count; ++i) {
        const int id=reverse ? n-1-i : i;
        if (l.CargoItems()==l.Capacity()) assert(l.Sell());
        assert(l.Deposit(w,id)); assert(!l.Deposit(w,id));
    }
    if(l.CargoItems()) assert(l.Sell());
    assert(!l.Sell());
}
static void CheckNetSale(Ledger& l) {
    const int gross=l.PendingCredits();
    const int outstanding=l.RecoveryOutstanding();
    const int offset=std::min(gross,outstanding);
    assert(l.PendingRecoveryOffset()==offset);
    assert(l.PendingNetCredits()==gross-offset);
    const int before=l.Balance();
    assert(l.Sell());
    assert(l.Balance()-before==gross-offset);
    assert(l.RecoveryOutstanding()==outstanding-offset);
    assert(l.PendingCredits()==0 && l.PendingNetCredits()==0 && l.PendingRecoveryOffset()==0);
}
static void Kill(Ledger& l,int w,int count,bool reverse=false) {
    const int n=SourceCount(w,l.CrewSize(),true);
    for(int i=0;i<count;++i) {
        const int id=reverse?n-1-i:i;
        assert(l.Kill(w,id)); assert(!l.Kill(w,id));
    }
}
static void Finish(Ledger& l,int w) {
    assert(l.ClaimContract()); assert(!l.ClaimContract());
    assert(!l.DefeatBoss()); assert(!l.BuyGear(Gear::Ship));
    assert(l.BuyGear(Gear::Vacuum)); assert(!l.BuyGear(Gear::Vacuum));
    assert(l.BuyGear(Gear::Suit));
    assert(l.DefeatBoss()); assert(!l.DefeatBoss());
    assert(!l.FinishGate(true));
    assert(l.BuyGear(Gear::Ship));
    assert(!l.FinishGate(false)); assert(l.FinishGate(true)); assert(!l.FinishGate(true));
    assert(l.Balance()>=0); assert(l.UnlockedWorld()==(w<4?w+1:4));
}
// Attempt every currently unlocked optional purchase from already cleared
// worlds, including side rewards and companion upgrades, then resume frontier.
static void SpendOptionalAlongRoute(Ledger& l, int frontier) {
    assert(l.CargoItems()==0);
    for (int prev=0;prev<frontier;++prev) {
        assert(l.Travel(prev));
        l.ClaimSide(true);
        for(int m=0;m<3;++m) l.BuyModule(static_cast<Module>(m));
        for(int r=0;r<3;++r)
            while(l.UpgradeCompanion(static_cast<Companion>(r))) {}
        assert(l.Balance()>=l.Reserved());
    }
    assert(l.Travel(frontier));
}
static void CheckEarlyOptional(int crew) {
    Ledger l(crew);
    Collect(l,0,SourceCount(0,crew,false));
    Kill(l,0,SourceCount(0,crew,true));
    Finish(l,0);
    assert(l.Balance()==200);
    assert(l.Reserved()==0 && l.Spendable()==200);
    assert(l.BuyModule(Module::Vacuum)); // before claiming any side reward
    assert(l.Balance()==140 && l.Spendable()==140);
    assert(l.ClaimSide(true));
    assert(l.CompanionTier(Companion::Attack)==1);
    assert(l.UpgradeCompanion(Companion::Attack));
    // Clear subsequent worlds on the cheapest normal-source quota route,
    // spending available optional funds before/after every major milestone.
    for (int w=1;w<Worlds;++w) {
        assert(l.Travel(w));
        SpendOptionalAlongRoute(l,w);
        // If accumulated savings can buy gear early, mandatory spending can use
        // those savings, but new frontier earnings must remain protected.
        l.BuyGear(Gear::Vacuum);
        l.BuyGear(Gear::Suit);
        const int ns=Quota(SourceCount(w,crew,false)), nm=Quota(SourceCount(w,crew,true));
        for(int id=0;id<ns;++id) {
            assert(l.Deposit(w,id));
            if(l.CargoItems()==l.Capacity() || id==ns-1) {
                assert(l.Sell());
                SpendOptionalAlongRoute(l,w);
            }
        }
        for(int id=0;id<nm;++id) {
            assert(l.Kill(w,id));
            SpendOptionalAlongRoute(l,w);
        }
        assert(l.ClaimContract());
        SpendOptionalAlongRoute(l,w);
        if(!l.GetWorld(w)->GearBought[0]) assert(l.BuyGear(Gear::Vacuum));
        SpendOptionalAlongRoute(l,w);
        if(!l.GetWorld(w)->GearBought[1]) assert(l.BuyGear(Gear::Suit));
        SpendOptionalAlongRoute(l,w);
        assert(l.DefeatBoss());
        SpendOptionalAlongRoute(l,w);
        assert(l.BuyGear(Gear::Ship));
        assert(l.FinishGate(true));
        assert(l.Balance()>=0);
    }
    assert(l.Complete());
}
static void Run(int crew, int pct, bool reverse) {
    Ledger l(crew);
    int gross=0, recovery=0, mandatory=0;
    for(int w=0;w<Worlds;++w) {
        assert(l.Travel(w)); assert(!l.Travel(w+1));
        assert(!l.ClaimContract());
        const int ns=SourceCount(w,crew,false), nm=SourceCount(w,crew,true);
        const int s=(ns*pct+99)/100,m=(nm*pct+99)/100;
        Collect(l,w,s,reverse); Kill(l,w,m,reverse);
        Finish(l,w);
        auto p=l.GetWorld(w);
        gross+=p->Earned; recovery+=p->Recovery; mandatory+=Budgets[w].Mandatory();
        assert(l.Balance()==gross-mandatory);
        assert(l.VacuumTier()==(w<4?w+2:5));
    }
    assert(l.Complete() && l.Ultimate() && l.SuitTier()==6 && l.ShipTier()==5);
    if(pct==100) {
        assert(gross==11200 && mandatory==8600 && recovery==0 && l.Balance()==2600);
        // All optional upgrades and every skin are obtainable without grinding.
        for(int w=0;w<Worlds;++w) {
            assert(l.Travel(w)); assert(!l.ClaimSide(false)); assert(l.ClaimSide(true)); assert(!l.ClaimSide(true));
            for(int m=0;m<3;++m) {
                assert(l.BuyModule(static_cast<Module>(m))); assert(!l.BuyModule(static_cast<Module>(m)));
            }
        }
        for(int r=0;r<3;++r) {
            auto role=static_cast<Companion>(r);
            assert(l.CompanionTier(role)==1);
            for(int i=2;i<=4;++i) { assert(l.UpgradeCompanion(role)); assert(l.CompanionTier(role)==i); }
            assert(!l.UpgradeCompanion(role));
        }
        for (int i=0;i<OptionalRoutes;++i) {
            const auto route=static_cast<Route>(i);
            assert(l.RouteUnlocked(route) && !l.RouteCompleted(route));
            assert(!l.ClaimOptionalRoute(route,false));
            assert(l.ClaimOptionalRoute(route,true) && l.RouteCompleted(route));
            assert(!l.ClaimOptionalRoute(route,true));
        }
        assert(l.Balance()==1000);
        assert(l.Capacity()==CargoCapacity(crew)+5);
        for(int seat=0;seat<crew;++seat) {
            for(int w=0;w<Worlds;++w) {
                for(int i=0;i<SkinsPerWorld;++i) {
                    assert(l.BuySkin(seat,w,i)); assert(!l.BuySkin(seat,w,i));
                }
                assert(l.OpenCapsule(seat,w,0)==-1);
            }
            assert(l.GetPlayer(seat)->Tokens==80);
        }
    }
    std::cout<<"crew="<<crew<<" coverage="<<pct<<" reverse="<<reverse<<" gross="<<gross
             <<" recovery="<<recovery<<" main surplus="<<gross-mandatory<<"\n";
}
int main() {
    static_assert(VacuumStats(1,0,false).MaxMassGrams==5000);
    static_assert(VacuumStats(5,5,true).MaxMassGrams==250000);
    static_assert(VacuumStats(5,5,true).RangeCm==2000);
    static_assert(VacuumStats(5,5,true).PullAccel==2530);
    static_assert(SuitDamage(20,1,0)==20 && SuitDamage(20,6,5)==13);
    static_assert(SuitDamage(1,6,5)==1 && SuitDamage(-1,6,5)==0);
    constexpr int minInt = std::numeric_limits<int>::min();
    constexpr int maxInt = std::numeric_limits<int>::max();
    // Integer callers must never wrap invalid input into a valid uint8 tier.
    static_assert(VacuumStats(257,0,false).MaxMassGrams==0);
    static_assert(VacuumStats(-251,5,true).RangeCm==0);
    static_assert(VacuumStats(minInt,5,true).PullAccel==0);
    static_assert(VacuumStats(maxInt,5,true).UpgradeCost==0);
    for(int tier : {minInt,-255,-251,-1,0,6,257,261,maxInt}) {
        const auto spec=VacuumStats(tier,maxInt,true);
        assert(spec.MaxMassGrams==0 && spec.RangeCm==0 && spec.PullAccel==0 && spec.UpgradeCost==0);
    }
    static_assert(SuitDamage(20,minInt,minInt)==20);
    static_assert(SuitDamage(20,minInt,maxInt)==18);
    static_assert(SuitDamage(20,maxInt,minInt)==15);
    static_assert(SuitDamage(20,maxInt,maxInt)==13);
    static_assert(SuitDamage(maxInt,minInt,minInt)==maxInt);
    static_assert(SuitDamage(minInt,maxInt,maxInt)==0);
    // Exercise extreme input tiers and module levels in the UBSan run too.
    for(int tier : {minInt,-1,0,1,6,maxInt}) for(int modules : {minInt,-1,0,5,maxInt}) {
        const int clampedTier = std::max(1,std::min(6,tier));
        const int clampedModules = std::max(0,std::min(5,modules));
        assert(SuitDamage(maxInt,tier,modules)==SuitDamage(maxInt,clampedTier,clampedModules));
    }
    static_assert(TravelSpeedPercent(5,5)==155 && CompanionStrengthPercent(4)==175);
    static_assert(CompanionStrengthPercent(0)==0);
    for(int crew=1;crew<=4;++crew) {
        CheckEarlyOptional(crew);
        Ledger l(crew);
        for(int w=0;w<Worlds;++w) {
            assert(l.Travel(w));
            for (int i=0;i<OptionalRoutes;++i)
                assert(l.RouteUnlocked(static_cast<Route>(i)) == (w >= RouteBudgets[i].RequiredGates));
            Collect(l,w,SourceCount(w,crew,false)); Kill(l,w,SourceCount(w,crew,true));
            Finish(l,w);
            if(w==0) {
                assert(l.Travel(1));
                assert(l.BuyModule(Module::Vacuum,0));
                assert(!l.BuyModule(Module::Vacuum,0) && !l.BuyModule(Module::Vacuum,2));
            }
        }
    }
    for(int crew=1;crew<=4;++crew) for(int w=0;w<Worlds;++w) {
        int cheapest[2]={};
        for(int kind=0;kind<2;++kind) {
            std::array<int,MaxSources> values{};
            const int n=SourceCount(w,crew,kind==1);
            int sum=0;
            for(int i=0;i<n;++i) { values[i]=SourceValue(w,crew,kind==1,i); assert(values[i]>0); sum+=values[i]; }
            assert(sum==(kind ? Budgets[w].MobPool : Budgets[w].ScrapPool));
            std::sort(values.begin(),values.begin()+n);
            for(int i=0;i<Quota(n);++i) cheapest[kind]+=values[i];
        }
        assert(cheapest[0]+cheapest[1]+Budgets[w].Contract >= Budgets[w].Vacuum+Budgets[w].Suit);
    }
    for(int crew=1;crew<=4;++crew) for(int pct : {60,70,80,100}) {
        Run(crew,pct,false); Run(crew,pct,true);
    }
    for (int crew=1; crew<=4; ++crew) {
        Ledger l(crew);
        for (int w=0;w<Worlds;++w) {
            assert(l.Travel(w));
            Collect(l,w,Quota(SourceCount(w,crew,false)));
            Kill(l,w,Quota(SourceCount(w,crew,true)));
            Finish(l,w);
        }
        for (int w=0;w<Worlds;++w) {
            assert(l.Travel(w));
            bool interleavedKill = false;
            for (int id=0;id<SourceCount(w,crew,false);++id) {
                if (l.GetWorld(w)->Deposited.test(id)) continue;
                if(l.CargoItems()==l.Capacity()) CheckNetSale(l);
                assert(l.Deposit(w,id));
                assert(l.PendingNetCredits()==l.PendingCredits()-l.PendingRecoveryOffset());
                // A kill while cargo is pending may reduce the advance and increase the projected net sale.
                if (!interleavedKill && l.RecoveryOutstanding()>0) {
                    for (int mob=0;mob<SourceCount(w,crew,true);++mob) {
                        if (l.GetWorld(w)->Killed.test(mob)) continue;
                        const int oldOffset=l.PendingRecoveryOffset(), oldGross=l.PendingCredits();
                        assert(l.Kill(w,mob));
                        assert(l.PendingCredits()==oldGross);
                        assert(l.PendingRecoveryOffset()<=oldOffset);
                        assert(l.PendingNetCredits()==oldGross-std::min(oldGross,l.RecoveryOutstanding()));
                        interleavedKill=true;
                        break;
                    }
                }
            }
            if(l.CargoItems()) CheckNetSale(l);
            for (int id=0;id<SourceCount(w,crew,true);++id)
                if (!l.GetWorld(w)->Killed.test(id)) assert(l.Kill(w,id));
            assert(l.GetWorld(w)->RecoveryOutstanding==0);
            assert(l.GetWorld(w)->Earned==Budgets[w].Gross());
        }
        assert(l.Balance()==2600);
    }
    Ledger invalid(0);
    assert(!invalid.Travel(0) && !invalid.ClaimContract() && !invalid.Deposit(0,0));
    assert(invalid.OpenCapsule(-1,-1,0)==-1);
    for(int crew=1;crew<=4;++crew) {
        Ledger l(crew);
        assert(!l.Deposit(-1,0) && !l.Kill(5,0) && !l.Deposit(0,80));
        assert(!l.BuyGear(static_cast<Gear>(99)) && !l.BuyModule(static_cast<Module>(-1)));
        assert(!l.UpgradeCompanion(Companion::Attack) && !l.BuySkin(0,1,0));
        for (int i=0;i<OptionalRoutes;++i) assert(!l.ClaimOptionalRoute(static_cast<Route>(i),true));
        assert(!l.ClaimOptionalRoute(static_cast<Route>(-1),true));
        for(int i=0;i<l.Capacity();++i) assert(l.Deposit(0,i));
        assert(!l.Deposit(0,l.Capacity())); assert(!l.Travel(0)); assert(l.Sell());
        assert(l.GetWorld(0)->Sold==l.Capacity());
        assert(!l.BuyModule(Module::Vacuum));
    }
    // Fixed-seed random order, interleaved invalid and replay transactions, exact
    // quota clears with optional purchases attempted before every milestone.
    std::mt19937 rng(413);
    for(int trial=0;trial<1000;++trial) {
        Ledger l(1+int(rng()%4));
        for(int w=0;w<Worlds;++w) {
            assert(l.Travel(w));
            for(int i=0;i<100;++i) {
                const auto before=l.Balance();
                l.Deposit(w+1,int(rng()%100)); l.Kill(w+1,int(rng()%100));
                assert(l.Balance()==before);
                assert(!l.BuySkin(-1,w,0)); assert(l.OpenCapsule(4,w,0)==-1);
            }
            const bool rev=rng()%2;
            Collect(l,w,Quota(SourceCount(w,l.CrewSize(),false)),rev);
            Kill(l,w,Quota(SourceCount(w,l.CrewSize(),true)),!rev);
            Finish(l,w);
            // Spend every available optional credit if possible; the next gate
            // must still clear on its own finite guaranteed route.
            for(int prev=0;prev<=w;++prev) {
                assert(l.Travel(prev)); l.ClaimSide(true);
                for(int m=0;m<3;++m) l.BuyModule(static_cast<Module>(m));
                for(int r=0;r<3;++r) l.UpgradeCompanion(static_cast<Companion>(r));
            }
            assert(l.Balance()>=0);
            const int seat=int(rng()%l.CrewSize());
            while(l.MissingSkins(seat,w)>0 && l.GetPlayer(seat)->Tokens>=CapsulePrice) {
                const int missing=l.MissingSkins(seat,w), balance=l.GetPlayer(seat)->Tokens;
                assert(l.OpenCapsule(seat,w,missing)==-1);
                assert(l.GetPlayer(seat)->Tokens==balance);
                assert(l.OpenCapsule(seat,w,int(rng()%missing))>=0);
                assert(l.MissingSkins(seat,w)==missing-1);
                assert(l.GetPlayer(seat)->Tokens==balance-CapsulePrice);
            }
        }
        assert(l.Complete());
    }
    std::cout<<"Economy: 32 coverage scenarios, 1000 randomized campaign transaction runs, all passed\n";
}
