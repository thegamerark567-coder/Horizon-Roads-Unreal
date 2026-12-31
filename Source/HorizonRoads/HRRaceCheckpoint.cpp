#include "HRRaceCheckpoint.h"
#include "HRRaceEventManager.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"

AHRRaceCheckpoint::AHRRaceCheckpoint()
{
    PrimaryActorTick.bCanEverTick = false;

    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("CheckpointTrigger"));
    SetRootComponent(Trigger);
    Trigger->SetBoxExtent(FVector(500.0f, 700.0f, 250.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionObjectType(ECC_WorldDynamic);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Trigger->SetGenerateOverlapEvents(true);
}

void AHRRaceCheckpoint::BeginPlay()
{
    Super::BeginPlay();
    Trigger->OnComponentBeginOverlap.AddDynamic(
        this, &AHRRaceCheckpoint::HandleBeginOverlap);
}

void AHRRaceCheckpoint::HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComponent,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor->IsA<APawn>() && RaceManager)
    {
        RaceManager->RegisterCheckpoint(CheckpointIndex);
    }
}