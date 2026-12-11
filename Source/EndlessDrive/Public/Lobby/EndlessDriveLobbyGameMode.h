// Copyright 2024 Endless Drive Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "EndlessDriveLobbyGameMode.generated.h"

class UEndlessDriveLobbyWidget;
class AEndlessDriveVehicle;
class UEndlessDriveGameInstance;

/**
 * Lobby Game Mode - handles multiplayer lobby, session management, and player readiness
 */
UCLASS()
class ENDLESSDRIVE_API AEndlessDriveLobbyGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AEndlessDriveLobbyGameMode();

    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    // Session Management
    UFUNCTION(BlueprintCallable, Category = "Lobby|Session")
    void CreateSession(const FString& SessionName, int32 MaxPlayers, bool bIsPublic, bool bUseLAN);

    UFUNCTION(BlueprintCallable, Category = "Lobby|Session")
    void FindSessions(bool bUseLAN);

    UFUNCTION(BlueprintCallable, Category = "Lobby|Session")
    void JoinSession(const FString& SessionName);

    UFUNCTION(BlueprintCallable, Category = "Lobby|Session")
    void LeaveSession();

    UFUNCTION(BlueprintCallable, Category = "Lobby|Session")
    void DestroySession();

    // Player Management
    UFUNCTION(BlueprintCallable, Category = "Lobby|Players")
    void SetPlayerReady(APlayerController* PlayerController, bool bReady);

    UFUNCTION(BlueprintCallable, Category = "Lobby|Players")
    void SetPlayerVehicle(APlayerController* PlayerController, const FString& VehicleID);

    UFUNCTION(BlueprintCallable, Category = "Lobby|Players")
    void SetPlayerColor(APlayerController* PlayerController, const FLinearColor& Color);

    UFUNCTION(BlueprintCallable, Category = "Lobby|Players")
    void KickPlayer(APlayerController* PlayerController, APlayerController* TargetPlayer);

    // Game Start
    UFUNCTION(BlueprintCallable, Category = "Lobby|Game")
    void StartGame(const FString& MapName);

    UFUNCTION(BlueprintCallable, Category = "Lobby|Game")
    void TravelToGameplay();

    // Settings
    UFUNCTION(BlueprintCallable, Category = "Lobby|Settings")
    void SetLobbySettings(const FLobbySettings& Settings);

    // Events
    UPROPERTY(BlueprintAssignable, Category = "Lobby|Events")
    FOnSessionCreated OnSessionCreatedDelegate;

    UPROPERTY(BlueprintAssignable, Category = "Lobby|Events")
    FOnSessionDestroyed OnSessionDestroyedDelegate;

    UPROPERTY(BlueprintAssignable, Category = "Lobby|Events")
    FOnSessionJoined OnSessionJoinedDelegate;

    UPROPERTY(BlueprintAssignable, Category = "Lobby|Events")
    FOnPlayerJoined OnPlayerJoinedDelegate;

    UPROPERTY(BlueprintAssignable, Category = "Lobby|Events")
    FOnPlayerLeft OnPlayerLeftDelegate;

    UPROPERTY(BlueprintAssignable, Category = "Lobby|Events")
    FOnPlayerReadyChanged OnPlayerReadyChangedDelegate;

    UPROPERTY(BlueprintAssignable, Category = "Lobby|Events")
    FOnLobbySettingsChanged OnLobbySettingsChangedDelegate;

    UPROPERTY(BlueprintAssignable, Category = "Lobby|Events")
    FOnGameStarting OnGameStartingDelegate;

protected:
    // Session callbacks
    void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
    void OnFindSessionsComplete(bool bWasSuccessful);
    void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
    void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);
    void OnStartSessionComplete(FName SessionName, bool bWasSuccessful);

    // Player callbacks
    virtual void PostLogin(APlayerController* NewPlayer) override;
    virtual void Logout(AController* Exiting) override;

    // Replication
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
    // Session interface
    IOnlineSessionPtr SessionInterface;
    FName CurrentSessionName;
    FNamedOnlineSession* CurrentSession;

    // Lobby state
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Lobby|State")
    FLobbySettings CurrentSettings;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Lobby|State")
    TArray<FLobbyPlayerInfo> PlayerList;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Lobby|State")
    bool bIsSessionActive;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Lobby|State")
    int32 MaxPlayers;

    // Widget
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Lobby|UI")
    TSubclassOf<UEndlessDriveLobbyWidget> LobbyWidgetClass;

    UPROPERTY()
    UEndlessDriveLobbyWidget* LobbyWidget;

    // Helpers
    void UpdatePlayerList();
    void CheckAllPlayersReady();
    void BroadcastLobbyUpdate();
    void OnPlayerControllerConnected(APlayerController* PC);
};

/**
 * Lobby settings structure
 */
USTRUCT(BlueprintType, Replicated)
struct FLobbySettings
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    FString LobbyName = TEXT("Endless Drive Lobby");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    int32 MaxPlayers = 8;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    bool bIsPublic = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    bool bAllowJoinInProgress = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    bool bRequireReadyToStart = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    FString GameMap = TEXT("/Game/Maps/CoastalHighway");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    EGameMode GameMode = EGameMode::FreeRoam;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    ETimeOfDay TimeOfDay = ETimeOfDay::Noon;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    EWeatherType Weather = EWeatherType::Clear;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    int32 TrafficDensity = 2; // 0=none, 1=light, 2=normal, 3=heavy

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    bool bCollisionsEnabled = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    bool bDamageEnabled = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    float SyncInterval = 0.1f;
};

/**
 * Player info in lobby
 */
USTRUCT(BlueprintType, Replicated)
struct FLobbyPlayerInfo
{
    GENERATED_BODY()

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player")
    FString PlayerName;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player")
    FString PlayerID;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player")
    bool bIsReady = false;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player")
    bool bIsHost = false;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player")
    FString SelectedVehicleID = TEXT("corvette_stingray");

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player")
    FLinearColor PlayerColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player")
    int32 PlayerIndex = 0;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player")
    int32 Ping = 0;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player")
    EPlayerPlatform Platform = EPlayerPlatform::PC;
};

/**
 * Game mode enum
 */
UENUM(BlueprintType)
enum class EGameMode : uint8
{
    FreeRoam,
    TimeTrial,
    Race,
    Drift,
    PoliceChase,
    TeamRace
};

/**
 * Time of day enum
 */
UENUM(BlueprintType)
enum class ETimeOfDay : uint8
{
    Dawn,
    Morning,
    Noon,
    Afternoon,
    Dusk,
    Night,
    Midnight
};

/**
 * Weather type enum
 */
UENUM(BlueprintType)
enum class EWeatherType : uint8
{
    Clear,
    FewClouds,
    Overcast,
    LightRain,
    HeavyRain,
    Thunderstorm,
    Fog,
    Snow
};

/**
 * Player platform enum
 */
UENUM(BlueprintType)
enum class EPlayerPlatform : uint8
{
    PC,
    PlayStation,
    Xbox,
    Switch,
    Mobile
};

// Delegate declarations
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSessionCreated, FName, SessionName, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionDestroyed, FName, SessionName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSessionJoined, FName, SessionName, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerJoined, FLobbyPlayerInfo, PlayerInfo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerLeft, FString, PlayerID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerReadyChanged, FString, PlayerID, bool, bReady);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLobbySettingsChanged, FLobbySettings, Settings);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameStarting);