#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SJHUD.generated.h"

UCLASS()
class SPACEJANITORS_API ASJHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
