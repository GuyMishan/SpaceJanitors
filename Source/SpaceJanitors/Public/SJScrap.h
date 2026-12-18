#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "SJScrap.generated.h"

class UStaticMeshComponent;
class ASJCharacter;
class ASJGameState;

UCLASS()
class SPACEJANITORS_API ASJScrap : public AActor
{
    GENERATED_BODY()
public:
    ASJScrap();
    virtual void Tick(float DeltaSeconds) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UStaticMeshComponent> Mesh;
    // Fixture/default mass may be assigned before FinishSpawning. Use the authority
    // setter for changes after spawn so both server and clients update the body.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_MassGrams) int32 MassGrams = 2000;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated) int32 CreditValue = 15;
    UPROPERTY(Replicated, BlueprintReadOnly) TObjectPtr<ASJCharacter> ClaimedBy;
    // Stable authored IDs (zero-based per destination); never set from client input.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="Campaign") int32 CampaignWorldIndex = -1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="Campaign") int32 CampaignSourceId = -1;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Campaign") int64 CampaignGeneration = 0;
    // Campaign source safe-return bounds are measured from the authored spawn.
    // Tune per source/map and keep its original spawn clear of hazards/KillZ.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Campaign", meta=(ClampMin="1000.0")) float CampaignRecoveryRadiusCm = 45000.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Campaign", meta=(ClampMin="100.0")) float CampaignRecoveryBelowCm = 1500.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Campaign", meta=(ClampMin="1000.0")) float CampaignRecoveryAboveCm = 25000.f;
    bool bRecoverOutsidePrototypeYard = false;
    bool TryDepositTo(ASJGameState& State, ASJCharacter* Character);
    bool TryClaim(ASJCharacter* Character);
    void ReleaseClaim(ASJCharacter* Character);
    void ArmLaunch(ASJCharacter* Character);
    bool SetMassGramsOnAuthority(int32 NewMassGrams);
private:
    double ArmedUntil = -1.0;
    UPROPERTY(ReplicatedUsing=OnRep_Consumed) bool bConsumed = false;
    FTimerHandle CampaignRespawnTimer;
    UFUNCTION() void OnRep_Consumed();
    void TryCampaignRespawn();
    FVector RecoveryLocation = FVector::ZeroVector;
    FRotator RecoveryRotation = FRotator::ZeroRotator;
    bool bRecoveryInitialized = false;
    bool HasCampaignSourceId() const;
    bool ShouldRecoverCampaignSource() const;
    void RecoverToSpawn(bool bResetRotation);
    void ApplyMassProperties();
    UFUNCTION() void OnRep_MassGrams();
    UFUNCTION() void OnScrapHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

protected:
    virtual void BeginPlay() override;
    virtual void FellOutOfWorld(const UDamageType& DamageType) override;
};
