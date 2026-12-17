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
    std::cout << "Combat rule tests passed (damage, range, rescue, protection)\n";
}
