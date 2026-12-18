#pragma once
// Legacy, portable campaign-route prototype retained for design/reference tests.
// NOT the authoritative campaign progression: this pre-economy experiment
// opens destinations on boss defeat alone and has no physical gate or ship purchase.
// Production campaign navigation must use SJ::Economy::Ledger from SJEconomy.h;
// do not use these helpers to authorize in-game travel or side destinations.
// The optional route table is only a prototype until integrated with the ledger.
#include <cstdint>

namespace SJ::LegacyCampaign
{
    // Explicit stable values support a future versioned save format.
    enum class Destination : std::int32_t
    {
        Ship=0,
        GalacticDump=1,
        SlimePlanet=2,
        SpaceStation=3,
        FrozenMoon=4,
        LivingPlanet=5,
        GalacticCustoms=6,
        AsteroidBelt=7,
        Arena=8,
        BlackMarket=9,
        ZeroGRacing=10,
        MysteryMoon=11,
        AbandonedUFO=12,
        Vault=13
    };

    constexpr int MainWorldCount=5;
    constexpr int OptionalDestinationCount=8;
    constexpr std::uint32_t AllMainWorlds=(1u << MainWorldCount)-1u;
    constexpr std::uint32_t AllOptionalDestinations=(1u << OptionalDestinationCount)-1u;

    struct CampaignState
    {
        Destination Current=Destination::Ship;
        std::uint32_t ContractMask=0;   // completed main-world objectives
        std::uint32_t BossMask=0;       // defeated main-world bosses
        std::uint32_t OptionalMask=0;   // first-time optional completions
    };

    constexpr bool IsMainWorld(Destination d)
    {
        return static_cast<int>(d)>=static_cast<int>(Destination::GalacticDump)
            && static_cast<int>(d)<=static_cast<int>(Destination::LivingPlanet);
    }
    constexpr bool IsOptionalDestination(Destination d)
    {
        return static_cast<int>(d)>=static_cast<int>(Destination::GalacticCustoms)
            && static_cast<int>(d)<=static_cast<int>(Destination::Vault);
    }
    constexpr bool ValidDestination(Destination d)
    {
        return d==Destination::Ship || IsMainWorld(d) || IsOptionalDestination(d);
    }
    constexpr std::uint32_t MainWorldBit(Destination d)
    {
        return IsMainWorld(d) ? (1u << (static_cast<int>(d)-1)) : 0u;
    }
    constexpr std::uint32_t OptionalDestinationBit(Destination d)
    {
        return IsOptionalDestination(d) ? (1u << (static_cast<int>(d)-6)) : 0u;
    }
    // Count set bits without platform-specific intrinsics.
    constexpr int CountCampaignBits(std::uint32_t bits)
    {
        int count=0;
        while (bits!=0u)
        {
            count+=static_cast<int>(bits & 1u);
            bits >>= 1u;
        }
        return count;
    }
    constexpr bool ValidMainProgress(const CampaignState& s)
    {
        if ((s.ContractMask & ~AllMainWorlds)!=0u || (s.BossMask & ~AllMainWorlds)!=0u)
            return false;
        // Boss clears must be an unbroken prefix. A contract is either already
        // paired with a boss clear, or the one outstanding current-world objective.
        const int cleared=CountCampaignBits(s.BossMask);
        if (s.BossMask != ((1u << cleared)-1u)) return false;
        const std::uint32_t next=cleared<MainWorldCount ? 1u << cleared : 0u;
        return s.ContractMask==s.BossMask || s.ContractMask==(s.BossMask | next);
    }
    constexpr std::uint32_t AvailableMainMask(const CampaignState& s)
    {
        // Invalid masks must not expose travel.
        if (!ValidMainProgress(s)) return 0u;
        const int cleared=CountCampaignBits(s.BossMask);
        return s.BossMask | (cleared<MainWorldCount ? (1u << cleared) : 0u);
    }
    constexpr std::uint32_t AvailableOptionalMask(const CampaignState& s)
    {
        if (!ValidMainProgress(s)) return 0u;
        const int cleared=CountCampaignBits(s.BossMask);
        std::uint32_t available=0u;
        // Customs introduces optional activity before the first boss. Other side
        // routes unlock after main clears; none are a prerequisite for the campaign.
        if ((s.ContractMask & MainWorldBit(Destination::GalacticDump))!=0u)
            available |= OptionalDestinationBit(Destination::GalacticCustoms);
        if (cleared>=1)
            available |= OptionalDestinationBit(Destination::AsteroidBelt)
                       | OptionalDestinationBit(Destination::Arena);
        if (cleared>=2)
            available |= OptionalDestinationBit(Destination::BlackMarket)
                       | OptionalDestinationBit(Destination::ZeroGRacing);
        if (cleared>=3) available |= OptionalDestinationBit(Destination::MysteryMoon);
        if (cleared>=4) available |= OptionalDestinationBit(Destination::AbandonedUFO);
        if (cleared>=5) available |= OptionalDestinationBit(Destination::Vault);
        return available;
    }
    constexpr bool ValidCampaign(const CampaignState& s)
    {
        if (!ValidMainProgress(s) || (s.OptionalMask & ~AvailableOptionalMask(s))!=0u)
            return false;
        if (s.Current==Destination::Ship) return true;
        if (IsMainWorld(s.Current))
            return (AvailableMainMask(s) & MainWorldBit(s.Current))!=0u;
        if (IsOptionalDestination(s.Current))
            return (AvailableOptionalMask(s) & OptionalDestinationBit(s.Current))!=0u;
        return false;
    }
    constexpr bool IsUnlocked(const CampaignState& s, Destination d)
    {
        if (!ValidCampaign(s)) return false;
        if (d==Destination::Ship) return true;
        if (IsMainWorld(d)) return (AvailableMainMask(s) & MainWorldBit(d))!=0u;
        if (IsOptionalDestination(d)) return (AvailableOptionalMask(s) & OptionalDestinationBit(d))!=0u;
        return false;
    }
    constexpr int CompletedMainWorlds(const CampaignState& s)
    {
        return ValidCampaign(s) ? CountCampaignBits(s.BossMask) : -1;
    }
    constexpr int CompletedOptionalDestinations(const CampaignState& s)
    {
        return ValidCampaign(s) ? CountCampaignBits(s.OptionalMask) : -1;
    }
    constexpr bool CampaignComplete(const CampaignState& s)
    {
        return ValidCampaign(s) && s.BossMask==AllMainWorlds;
    }
    constexpr bool HasCompletedContract(const CampaignState& s, Destination d)
    {
        return ValidCampaign(s) && (s.ContractMask & MainWorldBit(d))!=0u;
    }
    constexpr bool HasDefeatedBoss(const CampaignState& s, Destination d)
    {
        return ValidCampaign(s) && (s.BossMask & MainWorldBit(d))!=0u;
    }
    constexpr bool HasCompletedOptional(const CampaignState& s, Destination d)
    {
        return ValidCampaign(s) && (s.OptionalMask & OptionalDestinationBit(d))!=0u;
    }

    // Legacy prototype operations; failed operations do not mutate CampaignState.
    // Do not authorize actual server travel through these helpers.
    inline bool TravelTo(CampaignState& s, Destination d)
    {
        if (!IsUnlocked(s,d) || s.Current==d) return false;
        s.Current=d;
        return true;
    }
    inline bool CompleteMainContract(CampaignState& s, Destination d)
    {
        if (!ValidCampaign(s) || s.Current!=d || !IsMainWorld(d)
            || HasCompletedContract(s,d)) return false;
        s.ContractMask |= MainWorldBit(d);
        return true;
    }
    constexpr bool CanFightBoss(const CampaignState& s, Destination d)
    {
        return ValidCampaign(s) && s.Current==d && IsMainWorld(d)
            && HasCompletedContract(s,d) && !HasDefeatedBoss(s,d);
    }
    inline bool DefeatMainBoss(CampaignState& s, Destination d)
    {
        if (!CanFightBoss(s,d)) return false;
        s.BossMask |= MainWorldBit(d);
        return true;
    }
    inline bool CompleteOptionalDestination(CampaignState& s, Destination d)
    {
        if (!ValidCampaign(s) || s.Current!=d || !IsOptionalDestination(d)
            || HasCompletedOptional(s,d)) return false;
        s.OptionalMask |= OptionalDestinationBit(d);
        return true;
    }
}
