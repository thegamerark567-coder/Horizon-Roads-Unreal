#include "HRWorldBlockout.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AHRWorldBlockout::AHRWorldBlockout()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(
        TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(
        TEXT("/Engine/BasicShapes/Cone.Cone"));

    if (Cube.Succeeded()) CubeMesh = Cube.Object;
    if (Cylinder.Succeeded()) CylinderMesh = Cylinder.Object;
    if (Cone.Succeeded()) ConeMesh = Cone.Object;
}

void AHRWorldBlockout::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    BuildWorld();
}

void AHRWorldBlockout::ClearGeneratedComponents()
{
    TArray<UActorComponent*> Components;
    GetComponents(UStaticMeshComponent::StaticClass(), Components);

    for (UActorComponent* Component : Components)
    {
        if (Component && Component->GetFName() != TEXT("DefaultSceneRoot"))
        {
            Component->DestroyComponent();
        }
    }
}

UStaticMeshComponent* AHRWorldBlockout::AddMesh(
    const TCHAR* Name, UStaticMesh* Mesh, const FVector& Location,
    const FRotator& Rotation, const FVector& Scale)
{
    if (!Mesh) return nullptr;

    UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this, NAME_None);
    if (!Component) return nullptr;

    Component->SetStaticMesh(Mesh);
    Component->SetupAttachment(SceneRoot);
    Component->SetRelativeLocation(Location);
    Component->SetRelativeRotation(Rotation);
    Component->SetRelativeScale3D(Scale);
    Component->SetMobility(EComponentMobility::Static);
    Component->SetCollisionProfileName(TEXT("BlockAll"));
    Component->RegisterComponent();
    Component->Rename(Name);
    return Component;
}

void AHRWorldBlockout::BuildWorld()
{
    ClearGeneratedComponents();
    if (!CubeMesh) return;

    // One kilometre square starter terrain slab.
    AddMesh(TEXT("HR_Ground"), CubeMesh, FVector(0, 0, -180),
        FRotator::ZeroRotator, FVector(500.0f, 500.0f, 1.5f));

    // Closed scenic road loop. Each segment is a broad, raised asphalt blockout.
    const TArray<FVector> Route = {
        FVector(-36000, -18000, 0), FVector(-18000, -30000, 0),
        FVector(12000, -30000, 0), FVector(34000, -15000, 0),
        FVector(36000, 12000, 0), FVector(15000, 30000, 0),
        FVector(-16000, 30000, 0), FVector(-36000, 12000, 0)
    };

    for (int32 Index = 0; Index < Route.Num(); ++Index)
    {
        const FVector Start = Route[Index];
        const FVector End = Route[(Index + 1) % Route.Num()];
        const FVector Delta = End - Start;
        const float Length = Delta.Size();
        const FVector Midpoint = (Start + End) * 0.5f;
        const float Yaw = FMath::RadiansToDegrees(FMath::Atan2(Delta.Y, Delta.X));

        AddMesh(*FString::Printf(TEXT("HR_Road_%02d"), Index), CubeMesh,
            Midpoint + FVector(0, 0, -65), FRotator(0, Yaw, 0),
            FVector(Length / 100.0f, 14.0f, 0.35f));

        // Subtle centre-line markers, broken into short dashes.
        const int32 DashCount = FMath::Max(1, FMath::FloorToInt(Length / 1800.0f));
        for (int32 Dash = 0; Dash < DashCount; ++Dash)
        {
            const float Alpha = (Dash + 0.5f) / DashCount;
            const FVector Mark = FMath::Lerp(Start, End, Alpha) + FVector(0, 0, -42);
            AddMesh(*FString::Printf(TEXT("HR_Line_%02d_%03d"), Index, Dash),
                CubeMesh, Mark, FRotator(0, Yaw, 0), FVector(7.0f, 0.10f, 0.035f));
        }
    }

    FRandomStream Random(RandomSeed);

    // A compact skyline cluster placed inside the loop.
    for (int32 Index = 0; Index < BuildingCount; ++Index)
    {
        const float Angle = Random.FRandRange(0.0f, 2.0f * PI);
        const float Radius = Random.FRandRange(3500.0f, 19000.0f);
        const FVector Location(FMath::Cos(Angle) * Radius,
            FMath::Sin(Angle) * Radius, 0.0f);
        const float Width = Random.FRandRange(7.0f, 15.0f);
        const float Depth = Random.FRandRange(7.0f, 15.0f);
        const float Height = Random.FRandRange(12.0f, 55.0f);

        AddMesh(*FString::Printf(TEXT("HR_Building_%03d"), Index), CubeMesh,
            Location + FVector(0, 0, Height * 50.0f),
            FRotator(0, Random.FRandRange(-8.0f, 8.0f), 0),
            FVector(Width, Depth, Height));
    }

    // Roadside trees: tapered trunks with simple canopy proxies.
    for (int32 Index = 0; Index < TreeCount; ++Index)
    {
        const float Angle = Random.FRandRange(0.0f, 2.0f * PI);
        const float Radius = Random.FRandRange(39000.0f, 47000.0f);
        const FVector Location(FMath::Cos(Angle) * Radius,
            FMath::Sin(Angle) * Radius, 0.0f);
        const float Height = Random.FRandRange(5.0f, 9.0f);

        AddMesh(*FString::Printf(TEXT("HR_TreeTrunk_%03d"), Index), CylinderMesh,
            Location + FVector(0, 0, Height * 35.0f),
            FRotator::ZeroRotator, FVector(0.55f, 0.55f, Height * 0.7f));

        AddMesh(*FString::Printf(TEXT("HR_TreeCanopy_%03d"), Index), ConeMesh,
            Location + FVector(0, 0, Height * 100.0f),
            FRotator::ZeroRotator, FVector(3.2f, 3.2f, 4.5f));
    }
}