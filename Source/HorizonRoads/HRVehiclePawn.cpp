#include "HRVehiclePawn.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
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
    Chassis->SetMassOverrideInKg(NAME_None, 1450.0f, true);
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
    FollowCamera->SetRelativeRotation(FRotator(-10, 0, 0));
    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void AHRVehiclePawn::BeginPlay() { Super::BeginPlay(); }

float AHRVehiclePawn::GetSpeedKmh() const
{
    return Chassis ? Chassis->GetPhysicsLinearVelocity().Size() * 0.036f : 0.0f;
}

void AHRVehiclePawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!Chassis || !Chassis->IsSimulatingPhysics()) return;
    const FVector Velocity = Chassis->GetPhysicsLinearVelocity();
    const float SpeedKmh = GetSpeedKmh();
    const float SpeedFactor = FMath::Clamp(1.0f - SpeedKmh / FMath::Max(MaxSpeedKmh, 1.0f), 0.12f, 1.0f);
    if (FMath::Abs(ThrottleInput) > KINDA_SMALL_NUMBER)
        Chassis->AddForce(Chassis->GetForwardVector() * ThrottleInput * EngineForce * SpeedFactor);
    const float SteeringAuthority = FMath::Clamp(Velocity.Size() / 900.0f, 0.18f, 1.0f);
    Chassis->AddTorqueInRadians(FVector(0, 0, SteeringInput * SteeringTorque * SteeringAuthority));
    Chassis->SetLinearDamping(bHandbrake ? BrakeDamping : 0.12f);
    Chassis->SetAngularDamping(bHandbrake ? 5.0f : 1.8f);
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