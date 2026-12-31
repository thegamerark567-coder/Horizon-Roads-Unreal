#include "HRGameHUD.h"
#include "HRRaceEventManager.h"
#include "HRVehiclePawn.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"

void AHRGameHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas) return;

    const float W = Canvas->SizeX;
    const float H = Canvas->SizeY;
    const AHRVehiclePawn* Vehicle = Cast<AHRVehiclePawn>(GetOwningPawn());
    const float SpeedKmh = Vehicle && Vehicle->Chassis
        ? Vehicle->Chassis->GetPhysicsLinearVelocity().Size() * 0.036f : 0.0f;

    UFont* Font = GEngine ? GEngine->GetMediumFont() : nullptr;
    if (!Font) return;

    // Minimal motorsport HUD: speed panel and race status.
    DrawRect(FLinearColor(0.015f, 0.025f, 0.04f, 0.78f), 28.0f, H - 132.0f, 250.0f, 104.0f);
    DrawText(FString::Printf(TEXT("%.0f"), SpeedKmh), FLinearColor::White, 48.0f, H - 122.0f, Font, 2.0f);
    DrawText(TEXT("KM/H"), FLinearColor(0.35f, 0.85f, 1.0f), 52.0f, H - 54.0f, Font, 0.85f);

    const AHRRaceEventManager* Race = nullptr;
    for (TActorIterator<AHRRaceEventManager> It(GetWorld()); It; ++It)
    {
        Race = *It;
        break;
    }

    const float PanelX = W - 330.0f;
    DrawRect(FLinearColor(0.015f, 0.025f, 0.04f, 0.78f), PanelX, 28.0f, 300.0f, 112.0f);
    if (Race && Race->IsRaceActive())
    {
        DrawText(TEXT("RACE IN PROGRESS"), FLinearColor(0.2f, 0.9f, 1.0f), PanelX + 18.0f, 42.0f, Font, 0.9f);
        DrawText(FString::Printf(TEXT("CHECKPOINT  %d / %d"),
            Race->GetNextCheckpointIndex(), Race->GetTotalCheckpoints()),
            FLinearColor::White, PanelX + 18.0f, 72.0f, Font, 0.85f);
        DrawText(FString::Printf(TEXT("TIME  %06.2f"), Race->GetRaceElapsedTime()),
            FLinearColor(1.0f, 0.85f, 0.25f), PanelX + 18.0f, 102.0f, Font, 0.85f);
    }
    else
    {
        DrawText(TEXT("HORIZON ROADS"), FLinearColor(0.2f, 0.9f, 1.0f), PanelX + 18.0f, 42.0f, Font, 0.95f);
        DrawText(TEXT("FREE ROAM  |  EXPLORE"), FLinearColor::White, PanelX + 18.0f, 78.0f, Font, 0.8f);
    }
}
