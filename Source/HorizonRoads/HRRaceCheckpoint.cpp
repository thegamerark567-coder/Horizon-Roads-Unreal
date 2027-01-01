#include "HRRaceCheckpoint.h"
#include "HRRaceEventManager.h"
#include "HRVehiclePawn.h"
#include "Components/BoxComponent.h"

AHRRaceCheckpoint::AHRRaceCheckpoint()
{
    PrimaryActorTick.bCanEverTick = false;
    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("CheckpointTrigger"));
    SetRootComponent(Trigger);
    Trigger->SetBoxExtent(FVector(500.0f, 350.0f, 220.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Trigger->SetGenerateOverlapEvents(true);
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &AHRRaceCheckpoint::OnTriggerBeginOverlap);
}

void AHRRaceCheckpoint::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!Cast<AHRVehiclePawn>(OtherActor) || !RaceManager) return;
    RaceManager->RegisterCheckpoint(CheckpointIndex);
}