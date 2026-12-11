// Copyright 2024 Endless Drive Team. All Rights Reserved.

#include "Environment/EndlessDriveProceduralRoad.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "TrafficVehicle.h"

AEndlessDriveProceduralRoad::AEndlessDriveProceduralRoad()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.1f;

    // Create spline component
    RoadSpline = CreateDefaultSubobject<USplineComponent>(TEXT("RoadSpline"));
    SetRootComponent(RoadSpline);
    RoadSpline->SetClosedLoop(false);

    // Default configuration
    RoadWidth = 12.0f;
    ShoulderWidth = 3.0f;
    NumLanes = 4;
    LaneWidth = 3.5f;
    SegmentLength = 100.0f;
    MaxSegmentsAhead = 50;
    MaxSegmentsBehind = 5;
    SceneryDistance = 100.0f;
    TreeDensity = 0.02f;
    RockDensity = 0.005f;
    GrassDensity = 0.1f;
    FlowerDensity = 0.01f;
    TrafficDensity = 0.3f;
    TrafficSpawnDistance = 500.0f;
    TrafficDespawnDistance = 1000.0f;
}

void AEndlessDriveProceduralRoad::BeginPlay()
{
    Super::BeginPlay();

    // Generate initial road
    CreateRoadSplinePoints();
    GenerateRoad();
    GenerateScenery();

    if (HasAuthority())
    {
        SpawnTraffic();
    }
}

void AEndlessDriveProceduralRoad::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (HasAuthority())
    {
        UpdateTraffic(DeltaTime);
    }
}

void AEndlessDriveProceduralRoad::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    
    // Update spline points in editor
    CreateRoadSplinePoints();
}

void AEndlessDriveProceduralRoad::CreateRoadSplinePoints()
{
    if (!RoadSpline) return;

    // Clear existing points
    RoadSpline->ClearSplinePoints();

    // Create a coastal highway spline
    // This creates a winding coastal road with hills and curves
    TArray<FVector> SplinePoints;
    TArray<FRotator> SplineRotations;

    // Starting point
    SplinePoints.Add(FVector(0.0f, 0.0f, 50.0f));
    SplineRotations.Add(FRotator(0.0f, 0.0f, 0.0f));

    // Generate a long winding coastal road
    float CurrentX = 0.0f;
    float CurrentY = 0.0f;
    float CurrentZ = 50.0f;
    float CurrentYaw = 0.0f;

    for (int32 i = 1; i < 200; i++)
    {
        float SegmentLen = SegmentLength + FMath::RandRange(-20.0f, 20.0f);
        
        // Add coastal curves
        float CurveAmount = FMath::Sin(i * 0.05f) * 0.3f + FMath::Sin(i * 0.02f) * 0.5f;
        CurrentYaw += CurveAmount * 15.0f;

        // Add elevation changes
        float ElevationChange = FMath::Sin(i * 0.03f) * 2.0f + FMath::Sin(i * 0.01f) * 1.0f;
        CurrentZ += ElevationChange;

        // Calculate new position
        CurrentX += FMath::Cos(FMath::DegreesToRadians(CurrentYaw)) * SegmentLen;
        CurrentY += FMath::Sin(FMath::DegreesToRadians(CurrentYaw)) * SegmentLen;

        SplinePoints.Add(FVector(CurrentX, CurrentY, CurrentZ));
        SplineRotations.Add(FRotator(0.0f, CurrentYaw, 0.0f));
    }

    // Add points to spline
    for (int32 i = 0; i < SplinePoints.Num(); i++)
    {
        FSplinePoint Point;
        Point.InputKey = i;
        Point.Position = SplinePoints[i];
        Point.Rotation = SplineRotations[i];
        Point.Scale = FVector(1.0f);
        Point.Type = ESplinePointType::Curve;

        if (i == 0)
        {
            RoadSpline->AddPoint(Point, false);
        }
        else
        {
            RoadSpline->AddPoint(Point, false);
        }
    }

    // Update spline
    RoadSpline->UpdateSpline();
}

void AEndlessDriveProceduralRoad::GenerateRoad()
{
    if (!RoadSpline) return;

    // Clear existing meshes
    for (USplineMeshComponent* Mesh : RoadMeshes)
    {
        if (Mesh)
        {
            Mesh->DestroyComponent();
        }
    }
    RoadMeshes.Empty();

    for (USplineMeshComponent* Mesh : GuardrailMeshes)
    {
        if (Mesh)
        {
            Mesh->DestroyComponent();
        }
    }
    GuardrailMeshes.Empty();

    for (USplineMeshComponent* Mesh : ShoulderMeshes)
    {
        if (Mesh)
        {
            Mesh->DestroyComponent();
        }
    }
    ShoulderMeshes.Empty();

    // Get spline length
    float SplineLength = RoadSpline->GetSplineLength();
    int32 NumSegments = FMath::CeilToInt(SplineLength / SegmentLength);

    // Generate road segments
    for (int32 i = 0; i < NumSegments; i++)
    {
        float StartDist = i * SegmentLength;
        float EndDist = FMath::Min((i + 1) * SegmentLength, SplineLength);

        FVector StartPos = RoadSpline->GetLocationAtDistanceAlongSpline(StartDist, ESplineCoordinateSpace::World);
        FVector EndPos = RoadSpline->GetLocationAtDistanceAlongSpline(EndDist, ESplineCoordinateSpace::World);
        FVector StartTangent = RoadSpline->GetTangentAtDistanceAlongSpline(StartDist, ESplineCoordinateSpace::World);
        FVector EndTangent = RoadSpline->GetTangentAtDistanceAlongSpline(EndDist, ESplineCoordinateSpace::World);

        FRotator StartRot = StartTangent.Rotation();
        FRotator EndRot = EndTangent.Rotation();

        // Create road mesh
        USplineMeshComponent* RoadMeshComp = NewObject<USplineMeshComponent>(this, USplineMeshComponent::StaticClass(), FName(*FString::Printf(TEXT("RoadMesh_%d"), i)));
        RoadMeshComp->RegisterComponent();
        RoadMeshComp->SetMobility(EComponentMobility::Static);
        RoadMeshComp->SetStartAndEnd(StartPos, StartTangent, EndPos, EndTangent);
        RoadMeshComp->SetForwardAxis(ESplineMeshAxis::X, true);
        
        if (RoadMesh.IsValid())
        {
            RoadMeshComp->SetStaticMesh(RoadMesh.Get());
        }
        
        if (RoadMaterial.IsValid())
        {
            RoadMeshComp->SetMaterial(0, RoadMaterial.Get());
        }

        RoadMeshComp->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
        RoadMeshes.Add(RoadMeshComp);

        // Create shoulder meshes (left and right)
        for (int32 Side = -1; Side <= 1; Side += 2)
        {
            USplineMeshComponent* ShoulderMeshComp = NewObject<USplineMeshComponent>(this, USplineMeshComponent::StaticClass(), FName(*FString::Printf(TEXT("ShoulderMesh_%d_%d"), i, Side)));
            ShoulderMeshComp->RegisterComponent();
            ShoulderMeshComp->SetMobility(EComponentMobility::Static);
            
            FVector ShoulderStartPos = StartPos + StartRot.RotateVector(FVector(0.0f, Side * (RoadWidth * 0.5f + ShoulderWidth * 0.5f), 0.0f));
            FVector ShoulderEndPos = EndPos + EndRot.RotateVector(FVector(0.0f, Side * (RoadWidth * 0.5f + ShoulderWidth * 0.5f), 0.0f));
            FVector ShoulderStartTangent = StartTangent;
            FVector ShoulderEndTangent = EndTangent;

            ShoulderMeshComp->SetStartAndEnd(ShoulderStartPos, ShoulderStartTangent, ShoulderEndPos, ShoulderEndTangent);
            ShoulderMeshComp->SetForwardAxis(ESplineMeshAxis::X, true);
            
            if (ShoulderMesh.IsValid())
            {
                ShoulderMeshComp->SetStaticMesh(ShoulderMesh.Get());
            }
            
            if (ShoulderMaterial.IsValid())
            {
                ShoulderMeshComp->SetMaterial(0, ShoulderMaterial.Get());
            }

            ShoulderMeshComp->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
            ShoulderMeshes.Add(ShoulderMeshComp);

            // Guardrails on outer edges
            if (Side == -1) // Left side (cliff side)
            {
                USplineMeshComponent* GuardrailMeshComp = NewObject<USplineMeshComponent>(this, USplineMeshComponent::StaticClass(), FName(*FString::Printf(TEXT("GuardrailMesh_%d"), i)));
                GuardrailMeshComp->RegisterComponent();
                GuardrailMeshComp->SetMobility(EComponentMobility::Static);
                
                FVector GuardrailStartPos = StartPos + StartRot.RotateVector(FVector(0.0f, Side * (RoadWidth * 0.5f + 0.5f), 0.5f));
                FVector GuardrailEndPos = EndPos + EndRot.RotateVector(FVector(0.0f, Side * (RoadWidth * 0.5f + 0.5f), 0.5f));
                
                GuardrailMeshComp->SetStartAndEnd(GuardrailStartPos, StartTangent, GuardrailEndPos, EndTangent);
                GuardrailMeshComp->SetForwardAxis(ESplineMeshAxis::X, true);
                
                if (GuardrailMesh.IsValid())
                {
                    GuardrailMeshComp->SetStaticMesh(GuardrailMesh.Get());
                }
                
                if (GuardrailMaterial.IsValid())
                {
                    GuardrailMeshComp->SetMaterial(0, GuardrailMaterial.Get());
                }

                GuardrailMeshComp->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
                GuardrailMeshes.Add(GuardrailMeshComp);
            }
        }
    }

    GeneratedRoadLength = SplineLength;
    OnRoadUpdated.Broadcast();
}

void AEndlessDriveProceduralRoad::GenerateScenery()
{
    if (!RoadSpline) return;

    float SplineLength = RoadSpline->GetSplineLength();
    int32 NumSegments = FMath::CeilToInt(SplineLength / SegmentLength);

    // Create instanced static mesh components for different scenery types
    CreateInstancedComponents();

    for (int32 i = 0; i < NumSegments; i++)
    {
        float StartDist = i * SegmentLength;
        float EndDist = FMath::Min((i + 1) * SegmentLength, SplineLength);

        PlaceSceneryAlongSegment(i, StartDist, EndDist);
    }
}

void AEndlessDriveProceduralRoad::CreateInstancedComponents()
{
    // Trees
    for (int32 i = 0; i < TreeMeshes.Num(); i++)
    {
        UInstancedStaticMeshComponent* TreeInstance = NewObject<UInstancedStaticMeshComponent>(this, FName(*FString::Printf(TEXT("TreeInstance_%d"), i)));
        TreeInstance->RegisterComponent();
        TreeInstance->SetMobility(EComponentMobility::Static);
        
        if (TreeMeshes[i].IsValid())
        {
            TreeInstance->SetStaticMesh(TreeMeshes[i].Get());
        }
        
        TreeInstance->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
        TreeInstances.Add(TreeInstance);
    }

    // Rocks
    for (int32 i = 0; i < RockMeshes.Num(); i++)
    {
        UInstancedStaticMeshComponent* RockInstance = NewObject<UInstancedStaticMeshComponent>(this, FName(*FString::Printf(TEXT("RockInstance_%d"), i)));
        RockInstance->RegisterComponent();
        RockInstance->SetMobility(EComponentMobility::Static);
        
        if (RockMeshes[i].IsValid())
        {
            RockInstance->SetStaticMesh(RockMeshes[i].Get());
        }
        
        RockInstance->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
        RockInstances.Add(RockInstance);
    }

    // Grass
    for (int32 i = 0; i < GrassMeshes.Num(); i++)
    {
        UInstancedStaticMeshComponent* GrassInstance = NewObject<UInstancedStaticMeshComponent>(this, FName(*FString::Printf(TEXT("GrassInstance_%d"), i)));
        GrassInstance->RegisterComponent();
        GrassInstance->SetMobility(EComponentMobility::Static);
        
        if (GrassMeshes[i].IsValid())
        {
            GrassInstance->SetStaticMesh(GrassMeshes[i].Get());
        }
        
        GrassInstance->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
        GrassInstances.Add(GrassInstance);
    }

    // Flowers
    for (int32 i = 0; i < FlowerMeshes.Num(); i++)
    {
        UInstancedStaticMeshComponent* FlowerInstance = NewObject<UInstancedStaticMeshComponent>(this, FName(*FString::Printf(TEXT("FlowerInstance_%d"), i)));
        FlowerInstance->RegisterComponent();
        FlowerInstance->SetMobility(EComponentMobility::Static);
        
        if (FlowerMeshes[i].IsValid())
        {
            FlowerInstance->SetStaticMesh(FlowerMeshes[i].Get());
        }
        
        FlowerInstance->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
        FlowerInstances.Add(FlowerInstance);
    }

    // Streetlights
    if (StreetlightMesh.IsValid())
    {
        UInstancedStaticMeshComponent* StreetlightInstance = NewObject<UInstancedStaticMeshComponent>(this, TEXT("StreetlightInstance"));
        StreetlightInstance->RegisterComponent();
        StreetlightInstance->SetMobility(EComponentMobility::Static);
        StreetlightInstance->SetStaticMesh(StreetlightMesh.Get());
        
        if (StreetlightMaterial.IsValid())
        {
            StreetlightInstance->SetMaterial(0, StreetlightMaterial.Get());
        }
        
        StreetlightInstance->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
        StreetlightInstances.Add(StreetlightInstance);
    }

    // Signs
    for (int32 i = 0; i < SignMeshes.Num(); i++)
    {
        UInstancedStaticMeshComponent* SignInstance = NewObject<UInstancedStaticMeshComponent>(this, FName(*FString::Printf(TEXT("SignInstance_%d"), i)));
        SignInstance->RegisterComponent();
        SignInstance->SetMobility(EComponentMobility::Static);
        
        if (SignMeshes[i].IsValid())
        {
            SignInstance->SetStaticMesh(SignMeshes[i].Get());
        }
        
        SignInstance->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
        SignInstances.Add(SignInstance);
    }
}

void AEndlessDriveProceduralRoad::PlaceSceneryAlongSegment(int32 SegmentIndex, float StartDist, float EndDist)
{
    FRandomStream RandomStream(SegmentIndex * 12345 + 67890);
    
    float SegmentLen = EndDist - StartDist;
    int32 NumSteps = FMath::CeilToInt(SegmentLen / 10.0f);

    for (int32 Step = 0; Step < NumSteps; Step++)
    {
        float Dist = StartDist + (Step / float(NumSteps)) * SegmentLen;
        FVector RoadPos = RoadSpline->GetLocationAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
        FVector RoadTangent = RoadSpline->GetTangentAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
        FRotator RoadRot = RoadTangent.Rotation();
        FVector RoadRight = RoadRot.RotateVector(FVector(0.0f, 1.0f, 0.0f));
        FVector RoadUp = FVector(0.0f, 0.0f, 1.0f);

        // Both sides of road
        for (int32 Side = -1; Side <= 1; Side += 2)
        {
            float BaseOffset = RoadWidth * 0.5f + ShoulderWidth;
            
            // Streetlights
            if (RandomStream.FRand() < 0.01f)
            {
                FVector LightPos = RoadPos + RoadRight * (Side * (BaseOffset + 1.0f)) + RoadUp * 8.0f;
                FRotator LightRot = RoadRot;
                LightRot.Yaw += Side * 90.0f;
                
                if (StreetlightInstances.Num() > 0)
                {
                    FTransform Transform(LightRot, LightPos, FVector(1.0f));
                    StreetlightInstances[0]->AddInstance(Transform);
                }
            }

            // Signs
            if (RandomStream.FRand() < 0.005f && SignMeshes.Num() > 0)
            {
                int32 SignIndex = RandomStream.RandRange(0, SignMeshes.Num() - 1);
                FVector SignPos = RoadPos + RoadRight * (Side * (BaseOffset + 2.0f)) + RoadUp * 3.0f;
                FRotator SignRot = RoadRot;
                SignRot.Yaw += Side * 90.0f;
                
                FTransform Transform(SignRot, SignPos, FVector(1.0f));
                SignInstances[SignIndex]->AddInstance(Transform);
            }

            // Trees (further from road)
            if (RandomStream.FRand() < TreeDensity)
            {
                float TreeOffset = BaseOffset + 5.0f + RandomStream.FRand() * 30.0f;
                FVector TreePos = RoadPos + RoadRight * (Side * TreeOffset);
                
                // Adjust height to ground
                TreePos.Z = GetGroundHeightAt(TreePos);
                
                if (TreeMeshes.Num() > 0)
                {
                    int32 TreeIndex = RandomStream.RandRange(0, TreeMeshes.Num() - 1);
                    FRotator TreeRot(0.0f, RandomStream.FRand() * 360.0f, 0.0f);
                    FVector TreeScale = FVector(0.8f + RandomStream.FRand() * 0.4f);
                    
                    FTransform Transform(TreeRot, TreePos, TreeScale);
                    TreeInstances[TreeIndex]->AddInstance(Transform);
                }
            }

            // Rocks
            if (RandomStream.FRand() < RockDensity)
            {
                float RockOffset = BaseOffset + 3.0f + RandomStream.FRand() * 15.0f;
                FVector RockPos = RoadPos + RoadRight * (Side * RockOffset);
                RockPos.Z = GetGroundHeightAt(RockPos);
                
                if (RockMeshes.Num() > 0)
                {
                    int32 RockIndex = RandomStream.RandRange(0, RockMeshes.Num() - 1);
                    FRotator RockRot(RandomStream.FRand() * 30.0f, RandomStream.FRand() * 360.0f, RandomStream.FRand() * 30.0f);
                    FVector RockScale = FVector(0.5f + RandomStream.FRand() * 1.5f);
                    
                    FTransform Transform(RockRot, RockPos, RockScale);
                    RockInstances[RockIndex]->AddInstance(Transform);
                }
            }

            // Grass
            if (RandomStream.FRand() < GrassDensity)
            {
                float GrassOffset = BaseOffset + 1.0f + RandomStream.FRand() * 10.0f;
                FVector GrassPos = RoadPos + RoadRight * (Side * GrassOffset);
                GrassPos.Z = GetGroundHeightAt(GrassPos);
                
                if (GrassMeshes.Num() > 0)
                {
                    int32 GrassIndex = RandomStream.RandRange(0, GrassMeshes.Num() - 1);
                    FRotator GrassRot(0.0f, RandomStream.FRand() * 360.0f, 0.0f);
                    FVector GrassScale = FVector(0.5f + RandomStream.FRand() * 0.5f);
                    
                    FTransform Transform(GrassRot, GrassPos, GrassScale);
                    GrassInstances[GrassIndex]->AddInstance(Transform);
                }
            }

            // Flowers
            if (RandomStream.FRand() < FlowerDensity)
            {
                float FlowerOffset = BaseOffset + 1.0f + RandomStream.FRand() * 8.0f;
                FVector FlowerPos = RoadPos + RoadRight * (Side * FlowerOffset);
                FlowerPos.Z = GetGroundHeightAt(FlowerPos);
                
                if (FlowerMeshes.Num() > 0)
                {
                    int32 FlowerIndex = RandomStream.RandRange(0, FlowerMeshes.Num() - 1);
                    FRotator FlowerRot(0.0f, RandomStream.FRand() * 360.0f, 0.0f);
                    FVector FlowerScale = FVector(0.3f + RandomStream.FRand() * 0.4f);
                    
                    FTransform Transform(FlowerRot, FlowerPos, FlowerScale);
                    FlowerInstances[FlowerIndex]->AddInstance(Transform);
                }
            }
        }
    }
}

float AEndlessDriveProceduralRoad::GetGroundHeightAt(const FVector& Location) const
{
    // Simple ground height calculation - in practice would use landscape heightmap
    // For now, return a reasonable height based on distance from road center
    FVector ClosestPoint = GetClosestPointOnRoad(Location);
    float DistFromRoad = FVector::Dist(Location, ClosestPoint);
    
    // Ocean on left side (negative Y in our coordinate system)
    // This is a simplified version - would use actual landscape in production
    if (Location.Y < -500.0f)
    {
        return -10.0f; // Ocean level
    }
    
    return ClosestPoint.Z + FMath::Sin(Location.X * 0.01f) * 5.0f + FMath::Cos(Location.Y * 0.01f) * 3.0f;
}

void AEndlessDriveProceduralRoad::SpawnTraffic()
{
    if (!HasAuthority()) return;
    
    float SplineLength = RoadSpline->GetSplineLength();
    int32 NumTraffic = FMath::RoundToInt(SplineLength / 1000.0f * TrafficDensity * 10.0f);
    
    for (int32 i = 0; i < NumTraffic; i++)
    {
        float Dist = FMath::FRand() * SplineLength;
        int32 Lane = FMath::RandRange(0, NumLanes - 1);
        bool bForward = FMath::RandBool();
        
        FVector SpawnPos = GetRoadLocationAtDistance(Dist);
        FRotator SpawnRot = GetRoadRotationAtDistance(Dist);
        
        // Offset to lane
        float LaneOffset = (Lane - (NumLanes - 1) * 0.5f) * LaneWidth;
        FVector Right = SpawnRot.RotateVector(FVector(0.0f, 1.0f, 0.0f));
        SpawnPos += Right * LaneOffset;
        SpawnPos.Z += 50.0f; // Spawn above ground
        
        if (TrafficVehicleClasses.Num() > 0)
        {
            int32 VehicleIndex = FMath::RandRange(0, TrafficVehicleClasses.Num() - 1);
            TSubclassOf<ATrafficVehicle> VehicleClass = TrafficVehicleClasses[VehicleIndex];
            
            FActorSpawnParameters SpawnParams;
            SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
            
            ATrafficVehicle* TrafficVehicle = GetWorld()->SpawnActor<ATrafficVehicle>(VehicleClass, SpawnPos, SpawnRot, SpawnParams);
            if (TrafficVehicle)
            {
                TrafficVehicle->Initialize(Lane, bForward, Dist);
                TrafficVehicles.Add(TrafficVehicle);
            }
        }
    }
}

void AEndlessDriveProceduralRoad::UpdateTraffic(float DeltaTime)
{
    for (int32 i = TrafficVehicles.Num() - 1; i >= 0; i--)
    {
        ATrafficVehicle* Vehicle = TrafficVehicles[i];
        if (!Vehicle || Vehicle->IsPendingKill())
        {
            TrafficVehicles.RemoveAt(i);
            continue;
        }

        // Check despawn distance
        float PlayerDist = 0.0f; // Would get from player
        if (PlayerDist > TrafficDespawnDistance)
        {
            Vehicle->Destroy();
            TrafficVehicles.RemoveAt(i);
        }
    }
}

FVector AEndlessDriveProceduralRoad::GetRoadLocationAtDistance(float Distance) const
{
    if (!RoadSpline) return FVector::ZeroVector;
    return RoadSpline->GetLocationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
}

FRotator AEndlessDriveProceduralRoad::GetRoadRotationAtDistance(float Distance) const
{
    if (!RoadSpline) return FRotator::ZeroRotator;
    FVector Tangent = RoadSpline->GetTangentAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
    return Tangent.Rotation();
}

FVector AEndlessDriveProceduralRoad::GetClosestPointOnRoad(const FVector& WorldLocation) const
{
    if (!RoadSpline) return FVector::ZeroVector;
    
    float Distance;
    FVector ClosestPoint = RoadSpline->FindLocationClosestToWorldLocation(WorldLocation, ESplineCoordinateSpace::World, Distance);
    return ClosestPoint;
}

float AEndlessDriveProceduralRoad::GetDistanceAlongRoad(const FVector& WorldLocation) const
{
    if (!RoadSpline) return 0.0f;
    
    float Distance;
    RoadSpline->FindLocationClosestToWorldLocation(WorldLocation, ESplineCoordinateSpace::World, Distance);
    return Distance;
}

int32 AEndlessDriveProceduralRoad::GetLaneAtLocation(const FVector& WorldLocation) const
{
    FVector ClosestPoint = GetClosestPointOnRoad(WorldLocation);
    FVector ToLocation = WorldLocation - ClosestPoint;
    FVector RoadRight = GetRoadRotationAtDistance(GetDistanceAlongRoad(WorldLocation)).RotateVector(FVector(0.0f, 1.0f, 0.0f));
    
    float LateralOffset = FVector::DotProduct(ToLocation, RoadRight);
    int32 Lane = FMath::RoundToInt(LateralOffset / LaneWidth + (NumLanes - 1) * 0.5f);
    return FMath::Clamp(Lane, 0, NumLanes - 1);
}