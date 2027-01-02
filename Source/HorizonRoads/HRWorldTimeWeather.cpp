#include "HRWorldTimeWeather.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"

AHRWorldTimeWeather::AHRWorldTimeWeather()
{
    PrimaryActorTick.bCanEverTick = true;
    Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("DynamicSun"));
    SetRootComponent(Sun);
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetIntensity(8.0f);
    Sun->SetAtmosphereSunLight(true);
    Sky = CreateDefaultSubobject<USkyLightComponent>(TEXT("DynamicSkyLight"));
    Sky->SetupAttachment(Sun);
    Sky->SetMobility(EComponentMobility::Movable);
    Sky->SetIntensity(1.0f);
    Fog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("WorldFog"));
    Fog->SetupAttachment(Sun);
    Fog->SetFogDensity(FogDensity);
    Fog->SetVolumetricFog(true);
}

void AHRWorldTimeWeather::BeginPlay()
{
    Super::BeginPlay();
    ApplyTimeOfDay();
}

void AHRWorldTimeWeather::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bAdvanceTime && DayLengthMinutes > 0.0f)
    {
        TimeOfDayHours = FMath::Fmod(TimeOfDayHours + (24.0f / (DayLengthMinutes * 60.0f)) * DeltaSeconds, 24.0f);
        ApplyTimeOfDay();
    }
}

void AHRWorldTimeWeather::SetTimeOfDay(float Hours)
{
    TimeOfDayHours = FMath::Fmod(FMath::Max(0.0f, Hours), 24.0f);
    ApplyTimeOfDay();
}

void AHRWorldTimeWeather::ApplyTimeOfDay()
{
    if (!Sun) return;
    const float SunPitch = (TimeOfDayHours / 24.0f) * 360.0f - 90.0f;
    Sun->SetWorldRotation(FRotator(SunPitch, -35.0f, 0.0f));
    const float Daylight = FMath::Clamp(FMath::Sin((TimeOfDayHours - 6.0f) * PI / 12.0f), 0.0f, 1.0f);
    Sun->SetIntensity(FMath::Lerp(0.02f, 8.0f, FMath::Pow(Daylight, 0.65f)));
    Sun->SetLightColor(FLinearColor::LerpUsingHSV(FLinearColor(0.28f,0.38f,0.75f), FLinearColor(1.0f,0.82f,0.62f), Daylight));
    if (Sky) Sky->SetIntensity(FMath::Lerp(0.15f, 1.0f, Daylight));
    if (Fog) Fog->SetFogDensity(FogDensity);
}