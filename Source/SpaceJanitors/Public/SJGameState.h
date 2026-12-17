#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "SJGameState.generated.h"

UCLASS()
class SPACEJANITORS_API ASJGameState : public AGameStateBase
{
    GENERATED_BODY()
public:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    UPROPERTY(Replicated, BlueprintReadOnly) int32 CrewCredits = 0;
    UPROPERTY(Replicated, BlueprintReadOnly) int32 VacuumTier = 1;
    bool Sell(int32 Value);
    bool Upgrade();
};
