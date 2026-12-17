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
    virtual APlayerController* Login(UPlayer* NewPlayer, ENetRole InRemoteRole,
        const FString& Portal, const FString& Options, const FUniqueNetIdRepl& UniqueId,
        FString& ErrorMessage) override;
    // Can disable the fixture on the prototype yard; cannot enable it on other maps.
    UPROPERTY(EditDefaultsOnly, Category="Prototype") bool bSpawnPrototypeArena = true;
protected:
    virtual void BeginPlay() override;
};
