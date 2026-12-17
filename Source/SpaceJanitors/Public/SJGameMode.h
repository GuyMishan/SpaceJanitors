#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SJGameMode.generated.h"

UCLASS()
class SPACEJANITORS_API ASJGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASJGameMode();
    UPROPERTY(EditDefaultsOnly, Category="Prototype") bool bSpawnPrototypeArena = true;
protected:
    virtual void BeginPlay() override;
};
