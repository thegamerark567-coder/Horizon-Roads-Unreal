#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "HRPlayerSaveGame.generated.h"

UCLASS()
class HORIZONROADS_API UHRPlayerSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(VisibleAnywhere, Category="Progression")
    int32 Credits = 25000;
    UPROPERTY(VisibleAnywhere, Category="Progression")
    int32 PlayerLevel = 1;
    UPROPERTY(VisibleAnywhere, Category="Progression")
    int32 Experience = 0;
    UPROPERTY(VisibleAnywhere, Category="Garage")
    FString SelectedCarId = TEXT("starter_sport");
    UPROPERTY(VisibleAnywhere, Category="Garage")
    TArray<FString> UnlockedCarIds = { TEXT("starter_sport") };
    UPROPERTY(VisibleAnywhere, Category="Events")
    TArray<FString> CompletedEventIds;
};