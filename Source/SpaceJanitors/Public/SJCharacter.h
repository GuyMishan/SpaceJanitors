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
    UPROPERTY(Replicated, BlueprintReadOnly) int32 SuitIntegrity = 100;
    bool IsDowned() const { return SuitIntegrity == 0; }
    bool ApplyHazardDamage(int32 Damage);
private:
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
    float NextAcquireTime = 0.f;
    float NextActionTime = 0.f;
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
