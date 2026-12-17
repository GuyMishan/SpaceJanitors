#include "SJDrone.h"
#include "SJCharacter.h"
#include "Core/SJCombatRules.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

ASJDrone::ASJDrone()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.1f;
    SetReplicateMovement(true);
    Mesh->SetMobility(EComponentMobility::Movable);
    Mesh->SetRelativeScale3D(FVector(1.1));
    Health = 60;
    WarningMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WarningBeacon"));
    WarningMesh->SetupAttachment(Mesh);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
    if (Cone.Succeeded()) WarningMesh->SetStaticMesh(Cone.Object);
    WarningMesh->SetRelativeLocation(FVector(0,0,65));
    WarningMesh->SetRelativeScale3D(FVector(0.35));
    WarningMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WarningMesh->SetVisibility(false);
}
void ASJDrone::OnRep_Windup()
{
    WarningMesh->SetVisibility(bWindingUp);
}
void ASJDrone::SetWindup(bool bActive)
{
    if (bWindingUp == bActive) return;
    bWindingUp = bActive;
    OnRep_Windup();
    ForceNetUpdate();
}
bool ASJDrone::CanStrikeTarget(const ASJCharacter* Target) const
{
    if (!IsValid(Target) || !Target->GetController() || Target->IsDowned()) return false;
    const float Distance = float(FVector::Dist(GetActorLocation(), Target->GetActorLocation()));
    FCollisionQueryParams Params(SCENE_QUERY_STAT(DroneStrike), false, this);
    Params.AddIgnoredActor(Target);
    FHitResult Hit;
    const bool bClear = !GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), Target->GetActorLocation(), ECC_Visibility, Params);
    return SJ::CanStrike(true, bClear, Distance);
}
void ASJDrone::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!HasAuthority() || Health <= 0) return;
    const double Now = GetWorld()->GetTimeSeconds();
    if (bWindingUp) {
        if (Now < StrikeAt) return;
        if (auto* Target = AttackTarget.Get(); CanStrikeTarget(Target))
            Target->ApplyHazardDamage(SJ::DroneHitDamage);
        AttackTarget.Reset();
        SetWindup(false);
        NextAttackAt = Now + SJ::DroneCooldownSeconds;
        return;
    }
    ASJCharacter* Closest = nullptr;
    double BestDistance = FMath::Square(850.0);
    for (TActorIterator<ASJCharacter> It(GetWorld()); It; ++It) {
        if (!It->GetController() || It->IsDowned()) continue;
        const double Distance = FVector::DistSquared(GetActorLocation(), It->GetActorLocation());
        if (Distance < BestDistance) {
            Closest = *It;
            BestDistance = Distance;
        }
    }
    if (!Closest) return;
    if (CanStrikeTarget(Closest)) {
        if (Now >= NextAttackAt) {
            AttackTarget = Closest;
            StrikeAt = Now + SJ::DroneWindupSeconds;
            SetWindup(true);
        }
        return;
    }
    // Flat test arena only: no pathfinding, navigation or traversal.
    FVector Direction = Closest->GetActorLocation() - GetActorLocation();
    Direction.Z = 0;
    const FVector Step = Direction.GetSafeNormal() * FMath::Min(180.f * DeltaSeconds, float(Direction.Size()));
    FHitResult Hit;
    SetActorLocation(GetActorLocation() + Step, true, &Hit);
}
void ASJDrone::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(ASJDrone, bWindingUp);
}
