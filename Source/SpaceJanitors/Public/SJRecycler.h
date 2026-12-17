#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SJRecycler.generated.h"

class UStaticMeshComponent;
UCLASS()
class SPACEJANITORS_API ASJRecycler : public AActor
{
    GENERATED_BODY()
public:
    ASJRecycler();
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
};
