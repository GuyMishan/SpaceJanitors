#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "SJGameState.generated.h"

USTRUCT(BlueprintType)
struct FSJCrewSnapshot
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly) int32 Credits = 0;
    UPROPERTY(BlueprintReadOnly) int32 VacuumTier = 1;
    UPROPERTY(BlueprintReadOnly) int32 CargoCount = 0;
    UPROPERTY(BlueprintReadOnly) int32 CargoValue = 0;
    UPROPERTY(BlueprintReadOnly) int32 SoldCount = 0;
};

UCLASS()
class SPACEJANITORS_API ASJGameState : public AGameStateBase
{
    GENERATED_BODY()
public:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    UPROPERTY(Replicated, BlueprintReadOnly) FSJCrewSnapshot Crew;
    bool DepositScrap(int32 Value);
    bool SellCargo();
    bool Upgrade();
};
