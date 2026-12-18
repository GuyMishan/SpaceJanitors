#pragma once
// Campaign economy, independent of Unreal. All mutations are server-owned.
#include "Core/SJRules.h"
#include <array>
#include <bitset>

namespace SJ::Economy
{
    constexpr int Worlds = 5, MaxCrew = 4, MaxSources = 80, SkinsPerWorld = 6, OptionalRoutes = 8;
    enum class Gear : int { Vacuum, Suit, Ship };
    enum class Module : int { Vacuum, Suit, Ship };
    enum class Companion : int { Attack, Defense, Support };
    struct Budget {
        int Minutes, Vacuum, Suit, Ship, ScrapCount, ScrapPool, MobCount, MobPool;
        int Contract, Boss, Side, ModulePrice;
        constexpr int Mandatory() const { return Vacuum + Suit + Ship; }
        constexpr int Gross() const { return ScrapPool + MobPool + Contract + Boss; }
    };
    inline constexpr std::array<Budget, Worlds> Budgets{{
        {25,120,80,350,20,300,8,120,230,100,250,60},
        {30,300,200,450,20,500,10,250,350,150,300,90},
        {35,550,350,650,25,1000,10,300,450,250,350,120},
        {40,900,550,900,25,1500,12,600,550,350,400,160},
        {50,1200,800,1200,30,2400,15,900,550,350,450,220}
    }};
    enum class Route : int { Customs, AsteroidBelt, Arena, BlackMarket, ZeroGRacing, MysteryMoon, AbandonedUFO, Vault };
    struct RouteBudget { int RequiredGates, Credits; };
    // Customs requires the repaired ship, not just the first cleanup contract.
    inline constexpr std::array<RouteBudget, OptionalRoutes> RouteBudgets{{
        {1,100},{1,100},{1,125},{2,125},{2,125},{3,125},{4,150},{5,150}
    }};
    constexpr bool WorldValid(int w) { return w >= 0 && w < Worlds; }
    constexpr bool SeatValid(int seat, int size) { return seat >= 0 && seat < size; }
    constexpr int Scale(int crew) {
        return crew == 1 ? 100 : crew == 2 ? 160 : crew == 3 ? 210 : crew == 4 ? 250 : 0;
    }
    constexpr int CargoCapacity(int crew) { return Scale(crew) ? 6 + 4 * (crew - 1) : 0; }
    constexpr int SourceCount(int w, int crew, bool mobs) {
        return WorldValid(w) && Scale(crew)
            ? ((mobs ? Budgets[w].MobCount : Budgets[w].ScrapCount) * Scale(crew) + 99) / 100 : 0;
    }
    constexpr int Quota(int count) { return (count * 3 + 4) / 5; } // ceil(60%)
    constexpr bool PremiumSource(int w, int crew, bool mobs, int id) {
        const int n = SourceCount(w, crew, mobs);
        return id >= 0 && id < n && id >= n - n / 5;
    }
    constexpr int SourceValue(int w, int crew, bool mobs, int id) {
        const int n = SourceCount(w, crew, mobs);
        if (id < 0 || id >= n) return 0;
        const int pool = mobs ? Budgets[w].MobPool : Budgets[w].ScrapPool;
        // Last floor(20%) are high-value/heavy salvage or elite mobs, weighted 2x.
        // Weighted prefix difference conserves the entire pool exactly for any crew size.
        const int normal = n - n / 5;
        const int before = id + (id > normal ? id - normal : 0);
        const int after = before + (PremiumSource(w,crew,mobs,id) ? 2 : 1);
        return pool * after / (n + n / 5) - pool * before / (n + n / 5);
    }
    constexpr int GearPrice(int w, Gear gear) {
        if (!WorldValid(w)) return 0;
        switch (gear) {
            case Gear::Vacuum: return Budgets[w].Vacuum;
            case Gear::Suit: return Budgets[w].Suit;
            case Gear::Ship: return Budgets[w].Ship;
        }
        return 0;
    }
    // Fixed crew budget: unlocking a role upgrades the equipment of all crew seats.
    // Main campaign + revisit budget funds all three roles and optional modules if fully explored.
    constexpr int CompanionPrice(int tier) {
        return tier == 2 ? 120 : tier == 3 ? 240 : tier == 4 ? 440 : 0;
    }
    constexpr int SkinPrice(int id) {
        return id >= 0 && id < SkinsPerWorld ? 20 + (id / 2) * 5 : 0;
    }
    constexpr int CapsulePrice = 15;
    constexpr int BoundedLevel(int value, int max) { return value < 0 ? 0 : value > max ? max : value; }
    constexpr SJ::VacuumSpec VacuumStats(int tier, int modules, bool ultimate) {
        // Validate the full-width value before casting to the byte-backed enum.
        if (tier < int(SJ::Tier::Rusty) || tier > int(SJ::Tier::BlackHole)) return {};
        auto spec = SJ::Spec(static_cast<SJ::Tier>(tier));
        const int level = BoundedLevel(modules,5);
        spec.RangeCm = spec.RangeCm * (100+5*level) / 100;
        spec.PullAccel = spec.PullAccel * (100+3*level) / 100;
        if (ultimate && tier==5) spec.MaxMassGrams = 250000;
        return spec;
    }
    constexpr int SuitDamage(int damage, int tier, int modules) {
        if (damage <= 0) return 0;
        // Clamp before subtraction so malformed INT_MIN tiers cannot overflow.
        const int level = tier <= 1 ? 0 : BoundedLevel(tier-1,5);
        const int reduction = 5*level + 2*BoundedLevel(modules,5);
        return int((std::int64_t(damage)*(100-reduction)+99)/100);
    }
    constexpr int TravelSpeedPercent(int shipTier, int modules) {
        return 100 + 8*BoundedLevel(shipTier,5) + 3*BoundedLevel(modules,5);
    }
    constexpr int CompanionStrengthPercent(int tier) {
        return tier <= 0 ? 0 : 100 + 25*BoundedLevel(tier-1,3);
    }
    struct WorldProgress {
        std::bitset<MaxSources> Deposited, Killed;
        int Sold = 0, Earned = 0, Recovery = 0, RecoveryOutstanding = 0;
        std::array<bool,3> GearBought{}, Modules{};
        bool Contract = false, Boss = false, Gate = false, Side = false;
    };
    struct PlayerCosmetics {
        int Tokens = 0;
        std::array<std::bitset<SkinsPerWorld>, Worlds> Owned{};
    };
    class Ledger {
        int Size, Current = 0, Frontier = 0, Credits = 0, CargoCount = 0, CargoValue = 0;
        bool Finished = false;
        std::bitset<OptionalRoutes> CompletedRoutes;
        std::array<WorldProgress, Worlds> Progress{};
        std::array<PlayerCosmetics, MaxCrew> Players{};
        std::array<int,3> Companions{};
        void Earn(int w, int amount) { Credits += amount; Progress[w].Earned += amount; }
        void EarnSource(int w, int amount) {
            // An emergency grant is an advance against remaining finite sources,
            // so clearing the minimum then revisiting cannot inflate total income.
            auto& p = Progress[w];
            const int offset = amount < p.RecoveryOutstanding ? amount : p.RecoveryOutstanding;
            p.RecoveryOutstanding -= offset;
            Earn(w, amount - offset);
        }
        void GrantTokens(int amount) {
            for (int i=0; i<Size; ++i) Players[i].Tokens += amount;
        }
        bool SpendOptional(int amount) {
            if (amount <= 0 || Spendable() < amount) return false;
            Credits -= amount; return true;
        }
        static bool TypeValid(int type) { return type >= 0 && type < 3; }
    public:
        explicit Ledger(int crew = 1) : Size(Scale(crew) ? crew : 0) {}
        int CrewSize() const { return Size; }
        int World() const { return Current; }
        int UnlockedWorld() const { return Frontier; }
        bool Complete() const { return Finished; }
        int Balance() const { return Credits; }
        int Capacity() const { return Size ? CargoCapacity(Size) + ModuleLevel(Module::Ship) : 0; }
        int CargoItems() const { return CargoCount; }
        // Gross cargo value versus the actual payout after applying the world advance.
        int PendingCredits() const { return CargoValue; }
        int RecoveryOutstanding() const { return Progress[Current].RecoveryOutstanding; }
        int PendingRecoveryOffset() const {
            return CargoValue < RecoveryOutstanding() ? CargoValue : RecoveryOutstanding();
        }
        int PendingNetCredits() const { return CargoValue - PendingRecoveryOffset(); }
        int VacuumTier() const {
            int tier = 1;
            for (int i=0; i<4; ++i) if (Progress[i].GearBought[0]) ++tier;
            return tier;
        }
        int SuitTier() const {
            int tier = 1;
            for (const auto& p : Progress) if (p.GearBought[1]) ++tier;
            return tier;
        }
        int ShipTier() const {
            int tier = 0;
            for (const auto& p : Progress) if (p.GearBought[2]) ++tier;
            return tier;
        }
        bool Ultimate() const { return Progress[4].GearBought[0]; }
        const WorldProgress* GetWorld(int w) const { return WorldValid(w) ? &Progress[w] : nullptr; }
        const PlayerCosmetics* GetPlayer(int seat) const { return SeatValid(seat, Size) ? &Players[seat] : nullptr; }
        int CompanionTier(Companion role) const {
            const int i = int(role); return TypeValid(i) ? Companions[i] : 0;
        }
        int ModuleLevel(Module type) const {
            const int i = int(type);
            if (!TypeValid(i)) return 0;
            int level = 0;
            for (const auto& p : Progress) if (p.Modules[i]) ++level;
            return level;
        }
        int Reserved() const {
            if (Finished || !Size) return 0;
            int remaining = 0;
            for (int i=0; i<3; ++i) if (!Progress[Frontier].GearBought[i])
                remaining += GearPrice(Frontier, static_cast<Gear>(i));
            // The frontier's minimum route funds its own mandatory gear. Protect
            // current-world earnings, net of gear already paid for, not savings
            // or side-contract rewards from cleared worlds. A freshly unlocked
            // world therefore starts with no reserve until its first earnings.
            const int paid = Budgets[Frontier].Mandatory() - remaining;
            const int earned = Progress[Frontier].Earned;
            const int unspent = earned > paid ? earned - paid : 0;
            return unspent < remaining ? unspent : remaining;
        }
        int Spendable() const { return Credits > Reserved() ? Credits - Reserved() : 0; }
        bool Travel(int world) {
            // Cargo must be sold before take-off to avoid losing source attribution.
            if (!Size || !WorldValid(world) || world > Frontier || CargoCount) return false;
            Current = world; return true;
        }
        bool Deposit(int world, int id) {
            const int value = SourceValue(world, Size, false, id);
            if (!value || world != Current || CargoCount >= Capacity()) return false;
            auto& p = Progress[world];
            if (p.Deposited.test(id)) return false;
            p.Deposited.set(id); ++CargoCount; CargoValue += value; return true;
        }
        bool Sell() {
            if (!Size || CargoCount == 0) return false;
            Progress[Current].Sold += CargoCount;
            EarnSource(Current, CargoValue);
            CargoCount = CargoValue = 0;
            return true;
        }
        bool Kill(int world, int id) {
            const int value = SourceValue(world, Size, true, id);
            if (!value || world != Current) return false;
            auto& p = Progress[world];
            if (p.Killed.test(id)) return false;
            p.Killed.set(id); EarnSource(world, value); return true;
        }
        bool ClaimContract() {
            if (!Size) return false;
            auto& p = Progress[Current];
            if (p.Contract || p.Sold < Quota(SourceCount(Current,Size,false)) ||
                int(p.Killed.count()) < Quota(SourceCount(Current,Size,true))) return false;
            p.Contract = true; Earn(Current, Budgets[Current].Contract); GrantTokens(25);
            return true;
        }
        bool BuyGear(Gear gear) {
            const int i = int(gear);
            if (!Size || !TypeValid(i) || Current != Frontier || Finished) return false;
            auto& p = Progress[Current];
            const int price = GearPrice(Current, gear);
            if (p.GearBought[i] || Credits < price || (gear == Gear::Ship && !p.Boss)) return false;
            // Vacuum and suit are independently purchasable; ship only after the boss.
            p.GearBought[i] = true; Credits -= price; return true;
        }
        bool CanDefeatBoss() const {
            const auto& p = Progress[Current];
            return Size && p.Contract && p.GearBought[0] && p.GearBought[1] && !p.Boss;
        }
        bool DefeatBoss() {
            if (!CanDefeatBoss()) return false;
            auto& p = Progress[Current];
            p.Boss = true; Earn(Current, Budgets[Current].Boss); GrantTokens(25);
            // Minimum-route recovery grant: exact shortfall, based on gross world income,
            // not wallet balance. No incentive to waste currency and no repeat farming.
            if (p.Earned < Budgets[Current].Mandatory()) {
                p.Recovery = Budgets[Current].Mandatory() - p.Earned;
                p.RecoveryOutstanding = p.Recovery;
                Earn(Current, p.Recovery);
            }
            return true;
        }
        // Caller must validate the actual physical objective on the authority.
        bool FinishGate(bool physicalObjectiveVerified) {
            if (!Size || !physicalObjectiveVerified || Current != Frontier || Finished) return false;
            auto& p = Progress[Current];
            if (p.Gate || !p.Boss || !p.GearBought[2]) return false;
            p.Gate = true; GrantTokens(10);
            if (Current == Worlds-1) Finished = true;
            else ++Frontier;
            return true;
        }
        // Authored side/revisit objective, available only after the next world is opened
        // (world five after campaign completion); verification is server-side.
        bool ClaimSide(bool physicalObjectiveVerified) {
            if (!Size || !physicalObjectiveVerified || (Current >= Frontier && !Finished)) return false;
            auto& p = Progress[Current];
            if (!p.Gate || p.Side) return false;
            p.Side = true; Earn(Current, Budgets[Current].Side); GrantTokens(90);
            if (Current < 3) Companions[Current] = 1;
            return true;
        }
        bool RouteUnlocked(Route route) const {
            const int id = int(route);
            return Size && id >= 0 && id < OptionalRoutes &&
                (Finished ? Worlds : Frontier) >= RouteBudgets[id].RequiredGates;
        }
        bool RouteCompleted(Route route) const {
            return RouteUnlocked(route) && CompletedRoutes.test(int(route));
        }
        // Navigator/quest actor must confirm authorized arrival and actual completion.
        bool ClaimOptionalRoute(Route route, bool physicalObjectiveVerified) {
            if (!physicalObjectiveVerified || !RouteUnlocked(route) || RouteCompleted(route)) return false;
            const int id = int(route);
            CompletedRoutes.set(id);
            Credits += RouteBudgets[id].Credits;
            GrantTokens(10);
            return true;
        }
        bool BuyModule(Module type, int world = -1) {
            const int i = int(type);
            if (!Size || !TypeValid(i)) return false;
            if (world == -1) world = Current;
            if (!WorldValid(world) || world > Frontier) return false;
            auto& p = Progress[world];
            // Engineers sell all previous unlocked modules even without a revisit.
            if (!p.Gate || p.Modules[i] || !SpendOptional(Budgets[world].ModulePrice)) return false;
            p.Modules[i] = true; return true;
        }
        bool UpgradeCompanion(Companion role) {
            const int i = int(role);
            if (!Size || !TypeValid(i)) return false;
            const int tier = Companions[i] + 1;
            if (tier < 2 || tier > 4 || Frontier < tier-1) return false;
            if (!SpendOptional(CompanionPrice(tier))) return false;
            Companions[i] = tier; return true;
        }
        bool BuySkin(int seat, int world, int id) {
            const int price = SkinPrice(id);
            if (!SeatValid(seat,Size) || !WorldValid(world) || world > Frontier || !price) return false;
            auto& p = Players[seat];
            if (p.Owned[world].test(id) || p.Tokens < price) return false;
            p.Tokens -= price; p.Owned[world].set(id); return true;
        }
        int MissingSkins(int seat, int world) const {
            return SeatValid(seat,Size) && WorldValid(world) && world <= Frontier
                ? SkinsPerWorld - int(Players[seat].Owned[world].count()) : 0;
        }
        // randomIndex is sampled uniformly in [0, MissingSkins-1] by server RNG,
        // never accepted from a client. Returns awarded skin, or -1 on rejection.
        int OpenCapsule(int seat, int world, int randomIndex) {
            const int missing = MissingSkins(seat,world);
            if (randomIndex < 0 || randomIndex >= missing || Players[seat].Tokens < CapsulePrice) return -1;
            auto& p = Players[seat];
            for (int i=0; i<SkinsPerWorld; ++i) if (!p.Owned[world].test(i)) {
                if (randomIndex-- == 0) {
                    p.Owned[world].set(i); p.Tokens -= CapsulePrice; return i;
                }
            }
            return -1;
        }
    };
}
