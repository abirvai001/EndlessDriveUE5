// Copyright 2024 Endless Drive Team. All Rights Reserved.

#include "Vehicle/EndlessDriveVehicle.h"
#include "Vehicle/EndlessDriveVehicleSimulation.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/AudioComponent.h"
#include "Components/NiagaraComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Sound/SoundBase.h"
#include "NiagaraSystem.h"
#include "Net/UnrealNetwork.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "DrawDebugHelpers.h"

AEndlessDriveVehicle::AEndlessDriveVehicle()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.0f;

    // Enable replication
    bReplicates = true;
    SetReplicateMovement(true);
    NetUpdateFrequency = 60.0f;
    MinNetUpdateFrequency = 30.0f;

    // Vehicle Simulation
    VehicleSimulation = CreateDefaultSubobject<UEndlessDriveVehicleSimulation>(TEXT("VehicleSimulation"));
    VehicleSimulation->SetupAttachment(GetRootComponent());

    // Camera System - Chase Camera
    CameraSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("ChaseCameraSpringArm"));
    CameraSpringArm->SetupAttachment(GetRootComponent());
    CameraSpringArm->TargetArmLength = 800.0f;
    CameraSpringArm->SocketOffset = FVector(0.0f, 0.0f, 150.0f);
    CameraSpringArm->bUsePawnControlRotation = false;
    CameraSpringArm->bInheritPitch = true;
    CameraSpringArm->bInheritYaw = true;
    CameraSpringArm->bInheritRoll = true;
    CameraSpringArm->bDoCollisionTest = true;
    CameraSpringArm->ProbeSize = 20.0f;
    CameraSpringArm->CameraLagSpeed = 5.0f;
    CameraSpringArm->bEnableCameraLag = true;
    CameraSpringArm->bEnableCameraRotationLag = true;

    CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("ChaseCamera"));
    CameraComponent->SetupAttachment(CameraSpringArm, USpringArmComponent::SocketName);
    CameraComponent->bUsePawnControlRotation = false;
    CameraComponent->FieldOfView = 90.0f;

    // Hood Camera
    HoodCameraSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("HoodCameraSpringArm"));
    HoodCameraSpringArm->SetupAttachment(GetRootComponent());
    HoodCameraSpringArm->TargetArmLength = 0.0f;
    HoodCameraSpringArm->SocketOffset = FVector(150.0f, 0.0f, 80.0f);
    HoodCameraSpringArm->bUsePawnControlRotation = false;
    HoodCameraSpringArm->bInheritPitch = true;
    HoodCameraSpringArm->bInheritYaw = true;
    HoodCameraSpringArm->bInheritRoll = true;
    HoodCameraSpringArm->bDoCollisionTest = false;
    HoodCameraSpringArm->SetActive(false);

    HoodCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("HoodCamera"));
    HoodCameraComponent->SetupAttachment(HoodCameraSpringArm, USpringArmComponent::SocketName);
    HoodCameraComponent->bUsePawnControlRotation = false;
    HoodCameraComponent->FieldOfView = 100.0f;
    HoodCameraComponent->SetActive(false);

    // Default camera mode
    CurrentCameraMode = ECameraMode::Chase;

    // Visual Effects
    ExhaustParticles = CreateDefaultSubobject<UNiagaraComponent>(TEXT("ExhaustParticles"));
    ExhaustParticles->SetupAttachment(GetRootComponent());
    ExhaustParticles->SetAutoActivate(false);

    BrakeLightParticles = CreateDefaultSubobject<UNiagaraComponent>(TEXT("BrakeLightParticles"));
    BrakeLightParticles->SetupAttachment(GetRootComponent());
    BrakeLightParticles->SetAutoActivate(false);

    // Audio
    EngineAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("EngineAudio"));
    EngineAudio->SetupAttachment(GetRootComponent());
    EngineAudio->bAutoActivate = false;
    EngineAudio->bAllowSpatialization = true;
    EngineAudio->AttenuationSettings = nullptr; // Will be set from config

    TireSquealAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("TireSquealAudio"));
    TireSquealAudio->SetupAttachment(GetRootComponent());
    TireSquealAudio->bAutoActivate = false;
    TireSquealAudio->bAllowSpatialization = true;

    WindAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("WindAudio"));
    WindAudio->SetupAttachment(GetRootComponent());
    WindAudio->bAutoActivate = false;
    WindAudio->bAllowSpatialization = true;

    // Initialize runtime state
    CurrentSpeedKmh = 0.0f;
    CurrentRPM = 0.0f;
    CurrentGear = 1;
    bIsHandbrakeActive = false;
    bIsCruiseControlActive = false;
    CruiseTargetSpeed = 0.0f;

    ThrottleInput = 0.0f;
    BrakeInput = 0.0f;
    SteeringInput = 0.0f;
    bHornActive = false;
    HornTimer = 0.0f;
}

void AEndlessDriveVehicle::BeginPlay()
{
    Super::BeginPlay();

    // Apply vehicle config to chaos vehicle component
    if (UChaosWheeledVehicleMovementComponent* VehicleMovement = GetVehicleMovementComponent())
    {
        // Config will be applied from VehicleConfig data
        ApplyVehicleConfig();
    }

    // Initialize input
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            if (VehicleInputMapping)
            {
                Subsystem->AddMappingContext(VehicleInputMapping, 0);
            }
        }
    }

    // Start engine audio
    if (EngineAudio && VehicleConfig.EngineIdleSound.IsValid())
    {
        EngineAudio->SetSound(VehicleConfig.EngineIdleSound.Get());
        EngineAudio->Play();
    }

    // Start wind audio
    if (WindAudio && VehicleConfig.WindSound.IsValid())
    {
        WindAudio->SetSound(VehicleConfig.WindSound.Get());
        WindAudio->Play();
    }
}

void AEndlessDriveVehicle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Update telemetry
    UpdateTelemetry(DeltaTime);

    // Update camera
    UpdateCamera(DeltaTime);

    // Update visual effects
    UpdateExhaustEffect();
    UpdateEngineAudio();

    // Update cruise control
    if (bIsCruiseControlActive)
    {
        ApplySpeedLimiter();
    }

    // Horn timer
    if (bHornActive)
    {
        HornTimer += DeltaTime;
        if (HornTimer > 0.5f)
        {
            bHornActive = false;
        }
    }

    // Apply aerodynamic downforce
    ApplyAeroDownforce(DeltaTime);

    // Update tire friction based on conditions
    UpdateTireFriction();
}

void AEndlessDriveVehicle::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (IA_Throttle)
            EnhancedInput->BindAction(IA_Throttle, ETriggerEvent::Triggered, this, &AEndlessDriveVehicle::OnThrottle);
        
        if (IA_Brake)
            EnhancedInput->BindAction(IA_Brake, ETriggerEvent::Triggered, this, &AEndlessDriveVehicle::OnBrake);
        
        if (IA_Steer)
            EnhancedInput->BindAction(IA_Steer, ETriggerEvent::Triggered, this, &AEndlessDriveVehicle::OnSteer);
        
        if (IA_Handbrake)
            EnhancedInput->BindAction(IA_Handbrake, ETriggerEvent::Triggered, this, &AEndlessDriveVehicle::OnHandbrake);
        
        if (IA_ShiftUp)
            EnhancedInput->BindAction(IA_ShiftUp, ETriggerEvent::Started, this, &AEndlessDriveVehicle::OnShiftUp);
        
        if (IA_ShiftDown)
            EnhancedInput->BindAction(IA_ShiftDown, ETriggerEvent::Started, this, &AEndlessDriveVehicle::OnShiftDown);
        
        if (IA_ToggleCamera)
            EnhancedInput->BindAction(IA_ToggleCamera, ETriggerEvent::Started, this, &AEndlessDriveVehicle::OnToggleCamera);
        
        if (IA_Horn)
            EnhancedInput->BindAction(IA_Horn, ETriggerEvent::Started, this, &AEndlessDriveVehicle::OnHorn);
        
        if (IA_CruiseControl)
            EnhancedInput->BindAction(IA_CruiseControl, ETriggerEvent::Started, this, &AEndlessDriveVehicle::OnCruiseControl);
    }
}

void AEndlessDriveVehicle::OnThrottle(const FInputActionValue& Value)
{
    ThrottleInput = Value.Get<float>();
    SetThrottle(ThrottleInput);
}

void AEndlessDriveVehicle::OnBrake(const FInputActionValue& Value)
{
    BrakeInput = Value.Get<float>();
    SetBrake(BrakeInput);
    UpdateBrakeLights(BrakeInput > 0.1f);
}

void AEndlessDriveVehicle::OnSteer(const FInputActionValue& Value)
{
    SteeringInput = Value.Get<float>();
    SetSteering(SteeringInput);
}

void AEndlessDriveVehicle::OnHandbrake(const FInputActionValue& Value)
{
    bool bActive = Value.Get<bool>();
    SetHandbrake(bActive);
}

void AEndlessDriveVehicle::OnShiftUp(const FInputActionValue& Value)
{
    ShiftUp();
}

void AEndlessDriveVehicle::OnShiftDown(const FInputActionValue& Value)
{
    ShiftDown();
}

void AEndlessDriveVehicle::OnToggleCamera(const FInputActionValue& Value)
{
    ToggleCamera();
}

void AEndlessDriveVehicle::OnHorn(const FInputActionValue& Value)
{
    HonkHorn();
}

void AEndlessDriveVehicle::OnCruiseControl(const FInputActionValue& Value)
{
    ToggleCruiseControl();
}

void AEndlessDriveVehicle::SetThrottle(float Value)
{
    if (UChaosWheeledVehicleMovementComponent* VehicleMovement = GetVehicleMovementComponent())
    {
        VehicleMovement->SetThrottleInput(FMath::Clamp(Value, 0.0f, 1.0f));
    }
}

void AEndlessDriveVehicle::SetBrake(float Value)
{
    if (UChaosWheeledVehicleMovementComponent* VehicleMovement = GetVehicleMovementComponent())
    {
        VehicleMovement->SetBrakeInput(FMath::Clamp(Value, 0.0f, 1.0f));
    }
}

void AEndlessDriveVehicle::SetSteering(float Value)
{
    if (UChaosWheeledVehicleMovementComponent* VehicleMovement = GetVehicleMovementComponent())
    {
        VehicleMovement->SetSteeringInput(FMath::Clamp(Value, -1.0f, 1.0f));
    }
}

void AEndlessDriveVehicle::SetHandbrake(bool bActive)
{
    bIsHandbrakeActive = bActive;
    
    if (UChaosWheeledVehicleMovementComponent* VehicleMovement = GetVehicleMovementComponent())
    {
        VehicleMovement->SetHandbrakeInput(bActive);
    }
}

void AEndlessDriveVehicle::ShiftUp()
{
    if (CurrentGear < VehicleConfig.NumGears)
    {
        CurrentGear++;
        OnRep_CurrentGear();
        
        // Play shift sound
        // TODO: Play transmission sound
    }
}

void AEndlessDriveVehicle::ShiftDown()
{
    if (CurrentGear > 1)
    {
        CurrentGear--;
        OnRep_CurrentGear();
        
        // Play shift sound
        // TODO: Play transmission sound
    }
}

void AEndlessDriveVehicle::ToggleCamera()
{
    int32 NextMode = static_cast<int32>(CurrentCameraMode) + 1;
    if (NextMode >= 4) NextMode = 0;
    SwitchToCameraMode(static_cast<ECameraMode>(NextMode));
}

void AEndlessDriveVehicle::SwitchToCameraMode(ECameraMode NewMode)
{
    // Deactivate all cameras
    CameraComponent->SetActive(false);
    HoodCameraComponent->SetActive(false);

    CurrentCameraMode = NewMode;

    switch (NewMode)
    {
        case ECameraMode::Chase:
            CameraComponent->SetActive(true);
            CameraSpringArm->TargetArmLength = 800.0f;
            CameraSpringArm->SocketOffset = FVector(0.0f, 0.0f, 150.0f);
            CameraComponent->FieldOfView = 90.0f;
            break;

        case ECameraMode::Hood:
            HoodCameraComponent->SetActive(true);
            HoodCameraSpringArm->TargetArmLength = 0.0f;
            HoodCameraSpringArm->SocketOffset = FVector(150.0f, 0.0f, 80.0f);
            HoodCameraComponent->FieldOfView = 100.0f;
            break;

        case ECameraMode::Cinematic:
            CameraComponent->SetActive(true);
            CameraSpringArm->TargetArmLength = 1200.0f;
            CameraSpringArm->SocketOffset = FVector(0.0f, 0.0f, 300.0f);
            CameraComponent->FieldOfView = 70.0f;
            break;

        case ECameraMode::Drone:
            CameraComponent->SetActive(true);
            CameraSpringArm->TargetArmLength = 2000.0f;
            CameraSpringArm->SocketOffset = FVector(0.0f, 0.0f, 500.0f);
            CameraComponent->FieldOfView = 60.0f;
            break;
    }
}

void AEndlessDriveVehicle::UpdateCamera(float DeltaTime)
{
    if (!CameraSpringArm || !HoodCameraSpringArm) return;

    float SpeedFactor = FMath::Clamp(CurrentSpeedKmh / 300.0f, 0.0f, 1.0f);

    switch (CurrentCameraMode)
    {
        case ECameraMode::Chase:
        case ECameraMode::Cinematic:
        case ECameraMode::Drone:
            // Dynamic FOV based on speed
            float TargetFOV = 90.0f + SpeedFactor * 20.0f;
            CameraComponent->FieldOfView = FMath::FInterpTo(CameraComponent->FieldOfView, TargetFOV, DeltaTime, 5.0f);
            
            // Dynamic camera distance
            float TargetDistance = 800.0f + SpeedFactor * 400.0f;
            CameraSpringArm->TargetArmLength = FMath::FInterpTo(CameraSpringArm->TargetArmLength, TargetDistance, DeltaTime, 3.0f);
            break;

        case ECameraMode::Hood:
            // Hood camera is fixed
            break;
    }

    // Camera shake at high speed
    if (SpeedFactor > 0.8f)
    {
        float ShakeAmount = (SpeedFactor - 0.8f) * 5.0f;
        // Apply camera shake
        // CameraComponent->AddCameraShake(...)
    }
}

void AEndlessDriveVehicle::ToggleCruiseControl()
{
    bIsCruiseControlActive = !bIsCruiseControlActive;
    
    if (bIsCruiseControlActive)
    {
        CruiseTargetSpeed = CurrentSpeedKmh;
    }
}

void AEndlessDriveVehicle::ApplySpeedLimiter()
{
    if (CurrentSpeedKmh > CruiseTargetSpeed)
    {
        SetThrottle(0.0f);
        SetBrake(0.1f);
    }
    else if (CurrentSpeedKmh < CruiseTargetSpeed - 5.0f)
    {
        SetThrottle(0.3f);
        SetBrake(0.0f);
    }
}

void AEndlessDriveVehicle::HonkHorn()
{
    if (!bHornActive && VehicleConfig.HornSound.IsValid())
    {
        bHornActive = true;
        HornTimer = 0.0f;
        
        // Play horn sound
        UGameplayStatics::PlaySoundAtLocation(this, VehicleConfig.HornSound.Get(), GetActorLocation());
    }
}

void AEndlessDriveVehicle::ApplyAeroDownforce(float DeltaTime)
{
    if (!GetVehicleMovementComponent()) return;

    float SpeedMs = CurrentSpeedKmh / 3.6f;
    float DynamicPressure = 0.5f * VehicleSimulation->AirDensity * SpeedMs * SpeedMs;
    
    float Downforce = DynamicPressure * VehicleConfig.FrontalArea * (-VehicleConfig.LiftCoefficient);
    float Drag = DynamicPressure * VehicleConfig.FrontalArea * VehicleConfig.DragCoefficient;

    // Apply downforce to vehicle
    FVector DownforceVector = FVector(0.0f, 0.0f, -Downforce);
    GetMesh()->AddForceAtLocation(DownforceVector, GetActorLocation() + FVector(0.0f, 0.0f, 50.0f));

    // Apply drag
    FVector Velocity = GetVelocity();
    if (Velocity.Size() > 0.1f)
    {
        FVector DragVector = -Velocity.GetSafeNormal() * Drag;
        GetMesh()->AddForce(DragVector);
    }
}

void AEndlessDriveVehicle::UpdateTireFriction()
{
    // Update tire friction based on temperature, wear, and surface
    // This would integrate with the Chaos tire model
}

void AEndlessDriveVehicle::UpdateExhaustEffect()
{
    if (!ExhaustParticles || !VehicleConfig.ExhaustParticleSystem.IsValid()) return;

    float Throttle = ThrottleInput;
    float RPMFactor = FMath::Clamp(CurrentRPM / VehicleConfig.RedlineRPM, 0.0f, 1.0f);
    
    ExhaustParticles->SetFloatParameter(TEXT("Throttle"), Throttle);
    ExhaustParticles->SetFloatParameter(TEXT("RPM"), RPMFactor);
    ExhaustParticles->SetFloatParameter(TEXT("Speed"), CurrentSpeedKmh / 300.0f);
    
    // Activate/deactivate based on engine state
    if (Throttle > 0.1f || RPMFactor > 0.2f)
    {
        ExhaustParticles->Activate();
    }
    else
    {
        ExhaustParticles->Deactivate();
    }
}

void AEndlessDriveVehicle::UpdateBrakeLights(bool bBraking)
{
    if (BrakeLightParticles && VehicleConfig.BrakeGlowParticleSystem.IsValid())
    {
        if (bBraking)
        {
            BrakeLightParticles->Activate();
            BrakeLightParticles->SetFloatParameter(TEXT("Intensity"), 1.0f);
        }
        else
        {
            BrakeLightParticles->SetFloatParameter(TEXT("Intensity"), 0.2f); // Running lights
        }
    }
}

void AEndlessDriveVehicle::UpdateEngineAudio()
{
    if (!EngineAudio) return;

    float RPMFactor = FMath::Clamp(CurrentRPM / VehicleConfig.RedlineRPM, 0.0f, 1.0f);
    float LoadFactor = ThrottleInput;
    
    // Pitch based on RPM
    float TargetPitch = 0.5f + RPMFactor * 1.5f;
    EngineAudio->SetPitchMultiplier(FMath::FInterpTo(EngineAudio->PitchMultiplier, TargetPitch, 0.016f, 10.0f));
    
    // Volume based on load
    float TargetVolume = 0.3f + LoadFactor * 0.7f;
    EngineAudio->VolumeMultiplier = FMath::FInterpTo(EngineAudio->VolumeMultiplier, TargetVolume, 0.016f, 5.0f);
}

void AEndlessDriveVehicle::SpawnTireSmoke(int32 WheelIndex)
{
    if (WheelIndex < TireSmokeParticles.Num() && VehicleConfig.TireSmokeParticleSystem.IsValid())
    {
        UNiagaraComponent* Smoke = TireSmokeParticles[WheelIndex];
        if (Smoke)
        {
            Smoke->Activate();
        }
    }
}

void AEndlessDriveVehicle::OnRep_CurrentGear()
{
    // Client-side gear change effects
    // Play shift sound, haptic feedback, etc.
}

void AEndlessDriveVehicle::OnRep_VehicleState()
{
    // Client-side state synchronization
}

float AEndlessDriveVehicle::GetForwardSpeed() const
{
    FVector Velocity = GetVelocity();
    FVector Forward = GetActorForwardVector();
    return FVector::DotProduct(Velocity, Forward);
}

float AEndlessDriveVehicle::GetEngineRPM() const
{
    return CurrentRPM;
}

void AEndlessDriveVehicle::CalculateGearRatio()
{
    // Automatic gear calculation based on speed and RPM
    if (VehicleConfig.GearRatios.Num() > 0)
    {
        float WheelRPM = CurrentSpeedKmh * 1000.0f / (60.0f * 2.0f * PI * VehicleConfig.TireRadius);
        float EngineRPM = WheelRPM * VehicleConfig.GearRatios[FMath::Clamp(CurrentGear - 1, 0, VehicleConfig.GearRatios.Num() - 1)] * VehicleConfig.FinalDriveRatio;
        CurrentRPM = FMath::Clamp(EngineRPM, VehicleConfig.IdleRPM, VehicleConfig.RedlineRPM);
    }
}

void AEndlessDriveVehicle::ApplyVehicleConfig()
{
    if (UChaosWheeledVehicleMovementComponent* VehicleMovement = GetVehicleMovementComponent())
    {
        // Apply mass
        VehicleMovement->Mass = VehicleConfig.Mass;
        
        // Apply center of mass
        VehicleMovement->CenterOfMass = FVector(0.0f, 0.0f, -VehicleConfig.CenterOfMassHeight);
        
        // Apply suspension
        // This would require accessing individual wheel setups
    }
}

void AEndlessDriveVehicle::UpdateTelemetry(float DeltaTime)
{
    // Speed
    float ForwardSpeed = GetForwardSpeed();
    CurrentSpeedKmh = FMath::Abs(ForwardSpeed) * 3.6f;

    // RPM
    CalculateGearRatio();

    // Gear logic (automatic)
    if (VehicleConfig.GearRatios.Num() > 0 && CurrentGear > 0)
    {
        float TargetRPM = CurrentRPM;
        
        // Shift up
        if (TargetRPM > VehicleConfig.RedlineRPM * 0.95f && CurrentGear < VehicleConfig.NumGears)
        {
            ShiftUp();
        }
        // Shift down
        else if (TargetRPM < VehicleConfig.RedlineRPM * 0.3f && CurrentGear > 1)
        {
            ShiftDown();
        }
    }
}

void AEndlessDriveVehicle::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AEndlessDriveVehicle, CurrentSpeedKmh);
    DOREPLIFETIME(AEndlessDriveVehicle, CurrentRPM);
    DOREPLIFETIME(AEndlessDriveVehicle, CurrentGear);
    DOREPLIFETIME(AEndlessDriveVehicle, bIsHandbrakeActive);
    DOREPLIFETIME(AEndlessDriveVehicle, bIsCruiseControlActive);
    DOREPLIFETIME(AEndlessDriveVehicle, CruiseTargetSpeed);
    DOREPLIFETIME(AEndlessDriveVehicle, CurrentCameraMode);
}