#include "HRGameMode.h"
#include "HRVehiclePawn.h"

AHRGameMode::AHRGameMode()
{
    DefaultPawnClass = AHRVehiclePawn::StaticClass();
}
