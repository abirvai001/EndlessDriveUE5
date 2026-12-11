// Copyright 2024 Endless Drive Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "EndlessDriveGameInstance.generated.h"

class UEndlessDriveLobbyWidget;
class UEndlessDriveVehicleConfig;
class UDataTable;

/**
 * Game Instance - manages global game state, settings, and online subsystem
 */
UCLASS()
class ENDLESSDRIVE_API UEndlessDriveGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    UEndlessDriveGameInstance();

    virtual void Init() override;
    virtual void Shutdown() override;

    // Settings Management
    UFUNCTION(BlueprintCallable, Category = "Game|Settings")
    void LoadSettings();

    UFUNCTION(BlueprintCallable, Category = "Game|Settings")
    void SaveSettings();

    UFUNCTION(BlueprintCallable, Category = "Game|Settings")
    void ApplyVideoSettings();

    UFUNCTION(BlueprintCallable, Category = "Game|Settings")
    void ApplyAudioSettings();

    UFUNCTION(BlueprintCallable, Category = "Game|Settings")
    void ApplyControlSettings();

    UFUNCTION(BlueprintCallable, Category = "Game|Settings")
    void ResetToDefaults();

    // Vehicle Data
    UFUNCTION(BlueprintCallable, Category = "Game|Vehicles")
    UEndlessDriveVehicleConfig* GetVehicleConfig(const FString& VehicleID) const;

    UFUNCTION(BlueprintCallable, Category = "Game|Vehicles")
    TArray<UEndlessDriveVehicleConfig*> GetAllVehicleConfigs() const;

    UFUNCTION(BlueprintCallable, Category = "Game|Vehicles")
    TArray<FVehicleDisplayData> GetVehicleDisplayData() const;

    // Lobby/Session
    UFUNCTION(BlueprintCallable, Category = "Game|Lobby")
    void ShowMainMenu();

    UFUNCTION(BlueprintCallable, Category = "Game|Lobby")
    void ShowLobby();

    UFUNCTION(BlueprintCallable, Category = "Game|Lobby")
    void HostGame(const FLobbySettings& Settings);

    UFUNCTION(BlueprintCallable, Category = "Game|Lobby")
    void JoinGame(const FString& SessionName);

    // Profile
    UFUNCTION(BlueprintCallable, Category = "Game|Profile")
    void SetPlayerName(const FString& Name);

    UFUNCTION(BlueprintCallable, Category = "Game|Profile")
    FString GetPlayerName() const;

    // Stats
    UFUNCTION(BlueprintCallable, Category = "Game|Stats")
    void AddDistanceDriven(float DistanceKm);

    UFUNCTION(BlueprintCallable, Category = "Game|Stats")
    void AddTimeDriven(float TimeSeconds);

    UFUNCTION(BlueprintCallable, Category = "Game|Stats")
    void RecordBestLap(const FString& TrackName, float LapTime);

    // Accessors
    UPROPERTY(BlueprintReadOnly, Category = "Game|State")
    FString PlayerName;

    UPROPERTY(BlueprintReadOnly, Category = "Game|State")
    int32 PlayerLevel = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Game|State")
    int32 Experience = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Stats")
    float TotalDistanceKm = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Stats")
    float TotalTimeSeconds = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Stats")
    int32 TotalRaces = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Stats")
    int32 TotalWins = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Stats")
    TMap<FString, float> BestLapTimes;

    // Settings
    UPROPERTY(BlueprintReadWrite, Category = "Game|Settings", Config)
    FVideoSettings VideoSettings;

    UPROPERTY(BlueprintReadWrite, Category = "Game|Settings", Config)
    FAudioSettings AudioSettings;

    UPROPERTY(BlueprintReadWrite, Category = "Game|Settings", Config)
    FControlSettings ControlSettings;

    UPROPERTY(BlueprintReadWrite, Category = "Game|Settings", Config)
    FGameplaySettings GameplaySettings;

    // Data Tables
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
    TSoftObjectPtr<UDataTable> VehicleConfigTable;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
    TSoftObjectPtr<UDataTable> TrackDataTable;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
    TSoftObjectPtr<UDataTable> LocalizationTable;

    // Widget Classes
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<UEndlessDriveLobbyWidget> LobbyWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<class UUserWidget> HUDWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<class UUserWidget> PauseMenuWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<class UUserWidget> PhotoModeWidgetClass;

    // Runtime
    UPROPERTY()
    UEndlessDriveLobbyWidget* ActiveLobbyWidget;

    // Delegates
    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnSettingsChanged OnSettingsChanged;

    UPROPERTY(BlueprintAssignable, Category = "Game|Events")
    FOnVehicleUnlocked OnVehicleUnlocked;

protected:
    // Settings structs
    USTRUCT(BlueprintType)
    struct FVideoSettings
    {
        GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 ResolutionX = 1920;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 ResolutionY = 1080;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        EWindowMode::Type WindowMode = EWindowMode::Fullscreen;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        bool bVSync = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 FrameRateCap = 0; // 0 = unlimited

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 QualityPreset = 3; // 0=Low, 1=Medium, 2=High, 3=Ultra, 4=Cinematic

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        float RenderScale = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        bool bRayTracing = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        bool bDLSS = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 DLSSMode = 2; // 0=Performance, 1=Balanced, 2=Quality, 3=Ultra Performance

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        bool bMotionBlur = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        bool bBloom = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        bool bAmbientOcclusion = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        bool bVolumetricFog = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 ShadowQuality = 3;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 TextureQuality = 3;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 EffectsQuality = 3;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 PostProcessQuality = 3;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        bool bAntiAliasing = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video", Config)
        int32 AntiAliasingMethod = 1; // 0=FXAA, 1=TAA, 2=DLSS/FSR
    };

    USTRUCT(BlueprintType)
    struct FAudioSettings
    {
        GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        float MasterVolume = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        float MusicVolume = 0.7f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        float SFXVolume = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        float VoiceVolume = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        float EngineVolume = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        float TireVolume = 0.8f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        float WindVolume = 0.5f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        float UIVolume = 0.5f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        bool bDynamicRangeCompression = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        bool bSpatialAudio = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio", Config)
        int32 AudioQuality = 2; // 0=Low, 1=Medium, 2=High
    };

    USTRUCT(BlueprintType)
    struct FControlSettings
    {
        GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        float SteeringSensitivity = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        float ThrottleSensitivity = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        float BrakeSensitivity = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        float DeadzoneInner = 0.05f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        float DeadzoneOuter = 0.95f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        bool bInvertSteering = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        bool bInvertCameraY = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        float CameraSensitivity = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        EControlScheme ControlScheme = EControlScheme::Keyboard;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls", Config)
        TMap<FName, FInputActionKeyMapping> CustomKeyBindings;
    };

    USTRUCT(BlueprintType)
    struct FGameplaySettings
    {
        GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bAutoShift = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bTractionControl = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bABS = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bStabilityControl = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bRacingLine = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bBrakingMarkers = true;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bGhostCar = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        int32 Difficulty = 1; // 0=Easy, 1=Normal, 2=Hard, 3=Simulation

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bDamageEnabled = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bTireWear = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bFuelConsumption = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bMechanicalFailure = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        ETransmissionType TransmissionType = ETransmissionType::Automatic;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", Config)
        bool bAutoClutch = true;
    };

    // Enums
    UENUM(BlueprintType)
    enum class EControlScheme : uint8
    {
        Keyboard,
        Gamepad,
        Wheel,
        Custom
    };

    UENUM(BlueprintType)
    enum class ETransmissionType : uint8
    {
        Automatic,
        Manual,
        Sequential,
        ManualWithClutch
    };

    UENUM(BlueprintType)
    enum class EWindowMode : uint8
    {
        Fullscreen,
        WindowedFullscreen,
        Windowed
    };

    // Delegates
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSettingsChanged);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleUnlocked, FString, VehicleID);
};