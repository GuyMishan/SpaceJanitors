#include "SJCharacter.h"
#include "SJScrap.h"
#include "SJRecycler.h"
#include "SJGameState.h"
#include "Core/SJRules.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "EngineUtils.h"
#include "GameFramework/Controller.h"
#include "Net/UnrealNetwork.h"

ASJCharacter::ASJCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    Camera->SetupAttachment(GetCapsuleComponent());
    Camera->SetRelativeLocation(FVector(0,0,64));
    Camera->bUsePawnControlRotation = true;
    // Visible teammate proxy; the owning camera never sees its own placeholder body.
    auto* Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CrewProxy"));
    Body->SetupAttachment(GetCapsuleComponent());
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) Body->SetStaticMesh(Cube.Object);
    Body->SetRelativeScale3D(FVector(0.55, 0.55, 1.4));
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Body->SetOwnerNoSee(true);
}
void ASJCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis("MoveForward", this, &ASJCharacter::MoveForward);
    Input->BindAxis("MoveRight", this, &ASJCharacter::MoveRight);
    Input->BindAxis("Turn", this, &APawn::AddControllerYawInput);
    Input->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
    Input->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    Input->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
    Input->BindAction("Vacuum", IE_Pressed, this, &ASJCharacter::BeginVacuum);
    Input->BindAction("Vacuum", IE_Released, this, &ASJCharacter::EndVacuum);
    Input->BindAction("Launch", IE_Pressed, this, &ASJCharacter::Launch);
    Input->BindAction("Recycle", IE_Pressed, this, &ASJCharacter::Recycle);
    Input->BindAction("Upgrade", IE_Pressed, this, &ASJCharacter::Upgrade);
}
void ASJCharacter::MoveForward(float Value) { AddMovementInput(GetActorForwardVector(), Value); }
void ASJCharacter::MoveRight(float Value) { AddMovementInput(GetActorRightVector(), Value); }
void ASJCharacter::BeginVacuum() { ServerSetVacuum(true); }
void ASJCharacter::EndVacuum() { ServerSetVacuum(false); }
void ASJCharacter::Launch() { ServerLaunch(); }
void ASJCharacter::Recycle() { ServerRecycle(); }
void ASJCharacter::Upgrade() { ServerUpgrade(); }
ASJGameState* ASJCharacter::CrewState() const { return GetWorld()->GetGameState<ASJGameState>(); }
void ASJCharacter::ServerSetVacuum_Implementation(bool bActive)
{
    if (!Controller) return;
    bVacuumActive = bActive;
    if (!bActive) ReleaseScrap();
}
void ASJCharacter::ReleaseScrap()
{
    if (IsValid(HeldScrap)) HeldScrap->ReleaseClaim(this);
    HeldScrap = nullptr;
}
void ASJCharacter::EndPlay(const EEndPlayReason::Type Reason)
{
    if (HasAuthority()) ReleaseScrap();
    Super::EndPlay(Reason);
}
void ASJCharacter::UnPossessed()
{
    if (HasAuthority()) { bVacuumActive = false; ReleaseScrap(); }
    Super::UnPossessed();
}
void ASJCharacter::TryAcquire()
{
    const auto* State = CrewState();
    if (!State || !Controller) return;
    const auto Tier = static_cast<SJ::Tier>(State->VacuumTier);
    const FVector Eye = Camera->GetComponentLocation();
    const FVector Forward = GetBaseAimRotation().Vector();
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(VacuumTrace), false, this);
    if (!GetWorld()->LineTraceSingleByChannel(Hit, Eye, Eye + Forward * SJ::Spec(Tier).RangeCm, ECC_Visibility, Params)) return;
    auto* Scrap = Cast<ASJScrap>(Hit.GetActor());
    if (IsValid(Scrap) && SJ::CanPull(Tier, Scrap->MassGrams) && Scrap->TryClaim(this)) HeldScrap = Scrap;
}
void ASJCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!HasAuthority() || !bVacuumActive || !Controller) return;
    const auto* State = CrewState();
    if (!State) return;
    const auto Spec = SJ::Spec(static_cast<SJ::Tier>(State->VacuumTier));
    if (!IsValid(HeldScrap)) {
        HeldScrap = nullptr;
        if (GetWorld()->GetTimeSeconds() >= NextAcquireTime) {
            NextAcquireTime = GetWorld()->GetTimeSeconds() + 0.10f;
            TryAcquire();
        }
        return;
    }
    const FVector Eye = Camera->GetComponentLocation();
    const FVector Target = Eye + GetBaseAimRotation().Vector() * 160.f;
    const FVector Delta = Target - HeldScrap->GetActorLocation();
    if (FVector::DistSquared(Eye, HeldScrap->GetActorLocation()) > FMath::Square(float(Spec.RangeCm) + 100.f)) {
        ReleaseScrap(); return;
    }
    // Break the tether if a wall obscures the object.
    FHitResult Wall;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(VacuumOcclusion), false, this);
    Params.AddIgnoredActor(HeldScrap);
    if (GetWorld()->LineTraceSingleByChannel(Wall, Eye, HeldScrap->GetActorLocation(), ECC_Visibility, Params)) {
        ReleaseScrap(); return;
    }
    auto* Mesh = HeldScrap->Mesh.Get();
    const FVector DesiredVelocity = (Delta * 5.f).GetClampedToMaxSize(1000.f);
    FVector Acceleration = (DesiredVelocity - Mesh->GetPhysicsLinearVelocity()) * 8.f + FVector(0,0,980.f);
    Mesh->AddForce(Acceleration.GetClampedToMaxSize(float(Spec.PullAccel) * 2.f), NAME_None, true);
}
bool ASJCharacter::TryAction()
{
    if (!Controller || GetWorld()->GetTimeSeconds() < NextActionTime) return false;
    NextActionTime = GetWorld()->GetTimeSeconds() + 0.25f;
    return true;
}
void ASJCharacter::ServerLaunch_Implementation()
{
    if (!TryAction() || !IsValid(HeldScrap)) return;
    if (FVector::DistSquared(Camera->GetComponentLocation(), HeldScrap->GetActorLocation()) > FMath::Square(260.f)) return;
    HeldScrap->ArmLaunch(this);
    HeldScrap->Mesh->AddImpulse(GetBaseAimRotation().Vector() * 1400.f, NAME_None, true);
    bVacuumActive = false;
    ReleaseScrap();
}
bool ASJCharacter::IsNearRecycler() const
{
    for (TActorIterator<ASJRecycler> It(GetWorld()); It; ++It) {
        if (FVector::DistSquared(GetActorLocation(), It->GetActorLocation()) > FMath::Square(350.f)) continue;
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(RecyclerTrace), false, this);
        if (IsValid(HeldScrap)) Params.AddIgnoredActor(HeldScrap);
        if (!GetWorld()->LineTraceSingleByChannel(Hit, Camera->GetComponentLocation(), It->GetActorLocation(), ECC_Visibility, Params) || Hit.GetActor() == *It) return true;
    }
    return false;
}
void ASJCharacter::ServerRecycle_Implementation()
{
    if (!TryAction() || !IsValid(HeldScrap) || HeldScrap->ClaimedBy != this || !IsNearRecycler()) return;
    if (FVector::DistSquared(Camera->GetComponentLocation(), HeldScrap->GetActorLocation()) > FMath::Square(260.f)) return;
    auto* State = CrewState();
    if (!State || !State->Sell(HeldScrap->CreditValue)) return;
    ASJScrap* Sold = HeldScrap.Get();
    ReleaseScrap();
    Sold->Destroy();
}
void ASJCharacter::ServerUpgrade_Implementation()
{
    // Listen-server host alone may spend shared credits during the prototype.
    if (!TryAction() || !Controller->IsLocalController() || !IsNearRecycler()) return;
    if (auto* State = CrewState()) State->Upgrade();
}
void ASJCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(ASJCharacter, HeldScrap);
}
