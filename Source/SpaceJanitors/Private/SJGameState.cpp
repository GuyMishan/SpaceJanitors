#include "SJGameState.h"
#include "Core/SJRules.h"
#include "Net/UnrealNetwork.h"
bool ASJGameState::Sell(int32 Value)
{
    if (!HasAuthority() || !SJ::CreditSale(CrewCredits, Value)) return false;
    ForceNetUpdate();
    return true;
}
bool ASJGameState::Upgrade()
{
    if (!HasAuthority()) return false;
    auto Tier = static_cast<SJ::Tier>(VacuumTier);
    if (!SJ::PurchaseNext(Tier, CrewCredits)) return false;
    VacuumTier = static_cast<int32>(Tier);
    ForceNetUpdate();
    return true;
}
void ASJGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(ASJGameState, CrewCredits);
    DOREPLIFETIME(ASJGameState, VacuumTier);
}
