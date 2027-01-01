#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "HRVehiclePawn.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;

UCLASS()
class HORIZONROADS_API AHRVehiclePawn : public APawn
{
    GENERATED_BODY()

public:
    AHRVehiclePawn();

    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    UFUNCTION(BlueprintPure, Category="Vehicle|Telemetry")
    float GetSpeedKmh() const;

protected:
    virtual void BeginPlay() override;
    void SetThrottle(float Value);
    void SetSteering(float Value);
    void SetHandbrake();
    void ReleaseHandbrake();

    UPROPERTY(VisibleAnywhere, Category="Vehicle")
    TObjectPtr<UStaticMeshComponent> Chassis;
    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;
    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float EngineForce = 1450000.0f;
    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float SteeringTorque = 8500000.0f;
    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float BrakeDamping = 2.8f;
    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float MaxSpeedKmh = 260.0f;

private:
    float ThrottleInput = 0.0f;
    float SteeringInput = 0.0f;
    bool bHandbrake = false;
};