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
void ASJTarget::BeginPlay()
{
    Super::BeginPlay();
    CampaignSpawn = GetActorTransform();
    CampaignInitialHealth = FMath::Max(1,Health);
}
void ASJTarget::ApplyScrapDamage(int32 Damage)
{
    if (!HasAuthority() || Health <= 0 || Damage <= 0) return;
    auto* State = GetWorld()->GetGameState<ASJGameState>();
    const bool bCampaign = State && State->Crew.bCampaign;
    if (bCampaign && bCampaignBoss && !State->CanFightCampaignBoss(CampaignWorldIndex,CampaignGeneration)) return;
    Health = SJ::RemainingHealth(Health, Damage);
    if (Health == 0) {
        const bool bRewarded = bCampaign && (bCampaignBoss
            ? State->CampaignBoss(CampaignWorldIndex,CampaignGeneration)
            : State->CampaignKill(CampaignWorldIndex,CampaignMobId,CampaignGeneration));
        if (!bRewarded) { Destroy(); return; }
        bCampaignDepleted = true;
        OnCampaignDepleted();
        OnRep_Depleted();
        SetActorTransform(CampaignSpawn,false,nullptr,ETeleportType::TeleportPhysics);
        GetWorldTimerManager().SetTimer(CampaignRespawnTimer,this,&ASJTarget::TryCampaignRespawn,1.0f,true);
    }
    ForceNetUpdate();
}
void ASJTarget::OnRep_Depleted()
{
    SetActorHiddenInGame(bCampaignDepleted);
    SetActorEnableCollision(!bCampaignDepleted);
}
void ASJTarget::TryCampaignRespawn()
{
    if (!HasAuthority() || !bCampaignDepleted) return;
    auto* State = GetWorld()->GetGameState<ASJGameState>();
    if (!State || !State->Crew.bCampaign) return;
    const auto Kind = bCampaignBoss ? SJ::Economy::SourceKind::Boss : SJ::Economy::SourceKind::Mob;
    const int64 Next = State->CampaignReadyGeneration(CampaignWorldIndex,Kind,bCampaignBoss ? 0 : CampaignMobId);
    if (Next < 0 || Next != CampaignGeneration+1) return;
    SetActorTransform(CampaignSpawn,false,nullptr,ETeleportType::TeleportPhysics);
    CampaignGeneration = Next;
    Health = CampaignInitialHealth;
    bCampaignDepleted = false;
    OnRep_Depleted();
    GetWorldTimerManager().ClearTimer(CampaignRespawnTimer);
    ForceNetUpdate();
}
void ASJTarget::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(ASJTarget, Health);
    DOREPLIFETIME(ASJTarget, CampaignGeneration);
    DOREPLIFETIME(ASJTarget, bCampaignDepleted);
}
