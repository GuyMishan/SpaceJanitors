#include "SJScrap.h"
#include "SJCharacter.h"
#include "SJTarget.h"
#include "Core/SJRules.h"
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

ASJScrap::ASJScrap()
{
    bReplicates = true;
    SetReplicateMovement(true);
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScrapMesh"));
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
    Mesh->SetWorldScale3D(FVector(MassGrams <= 5000 ? 0.35 : MassGrams <= 15000 ? 0.5 : 0.7));
    Mesh->SetMassOverrideInKg(NAME_None, FMath::Max(0.1f, MassGrams / 1000.f), true);
}
bool ASJScrap::TryClaim(ASJCharacter* Character)
{
    if (!HasAuthority() || !IsValid(Character) || IsValid(ClaimedBy)) return false;
    ArmedUntil = -1.0;
    ClaimedBy = Character;
    ForceNetUpdate();
    return true;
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
}

void ASJScrap::ArmLaunch(ASJCharacter* Character)
{
    if (HasAuthority() && ClaimedBy == Character)
        ArmedUntil = GetWorld()->GetTimeSeconds() + 2.0;
}
void ASJScrap::OnScrapHit(UPrimitiveComponent*, AActor* OtherActor, UPrimitiveComponent*, FVector, const FHitResult&)
{
    if (!HasAuthority() || ArmedUntil < GetWorld()->GetTimeSeconds()) return;
    ArmedUntil = -1.0; // Only the first collision after an intentional launch counts.
    if (auto* Target = Cast<ASJTarget>(OtherActor))
        Target->ApplyScrapDamage(SJ::LaunchDamage(MassGrams));
}
