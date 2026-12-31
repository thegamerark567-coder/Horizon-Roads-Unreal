#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HRRaceEventManager.generated.h"

UCLASS()
class HORIZONROADS_API AHRRaceEventManager : public AActor
{
    GENERATED_BODY()

public:
    AHRRaceEventManager();

    UFUNCTION(BlueprintCallable, Category = "Horizon Roads|Race")
    void StartRace();

    UFUNCTION(BlueprintCallable, Category = "Horizon Roads|Race")
    void ResetRace();

    void RegisterCheckpoint(int32 CheckpointIndex);

    UFUNCTION(BlueprintPure, Category = "Horizon Roads|Race")
    bool IsRaceActive() const { return bRaceActive; }

    UFUNCTION(BlueprintPure, Category = "Horizon Roads|Race")
    int32 GetNextCheckpointIndex() const { return NextCheckpointIndex; }

    UFUNCTION(BlueprintPure, Category = "Horizon Roads|Race")
    int32 GetTotalCheckpoints() const { return TotalCheckpoints; }

    UFUNCTION(BlueprintPure, Category = "Horizon Roads|Race")
    float GetRaceElapsedTime() const;

protected:
    UPROPERTY(EditInstanceOnly, Category = "Race Setup", meta = (ClampMin = "1"))
    int32 TotalCheckpoints = 5;

private:
    bool bRaceActive = false;
    int32 NextCheckpointIndex = 0;
    float RaceStartTime = 0.0f;
};
