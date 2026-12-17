#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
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
    bool bRecoverOutsidePrototypeYard = false;
    bool TryDepositTo(ASJGameState& State, ASJCharacter* Character);
    bool TryClaim(ASJCharacter* Character);
    void ReleaseClaim(ASJCharacter* Character);
    void ArmLaunch(ASJCharacter* Character);
    bool SetMassGramsOnAuthority(int32 NewMassGrams);
private:
    double ArmedUntil = -1.0;
    bool bConsumed = false;
    FVector RecoveryLocation = FVector::ZeroVector;
    void ApplyMassProperties();
    UFUNCTION() void OnRep_MassGrams();
    UFUNCTION() void OnScrapHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

protected:
    virtual void BeginPlay() override;
};
