#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HRSplineTrafficVehicle.generated.h"

class USplineComponent;
class UStaticMeshComponent;

UCLASS()
class HORIZONROADS_API AHRSplineTrafficVehicle : public AActor
{
    GENERATED_BODY()
public:
    AHRSplineTrafficVehicle();
    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category="Traffic")
    TObjectPtr<UStaticMeshComponent> VehicleMesh;

    UPROPERTY(EditInstanceOnly, Category="Traffic|Route")
    TObjectPtr<USplineComponent> Route;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="100.0"))
    float CruiseSpeedKmh = 65.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Route")
    float StartDistanceAlongRoute = 0.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Route")
    float LateralOffset = 0.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Route")
    bool bLoopRoute = true;

private:
    float DistanceAlongRoute = 0.0f;
};