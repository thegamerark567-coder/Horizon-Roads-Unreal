#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HRGameHUD.generated.h"

UCLASS()
class HORIZONROADS_API AHRGameHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
