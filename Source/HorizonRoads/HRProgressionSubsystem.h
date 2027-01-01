#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "HRProgressionSubsystem.generated.h"

class UHRPlayerSaveGame;

UCLASS()
class HORIZONROADS_API UHRProgressionSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="Horizon Roads|Progression")
    bool LoadProgress();
    UFUNCTION(BlueprintCallable, Category="Horizon Roads|Progression")
    bool SaveProgress();
    UFUNCTION(BlueprintCallable, Category="Horizon Roads|Progression")
    void AwardCredits(int32 Amount);
    UFUNCTION(BlueprintCallable, Category="Horizon Roads|Progression")
    void AwardExperience(int32 Amount);
    UFUNCTION(BlueprintCallable, Category="Horizon Roads|Garage")
    bool UnlockCar(const FString& CarId, int32 Cost);
    UFUNCTION(BlueprintCallable, Category="Horizon Roads|Events")
    bool CompleteEvent(const FString& EventId, int32 CreditReward, int32 ExperienceReward);
    UFUNCTION(BlueprintPure, Category="Horizon Roads|Progression")
    int32 GetCredits() const;
    UFUNCTION(BlueprintPure, Category="Horizon Roads|Progression")
    int32 GetPlayerLevel() const;
    UFUNCTION(BlueprintPure, Category="Horizon Roads|Garage")
    bool IsCarUnlocked(const FString& CarId) const;

protected:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

private:
    UPROPERTY()
    TObjectPtr<UHRPlayerSaveGame> SaveData;
    FString SaveSlot = TEXT("HorizonRoads_Profile");
    int32 UserIndex = 0;
};