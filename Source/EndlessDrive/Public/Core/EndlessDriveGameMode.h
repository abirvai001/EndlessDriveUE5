// Copyright 2024 Endless Drive Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "EndlessDriveGameMode.generated.h"

class AEndlessDriveVehicle;
class AEndlessDriveCheckpoint;
class UEndlessDriveGameInstance;

/**
 * Single-player Game Mode for Endless Drive
 * Handles free roam, time trials, and checkpoint progression
 */
UCLASS()
class ENDLESSDRIVE_API AEndlessDriveGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AEndlessDriveGameMode();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    // Game State
    UFUNCTION(BlueprintCallable, Category = "Game|State")
    void StartFreeRoam();

    UFUNCTION(BlueprintCallable, Category = "Game|State")
    void StartTimeTrial();

    UFUNCTION(BlueprintCallable, Category = "Game|State")
    void PauseGame();

    UFUNCTION(BlueprintCallable, Category = "Game|State")
    void ResumeGame();

    // Checkpoint System
    UFUNCTION(BlueprintCallable, Category = "Game|Checkpoints")
    void RegisterCheckpoint(AEndlessDriveCheckpoint* Checkpoint);

    UFUNCTION(BlueprintCallable, Category = "Game|Checkpoints")
    void UnregisterCheckpoint(AEndlessDriveCheckpoint* Checkpoint);

    UFUNCTION(BlueprintCallable, Category = "Game|Checkpoints")
    void OnVehiclePassCheckpoint(AEndlessDriveVehicle* Vehicle, AEndlessDriveCheckpoint* Checkpoint);

    // Vehicle Management
    UFUNCTION(BlueprintCallable, Category = "Game|Vehicles")
    AEndlessDriveVehicle* SpawnPlayerVehicle(const FTransform& SpawnTransform, const FString& VehicleID);

    UFUNCTION(BlueprintCallable, Category = "Game|Vehicles")
    void DestroyPlayerVehicle(AEndlessDriveVehicle* Vehicle);

    // Time Trial
    UFUNCTION(BlueprintCallable, Category = "Game|TimeTrial")
    void StartTimeTrial(AEndlessDriveVehicle* Vehicle);

    UFUNCTION(BlueprintCallable, Category = "Game|TimeTrial")
    void EndTimeTrial();

    UFUNCTION(BlueprintCallable, Category = "Game|TimeTrial")
    void RecordSectorTime(AEndlessDriveVehicle* Vehicle, int32 SectorIndex, float Time);

    UFUNCTION(BlueprintCallable, Category = "Game|TimeTrial")
    void UpdateBestLap(AEndlessDriveVehicle* Vehicle, float LapTime);

    // Photo Mode
    UFUNCTION(BlueprintCallable, Category = "Game|PhotoMode")
    void EnterPhotoMode();

    UFUNCTION(BlueprintCallable, Category = "Game|PhotoMode")
    void ExitPhotoMode();

    // Events
    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnFreeRoamStarted OnFreeRoamStarted;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnTimeTrialStarted OnTimeTrialStarted;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnCheckpointPassed OnCheckpointPassed;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnSectorCompleted OnSectorCompleted;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnLapCompleted OnLapCompleted;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnBestLapUpdated OnBestLapUpdated;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnVehicleSpawned OnVehicleSpawned;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnPhotoModeToggled OnPhotoModeToggled;

protected:
    // State
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    EGameState CurrentGameState;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    EGameModeType CurrentGameModeType;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    int32 CurrentLap;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    int32 CurrentSector;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    float SectorTime;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    float LapTime;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    float BestLapTime;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    TArray<AEndlessDriveCheckpoint*> Checkpoints;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    AEndlessDriveVehicle* PlayerVehicle;

    // Settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    int32 NumSectors = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    float TimeTrialDurationMinutes = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    bool bEnableGhostCar = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    bool bShowRacingLine = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    bool bShowBrakingMarkers = true;

    // References
    UPROPERTY()
    UEndlessDriveGameInstance* GameInstance;

    // Helpers
    virtual void PostLogin(APlayerController* NewPlayer) override;
    virtual void Logout(AController* Exiting) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    void InitializeCheckpoints();
    void UpdateTimeTrialTimer(float DeltaTime);
    void UpdateSectorTime(float DeltaTime);
    void CheckTimeTrialEnd();
    FTransform GetPlayerSpawnTransform();

private:
    float GameTimer;
    bool bTimerRunning;
};

/**
 * Game state enum
 */
UENUM(BlueprintType)
enum class EGameState : uint8
{
    MainMenu,
    FreeRoam,
    TimeTrial,
    Paused,
    PhotoMode
};

/**
 * Game mode type enum
 */
UENUM(BlueprintType)
enum class EGameModeType : uint8
{
    FreeRoam,
    TimeTrial
};

/**
 * Checkpoint actor for track progression
 */
UCLASS()
class ENDLESSDRIVE_API AEndlessDriveCheckpoint : public AActor
{
    GENERATED_BODY()

public:
    AEndlessDriveCheckpoint();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Checkpoint")
    class UBoxComponent* TriggerVolume;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Checkpoint")
    class UBillboardComponent* Billboard;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Checkpoint")
    int32 CheckpointIndex = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Checkpoint")
    bool bIsSectorBoundary = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Checkpoint")
    bool bIsStartFinish = false;

    UPROPERTY(BlueprintAssignable, Category = "Checkpoint")
    FOnCheckpointTriggered OnTriggered;

protected:
    virtual void BeginPlay() override;

    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};

/**
 * Ghost car for time trial comparison
 */
UCLASS()
class ENDLESSDRIVE_API AGhostCar : public AActor
{
    GENERATED_BODY()

public:
    AGhostCar();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ghost")
    class USkeletalMeshComponent* GhostMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ghost")
    TArray<FTransform> RecordedTransforms;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ghost")
    TArray<float> RecordedTimes;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ghost")
    float PlaybackSpeed = 1.0f;

    UFUNCTION(BlueprintCallable, Category = "Ghost")
    void StartRecording(AEndlessDriveVehicle* SourceVehicle);

    UFUNCTION(BlueprintCallable, Category = "Ghost")
    void StartPlayback();

    UFUNCTION(BlueprintCallable, Category = "Ghost")
    void Stop();

protected:
    virtual void Tick(float DeltaTime) override;

private:
    int32 CurrentFrameIndex;
    bool bIsRecording;
    bool bIsPlaying;
    float PlaybackTimer;
};

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFreeRoamStarted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimeTrialStarted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCheckpointPassed, AEndlessDriveVehicle*, Vehicle, AEndlessDriveCheckpoint*, Checkpoint);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSectorCompleted, AEndlessDriveVehicle*, Vehicle, int32, SectorIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLapCompleted, AEndlessDriveVehicle*, Vehicle, int32, LapNumber);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBestLapUpdated, AEndlessDriveVehicle*, Vehicle, float, LapTime);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleSpawned, AEndlessDriveVehicle*, Vehicle);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPhotoModeToggled, bool, bEnabled);