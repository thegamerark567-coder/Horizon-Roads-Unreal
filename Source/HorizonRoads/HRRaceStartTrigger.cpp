#include "HRRaceStartTrigger.h"
#include "HRRaceEventManager.h"
#include "HRVehiclePawn.h"
#include "Components/BoxComponent.h"

AHRRaceStartTrigger::AHRRaceStartTrigger()
{
    PrimaryActorTick.bCanEverTick = false;
    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("RaceStartTrigger"));
    SetRootComponent(Trigger);
    Trigger->SetBoxExtent(FVector(450.0f, 300.0f, 180.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Trigger->SetGenerateOverlapEvents(true);
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &AHRRaceStartTrigger::OnTriggerBeginOverlap);
}

void AHRRaceStartTrigger::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (bHasStarted && bStartOnlyOnce) return;
    if (!Cast<AHRVehiclePawn>(OtherActor) || !RaceManager || RaceManager->IsRaceActive()) return;
    RaceManager->StartRace();
    bHasStarted = true;
}