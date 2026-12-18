#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "SJTarget.generated.h"

class UStaticMeshComponent;

// A stationary combat experiment. Not an AI enemy or campaign boss.
UCLASS()
class SPACEJANITORS_API ASJTarget : public AActor
{
    GENERATED_BODY()
public:
    ASJTarget();
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
    UPROPERTY(Replicated, BlueprintReadOnly) int32 Health = 100;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Campaign") int32 CampaignWorldIndex = -1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Campaign") int32 CampaignMobId = -1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Campaign") bool bCampaignBoss = false;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Campaign") int64 CampaignGeneration = 0;
    void ApplyScrapDamage(int32 Damage);
protected:
    virtual void BeginPlay() override;
    virtual void OnCampaignDepleted() {}
private:
    UPROPERTY(ReplicatedUsing=OnRep_Depleted) bool bCampaignDepleted = false;
    FTimerHandle CampaignRespawnTimer;
    FTransform CampaignSpawn;
    int32 CampaignInitialHealth = 100;
    UFUNCTION() void OnRep_Depleted();
    void TryCampaignRespawn();
};
