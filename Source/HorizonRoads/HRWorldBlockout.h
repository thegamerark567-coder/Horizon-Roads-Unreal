#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HRWorldBlockout.generated.h"

class UStaticMesh;
class UStaticMeshComponent;
class USceneComponent;

UCLASS()
class HORIZONROADS_API AHRWorldBlockout : public AActor
{
    GENERATED_BODY()

public:
    AHRWorldBlockout();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

    UPROPERTY(VisibleAnywhere, Category = "World")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(EditAnywhere, Category = "World|Generation", meta = (ClampMin = "1", ClampMax = "120"))
    int32 BuildingCount = 48;

    UPROPERTY(EditAnywhere, Category = "World|Generation", meta = (ClampMin = "1", ClampMax = "200"))
    int32 TreeCount = 80;

    UPROPERTY(EditAnywhere, Category = "World|Generation")
    int32 RandomSeed = 2406;

private:
    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CylinderMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> ConeMesh;

    void ClearGeneratedComponents();
    UStaticMeshComponent* AddMesh(const TCHAR* Name, UStaticMesh* Mesh,
        const FVector& Location, const FRotator& Rotation, const FVector& Scale);
    void BuildWorld();
};
