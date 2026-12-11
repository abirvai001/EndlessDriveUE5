// Copyright 2024 Endless Drive Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "EndlessDriveGameMode.generated.h"

class AEndlessDriveVehicle;
class UEndlessDriveGameInstance;

/**
 * Main Game Mode for gameplay (not lobby)
 * Handles race logic, checkpoints, time trials, etc.
 */
UCLASS()
class ENDLESSDRIVE_API AEndlessDriveGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AEndlessDriveGameMode();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    // Race Management
    UFUNCTION(BlueprintCallable, Category = "Game|Race")
    void StartRace();

    UFUNCTION(BlueprintCallable, Category = "Game|Race")
    void EndRace(EEndRaceReason Reason);

    UFUNCTION(BlueprintCallable, Category = "Game|Race")
    void PauseRace();

    UFUNCTION(BlueprintCallable, Category = "Game|Race")
    void ResumeRace();

    // Checkpoint System
    UFUNCTION(BlueprintCallable, Category = "Game|Checkpoints")
    void RegisterCheckpoint(class AEndlessDriveCheckpoint* Checkpoint);

    UFUNCTION(BlueprintCallable, Category = "Game|Checkpoints")
    void UnregisterCheckpoint(class AEndlessDriveCheckpoint* Checkpoint);

    UFUNCTION(BlueprintCallable, Category = "Game|Checkpoints")
    void OnVehiclePassCheckpoint(AEndlessDriveVehicle* Vehicle, class AEndlessDriveCheckpoint* Checkpoint);

    // Vehicle Management
    UFUNCTION(BlueprintCallable, Category = "Game|Vehicles")
    AEndlessDriveVehicle* SpawnPlayerVehicle(const FTransform& SpawnTransform, const FString& VehicleID, AController* Owner);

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

    // Free Roam
    UFUNCTION(BlueprintCallable, Category = "Game|FreeRoam")
    void EnableFreeRoam();

    UFUNCTION(BlueprintCallable, Category = "Game|FreeRoam")
    void DisableFreeRoam();

    // Traffic
    UFUNCTION(BlueprintCallable, Category = "Game|Traffic")
    void SetTrafficDensity(int32 Density);

    UFUNCTION(BlueprintCallable, Category = "Game|Traffic")
    void SpawnTrafficVehicle(const FTransform& SpawnTransform);

    // Events
    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnRaceStarted OnRaceStarted;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnRaceEnded OnRaceEnded;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnCheckpointPassed OnCheckpointPassed;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnLapCompleted OnLapCompleted;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnBestLapUpdated OnBestLapUpdated;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnVehicleSpawned OnVehicleSpawned;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnFreeRoamToggled OnFreeRoamToggled;

protected:
    // State
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    EGameState CurrentGameState;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    EGameModeType CurrentGameModeType;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    int32 CurrentLap;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    int32 TotalLaps;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    float RaceTimeRemaining;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    TArray<class AEndlessDriveCheckpoint*> Checkpoints;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    TArray<AEndlessDriveVehicle*> ActiveVehicles;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Game|State")
    TArray<ATrafficVehicle*> TrafficVehicles;

    // Settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    float DefaultRaceTimeMinutes = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    int32 DefaultLapCount = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    bool bAllowVehicleDamage = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    bool bEnableTraffic = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Settings")
    int32 MaxTrafficVehicles = 20;

    // References
    UPROPERTY()
    UEndlessDriveGameInstance* GameInstance;

    // Helpers
    virtual void PostLogin(APlayerController* NewPlayer) override;
    virtual void Logout(AController* Exiting) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    void InitializeCheckpoints();
    void UpdateRaceTimer(float DeltaTime);
    void UpdateTraffic(float DeltaTime);
    void CheckRaceEndConditions();
    FTransform GetNextSpawnTransform();

private:
    float RaceTimer;
    bool bRaceStarted;
};

/**
 * Game state enum
 */
UENUM(BlueprintType)
enum class EGameState : uint8
{
    WaitingForPlayers,
    Countdown,
    Racing,
    Paused,
    Finished,
    FreeRoam
};

/**
 * Game mode type enum
 */
UENUM(BlueprintType)
enum class EGameModeType : uint8
{
    FreeRoam,
    TimeTrial,
    SprintRace,
    CircuitRace,
    DriftChallenge,
    PoliceChase,
    TeamRace
};

/**
 * End race reason enum
 */
UENUM(BlueprintType)
enum class EEndRaceReason : uint8
{
    Completed,
    TimeExpired,
    PlayerQuit,
    Disconnected,
    Crashed,
    AdminEnded
};

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRaceStarted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRaceEnded, EEndRaceReason, Reason);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCheckpointPassed, AEndlessDriveVehicle*, Vehicle, class AEndlessDriveCheckpoint*, Checkpoint);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLapCompleted, AEndlessDriveVehicle*, Vehicle, int32, LapNumber);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBestLapUpdated, AEndlessDriveVehicle*, Vehicle, float, LapTime);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleSpawned, AEndlessDriveVehicle*, Vehicle);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFreeRoamToggled, bool, bEnabled);