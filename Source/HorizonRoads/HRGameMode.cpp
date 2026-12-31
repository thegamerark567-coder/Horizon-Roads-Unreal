#include "HRGameMode.h"
#include "HRVehiclePawn.h"
#include "HRGameHUD.h"

AHRGameMode::AHRGameMode()
{
    DefaultPawnClass = AHRVehiclePawn::StaticClass();
    HUDClass = AHRGameHUD::StaticClass();
}
