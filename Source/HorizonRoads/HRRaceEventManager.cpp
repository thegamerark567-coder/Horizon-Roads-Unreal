#include "HRRaceEventManager.h"
#include "Engine/Engine.h"
#include "Engine/World.h"

AHRRaceEventManager::AHRRaceEventManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AHRRaceEventManager::StartRace()
{
    ResetRace();
    if (!GetWorld()) return;

    RaceStartTime = GetWorld()->GetTimeSeconds();
    bRaceActive = true;
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green,
            TEXT("HORIZON ROADS  |  RACE START"));
    }
}

void AHRRaceEventManager::ResetRace()
{
    bRaceActive = false;
    NextCheckpointIndex = 0;
    RaceStartTime = 0.0f;
}

float AHRRaceEventManager::GetRaceElapsedTime() const
{
    return bRaceActive && GetWorld()
        ? FMath::Max(0.0f, GetWorld()->GetTimeSeconds() - RaceStartTime) : 0.0f;
}

void AHRRaceEventManager::RegisterCheckpoint(const int32 CheckpointIndex)
{
    if (!bRaceActive || !GetWorld()) return;

    if (CheckpointIndex != NextCheckpointIndex)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Yellow,
                TEXT("Wrong checkpoint - follow the route"));
        }
        return;
    }

    ++NextCheckpointIndex;
    if (NextCheckpointIndex >= TotalCheckpoints)
    {
        bRaceActive = false;
        const float FinishTime = GetWorld()->GetTimeSeconds() - RaceStartTime;
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 8.0f, FColor::Green,
                FString::Printf(TEXT("RACE COMPLETE  |  TIME: %.2f s"), FinishTime));
        }
        return;
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan,
            FString::Printf(TEXT("CHECKPOINT %d / %d"), NextCheckpointIndex, TotalCheckpoints));
    }
}
