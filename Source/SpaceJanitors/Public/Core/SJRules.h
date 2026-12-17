#pragma once
// Portable gameplay rules. No Unreal dependency: tested with a normal C++ compiler.
#include <cstdint>
#include <limits>

namespace SJ
{
    enum class Tier : std::uint8_t { Rusty=1, Magnetic, Extractor, Gravity, BlackHole };
    struct VacuumSpec { int MaxMassGrams; int RangeCm; int PullAccel; int UpgradeCost; };
    constexpr bool ValidTier(Tier t) { return int(t) >= 1 && int(t) <= 5; }
    constexpr VacuumSpec Spec(Tier t)
    {
        switch (t) {
        case Tier::Rusty: return {5000, 800, 900, 0};
        case Tier::Magnetic: return {15000, 1000, 1200, 90};
        case Tier::Extractor: return {30000, 1200, 1500, 220};
        case Tier::Gravity: return {80000, 1400, 1800, 450};
        case Tier::BlackHole: return {200000, 1600, 2200, 850};
        default: return {};
        }
    }
    struct ScrapSpec { int MassGrams; int CreditValue; int Count; };
    constexpr ScrapSpec PrototypeScrap(int index)
    {
        switch (index) {
        case 0: return {2000, 15, 8};
        case 1: return {9000, 35, 6};
        case 2: return {25000, 70, 7};
        default: return {};
        }
    }
    constexpr int PrototypeScrapCount = 3;
    constexpr bool CanPull(Tier t, int massGrams)
    {
        return ValidTier(t) && massGrams > 0 && massGrams <= Spec(t).MaxMassGrams;
    }
    // Launch damage is a bounded prototype rule, not a physics-energy simulation.
    constexpr int LaunchDamage(int massGrams)
    {
        return massGrams <= 0 ? 0 : massGrams >= 20000 ? 50 : 10 + massGrams / 500;
    }
    constexpr int RemainingHealth(int health, int damage)
    {
        return health <= 0 ? 0 : damage <= 0 ? health : damage >= health ? 0 : health - damage;
    }
    constexpr bool ValidValue(int value) { return value > 0 && value <= 10000; }
    constexpr bool CanCredit(int balance, int value)
    {
        return balance >= 0 && ValidValue(value) && balance <= std::numeric_limits<int>::max() - value;
    }
    constexpr bool CanStore(int count, int capacity)
    {
        return capacity > 0 && count >= 0 && count < capacity;
    }
    inline bool PurchaseNext(Tier& tier, int& credits)
    {
        if (!ValidTier(tier) || tier == Tier::BlackHole || credits < 0) return false;
        const auto next = static_cast<Tier>(int(tier) + 1);
        const int cost = Spec(next).UpgradeCost;
        if (credits < cost) return false;
        credits -= cost;
        tier = next;
        return true;
    }
    inline bool CreditSale(int& credits, int value)
    {
        if (!CanCredit(credits, value)) return false;
        credits += value;
        return true;
    }
}
