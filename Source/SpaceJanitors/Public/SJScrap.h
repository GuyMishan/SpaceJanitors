#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SJScrap.generated.h"

class UStaticMeshComponent;
class ASJCharacter;

UCLASS()
class SPACEJANITORS_API ASJScrap : public AActor
{
    GENERATED_BODY()
public:
    ASJScrap();
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UStaticMeshComponent> Mesh;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated) int32 MassGrams = 2000;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated) int32 CreditValue = 15;
    UPROPERTY(Replicated, BlueprintReadOnly) TObjectPtr<ASJCharacter> ClaimedBy;
    bool TryClaim(ASJCharacter* Character);
    void ReleaseClaim(ASJCharacter* Character);
protected:
    virtual void BeginPlay() override;
};
