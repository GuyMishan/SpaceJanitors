#include "Core/SJCampaignRules.h"
#include <cassert>
#include <iostream>
#include <limits>
#include <random>

namespace Legacy = SJ::LegacyCampaign;
using Legacy::Destination;
using Legacy::CampaignState;

static bool Equal(const CampaignState& a, const CampaignState& b)
{
    return a.Current==b.Current && a.ContractMask==b.ContractMask
        && a.BossMask==b.BossMask && a.OptionalMask==b.OptionalMask;
}

static constexpr Destination MainWorlds[] = {
    Destination::GalacticDump, Destination::SlimePlanet,
    Destination::SpaceStation, Destination::FrozenMoon, Destination::LivingPlanet
};
static constexpr Destination OptionalWorlds[] = {
    Destination::GalacticCustoms, Destination::AsteroidBelt, Destination::Arena,
    Destination::BlackMarket, Destination::ZeroGRacing, Destination::MysteryMoon,
    Destination::AbandonedUFO, Destination::Vault
};

static void AssertRejected(CampaignState s, Destination d)
{
    const CampaignState before=s;
    assert(!Legacy::TravelTo(s,d) && Equal(s,before));
    assert(!Legacy::CompleteMainContract(s,d) && Equal(s,before));
    assert(!Legacy::DefeatMainBoss(s,d) && Equal(s,before));
    assert(!Legacy::CompleteOptionalDestination(s,d) && Equal(s,before));
}

int main()
{
    static_assert(Legacy::ValidCampaign(CampaignState{}));
    static_assert(Legacy::IsUnlocked(CampaignState{}, Destination::GalacticDump));
    static_assert(!Legacy::IsUnlocked(CampaignState{}, Destination::SlimePlanet));
    static_assert(Legacy::MainWorldBit(static_cast<Destination>(-1))==0u);
    static_assert(Legacy::OptionalDestinationBit(static_cast<Destination>(1000))==0u);
    CampaignState s;
    assert(Legacy::CompletedMainWorlds(s)==0 && Legacy::CompletedOptionalDestinations(s)==0);
    for (int i=1; i<Legacy::MainWorldCount; ++i) AssertRejected(s,MainWorlds[i]);
    for (Destination d : OptionalWorlds) AssertRejected(s,d);
    AssertRejected(s,static_cast<Destination>(std::numeric_limits<int>::min()));
    AssertRejected(s,static_cast<Destination>(std::numeric_limits<int>::max()));
    AssertRejected(s,static_cast<Destination>(14));
    assert(!Legacy::CompleteMainContract(s,Destination::GalacticDump));
    assert(!Legacy::DefeatMainBoss(s,Destination::GalacticDump));

    for (int i=0; i<Legacy::MainWorldCount; ++i)
    {
        const Destination d=MainWorlds[i];
        assert(Legacy::TravelTo(s,d));
        assert(!Legacy::TravelTo(s,d));
        assert(!Legacy::CanFightBoss(s,d));
        assert(!Legacy::DefeatMainBoss(s,d));
        assert(!Legacy::CompleteOptionalDestination(s,d));
        assert(Legacy::CompleteMainContract(s,d));
        const auto afterContract=s;
        assert(!Legacy::CompleteMainContract(s,d) && Equal(s,afterContract));
        if (i+1<Legacy::MainWorldCount) assert(!Legacy::IsUnlocked(s,MainWorlds[i+1]));
        if (i==0)
        {
            assert(Legacy::IsUnlocked(s,Destination::GalacticCustoms));
            assert(!Legacy::IsUnlocked(s,Destination::AsteroidBelt));
            assert(Legacy::TravelTo(s,Destination::GalacticCustoms));
            assert(!Legacy::CanFightBoss(s,d));
            assert(!Legacy::CompleteMainContract(s,d));
            assert(Legacy::CompleteOptionalDestination(s,Destination::GalacticCustoms));
            assert(!Legacy::CompleteOptionalDestination(s,Destination::GalacticCustoms));
            assert(Legacy::TravelTo(s,Destination::Ship));
            assert(Legacy::TravelTo(s,d));
        }
        assert(Legacy::CanFightBoss(s,d));
        assert(Legacy::DefeatMainBoss(s,d));
        const auto afterBoss=s;
        assert(!Legacy::DefeatMainBoss(s,d) && Equal(s,afterBoss));
        assert(Legacy::HasDefeatedBoss(s,d) && Legacy::HasCompletedContract(s,d));
        assert(Legacy::CompletedMainWorlds(s)==i+1);
        assert(Legacy::CampaignComplete(s)==(i==Legacy::MainWorldCount-1));
        assert(Legacy::TravelTo(s,Destination::Ship));
    }
    assert(Legacy::CampaignComplete(s) && Legacy::CompletedOptionalDestinations(s)==1);
    assert(s.BossMask==Legacy::AllMainWorlds && s.ContractMask==Legacy::AllMainWorlds);
    for (int i=1; i<Legacy::OptionalDestinationCount; ++i)
    {
        assert(Legacy::IsUnlocked(s,OptionalWorlds[i]));
        assert(Legacy::TravelTo(s,OptionalWorlds[i]));
        assert(Legacy::CompleteOptionalDestination(s,OptionalWorlds[i]));
        assert(!Legacy::CompleteOptionalDestination(s,OptionalWorlds[i]));
    }
    assert(Legacy::CompletedOptionalDestinations(s)==Legacy::OptionalDestinationCount);
    assert(s.OptionalMask==Legacy::AllOptionalDestinations);
    assert(Legacy::TravelTo(s,Destination::GalacticDump));
    assert(!Legacy::CompleteMainContract(s,Destination::GalacticDump));
    assert(!Legacy::DefeatMainBoss(s,Destination::GalacticDump));

    // Every optional remains optional: a clean main-only campaign also completes.
    CampaignState mainOnly;
    for (Destination d : MainWorlds)
    {
        assert(Legacy::TravelTo(mainOnly,d));
        assert(Legacy::CompleteMainContract(mainOnly,d));
        assert(Legacy::DefeatMainBoss(mainOnly,d));
    }
    assert(Legacy::CampaignComplete(mainOnly) && mainOnly.OptionalMask==0u);

    // Side unlock masks are exact at every legal milestone. Check all possible
    // completion subsets and current destinations (including out-of-range IDs).
    const std::uint32_t optionalAfterBoss[] = {0u,7u,31u,63u,127u,255u};
    for (int cleared=0; cleared<=Legacy::MainWorldCount; ++cleared)
    {
        const std::uint32_t prefix=(1u<<cleared)-1u;
        for (int outstanding=0; outstanding<=(cleared<Legacy::MainWorldCount ? 1 : 0); ++outstanding)
        {
            const std::uint32_t contract=prefix | (outstanding ? 1u<<cleared : 0u);
            const std::uint32_t available=optionalAfterBoss[cleared] | (contract!=0u ? 1u : 0u);
            const CampaignState base{Destination::Ship,contract,prefix,0};
            assert(Legacy::AvailableOptionalMask(base)==available);
            for (std::uint32_t optional=0; optional<=Legacy::AllOptionalDestinations; ++optional)
            {
                const CampaignState candidate{Destination::Ship,contract,prefix,optional};
                assert(Legacy::ValidCampaign(candidate)==((optional & ~available)==0u));
            }
            for (int id=-1; id<=14; ++id)
            {
                const auto d=static_cast<Destination>(id);
                const bool expected=id==0
                    || (id>=1 && id<=Legacy::MainWorldCount && id<=cleared+1)
                    || (id>=6 && id<=13 && (available & (1u<<(id-6)))!=0u);
                assert(Legacy::IsUnlocked(base,d)==expected);
                CampaignState candidate=base;
                candidate.Current=d;
                assert(Legacy::ValidCampaign(candidate)==expected);
            }
        }
    }

    // All possible small main-progress masks, including unsupported high bits.
    for (std::uint32_t bosses=0; bosses<64; ++bosses)
    {
        for (std::uint32_t contracts=0; contracts<64; ++contracts)
        {
            bool expected=false;
            for (int count=0; count<=Legacy::MainWorldCount; ++count)
            {
                const std::uint32_t prefix=(1u<<count)-1u;
                const std::uint32_t next=count<Legacy::MainWorldCount ? (1u<<count) : 0u;
                if (bosses==prefix && (contracts==prefix || contracts==(prefix|next))) expected=true;
            }
            const CampaignState candidate{Destination::Ship,contracts,bosses,0};
            assert(Legacy::ValidCampaign(candidate)==expected);
            if (!expected) AssertRejected(candidate,Destination::GalacticDump);
        }
    }
    AssertRejected({Destination::Ship,0,0,1u},Destination::GalacticDump);
    AssertRejected({Destination::LivingPlanet,0,0,0},Destination::GalacticDump);
    AssertRejected({Destination::Vault,0,0,0},Destination::GalacticDump);
    AssertRejected({static_cast<Destination>(-99),0,0,0},Destination::GalacticDump);
    AssertRejected({Destination::Ship,0,0,0x80000000u},Destination::GalacticDump);
    AssertRejected({Destination::Ship,0x80000000u,0,0},Destination::GalacticDump);
    AssertRejected({Destination::Ship,0,0x80000000u,0},Destination::GalacticDump);

    // Random deterministic requests: accepted mutations preserve state validity and
    // monotonic progress; rejected requests must leave all fields exactly unchanged.
    std::mt19937 rng(0x51A4u);
    s=CampaignState{};
    for (int i=0; i<10000; ++i)
    {
        const auto d=static_cast<Destination>(static_cast<int>(rng()%22u)-4);
        const CampaignState before=s;
        bool ok=false;
        switch (rng()%4u)
        {
            case 0: ok=Legacy::TravelTo(s,d); break;
            case 1: ok=Legacy::CompleteMainContract(s,d); break;
            case 2: ok=Legacy::DefeatMainBoss(s,d); break;
            default: ok=Legacy::CompleteOptionalDestination(s,d); break;
        }
        assert(Legacy::ValidCampaign(s));
        assert((before.ContractMask & s.ContractMask)==before.ContractMask);
        assert((before.BossMask & s.BossMask)==before.BossMask);
        assert((before.OptionalMask & s.OptionalMask)==before.OptionalMask);
        if (!ok) assert(Equal(s,before));
    }
    assert(Legacy::CampaignComplete(s));
    std::cout << "Legacy route prototype passed sequential boss-only gates, side routes, 4096 main-mask combinations, 2816 optional-mask combinations, and 10000 randomized requests\n";
}
