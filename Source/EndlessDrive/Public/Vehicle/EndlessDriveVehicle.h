// Copyright 2024 Endless Drive Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ChaosVehicles/WheeledVehiclePawn.h"
#include "Vehicle/EndlessDriveVehicleSimulation.h"
#include "EndlessDriveVehicle.generated.h"

class UEndlessDriveVehicleSimulation;
class UAudioComponent;
class USceneComponent;
class UStaticMeshComponent;
class UNiagaraComponent;
class UCameraComponent;
class USpringArmComponent;

/**
 * Base class for all Endless Drive vehicles
 * Uses Chaos Vehicle Physics for realistic simulation
 */
UCLASS()
class ENDLESSDRIVE_API AEndlessDriveVehicle : public AWheeledVehiclePawn
{
    GENERATED_BODY()

public:
    AEndlessDriveVehicle();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    // Vehicle Configuration
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Config")
    FVehicleConfigData VehicleConfig;

    // Physics Simulation
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Physics", meta = (AllowPrivateAccess = "true"))
    UEndlessDriveVehicleSimulation* VehicleSimulation;

    // Camera System
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Camera", meta = (AllowPrivateAccess = "true"))
    USpringArmComponent* CameraSpringArm;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Camera", meta = (AllowPrivateAccess = "true"))
    UCameraComponent* CameraComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Camera", meta = (AllowPrivateAccess = "true"))
    USpringArmComponent* HoodCameraSpringArm;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Camera", meta = (AllowPrivateAccess = "true"))
    UCameraComponent* HoodCameraComponent;

    // Visual Effects
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Effects", meta = (AllowPrivateAccess = "true"))
    UNiagaraComponent* ExhaustParticles;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Effects", meta = (AllowPrivateAccess = "true"))
    UNiagaraComponent* BrakeLightParticles;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Effects", meta = (AllowPrivateAccess = "true"))
    TArray<UNiagaraComponent*> TireSmokeParticles;

    // Audio
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Audio", meta = (AllowPrivateAccess = "true"))
    UAudioComponent* EngineAudio;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Audio", meta = (AllowPrivateAccess = "true"))
    UAudioComponent* TireSquealAudio;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|Audio", meta = (AllowPrivateAccess = "true"))
    UAudioComponent* WindAudio;

    // Input Actions
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputAction* IA_Throttle;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputAction* IA_Brake;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputAction* IA_Steer;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputAction* IA_Handbrake;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputAction* IA_ShiftUp;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputAction* IA_ShiftDown;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputAction* IA_ToggleCamera;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputAction* IA_Horn;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputAction* IA_CruiseControl;

    // Input Mapping Context
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|Input")
    class UInputMappingContext* VehicleInputMapping;

    // Runtime State
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
    float CurrentSpeedKmh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
    float CurrentRPM;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
    int32 CurrentGear;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
    bool bIsHandbrakeActive;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
    bool bIsCruiseControlActive;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
    float CruiseTargetSpeed;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle|State")
    ECameraMode CurrentCameraMode;

    // Camera Modes
    UENUM(BlueprintType)
    enum class ECameraMode : uint8
    {
        Chase,
        Hood,
        Cinematic,
        Drone
    };

    // Functions
    UFUNCTION(BlueprintCallable, Category = "Vehicle|Control")
    void SetThrottle(float Value);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Control")
    void SetBrake(float Value);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Control")
    void SetSteering(float Value);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Control")
    void SetHandbrake(bool bActive);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Control")
    void ShiftUp();

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Control")
    void ShiftDown();

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Control")
    void ToggleCamera();

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Control")
    void ToggleCruiseControl();

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Control")
    void HonkHorn();

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Physics")
    void ApplyAeroDownforce(float DeltaTime);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Physics")
    void UpdateTireFriction();

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Visuals")
    void UpdateExhaustEffect();

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Visuals")
    void UpdateBrakeLights(bool bBraking);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Visuals")
    void UpdateEngineAudio();

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Visuals")
    void SpawnTireSmoke(int32 WheelIndex);

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Multiplayer")
    void OnRep_CurrentGear();

    UFUNCTION(BlueprintCallable, Category = "Vehicle|Multiplayer")
    void OnRep_VehicleState();

protected:
    // Input callbacks
    void OnThrottle(const FInputActionValue& Value);
    void OnBrake(const FInputActionValue& Value);
    void OnSteer(const FInputActionValue& Value);
    void OnHandbrake(const FInputActionValue& Value);
    void OnShiftUp(const FInputActionValue& Value);
    void OnShiftDown(const FInputActionValue& Value);
    void OnToggleCamera(const FInputActionValue& Value);
    void OnHorn(const FInputActionValue& Value);
    void OnCruiseControl(const FInputActionValue& Value);

    // Camera switching
    void SwitchToCameraMode(ECameraMode NewMode);
    void UpdateCamera(float DeltaTime);

    // Physics helpers
    float GetForwardSpeed() const;
    float GetEngineRPM() const;
    void CalculateGearRatio();
    void ApplySpeedLimiter();

    // Replication
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
    float ThrottleInput;
    float BrakeInput;
    float SteeringInput;
    bool bHornActive;
    float HornTimer;
};

/**
 * Vehicle configuration data structure
 */
USTRUCT(BlueprintType)
struct FVehicleConfigData
{
    GENERATED_BODY()

    // Identity
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
    FString VehicleName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
    FString VehicleID;

    // Performance
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance", meta = (ClampMin = "0", UIMin = "0"))
    float MaxSpeedKmh = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance", meta = (ClampMin = "0", UIMin = "0"))
    float MaxAcceleration = 30.0f; // m/s^2

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance", meta = (ClampMin = "0", UIMin = "0"))
    float BrakeForce = 40.0f; // m/s^2

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance", meta = (ClampMin = "0", UIMin = "0"))
    float LateralGrip = 12.0f;

    // Engine
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine")
    int32 NumGears = 7;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine")
    TArray<float> GearRatios;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine", meta = (ClampMin = "0", UIMin = "0"))
    float FinalDriveRatio = 3.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine", meta = (ClampMin = "0", UIMin = "0"))
    float RedlineRPM = 8500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine", meta = (ClampMin = "0", UIMin = "0"))
    float IdleRPM = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine")
    float MaxEngineTorque = 800.0f; // Nm

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine")
    float MaxEnginePower = 750.0f; // HP

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine")
    FCurveFloat EngineTorqueCurve;

    // Dimensions
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimensions", meta = (ClampMin = "0", UIMin = "0"))
    float Wheelbase = 2.7f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimensions", meta = (ClampMin = "0", UIMin = "0"))
    float TrackWidthFront = 1.65f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimensions", meta = (ClampMin = "0", UIMin = "0"))
    float TrackWidthRear = 1.60f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimensions", meta = (ClampMin = "0", UIMin = "0"))
    float Length = 4.63f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimensions", meta = (ClampMin = "0", UIMin = "0"))
    float Width = 1.93f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimensions", meta = (ClampMin = "0", UIMin = "0"))
    float Height = 1.23f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimensions", meta = (ClampMin = "0", UIMin = "0"))
    float GroundClearance = 0.12f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimensions", meta = (ClampMin = "0", UIMin = "0"))
    float FrontOverhang = 0.85f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimensions", meta = (ClampMin = "0", UIMin = "0"))
    float RearOverhang = 1.06f;

    // Mass Distribution
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mass", meta = (ClampMin = "0", UIMin = "0"))
    float Mass = 1550.0f; // kg

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mass", meta = (ClampMin = "0", UIMin = "0"))
    float WeightDistributionFront = 0.42f; // 0-1

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mass", meta = (ClampMin = "0", UIMin = "0"))
    float CenterOfMassHeight = 0.45f;

    // Aerodynamics
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics", meta = (ClampMin = "0", UIMin = "0"))
    float DragCoefficient = 0.29f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics", meta = (ClampMin = "0", UIMin = "0"))
    float FrontalArea = 2.2f; // m^2

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics", meta = (ClampMin = "0", UIMin = "0"))
    float LiftCoefficient = -0.15f; // Negative = downforce

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics", meta = (ClampMin = "0", UIMin = "0"))
    float ActiveAeroMaxDownforce = 500.0f; // N at max speed

    // Suspension
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Suspension", meta = (ClampMin = "0", UIMin = "0"))
    float SuspensionStiffnessFront = 45000.0f; // N/m

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Suspension", meta = (ClampMin = "0", UIMin = "0"))
    float SuspensionStiffnessRear = 48000.0f; // N/m

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Suspension", meta = (ClampMin = "0", UIMin = "0"))
    float SuspensionDampingFront = 4500.0f; // Ns/m

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Suspension", meta = (ClampMin = "0", UIMin = "0"))
    float SuspensionDampingRear = 4800.0f; // Ns/m

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Suspension", meta = (ClampMin = "0", UIMin = "0"))
    float SuspensionTravel = 0.12f; // m

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Suspension")
    float AntiRollBarFront = 15000.0f; // Nm/rad

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Suspension")
    float AntiRollBarRear = 12000.0f; // Nm/rad

    // Tires
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tires", meta = (ClampMin = "0", UIMin = "0"))
    float TireRadius = 0.34f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tires", meta = (ClampMin = "0", UIMin = "0"))
    float TireWidth = 0.285f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tires")
    float TirePressure = 2.2f; // bar

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tires")
    FCurveFloat TireFrictionCurve;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tires")
    float PeakSlipAngle = 8.0f; // degrees

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tires")
    float PeakLongitudinalSlip = 0.15f;

    // Visual
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
    FLinearBodyColor PaintColor = FLinearColor(0.78f, 0.06f, 0.18f); // Torch Red

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
    FLinearColor RimColor = FLinearColor(0.1f, 0.1f, 0.1f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
    FLinearColor CaliperColor = FLinearColor(1.0f, 0.2f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
    TSoftObjectPtr<UStaticMesh> VehicleMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
    TArray<TSoftObjectPtr<UStaticMesh>> WheelMeshes;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
    TSoftObjectPtr<UMaterialInterface> PaintMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
    TSoftObjectPtr<UMaterialInterface> RimMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
    TSoftObjectPtr<UMaterialInterface> GlassMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
    TSoftObjectPtr<UMaterialInterface> BrakeCaliperMaterial;

    // Audio
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TSoftObjectPtr<USoundBase> EngineStartSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TSoftObjectPtr<USoundBase> EngineIdleSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TSoftObjectPtr<USoundBase> EngineRevSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TSoftObjectPtr<USoundBase> EngineLoadSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TSoftObjectPtr<USoundBase> TireSquealSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TSoftObjectPtr<USoundBase> WindSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TSoftObjectPtr<USoundBase> TransmissionWhineSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TSoftObjectPtr<USoundBase> BackfireSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TSoftObjectPtr<USoundBase> HornSound;

    // Effects
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
    TSoftObjectPtr<UNiagaraSystem> ExhaustParticleSystem;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
    TSoftObjectPtr<UNiagaraSystem> TireSmokeParticleSystem;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
    TSoftObjectPtr<UNiagaraSystem> BrakeGlowParticleSystem;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
    TSoftObjectPtr<UNiagaraSystem> BackfireParticleSystem;

    // Default constructor
    FVehicleConfigData()
    {
        VehicleName = TEXT("Generic Vehicle");
        VehicleID = TEXT("generic");
        GearRatios = {3.5f, 2.4f, 1.8f, 1.4f, 1.1f, 0.9f, 0.75f};
    }
};