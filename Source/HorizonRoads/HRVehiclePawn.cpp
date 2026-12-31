#include "HRVehiclePawn.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"

AHRVehiclePawn::AHRVehiclePawn()
{
    PrimaryActorTick.bCanEverTick = true;
    Chassis = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Chassis"));
    SetRootComponent(Chassis);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> BodyMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (BodyMesh.Succeeded()) Chassis->SetStaticMesh(BodyMesh.Object);
    Chassis->SetRelativeScale3D(FVector(2.15f, 0.95f, 0.42f));
    Chassis->SetRelativeLocation(FVector(0, 0, 72));
    Chassis->SetSimulatePhysics(true);
    Chassis->SetMassOverrideIn kg(NAME_None, 1450.0f, true);
    Chassis->SetLinearDamping(0.12f);
    Chassis->SetAngularDamping(1.8f);
    Chassis->SetCollisionProfileName(TEXT("PhysicsActor"));
    Chassis->SetCenterOfMass(FVector(0, 0, -28));

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(Chassis);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SocketOffset = FVector(0, 0, 190);
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 5.5f;
    CameraBoom->bUsePawnControlRotation = false;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->SetRelativeRotation(FRotator(-10.0f, 0.0f, 0.0f));
    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void AHRVehiclePawn::BeginPlay()
{
    Super::BeginPlay();
}

void AHRVehiclePawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!Chassis || !Chassis->IsSimulatingPhysics()) return;

    const FVector Forward = Chassis->GetForwardVector();
    const FVector Velocity = Chassis->GetPhysicsLinearVelocity();
    const float SpeedKmh = Velocity.Size() * 0.036f;
    const float SpeedFactor = FMath::Clamp(1.0f - SpeedKmh / MaxSpeedKmh, 0.12f, 1.0f);

    if (FMath::Abs(ThrottleInput) > KINDA_SMALL_NUMBER)
        Chassis->AddForce(Forward * ThrottleInput * EngineForce * SpeedFactor);

    const float SteeringAuthority = FMath::Clamp(Velocity.Size() / 900.0f, 0.18f, 1.0f);
    Chassis->AddTorqueInRadians(FVector(0, 0, SteeringInput * SteeringTorque * SteeringAuthority));

    if (bHandbrake)
    {
        Chassis->SetLinearDamping(BrakeDamping);
        Chassis->SetAngularDamping(5.0f);
    }
    else
    {
        Chassis->SetLinearDamping(0.12f);
        Chassis->SetAngularDamping(1.8f);
    }
}

void AHRVehiclePawn::SetThrottle(float Value) { ThrottleInput = FMath::Clamp(Value, -1.0f, 1.0f); }
void AHRVehiclePawn::SetSteering(float Value) { SteeringInput = FMath::Clamp(Value, -1.0f, 1.0f); }
void AHRVehiclePawn::SetHandbrake() { bHandbrake = true; }
void AHRVehiclePawn::ReleaseHandbrake() { bHandbrake = false; }

void AHRVehiclePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("Throttle"), this, &AHRVehiclePawn::SetThrottle);
    PlayerInputComponent->BindAxis(TEXT("Steering"), this, &AHRVehiclePawn::SetSteering);
    PlayerInputComponent->BindAction(TEXT("Handbrake"), IE_Pressed, this, &AHRVehiclePawn::SetHandbrake);
    PlayerInputComponent->BindAction(TEXT("Handbrake"), IE_Released, this, &AHRVehiclePawn::ReleaseHandbrake);
}
