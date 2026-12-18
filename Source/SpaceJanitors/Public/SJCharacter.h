#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SJCharacter.generated.h"

class UCameraComponent;
class ASJScrap;
class ASJGameState;

UCLASS()
class SPACEJANITORS_API ASJCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    ASJCharacter();
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    virtual void UnPossessed() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(Replicated, BlueprintReadOnly) TObjectPtr<ASJScrap> HeldScrap;
    FString GetActionMessage() const;
    UPROPERTY(ReplicatedUsing=OnRep_SuitIntegrity, BlueprintReadOnly) int32 SuitIntegrity = 100;
    bool IsDowned() const { return SuitIntegrity == 0; }
    bool ApplyHazardDamage(int32 Damage);
protected:
    virtual bool CanJumpInternal_Implementation() const override;
private:
    UFUNCTION() void OnRep_SuitIntegrity();
    void RefreshDownedMovement();
    void BeginJump();
    bool bDownedMovementSuppressed = false;
    float SavedMaxWalkSpeed = 0.f;
    float SavedMaxWalkSpeedCrouched = 0.f;
    float SavedMaxAcceleration = 0.f;
    float SavedAirControl = 0.f;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void BeginVacuum();
    void EndVacuum();
    void Launch();
    void Deposit();
    void SellCargo();
    void Upgrade();
    void Rescue();
    UFUNCTION(Server, Reliable) void ServerRescue();
    UFUNCTION(Server, Reliable) void ServerSetVacuum(bool bActive);
    UFUNCTION(Server, Reliable) void ServerLaunch();
    UFUNCTION(Server, Reliable) void ServerDeposit();
    UFUNCTION(Server, Reliable) void ServerSellCargo();
    UFUNCTION(Client, Reliable) void ClientActionMessage(const FString& Message);
    UFUNCTION(Server, Reliable) void ServerUpgrade();
    bool bVacuumActive = false;
    bool bVacuumRequested = false; // Latest accepted server-side button intent.
    void StartVacuumIfReady(double Now);
    void StopVacuum();
    float NextAcquireTime = 0.f;
    double NextVacuumStartTime = 0.0;
    float NextActionTime = 0.f;
    double NextVacuumPulseAt = 0.0;
    void TryVacuumPulse();
    void ReleaseScrap();
    void TryAcquire();
    bool IsNearRecycler() const;
    bool CanUseHeldScrap() const;
    FString ActionMessage;
    double ActionMessageUntil = -1.0;
    double RecoveryAt = -1.0;
    double InvulnerableUntil = -1.0;
    void Recover(bool bAssisted);
    bool TryAction();
    ASJGameState* CrewState() const;
};
