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
private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void BeginVacuum();
    void EndVacuum();
    void Launch();
    void Recycle();
    void Upgrade();
    UFUNCTION(Server, Reliable) void ServerSetVacuum(bool bActive);
    UFUNCTION(Server, Reliable) void ServerLaunch();
    UFUNCTION(Server, Reliable) void ServerRecycle();
    UFUNCTION(Server, Reliable) void ServerUpgrade();
    bool bVacuumActive = false;
    float NextAcquireTime = 0.f;
    float NextActionTime = 0.f;
    void ReleaseScrap();
    void TryAcquire();
    bool IsNearRecycler() const;
    bool TryAction();
    ASJGameState* CrewState() const;
};
