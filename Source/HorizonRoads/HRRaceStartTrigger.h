#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HRRaceStartTrigger.generated.h"

class UBoxComponent;
class UBillboardComponent;
class AHRRaceEventManager;

UCLASS()
class HORIZONROADS_API AHRRaceStartTrigger : public AActor
{
    GENERATED_BODY()
public:
    AHRRaceStartTrigger();
protected:
    UPROPERTY(VisibleAnywhere, Category="Race")
    TObjectPtr<UBoxComponent> Trigger;
    UPROPERTY(EditInstanceOnly, Category="Race")
    TObjectPtr<AHRRaceEventManager> RaceManager;
    UPROPERTY(EditAnywhere, Category="Race")
    bool bStartOnlyOnce = true;
    bool bHasStarted = false;
    UFUNCTION()
    void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};