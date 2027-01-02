#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HRWorldTimeWeather.generated.h"

class ADirectionalLight;
class ASkyLight;
class AExponentialHeightFog;
class UDirectionalLightComponent;
class USkyLightComponent;
class UExponentialHeightFogComponent;

UCLASS()
class HORIZONROADS_API AHRWorldTimeWeather : public AActor
{
    GENERATED_BODY()
public:
    AHRWorldTimeWeather();
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category="World|Time")
    void SetTimeOfDay(float Hours);

    UFUNCTION(BlueprintPure, Category="World|Time")
    float GetTimeOfDay() const { return TimeOfDayHours; }

protected:
    UPROPERTY(EditAnywhere, Category="World|Time", meta=(ClampMin="0.0", ClampMax="24.0"))
    float TimeOfDayHours = 16.5f;
    UPROPERTY(EditAnywhere, Category="World|Time")
    float DayLengthMinutes = 45.0f;
    UPROPERTY(EditAnywhere, Category="World|Time")
    bool bAdvanceTime = true;
    UPROPERTY(EditAnywhere, Category="World|Weather")
    float FogDensity = 0.018f;

private:
    UPROPERTY()
    TObjectPtr<UDirectionalLightComponent> Sun;
    UPROPERTY()
    TObjectPtr<USkyLightComponent> Sky;
    UPROPERTY()
    TObjectPtr<UExponentialHeightFogComponent> Fog;
    void ApplyTimeOfDay();
};