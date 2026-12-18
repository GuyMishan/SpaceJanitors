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
bool ASJDrone::HasClearPathTo(const ASJCharacter* Target) const
{
    if (!IsValid(Target)) return false;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(DroneVisibility), false, this);
    Params.AddIgnoredActor(Target);
    FHitResult Hit;
    return !GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), Target->GetActorLocation(), ECC_Visibility, Params);
}
bool ASJDrone::CanStrikeTarget(const ASJCharacter* Target) const
{
    if (!IsValid(Target) || !Target->GetController() || Target->IsDowned()) return false;
    const float Distance = float(FVector::Dist(GetActorLocation(), Target->GetActorLocation()));
    if (Distance > SJ::DroneAttackRangeCm) return false;
    return SJ::CanStrike(true, HasClearPathTo(Target), Distance);
}
bool ASJDrone::TryPursue(const ASJCharacter& Target, float DeltaSeconds)
{
    // Flat yard only. A swept direct move plus one bounded tangent move can avoid
    // grazing a small prop; an obstructed route is not a pathfinding problem here.
    const FVector Start = GetActorLocation();
    FVector Direction = Target.GetActorLocation() - Start;
    Direction.Z = 0;
    const double Budget = FMath::Min(180.0 * FMath::Clamp(double(DeltaSeconds), 0.0, 0.25), Direction.Size());
    if (Budget <= KINDA_SMALL_NUMBER) return false;
    Direction = Direction.GetSafeNormal();

    FHitResult Hit;
    SetActorLocation(Start + Direction * Budget, true, &Hit);
    if (Hit.bBlockingHit && !Hit.bStartPenetrating) {
        const double Remaining = Budget * (1.0 - FMath::Clamp(double(Hit.Time), 0.0, 1.0));
        FVector Normal(Hit.Normal.X, Hit.Normal.Y, 0.0);
        Normal = Normal.GetSafeNormal();
        if (Remaining > KINDA_SMALL_NUMBER && !Normal.IsNearlyZero()) {
            // Prefer a tangent oriented toward the goal. Head-on contact takes a
            // deterministic side step instead of oscillating via random choices.
            FVector Tangent(-Normal.Y, Normal.X, 0.0);
            if (FVector::DotProduct(Tangent, Direction) < 0.0) Tangent *= -1.0;
            FHitResult SideHit;
            SetActorLocation(GetActorLocation() + Tangent * Remaining, true, &SideHit);
        }
    }
    return FVector::DistSquared2D(Start, GetActorLocation()) > FMath::Square(1.0);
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
        if (Now < RetryPursuitAt && BlockedPursuitTarget.Get() == *It) continue;
        const double Distance = FVector::DistSquared(GetActorLocation(), It->GetActorLocation());
        if (Distance < BestDistance && HasClearPathTo(*It)) {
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
    if (!TryPursue(*Closest, DeltaSeconds)) {
        // Let another visible crew member win selection if this one cannot be
        // reached by a swept move. Retry shortly if no alternative presents.
        BlockedPursuitTarget = Closest;
        RetryPursuitAt = Now + 0.75;
    }
}
void ASJDrone::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(ASJDrone, bWindingUp);
}

void ASJDrone::OnCampaignDepleted()
{
    AttackTarget.Reset();
    BlockedPursuitTarget.Reset();
    StrikeAt = NextAttackAt = RetryPursuitAt = 0.0;
    SetWindup(false);
}
