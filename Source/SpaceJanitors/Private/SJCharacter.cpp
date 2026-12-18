#include "SJCharacter.h"
#include "SJScrap.h"
#include "SJRecycler.h"
#include "SJGameState.h"
#include "SJTarget.h"
#include "Core/SJCrewLedger.h"
#include "Core/SJCombatRules.h"
#include "GameFramework/CharacterMovementComponent.h"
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
    Input->BindAction("Jump", IE_Pressed, this, &ASJCharacter::BeginJump);
    Input->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
    Input->BindAction("Vacuum", IE_Pressed, this, &ASJCharacter::BeginVacuum);
    Input->BindAction("Vacuum", IE_Released, this, &ASJCharacter::EndVacuum);
    Input->BindAction("Launch", IE_Pressed, this, &ASJCharacter::Launch);
    Input->BindAction("Deposit", IE_Pressed, this, &ASJCharacter::Deposit);
    Input->BindAction("SellCargo", IE_Pressed, this, &ASJCharacter::SellCargo);
    Input->BindAction("Upgrade", IE_Pressed, this, &ASJCharacter::Upgrade);
    Input->BindAction("Rescue", IE_Pressed, this, &ASJCharacter::Rescue);
}
bool ASJCharacter::CanJumpInternal_Implementation() const
{
    // Checked by character movement on authority as well as client prediction.
    return !IsDowned() && Super::CanJumpInternal_Implementation();
}
void ASJCharacter::BeginJump()
{
    if (!IsDowned()) Jump();
}
void ASJCharacter::OnRep_SuitIntegrity()
{
    RefreshDownedMovement();
}
void ASJCharacter::RefreshDownedMovement()
{
    auto* Movement = GetCharacterMovement();
    if (!Movement || bDownedMovementSuppressed == IsDowned()) return;

    bDownedMovementSuppressed = IsDowned();
    if (bDownedMovementSuppressed) {
        SavedMaxWalkSpeed = Movement->MaxWalkSpeed;
        SavedMaxWalkSpeedCrouched = Movement->MaxWalkSpeedCrouched;
        SavedMaxAcceleration = Movement->MaxAcceleration;
        SavedAirControl = Movement->AirControl;
        // Zero speed/acceleration suppress client-generated and server-applied movement
        // input without entering MOVE_None, which also disables falling.
        Movement->MaxWalkSpeed = 0.f;
        Movement->MaxWalkSpeedCrouched = 0.f;
        Movement->MaxAcceleration = 0.f;
        Movement->AirControl = 0.f;

        if (HasAuthority() || IsLocallyControlled()) {
            const double VerticalVelocity = Movement->IsFalling() ? Movement->Velocity.Z : 0.0;
            StopJumping();
            ConsumeMovementInputVector();
            Movement->StopMovementImmediately();
            Movement->Velocity.Z = VerticalVelocity;
        }
    } else {
        Movement->MaxWalkSpeed = SavedMaxWalkSpeed;
        Movement->MaxWalkSpeedCrouched = SavedMaxWalkSpeedCrouched;
        Movement->MaxAcceleration = SavedMaxAcceleration;
        Movement->AirControl = SavedAirControl;
        if (HasAuthority() || IsLocallyControlled()) {
            StopJumping();
            ConsumeMovementInputVector();
        }
        // Let the movement component retain its real walking/falling mode; do not
        // put an airborne recovered character into walking or snap it to the floor.
    }
}
void ASJCharacter::MoveForward(float Value) { if (!IsDowned()) AddMovementInput(GetActorForwardVector(), Value); }
void ASJCharacter::MoveRight(float Value) { if (!IsDowned()) AddMovementInput(GetActorRightVector(), Value); }
void ASJCharacter::BeginVacuum() { ServerSetVacuum(true); }
void ASJCharacter::EndVacuum() { ServerSetVacuum(false); }
void ASJCharacter::Launch() { ServerLaunch(); }
void ASJCharacter::Deposit() { ServerDeposit(); }
void ASJCharacter::SellCargo() { ServerSellCargo(); }
void ASJCharacter::Upgrade() { ServerUpgrade(); }
void ASJCharacter::Rescue() { ServerRescue(); }
ASJGameState* ASJCharacter::CrewState() const { return GetWorld()->GetGameState<ASJGameState>(); }
void ASJCharacter::ServerSetVacuum_Implementation(bool bActive)
{
    if (!Controller || IsDowned() || bVacuumRequested == bActive) return;
    if (bActive) {
        bVacuumRequested = true;
        StartVacuumIfReady(GetWorld()->GetTimeSeconds());
    } else {
        StopVacuum(); // Never delay release, even when a start is pending.
    }
}
void ASJCharacter::StartVacuumIfReady(double Now)
{
    if (!bVacuumRequested || bVacuumActive || Now < NextVacuumStartTime) return;
    bVacuumActive = true;
    NextVacuumStartTime = Now + 0.1;
}
void ASJCharacter::StopVacuum()
{
    bVacuumRequested = false;
    bVacuumActive = false;
    ReleaseScrap();
}
void ASJCharacter::ReleaseScrap()
{
    if (IsValid(HeldScrap)) HeldScrap->ReleaseClaim(this);
    HeldScrap = nullptr;
}
void ASJCharacter::EndPlay(const EEndPlayReason::Type Reason)
{
    if (HasAuthority()) StopVacuum();
    Super::EndPlay(Reason);
}
void ASJCharacter::UnPossessed()
{
    if (HasAuthority()) StopVacuum();
    Super::UnPossessed();
}
void ASJCharacter::TryAcquire()
{
    const auto* State = CrewState();
    if (!State || !Controller) return;
    const auto Tier = static_cast<SJ::Tier>(State->Crew.VacuumTier);
    const auto VacuumSpec = State->Crew.bCampaign
        ? SJ::Economy::VacuumStats(State->Crew.VacuumTier, State->Crew.VacuumModules, State->Crew.bUltimate)
        : SJ::Spec(Tier);
    const FVector Eye = Camera->GetComponentLocation();
    const FVector Forward = GetBaseAimRotation().Vector();
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(VacuumTrace), false, this);
    if (!GetWorld()->LineTraceSingleByChannel(Hit, Eye, Eye + Forward * VacuumSpec.RangeCm, ECC_Visibility, Params)) return;
    auto* Scrap = Cast<ASJScrap>(Hit.GetActor());
    if (IsValid(Scrap) && Scrap->MassGrams > 0 && Scrap->MassGrams <= VacuumSpec.MaxMassGrams && Scrap->TryClaim(this)) HeldScrap = Scrap;
}
void ASJCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!HasAuthority()) return;
    if (IsDowned()) {
        if (GetWorld()->GetTimeSeconds() >= RecoveryAt) Recover(false);
        return;
    }
    if (!Controller) return;
    // A genuine second press during the start-rate window remains pending until
    // the latest intent is released or the next permitted start time arrives.
    StartVacuumIfReady(GetWorld()->GetTimeSeconds());
    if (!bVacuumActive) return;
    const auto* State = CrewState();
    if (!State) return;
    const auto Spec = State->Crew.bCampaign
        ? SJ::Economy::VacuumStats(State->Crew.VacuumTier, State->Crew.VacuumModules, State->Crew.bUltimate)
        : SJ::Spec(static_cast<SJ::Tier>(State->Crew.VacuumTier));
    if (!IsValid(HeldScrap) || HeldScrap->ClaimedBy != this) {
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
    if (!Controller || IsDowned() || GetWorld()->GetTimeSeconds() < NextActionTime) return false;
    NextActionTime = GetWorld()->GetTimeSeconds() + 0.25f;
    return true;
}
void ASJCharacter::ServerLaunch_Implementation()
{
    if (!TryAction()) return;
    // An invalid tether is not permission to launch through walls. Only the
    // empty-handed campaign player gets the ammunition-free emergency pulse.
    if (!IsValid(HeldScrap)) {
        TryVacuumPulse();
        return;
    }
    if (!CanUseHeldScrap()) return;
    HeldScrap->ArmLaunch(this);
    HeldScrap->Mesh->AddImpulse(GetBaseAimRotation().Vector() * 1400.f, NAME_None, true);
    StopVacuum();
}
void ASJCharacter::TryVacuumPulse()
{
    if (!HasAuthority() || !Controller || !GetWorld() || !Camera) return;
    const auto* State = CrewState();
    const double Now = GetWorld()->GetTimeSeconds();
    if (!SJ::CanUseVacuumPulse(State && State->Crew.bCampaign, !IsDowned(),
                               IsValid(HeldScrap), Now, NextVacuumPulseAt)) return;
    NextVacuumPulseAt = Now + SJ::VacuumPulseCooldownSeconds;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(VacuumPulse), false, this);
    const FVector Eye = Camera->GetComponentLocation();
    if (GetWorld()->LineTraceSingleByChannel(Hit, Eye,
        Eye + GetBaseAimRotation().Vector() * SJ::VacuumPulseRangeCm, ECC_Visibility, Params)) {
        if (auto* Target = Cast<ASJTarget>(Hit.GetActor()); IsValid(Target))
            Target->ApplyScrapDamage(State->Crew.bUltimate ? 12 : SJ::VacuumPulseDamage);
    }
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
bool ASJCharacter::CanUseHeldScrap() const
{
    if (!IsValid(HeldScrap) || HeldScrap->ClaimedBy != this) return false;
    const FVector Eye = Camera->GetComponentLocation();
    if (FVector::DistSquared(Eye, HeldScrap->GetActorLocation()) > FMath::Square(260.f)) return false;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(HeldScrapActionTrace), false, this);
    Params.AddIgnoredActor(HeldScrap);
    return !GetWorld()->LineTraceSingleByChannel(Hit, Eye, HeldScrap->GetActorLocation(), ECC_Visibility, Params);
}
void ASJCharacter::ClientActionMessage_Implementation(const FString& Message)
{
    ActionMessage = Message;
    ActionMessageUntil = GetWorld()->GetTimeSeconds() + 3.0;
}
FString ASJCharacter::GetActionMessage() const
{
    return GetWorld() && GetWorld()->GetTimeSeconds() < ActionMessageUntil ? ActionMessage : FString();
}
void ASJCharacter::ServerDeposit_Implementation()
{
    if (!TryAction()) return;
    if (!IsNearRecycler() || !CanUseHeldScrap()) {
        ClientActionMessage(TEXT("Bring tethered scrap close to the recycler."));
        return;
    }
    auto* State = CrewState();
    if (!State || !HeldScrap->TryDepositTo(*State, this)) {
        ClientActionMessage(TEXT("Cargo full or invalid scrap. Sell cargo first."));
        return;
    }
    HeldScrap = nullptr;
    ClientActionMessage(TEXT("Scrap deposited in shared cargo."));
}
void ASJCharacter::ServerSellCargo_Implementation()
{
    if (!TryAction()) return;
    if (!IsNearRecycler()) {
        ClientActionMessage(TEXT("Approach the recycler to sell cargo."));
        return;
    }
    auto* State = CrewState();
    if (!State) return;
    const int64 PreviousCredits = State->Crew.Credits;
    const bool bPreviousContract = State->Crew.bContractComplete;
    if (!State->SellCargo()) {
        ClientActionMessage(TEXT("No cargo to sell or sale unavailable."));
        return;
    }
    const bool bContract = !bPreviousContract && State->Crew.bContractComplete;
    ClientActionMessage(FString::Printf(TEXT("+%lld credits%s"), static_cast<long long>(State->Crew.Credits - PreviousCredits),
        bContract ? TEXT(" (contract reward included!)") : TEXT("")));
}
void ASJCharacter::ServerUpgrade_Implementation()
{
    if (!TryAction()) return;
    // Only the listen-server host may spend shared credits during this prototype.
    if (!Controller->IsLocalController()) {
        ClientActionMessage(TEXT("Only the host can buy crew upgrades."));
        return;
    }
    if (!IsNearRecycler()) {
        ClientActionMessage(TEXT("Approach the recycler to upgrade."));
        return;
    }
    if (auto* State = CrewState()) {
        ClientActionMessage(State->Upgrade() ? TEXT("Crew vacuum/ability upgraded!") : TEXT("Upgrade unavailable."));
    }
}
bool ASJCharacter::ApplyHazardDamage(int32 Damage)
{
    if (!HasAuthority() || !Controller) return false;
    const double Now = GetWorld()->GetTimeSeconds();
    const auto* State = CrewState();
    const int32 EffectiveDamage = State && State->Crew.bCampaign
        ? SJ::Economy::SuitDamage(Damage, State->Crew.SuitTier, State->Crew.SuitModules) : Damage;
    const int32 NewIntegrity = SJ::ApplySuitDamage(SuitIntegrity, EffectiveDamage, Now < InvulnerableUntil);
    if (NewIntegrity == SuitIntegrity) return false;
    SuitIntegrity = NewIntegrity;
    if (IsDowned()) {
        StopVacuum();
        RefreshDownedMovement();
        RecoveryAt = Now + SJ::AutoRecoverySeconds;
        ClientActionMessage(TEXT("Suit disabled! Teammate rescue or automatic recovery."));
    } else {
        ClientActionMessage(TEXT("Drone hit your suit!"));
    }
    ForceNetUpdate();
    return true;
}
void ASJCharacter::Recover(bool bAssisted)
{
    if (!HasAuthority() || !IsDowned()) return;
    SuitIntegrity = SJ::RecoverSuit(SuitIntegrity, bAssisted);
    InvulnerableUntil = GetWorld()->GetTimeSeconds() + SJ::RecoveryGraceSeconds;
    RefreshDownedMovement();
    if (Controller) ClientActionMessage(bAssisted ? TEXT("Teammate restored your suit!") : TEXT("Emergency suit recovery complete."));
    ForceNetUpdate();
}
void ASJCharacter::ServerRescue_Implementation()
{
    if (!TryAction()) return;
    ASJCharacter* Closest = nullptr;
    double BestDistance = FMath::Square(300.0);
    for (TActorIterator<ASJCharacter> It(GetWorld()); It; ++It) {
        if (*It == this || !It->IsDowned() || !It->GetController()) continue;
        const double Distance = FVector::DistSquared(GetActorLocation(), It->GetActorLocation());
        if (Distance > BestDistance) continue;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(RescueTrace), false, this);
        Params.AddIgnoredActor(*It);
        FHitResult Hit;
        if (GetWorld()->LineTraceSingleByChannel(Hit, Camera->GetComponentLocation(), It->GetActorLocation(), ECC_Visibility, Params)) continue;
        Closest = *It;
        BestDistance = Distance;
    }
    if (!Closest) {
        ClientActionMessage(TEXT("No downed teammate within reach."));
        return;
    }
    Closest->Recover(true);
    ClientActionMessage(TEXT("Teammate rescued!"));
}
void ASJCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(ASJCharacter, HeldScrap);
    DOREPLIFETIME(ASJCharacter, SuitIntegrity);
}
