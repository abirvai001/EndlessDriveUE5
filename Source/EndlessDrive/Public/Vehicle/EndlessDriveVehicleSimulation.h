// Copyright 2024 Endless Drive Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ChaosWheeledVehicleSimulation.h"
#include "EndlessDriveVehicleSimulation.generated.h"

class AEndlessDriveVehicle;

/**
 * Custom Chaos vehicle simulation for Endless Drive
 * Provides advanced physics features beyond standard Chaos
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ENDLESSDRIVE_API UEndlessDriveVehicleSimulation : public UChaosWheeledVehicleSimulation
{
    GENERATED_BODY()

public:
    UEndlessDriveVehicleSimulation();

    virtual void Initialize(FWheeledVehicleSimulationData& SimulationData) override;
    virtual void Simulate(float DeltaTime) override;

    // Advanced physics features
    UFUNCTION(BlueprintCallable, Category = "Vehicle|Simulation")
    void ApplyAerodynamicForces(float DeltaTime);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Simulation")
    void ApplyTireForces(float DeltaTime);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Simulation")
    void ApplySuspensionForces(float DeltaTime);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Simulation")
    void UpdateDifferential(float DeltaTime);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Simulation")
    void UpdateTransmission(float DeltaTime);

    // Telemetry
    UFUNCTION(BlueprintCallable, Category = "Vehicle|Telemetry")
    FVehicleTelemetryData GetTelemetryData() const;

    // Configuration
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Aerodynamics")
    float AirDensity = 1.225f; // kg/m^3

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Aerodynamics")
    float ReferenceSpeedForAero = 100.0f; // km/h

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Tires")
    float TireTempOptimal = 90.0f; // Celsius

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Tires")
    float TireHeatingRate = 5.0f; // Celsius per second under load

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Tires")
    float TireCoolingRate = 2.0f; // Celsius per second

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Tires")
    float TireWearRate = 0.0001f; // per meter

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Engine")
    float EngineInertia = 0.5f; // kg*m^2

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Engine")
    float EngineFrictionTorque = 50.0f; // Nm

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Engine")
    float ClutchSlipThreshold = 100.0f; // Nm

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Differential")
    float DifferentialLockRatio = 0.3f; // 0 = open, 1 = locked

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simulation|Differential")
    float PreloadTorque = 50.0f; // Nm

protected:
    // Vehicle reference
    AEndlessDriveVehicle* VehicleOwner;

    // Runtime state
    TArray<float> WheelAngularVelocities;
    TArray<float> WheelTemperatures;
    TArray<float> WheelWearLevels;
    float EngineAngularVelocity;
    float TurboBoostPressure;
    float ClutchSlip;
    int32 CurrentGearInternal;

    // Telemetry
    struct FVehicleTelemetryData
    {
        float SpeedKmh;
        float RPM;
        int32 Gear;
        float Throttle;
        float Brake;
        float Steering;
        float GForceLat;
        float GForceLon;
        float GForceVert;
        float TireTempFL;
        float TireTempFR;
        float TireTempRL;
        float TireTempRR;
        float TireLoadFL;
        float TireLoadFR;
        float TireLoadRL;
        float TireLoadRR;
        float SuspensionTravelFL;
        float SuspensionTravelFR;
        float SuspensionTravelRL;
        float SuspensionTravelRR;
        float AeroDownforce;
        float AeroDrag;
        float FuelLevel;
        float EngineTemp;
        float OilTemp;
        float OilPressure;
    };
};

/**
 * Telemetry data structure for UI/HUD
 */
USTRUCT(BlueprintType)
struct FVehicleTelemetryData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float SpeedKmh = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float RPM = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    int32 Gear = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float Throttle = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float Brake = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float Steering = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float GForceLat = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float GForceLon = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float GForceVert = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float TireTempFL = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float TireTempFR = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float TireTempRL = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float TireTempRR = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float TireLoadFL = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float TireLoadFR = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float TireLoadRL = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float TireLoadRR = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float SuspensionTravelFL = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float SuspensionTravelFR = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float SuspensionTravelRL = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float SuspensionTravelRR = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float AeroDownforce = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float AeroDrag = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float FuelLevel = 100.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float EngineTemp = 90.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float OilTemp = 100.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Telemetry")
    float OilPressure = 4.5f;
};