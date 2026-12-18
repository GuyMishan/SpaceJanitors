#include "SJTarget.h"
#include "SJGameState.h"
#include "Engine/World.h"
#include "Core/SJRules.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

ASJTarget::ASJTarget()
{
    bReplicates = true;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TargetMesh"));
    SetRootComponent(Mesh);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (Sphere.Succeeded()) Mesh->SetStaticMesh(Sphere.Object);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    Mesh->SetRelativeScale3D(FVector(1.6));
}
void ASJTarget::ApplyScrapDamage(int32 Damage)
{
    if (!HasAuthority() || Health <= 0 || Damage <= 0) return;
    auto* State = GetWorld()->GetGameState<ASJGameState>();
    const bool bCampaign = State && State->Crew.bCampaign;
    if (bCampaign && bCampaignBoss && !State->CanFightCampaignBoss(CampaignWorldIndex)) return;
    Health = SJ::RemainingHealth(Health, Damage);
    if (Health == 0) {
        if (bCampaign) {
            if (bCampaignBoss) State->CampaignBoss(CampaignWorldIndex);
            else State->CampaignKill(CampaignWorldIndex, CampaignMobId);
        }
        Destroy();
    }
    else ForceNetUpdate();
}
void ASJTarget::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(ASJTarget, Health);
}
