#pragma once
#include "CoreMinimal.h"
#include "SJTarget.h"
#include "SJDrone.generated.h"

class ASJCharacter;
class UStaticMeshComponent;

// Minimal hostile janitorial drone. Server-only chase and telegraphed contact attack.
UCLASS()
class SPACEJANITORS_API ASJDrone : public ASJTarget
{
    GENERATED_BODY()
public:
    ASJDrone();
    virtual void Tick(float DeltaSeconds) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    UPROPERTY(ReplicatedUsing=OnRep_Windup, BlueprintReadOnly) bool bWindingUp = false;
protected:
    virtual void OnCampaignDepleted() override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> WarningMesh;
    TWeakObjectPtr<ASJCharacter> AttackTarget;
    double StrikeAt = 0.0;
    double NextAttackAt = 0.0;
    TWeakObjectPtr<ASJCharacter> BlockedPursuitTarget;
    double RetryPursuitAt = 0.0;
    bool HasClearPathTo(const ASJCharacter* Target) const;
    bool TryPursue(const ASJCharacter& Target, float DeltaSeconds);
    bool CanStrikeTarget(const ASJCharacter* Target) const;
    UFUNCTION() void OnRep_Windup();
    void SetWindup(bool bActive);
};
