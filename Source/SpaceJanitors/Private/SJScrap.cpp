#include "SJScrap.h"
#include "SJCharacter.h"
#include "SJTarget.h"
#include "SJGameState.h"
#include "Core/SJRules.h"
#include "Core/SJEconomy.h"
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

ASJScrap::ASJScrap()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.5f;
    bReplicates = true;
    SetReplicateMovement(true);
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScrapMesh"));
    Mesh->SetMobility(EComponentMobility::Movable);
    SetRootComponent(Mesh);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) Mesh->SetStaticMesh(Cube.Object);
    Mesh->SetRelativeScale3D(FVector(0.35));
    Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
    Mesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    Mesh->SetSimulatePhysics(true);
    Mesh->SetNotifyRigidBodyCollision(true);
    Mesh->OnComponentHit.AddDynamic(this, &ASJScrap::OnScrapHit);
}
void ASJScrap::BeginPlay()
{
    Super::BeginPlay();
    RecoveryLocation = GetActorLocation();
    RecoveryRotation = GetActorRotation();
    bRecoveryInitialized = true;
    SetActorTickEnabled(HasAuthority() && (bRecoverOutsidePrototypeYard || HasCampaignSourceId()));
    ApplyMassProperties();
}
void ASJScrap::ApplyMassProperties()
{
    if (!Mesh) return;
    // Scale is derived from the replicated value, not from movement replication.
    Mesh->SetWorldScale3D(FVector(MassGrams <= 5000 ? 0.35 : MassGrams <= 15000 ? 0.5 : 0.7));
    Mesh->SetMassOverrideInKg(NAME_None, FMath::Max(0.1f, MassGrams / 1000.f), true);
}
void ASJScrap::OnRep_MassGrams()
{
    ApplyMassProperties();
}
bool ASJScrap::SetMassGramsOnAuthority(int32 NewMassGrams)
{
    // Changing a held or armed object would change the tier gate or launch damage
    // in flight. Only idle, unconsumed scrap may be retuned at runtime.
    if (!HasAuthority() || bConsumed || IsValid(ClaimedBy) || NewMassGrams < 100) return false;
    if (GetWorld() && ArmedUntil >= GetWorld()->GetTimeSeconds()) return false;
    if (MassGrams == NewMassGrams) return true;
    MassGrams = NewMassGrams;
    ApplyMassProperties();
    ForceNetUpdate();
    return true;
}
bool ASJScrap::TryClaim(ASJCharacter* Character)
{
    if (!HasAuthority() || bConsumed || !IsValid(Character) || IsValid(ClaimedBy)) return false;
    ArmedUntil = -1.0;
    ClaimedBy = Character;
    ForceNetUpdate();
    return true;
}
bool ASJScrap::TryDepositTo(ASJGameState& State, ASJCharacter* Character)
{
    if (!HasAuthority() || bConsumed || !IsValid(Character) || ClaimedBy != Character) return false;
    if (!State.DepositScrap(CreditValue, CampaignWorldIndex, CampaignSourceId)) return false;
    // Ledger commit and this latch are in the same authoritative game-thread call.
    // Even if Destroy unexpectedly refuses, this item can never be claimed or sold again.
    bConsumed = true;
    ArmedUntil = -1.0;
    ReleaseClaim(Character);
    SetActorEnableCollision(false);
    Mesh->SetSimulatePhysics(false);
    SetActorHiddenInGame(true);
    SetActorTickEnabled(false);
    Destroy();
    return true;
}
bool ASJScrap::HasCampaignSourceId() const
{
    return SJ::Economy::WorldValid(CampaignWorldIndex) &&
        CampaignSourceId >= 0 && CampaignSourceId < SJ::Economy::MaxSources;
}
bool ASJScrap::ShouldRecoverCampaignSource() const
{
    if (!HasAuthority() || bConsumed || !bRecoveryInitialized || !HasCampaignSourceId()) return false;
    const auto* State = GetWorld() ? GetWorld()->GetGameState<ASJGameState>() : nullptr;
    return State && State->Crew.bCampaign &&
        SJ::Economy::SourceValue(CampaignWorldIndex, State->Crew.CrewSize, false, CampaignSourceId) > 0;
}
void ASJScrap::RecoverToSpawn(bool bResetRotation)
{
    if (!HasAuthority() || bConsumed || !Mesh || !bRecoveryInitialized) return;
    ClaimedBy = nullptr;
    ArmedUntil = -1.0;
    if (bResetRotation)
        SetActorLocationAndRotation(RecoveryLocation, RecoveryRotation, false, nullptr, ETeleportType::TeleportPhysics);
    else
        SetActorLocation(RecoveryLocation, false, nullptr, ETeleportType::TeleportPhysics);
    Mesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
    Mesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
    ForceNetUpdate();
}
void ASJScrap::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!HasAuthority() || bConsumed) return;
    const FVector P = GetActorLocation();
    if (ShouldRecoverCampaignSource()) {
        const FVector Relative = P - RecoveryLocation;
        const double Radius = FMath::Max(1000.f, CampaignRecoveryRadiusCm);
        if (Relative.SizeSquared2D() > Radius * Radius ||
            Relative.Z < -FMath::Max(100.f, CampaignRecoveryBelowCm) ||
            Relative.Z > FMath::Max(1000.f, CampaignRecoveryAboveCm))
            RecoverToSpawn(true);
        return;
    }
    // Keep the existing prototype-yard behavior and fixed test boundaries.
    if (!bRecoverOutsidePrototypeYard) return;
    if (FMath::Abs(P.X) <= 1700.0 && FMath::Abs(P.Y) <= 1700.0 && P.Z >= -150.0 && P.Z <= 2500.0) return;
    RecoverToSpawn(false);
}
void ASJScrap::FellOutOfWorld(const UDamageType& DamageType)
{
    // KillZ may be crossed between periodic checks. Preserve the same finite
    // campaign source actor (not a newly credited respawn) even in that case.
    if (ShouldRecoverCampaignSource()) {
        RecoverToSpawn(true);
        return;
    }
    Super::FellOutOfWorld(DamageType);
}
void ASJScrap::ReleaseClaim(ASJCharacter* Character)
{
    if (HasAuthority() && ClaimedBy == Character) {
        ClaimedBy = nullptr;
        ForceNetUpdate();
    }
}
void ASJScrap::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(ASJScrap, MassGrams);
    DOREPLIFETIME(ASJScrap, CreditValue);
    DOREPLIFETIME(ASJScrap, ClaimedBy);
    DOREPLIFETIME(ASJScrap, CampaignWorldIndex);
    DOREPLIFETIME(ASJScrap, CampaignSourceId);
}

void ASJScrap::ArmLaunch(ASJCharacter* Character)
{
    if (HasAuthority() && ClaimedBy == Character)
        ArmedUntil = GetWorld()->GetTimeSeconds() + 2.0;
}
void ASJScrap::OnScrapHit(UPrimitiveComponent*, AActor* OtherActor, UPrimitiveComponent*, FVector, const FHitResult&)
{
    if (!HasAuthority() || bConsumed || ArmedUntil < GetWorld()->GetTimeSeconds()) return;
    ArmedUntil = -1.0; // Only the first collision after an intentional launch counts.
    if (auto* Target = Cast<ASJTarget>(OtherActor))
        Target->ApplyScrapDamage(SJ::LaunchDamage(MassGrams));
}
