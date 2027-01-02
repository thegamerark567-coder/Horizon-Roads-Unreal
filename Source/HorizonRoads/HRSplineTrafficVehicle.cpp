#include "HRSplineTrafficVehicle.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AHRSplineTrafficVehicle::AHRSplineTrafficVehicle()
{
    PrimaryActorTick.bCanEverTick = true;
    VehicleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrafficVehicleMesh"));
    SetRootComponent(VehicleMesh);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> BodyMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (BodyMesh.Succeeded()) VehicleMesh->SetStaticMesh(BodyMesh.Object);
    VehicleMesh->SetRelativeScale3D(FVector(2.0f, 0.9f, 0.45f));
    VehicleMesh->SetCollisionProfileName(TEXT("BlockAll"));
    VehicleMesh->SetSimulatePhysics(false);
}

void AHRSplineTrafficVehicle::BeginPlay()
{
    Super::BeginPlay();
    DistanceAlongRoute = FMath::Max(0.0f, StartDistanceAlongRoute);
}

void AHRSplineTrafficVehicle::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!Route || DeltaSeconds <= 0.0f) return;

    const float RouteLength = Route->GetSplineLength();
    if (RouteLength <= KINDA_SMALL_NUMBER) return;

    DistanceAlongRoute += (CruiseSpeedKmh / 3.6f) * DeltaSeconds;
    if (bLoopRoute) DistanceAlongRoute = FMath::Fmod(DistanceAlongRoute, RouteLength);
    else if (DistanceAlongRoute >= RouteLength)
    {
        SetActorTickEnabled(false);
        return;
    }

    const float SampleDistance = FMath::Clamp(DistanceAlongRoute, 0.0f, RouteLength);
    const FVector RouteLocation = Route->GetLocationAtDistanceAlongSpline(SampleDistance, ESplineCoordinateSpace::World);
    const FVector RouteRight = Route->GetRightVectorAtDistanceAlongSpline(SampleDistance, ESplineCoordinateSpace::World);
    const FRotator RouteRotation = Route->GetRotationAtDistanceAlongSpline(SampleDistance, ESplineCoordinateSpace::World);
    SetActorLocationAndRotation(RouteLocation + RouteRight * LateralOffset, RouteRotation, false, nullptr, ETeleportType::None);
}