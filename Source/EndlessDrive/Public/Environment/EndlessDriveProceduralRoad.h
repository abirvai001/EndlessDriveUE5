// Copyright 2024 Endless Drive Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SplineComponent.h"
#include "EndlessDriveProceduralRoad.generated.h"

class USplineMeshComponent;
class UStaticMesh;
class UMaterialInterface;
class UNiagaraComponent;

/**
 * Procedural road system - generates infinite coastal highway
 * Features: spline-based road, guardrails, traffic lanes, scenery
 */
UCLASS()
class ENDLESSDRIVE_API AEndlessDriveProceduralRoad : public AActor
{
    GENERATED_BODY()

public:
    AEndlessDriveProceduralRoad();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void OnConstruction(const FTransform& Transform) override;

    // Road Generation
    UFUNCTION(BlueprintCallable, Category = "Road|Generation")
    void GenerateRoad();

    UFUNCTION(BlueprintCallable, Category = "Road|Generation")
    void UpdateRoadSegments();

    UFUNCTION(BlueprintCallable, Category = "Road|Generation")
    void AddRoadSegment(const FVector& Start, const FVector& End, const FRotator& StartRot, const FRotator& EndRot);

    UFUNCTION(BlueprintCallable, Category = "Road|Generation")
    void RemoveOldSegments();

    // Scenery
    UFUNCTION(BlueprintCallable, Category = "Road|Scenery")
    void GenerateScenery();

    UFUNCTION(BlueprintCallable, Category = "Road|Scenery")
    void PlaceTrees();

    UFUNCTION(BlueprintCallable, Category = "Road|Scenery")
    void PlaceRocks();

    UFUNCTION(BlueprintCallable, Category = "Road|Scenery")
    void PlaceGuardrails();

    UFUNCTION(BlueprintCallable, Category = "Road|Scenery")
    void PlaceStreetlights();

    UFUNCTION(BlueprintCallable, Category = "Road|Scenery")
    void PlaceSignage();

    // Traffic
    UFUNCTION(BlueprintCallable, Category = "Road|Traffic")
    void SpawnTraffic();

    UFUNCTION(BlueprintCallable, Category = "Road|Traffic")
    void UpdateTraffic(float DeltaTime);

    // Queries
    UFUNCTION(BlueprintCallable, Category = "Road|Queries")
    FVector GetRoadLocationAtDistance(float Distance) const;

    UFUNCTION(BlueprintCallable, Category = "Road|Queries")
    FRotator GetRoadRotationAtDistance(float Distance) const;

    UFUNCTION(BlueprintCallable, Category = "Road|Queries")
    FVector GetClosestPointOnRoad(const FVector& WorldLocation) const;

    UFUNCTION(BlueprintCallable, Category = "Road|Queries")
    float GetDistanceAlongRoad(const FVector& WorldLocation) const;

    UFUNCTION(BlueprintCallable, Category = "Road|Queries")
    int32 GetLaneAtLocation(const FVector& WorldLocation) const;

    // Events
    UPROPERTY(BlueprintAssignable, Category = "Road|Events")
    FOnRoadSegmentGenerated OnRoadSegmentGenerated;

    UPROPERTY(BlueprintAssignable, Category = "Road|Events")
    FOnRoadUpdated OnRoadUpdated;

protected:
    // Spline for road path
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    USplineComponent* RoadSpline;

    // Road mesh components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<USplineMeshComponent*> RoadMeshes;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<USplineMeshComponent*> GuardrailMeshes;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<USplineMeshComponent*> ShoulderMeshes;

    // Scenery components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<UInstancedStaticMeshComponent*> TreeInstances;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<UInstancedStaticMeshComponent*> RockInstances;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<UInstancedStaticMeshComponent*> GrassInstances;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<UInstancedStaticMeshComponent*> FlowerInstances;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<UInstancedStaticMeshComponent*> StreetlightInstances;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<UInstancedStaticMeshComponent*> SignInstances;

    // Traffic
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road|Components", meta = (AllowPrivateAccess = "true"))
    TArray<class ATrafficVehicle*> TrafficVehicles;

    // Configuration
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    float RoadWidth = 12.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    float ShoulderWidth = 3.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    int32 NumLanes = 4;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    float LaneWidth = 3.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    float SegmentLength = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    int32 MaxSegmentsAhead = 50;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    int32 MaxSegmentsBehind = 5;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    float SceneryDistance = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    float TreeDensity = 0.02f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    float RockDensity = 0.005f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    float GrassDensity = 0.1f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Config")
    float FlowerDensity = 0.01f;

    // Meshes
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Meshes")
    TSoftObjectPtr<UStaticMesh> RoadMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Meshes")
    TSoftObjectPtr<UStaticMesh> GuardrailMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Meshes")
    TSoftObjectPtr<UStaticMesh> ShoulderMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Meshes")
    TArray<TSoftObjectPtr<UStaticMesh>> TreeMeshes;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Meshes")
    TArray<TSoftObjectPtr<UStaticMesh>> RockMeshes;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Meshes")
    TArray<TSoftObjectPtr<UStaticMesh>> GrassMeshes;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Meshes")
    TArray<TSoftObjectPtr<UStaticMesh>> FlowerMeshes;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Meshes")
    TSoftObjectPtr<UStaticMesh> StreetlightMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Meshes")
    TArray<TSoftObjectPtr<UStaticMesh>> SignMeshes;

    // Materials
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Materials")
    TSoftObjectPtr<UMaterialInterface> RoadMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Materials")
    TSoftObjectPtr<UMaterialInterface> GuardrailMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Materials")
    TSoftObjectPtr<UMaterialInterface> ShoulderMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Materials")
    TSoftObjectPtr<UMaterialInterface> StreetlightMaterial;

    // Traffic
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Traffic")
    TArray<TSoftClassPtr<ATrafficVehicle>> TrafficVehicleClasses;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Traffic")
    float TrafficDensity = 0.3f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Traffic")
    float TrafficSpawnDistance = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Traffic")
    float TrafficDespawnDistance = 1000.0f;

    // Ocean reference
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road|Environment")
    class AWaterBodyOcean* OceanBody;

    // Runtime state
    UPROPERTY()
    float GeneratedRoadLength = 0.0f;

    UPROPERTY()
    int32 NextSplinePointIndex = 0;

    // Delegates
    void OnSplineChanged();

private:
    // Generation helpers
    void CreateRoadSplinePoints();
    FVector CalculateRoadPoint(float Distance, float Offset) const;
    FRotator CalculateRoadRotation(float Distance) const;
    void SpawnSegmentMeshes(int32 SegmentIndex);
    void SpawnSceneryForSegment(int32 SegmentIndex);
    void SpawnTrafficForSegment(int32 SegmentIndex);
    void CleanupOldSegments();

    // Scenery placement
    void PlaceSceneryAlongSegment(int32 SegmentIndex, float StartDist, float EndDist);
    FVector GetRandomOffsetFromRoad(float Distance, float MinOffset, float MaxOffset) const;
    bool CanPlaceSceneryAt(const FVector& Location) const;
};

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRoadSegmentGenerated, int32, SegmentIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRoadUpdated);