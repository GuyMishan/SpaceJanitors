#pragma once
#include "Core/SJRules.h"

namespace SJ
{
    constexpr int MaxSuitIntegrity = 100;
    constexpr int DroneHitDamage = 20;
    constexpr int AutoRecoveryIntegrity = 40;
    constexpr int AssistedRecoveryIntegrity = 65;
    constexpr float AutoRecoverySeconds = 15.f;
    constexpr float RecoveryGraceSeconds = 3.f;
    constexpr float DroneAttackRangeCm = 160.f;
    constexpr float DroneWindupSeconds = 0.75f;
    constexpr float DroneCooldownSeconds = 1.5f;
    // Campaign-only emergency attack: finite salvage can all be sold.
    constexpr int VacuumPulseDamage = 8;
    constexpr float VacuumPulseRangeCm = 450.f;
    constexpr double VacuumPulseCooldownSeconds = 1.0;
    constexpr bool CanUseVacuumPulse(bool campaign, bool standing, bool hasHeldScrap,
                                     double now, double nextPulse)
    {
        return campaign && standing && !hasHeldScrap && now >= nextPulse;
    }

    constexpr int ApplySuitDamage(int integrity, int damage, bool protectedByRecovery)
    {
        if (integrity <= 0 || integrity > MaxSuitIntegrity || damage <= 0 || protectedByRecovery)
            return integrity;
        return RemainingHealth(integrity, damage);
    }
    constexpr int RecoverSuit(int integrity, bool assisted)
    {
        return integrity == 0 ? (assisted ? AssistedRecoveryIntegrity : AutoRecoveryIntegrity) : integrity;
    }
    constexpr bool CanStrike(bool targetStanding, bool clearPath, float distanceCm)
    {
        return targetStanding && clearPath && distanceCm >= 0.f && distanceCm <= DroneAttackRangeCm;
    }
}
