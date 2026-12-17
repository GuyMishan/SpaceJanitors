#include "SJScrap.h"
#include "SJCharacter.h"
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
}
void ASJScrap::BeginPlay()
{
    Super::BeginPlay();
    Mesh->SetMassOverrideInKg(NAME_None, FMath::Max(0.1f, MassGrams / 1000.f), true);
}
bool ASJScrap::TryClaim(ASJCharacter* Character)
{
    if (!HasAuthority() || !IsValid(Character) || IsValid(ClaimedBy)) return false;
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
