#include "Core/SJCombatRules.h"
#include <cassert>
#include <iostream>
#include <limits>

int main()
{
    using namespace SJ;
    assert(CanStrike(true,true,DroneAttackRangeCm));
    assert(!CanStrike(true,true,DroneAttackRangeCm+1));
    assert(!CanStrike(false,true,1));
    assert(!CanStrike(true,false,1));
    assert(!CanStrike(true,true,-1));
    assert(!CanStrike(true,true,std::numeric_limits<float>::quiet_NaN()));
    int integrity=MaxSuitIntegrity;
    assert(ApplySuitDamage(integrity,DroneHitDamage,true)==MaxSuitIntegrity);
    assert(ApplySuitDamage(integrity,-20,false)==MaxSuitIntegrity);
    for (int i=0; i<5; ++i) integrity=ApplySuitDamage(integrity,DroneHitDamage,false);
    assert(integrity==0);
    assert(ApplySuitDamage(integrity,DroneHitDamage,false)==0);
    assert(RecoverSuit(integrity,true)==AssistedRecoveryIntegrity);
    assert(RecoverSuit(integrity,false)==AutoRecoveryIntegrity);
    assert(RecoverSuit(AssistedRecoveryIntegrity,true)==AssistedRecoveryIntegrity);
    assert(ApplySuitDamage(AutoRecoveryIntegrity,DroneHitDamage,true)==AutoRecoveryIntegrity);
    assert(ApplySuitDamage(AutoRecoveryIntegrity,DroneHitDamage,false)==20);
    assert(ApplySuitDamage(20,std::numeric_limits<int>::max(),false)==0);
    assert(DroneWindupSeconds>0 && DroneCooldownSeconds>DroneWindupSeconds && RecoveryGraceSeconds>DroneCooldownSeconds);
    assert(VacuumPulseDamage > 0 && VacuumPulseDamage < LaunchDamage(2000));
    assert(VacuumPulseRangeCm > DroneAttackRangeCm);
    assert(CanUseVacuumPulse(true,true,false,0.0,0.0));
    assert(!CanUseVacuumPulse(true,true,false,0.999,VacuumPulseCooldownSeconds));
    assert(CanUseVacuumPulse(true,true,false,1.0,VacuumPulseCooldownSeconds));
    assert(!CanUseVacuumPulse(false,true,false,10.0,0.0));
    assert(!CanUseVacuumPulse(true,false,false,10.0,0.0));
    assert(!CanUseVacuumPulse(true,true,true,10.0,0.0));
    assert(!CanUseVacuumPulse(true,true,false,std::numeric_limits<double>::quiet_NaN(),0.0));
    // A player who recycled every scrap item still has unlimited low-damage attacks.
    int mobHealth=60;
    int pulses=0;
    while(mobHealth>0) {
        mobHealth=RemainingHealth(mobHealth,VacuumPulseDamage);
        ++pulses;
    }
    assert(pulses==8);
    std::cout << "Combat rule tests passed (damage, range, rescue, protection, emergency vacuum pulse)\n";
}
