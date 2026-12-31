#include "HRRaceEventManager.h"
#include "Engine/Engine.h"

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
            const FString Result = FString::Printf(
                TEXT("RACE COMPLETE  |  TIME: %.2f s"), FinishTime);
            GEngine->AddOnScreenDebugMessage(-1, 8.0f, FColor::Green, Result);
        }
        return;
    }

    if (GEngine)
    {
        const FString Progress = FString::Printf(
            TEXT("CHECKPOINT %d / %d"), NextCheckpointIndex, TotalCheckpoints);
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan, Progress);
    }
}