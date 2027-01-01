#include "HRProgressionSubsystem.h"
#include "HRPlayerSaveGame.h"
#include "Kismet/GameplayStatics.h"

void UHRProgressionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    LoadProgress();
}

bool UHRProgressionSubsystem::LoadProgress()
{
    if (UGameplayStatics::DoesSaveGameExist(SaveSlot, UserIndex))
        SaveData = Cast<UHRPlayerSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlot, UserIndex));
    if (!SaveData) SaveData = Cast<UHRPlayerSaveGame>(UGameplayStatics::CreateSaveGameObject(UHRPlayerSaveGame::StaticClass()));
    return SaveData != nullptr;
}

bool UHRProgressionSubsystem::SaveProgress()
{
    return SaveData && UGameplayStatics::SaveGameToSlot(SaveData, SaveSlot, UserIndex);
}

void UHRProgressionSubsystem::AwardCredits(int32 Amount)
{
    if (!SaveData || Amount <= 0) return;
    SaveData->Credits = FMath::Clamp(SaveData->Credits + Amount, 0, MAX_int32);
    SaveProgress();
}

void UHRProgressionSubsystem::AwardExperience(int32 Amount)
{
    if (!SaveData || Amount <= 0) return;
    SaveData->Experience += Amount;
    while (SaveData->Experience >= SaveData->PlayerLevel * 1000)
    {
        SaveData->Experience -= SaveData->PlayerLevel * 1000;
        ++SaveData->PlayerLevel;
    }
    SaveProgress();
}

bool UHRProgressionSubsystem::UnlockCar(const FString& CarId, int32 Cost)
{
    if (!SaveData || CarId.IsEmpty() || Cost < 0 || SaveData->Credits < Cost) return false;
    if (SaveData->UnlockedCarIds.Contains(CarId)) return true;
    SaveData->Credits -= Cost;
    SaveData->UnlockedCarIds.Add(CarId);
    SaveData->SelectedCarId = CarId;
    return SaveProgress();
}

bool UHRProgressionSubsystem::CompleteEvent(const FString& EventId, int32 CreditReward, int32 ExperienceReward)
{
    if (!SaveData || EventId.IsEmpty() || SaveData->CompletedEventIds.Contains(EventId)) return false;
    SaveData->CompletedEventIds.Add(EventId);
    AwardCredits(FMath::Max(0, CreditReward));
    AwardExperience(FMath::Max(0, ExperienceReward));
    return SaveProgress();
}

int32 UHRProgressionSubsystem::GetCredits() const { return SaveData ? SaveData->Credits : 0; }
int32 UHRProgressionSubsystem::GetPlayerLevel() const { return SaveData ? SaveData->PlayerLevel : 1; }
bool UHRProgressionSubsystem::IsCarUnlocked(const FString& CarId) const
{
    return SaveData && SaveData->UnlockedCarIds.Contains(CarId);
}