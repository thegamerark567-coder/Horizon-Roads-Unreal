#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HRRaceCheckpoint.generated.h"

class UBoxComponent;
class AHRRaceEventManager;

UCLASS()
class HORIZONROADS_API AHRRaceCheckpoint : public AActor
{
    GENERATED_BODY()

public:
    AHRRaceCheckpoint();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
    TObjectPtr<UBoxComponent> Trigger;

    UPROPERTY(EditInstanceOnly, Category = "Checkpoint")
    TObjectPtr<AHRRaceEventManager> RaceManager;

    UPROPERTY(EditInstanceOnly, Category = "Checkpoint", meta = (ClampMin = "0"))
    int32 CheckpointIndex = 0;

    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor, UPrimitiveComponent* OtherComponent,
        int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};