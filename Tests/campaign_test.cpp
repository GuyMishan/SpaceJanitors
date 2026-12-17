#include "Core/SJCampaignRules.h"
#include <cassert>
#include <iostream>
#include <limits>
#include <random>

using SJ::Destination;
using SJ::CampaignState;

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
    assert(!SJ::TravelTo(s,d) && Equal(s,before));
    assert(!SJ::CompleteMainContract(s,d) && Equal(s,before));
    assert(!SJ::DefeatMainBoss(s,d) && Equal(s,before));
    assert(!SJ::CompleteOptionalDestination(s,d) && Equal(s,before));
}

int main()
{
    static_assert(SJ::ValidCampaign(CampaignState{}));
    static_assert(SJ::IsUnlocked(CampaignState{}, Destination::GalacticDump));
    static_assert(!SJ::IsUnlocked(CampaignState{}, Destination::SlimePlanet));
    static_assert(SJ::MainWorldBit(static_cast<Destination>(-1))==0u);
    static_assert(SJ::OptionalDestinationBit(static_cast<Destination>(1000))==0u);
    CampaignState s;
    assert(SJ::CompletedMainWorlds(s)==0 && SJ::CompletedOptionalDestinations(s)==0);
    for (int i=1; i<SJ::MainWorldCount; ++i) AssertRejected(s,MainWorlds[i]);
    for (Destination d : OptionalWorlds) AssertRejected(s,d);
    AssertRejected(s,static_cast<Destination>(std::numeric_limits<int>::min()));
    AssertRejected(s,static_cast<Destination>(std::numeric_limits<int>::max()));
    AssertRejected(s,static_cast<Destination>(14));
    assert(!SJ::CompleteMainContract(s,Destination::GalacticDump));
    assert(!SJ::DefeatMainBoss(s,Destination::GalacticDump));

    for (int i=0; i<SJ::MainWorldCount; ++i)
    {
        const Destination d=MainWorlds[i];
        assert(SJ::TravelTo(s,d));
        assert(!SJ::TravelTo(s,d));
        assert(!SJ::CanFightBoss(s,d));
        assert(!SJ::DefeatMainBoss(s,d));
        assert(!SJ::CompleteOptionalDestination(s,d));
        assert(SJ::CompleteMainContract(s,d));
        const auto afterContract=s;
        assert(!SJ::CompleteMainContract(s,d) && Equal(s,afterContract));
        if (i+1<SJ::MainWorldCount) assert(!SJ::IsUnlocked(s,MainWorlds[i+1]));
        if (i==0)
        {
            assert(SJ::IsUnlocked(s,Destination::GalacticCustoms));
            assert(!SJ::IsUnlocked(s,Destination::AsteroidBelt));
            assert(SJ::TravelTo(s,Destination::GalacticCustoms));
            assert(!SJ::CanFightBoss(s,d));
            assert(!SJ::CompleteMainContract(s,d));
            assert(SJ::CompleteOptionalDestination(s,Destination::GalacticCustoms));
            assert(!SJ::CompleteOptionalDestination(s,Destination::GalacticCustoms));
            assert(SJ::TravelTo(s,Destination::Ship));
            assert(SJ::TravelTo(s,d));
        }
        assert(SJ::CanFightBoss(s,d));
        assert(SJ::DefeatMainBoss(s,d));
        const auto afterBoss=s;
        assert(!SJ::DefeatMainBoss(s,d) && Equal(s,afterBoss));
        assert(SJ::HasDefeatedBoss(s,d) && SJ::HasCompletedContract(s,d));
        assert(SJ::CompletedMainWorlds(s)==i+1);
        assert(SJ::CampaignComplete(s)==(i==SJ::MainWorldCount-1));
        assert(SJ::TravelTo(s,Destination::Ship));
    }
    assert(SJ::CampaignComplete(s) && SJ::CompletedOptionalDestinations(s)==1);
    assert(s.BossMask==SJ::AllMainWorlds && s.ContractMask==SJ::AllMainWorlds);
    for (int i=1; i<SJ::OptionalDestinationCount; ++i)
    {
        assert(SJ::IsUnlocked(s,OptionalWorlds[i]));
        assert(SJ::TravelTo(s,OptionalWorlds[i]));
        assert(SJ::CompleteOptionalDestination(s,OptionalWorlds[i]));
        assert(!SJ::CompleteOptionalDestination(s,OptionalWorlds[i]));
    }
    assert(SJ::CompletedOptionalDestinations(s)==SJ::OptionalDestinationCount);
    assert(s.OptionalMask==SJ::AllOptionalDestinations);
    assert(SJ::TravelTo(s,Destination::GalacticDump));
    assert(!SJ::CompleteMainContract(s,Destination::GalacticDump));
    assert(!SJ::DefeatMainBoss(s,Destination::GalacticDump));

    // Every optional remains optional: a clean main-only campaign also completes.
    CampaignState mainOnly;
    for (Destination d : MainWorlds)
    {
        assert(SJ::TravelTo(mainOnly,d));
        assert(SJ::CompleteMainContract(mainOnly,d));
        assert(SJ::DefeatMainBoss(mainOnly,d));
    }
    assert(SJ::CampaignComplete(mainOnly) && mainOnly.OptionalMask==0u);

    // Side unlock masks are exact at every legal milestone. Check all possible
    // completion subsets and current destinations (including out-of-range IDs).
    const std::uint32_t optionalAfterBoss[] = {0u,7u,31u,63u,127u,255u};
    for (int cleared=0; cleared<=SJ::MainWorldCount; ++cleared)
    {
        const std::uint32_t prefix=(1u<<cleared)-1u;
        for (int outstanding=0; outstanding<=(cleared<SJ::MainWorldCount ? 1 : 0); ++outstanding)
        {
            const std::uint32_t contract=prefix | (outstanding ? 1u<<cleared : 0u);
            const std::uint32_t available=optionalAfterBoss[cleared] | (contract!=0u ? 1u : 0u);
            const CampaignState base{Destination::Ship,contract,prefix,0};
            assert(SJ::AvailableOptionalMask(base)==available);
            for (std::uint32_t optional=0; optional<=SJ::AllOptionalDestinations; ++optional)
            {
                const CampaignState candidate{Destination::Ship,contract,prefix,optional};
                assert(SJ::ValidCampaign(candidate)==((optional & ~available)==0u));
            }
            for (int id=-1; id<=14; ++id)
            {
                const auto d=static_cast<Destination>(id);
                const bool expected=id==0
                    || (id>=1 && id<=SJ::MainWorldCount && id<=cleared+1)
                    || (id>=6 && id<=13 && (available & (1u<<(id-6)))!=0u);
                assert(SJ::IsUnlocked(base,d)==expected);
                CampaignState candidate=base;
                candidate.Current=d;
                assert(SJ::ValidCampaign(candidate)==expected);
            }
        }
    }

    // All possible small main-progress masks, including unsupported high bits.
    for (std::uint32_t bosses=0; bosses<64; ++bosses)
    {
        for (std::uint32_t contracts=0; contracts<64; ++contracts)
        {
            bool expected=false;
            for (int count=0; count<=SJ::MainWorldCount; ++count)
            {
                const std::uint32_t prefix=(1u<<count)-1u;
                const std::uint32_t next=count<SJ::MainWorldCount ? (1u<<count) : 0u;
                if (bosses==prefix && (contracts==prefix || contracts==(prefix|next))) expected=true;
            }
            const CampaignState candidate{Destination::Ship,contracts,bosses,0};
            assert(SJ::ValidCampaign(candidate)==expected);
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
            case 0: ok=SJ::TravelTo(s,d); break;
            case 1: ok=SJ::CompleteMainContract(s,d); break;
            case 2: ok=SJ::DefeatMainBoss(s,d); break;
            default: ok=SJ::CompleteOptionalDestination(s,d); break;
        }
        assert(SJ::ValidCampaign(s));
        assert((before.ContractMask & s.ContractMask)==before.ContractMask);
        assert((before.BossMask & s.BossMask)==before.BossMask);
        assert((before.OptionalMask & s.OptionalMask)==before.OptionalMask);
        if (!ok) assert(Equal(s,before));
    }
    assert(SJ::CampaignComplete(s));
    std::cout << "Campaign rules passed sequential gates, side routes, 4096 main-mask combinations, 2816 optional-mask combinations, and 10000 randomized requests\n";
}
