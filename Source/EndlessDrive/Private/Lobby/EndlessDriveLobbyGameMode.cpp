// Copyright 2024 Endless Drive Team. All Rights Reserved.

#include "Lobby/EndlessDriveLobbyGameMode.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Net/UnrealNetwork.h"

AEndlessDriveLobbyGameMode::AEndlessDriveLobbyGameMode()
{
    bReplicates = true;
    MaxPlayers = 8;
    bIsSessionActive = false;
    
    // Default lobby settings
    CurrentSettings.LobbyName = TEXT("Endless Drive Lobby");
    CurrentSettings.MaxPlayers = 8;
    CurrentSettings.bIsPublic = true;
    CurrentSettings.GameMap = TEXT("/Game/Maps/CoastalHighway");
    CurrentSettings.GameMode = EGameMode::FreeRoam;
    CurrentSettings.TimeOfDay = ETimeOfDay::Noon;
    CurrentSettings.Weather = EWeatherType::Clear;
    CurrentSettings.TrafficDensity = 2;
    CurrentSettings.bCollisionsEnabled = true;
    CurrentSettings.bDamageEnabled = false;
    CurrentSettings.SyncInterval = 0.1f;
}

void AEndlessDriveLobbyGameMode::BeginPlay()
{
    Super::BeginPlay();

    // Get session interface
    IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get();
    if (OnlineSub)
    {
        SessionInterface = OnlineSub->GetSessionInterface();
        if (SessionInterface.IsValid())
        {
            // Register delegates
            SessionInterface->OnCreateSessionCompleteDelegates.AddUObject(this, &AEndlessDriveLobbyGameMode::OnCreateSessionComplete);
            SessionInterface->OnFindSessionsCompleteDelegates.AddUObject(this, &AEndlessDriveLobbyGameMode::OnFindSessionsComplete);
            SessionInterface->OnJoinSessionCompleteDelegates.AddUObject(this, &AEndlessDriveLobbyGameMode::OnJoinSessionComplete);
            SessionInterface->OnDestroySessionCompleteDelegates.AddUObject(this, &AEndlessDriveLobbyGameMode::OnDestroySessionComplete);
            SessionInterface->OnStartSessionCompleteDelegates.AddUObject(this, &AEndlessDriveLobbyGameMode::OnStartSessionComplete);
        }
    }

    // Create lobby widget for host
    if (HasAuthority() && LobbyWidgetClass)
    {
        LobbyWidget = CreateWidget<UEndlessDriveLobbyWidget>(GetWorld(), LobbyWidgetClass);
        if (LobbyWidget)
        {
            LobbyWidget->InitializeLobby(this);
            LobbyWidget->AddToViewport();
        }
    }
}

void AEndlessDriveLobbyGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (SessionInterface.IsValid())
    {
        SessionInterface->OnCreateSessionCompleteDelegates.RemoveAll(this);
        SessionInterface->OnFindSessionsCompleteDelegates.RemoveAll(this);
        SessionInterface->OnJoinSessionCompleteDelegates.RemoveAll(this);
        SessionInterface->OnDestroySessionCompleteDelegates.RemoveAll(this);
        SessionInterface->OnStartSessionCompleteDelegates.RemoveAll(this);
    }

    Super::EndPlay(EndPlayReason);
}

void AEndlessDriveLobbyGameMode::CreateSession(const FString& SessionName, int32 MaxPlayers, bool bIsPublic, bool bUseLAN)
{
    if (!SessionInterface.IsValid()) return;

    FOnlineSessionSettings SessionSettings;
    SessionSettings.bIsLANMatch = bUseLAN;
    SessionSettings.bIsDedicated = false;
    SessionSettings.NumPublicConnections = MaxPlayers;
    SessionSettings.bShouldAdvertise = bIsPublic;
    SessionSettings.bAllowJoinInProgress = CurrentSettings.bAllowJoinInProgress;
    SessionSettings.bUsesPresence = true;
    SessionSettings.bAllowJoinViaPresence = true;
    SessionSettings.bAllowInvites = true;
    SessionSettings.Set(TEXT("GAMEMODE"), CurrentSettings.GameMap, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
    SessionSettings.Set(TEXT("LOBBYNAME"), CurrentSettings.LobbyName, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
    SessionSettings.Set(TEXT("GAMEMODETYPE"), (uint8)CurrentSettings.GameMode, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
    SessionSettings.Set(TEXT("TIMEOFDAY"), (uint8)CurrentSettings.TimeOfDay, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
    SessionSettings.Set(TEXT("WEATHER"), (uint8)CurrentSettings.Weather, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
    SessionSettings.Set(TEXT("TRAFFICDENSITY"), CurrentSettings.TrafficDensity, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
    SessionSettings.Set(TEXT("COLLISIONS"), CurrentSettings.bCollisionsEnabled, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
    SessionSettings.Set(TEXT("DAMAGE"), CurrentSettings.bDamageEnabled, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);

    CurrentSessionName = FName(*SessionName);
    SessionInterface->CreateSession(0, CurrentSessionName, SessionSettings);
}

void AEndlessDriveLobbyGameMode::FindSessions(bool bUseLAN)
{
    if (!SessionInterface.IsValid()) return;

    SessionSearch = MakeShareable(new FOnlineSessionSearch());
    SessionSearch->bIsLanQuery = bUseLAN;
    SessionSearch->MaxSearchResults = 50;
    SessionSearch->QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);

    SessionInterface->FindSessions(0, SessionSearch.ToSharedRef());
}

void AEndlessDriveLobbyGameMode::JoinSession(const FString& SessionName)
{
    if (!SessionInterface.IsValid() || !SessionSearch.IsValid()) return;

    for (const FOnlineSessionSearchResult& Result : SessionSearch->SearchResults)
    {
        if (Result.Session.SessionInfo.IsValid() && 
            Result.Session.SessionSettings.GetSessionName().ToString() == SessionName)
        {
            SessionInterface->JoinSession(0, FName(*SessionName), Result);
            return;
        }
    }
}

void AEndlessDriveLobbyGameMode::LeaveSession()
{
    if (!SessionInterface.IsValid()) return;

    if (CurrentSessionName.IsNone())
    {
        // We're host, destroy session
        DestroySession();
    }
    else
    {
        // We're client, leave session
        // The server will handle player removal
    }
}

void AEndlessDriveLobbyGameMode::DestroySession()
{
    if (!SessionInterface.IsValid() || CurrentSessionName.IsNone()) return;

    SessionInterface->DestroySession(CurrentSessionName);
}

void AEndlessDriveLobbyGameMode::SetPlayerReady(APlayerController* PlayerController, bool bReady)
{
    if (!PlayerController) return;

    for (FLobbyPlayerInfo& Player : PlayerList)
    {
        if (Player.PlayerID == PlayerController->GetPlayerState<APlayerState>()->GetPlayerId())
        {
            Player.bIsReady = bReady;
            OnPlayerReadyChangedDelegate.Broadcast(Player.PlayerID, bReady);
            CheckAllPlayersReady();
            break;
        }
    }
}

void AEndlessDriveLobbyGameMode::SetPlayerVehicle(APlayerController* PlayerController, const FString& VehicleID)
{
    if (!PlayerController) return;

    for (FLobbyPlayerInfo& Player : PlayerList)
    {
        if (Player.PlayerID == PlayerController->GetPlayerState<APlayerState>()->GetPlayerId())
        {
            Player.SelectedVehicleID = VehicleID;
            BroadcastLobbyUpdate();
            break;
        }
    }
}

void AEndlessDriveLobbyGameMode::SetPlayerColor(APlayerController* PlayerController, const FLinearColor& Color)
{
    if (!PlayerController) return;

    for (FLobbyPlayerInfo& Player : PlayerList)
    {
        if (Player.PlayerID == PlayerController->GetPlayerState<APlayerState>()->GetPlayerId())
        {
            Player.PlayerColor = Color;
            BroadcastLobbyUpdate();
            break;
        }
    }
}

void AEndlessDriveLobbyGameMode::KickPlayer(APlayerController* PlayerController, APlayerController* TargetPlayer)
{
    // Only host can kick
    if (!PlayerController || !TargetPlayer) return;
    if (PlayerController != GetWorld()->GetFirstPlayerController()) return;

    // Find and remove player
    for (int32 i = PlayerList.Num() - 1; i >= 0; i--)
    {
        if (PlayerList[i].PlayerID == TargetPlayer->GetPlayerState<APlayerState>()->GetPlayerId())
        {
            PlayerList.RemoveAt(i);
            BroadcastLobbyUpdate();
            break;
        }
    }

    // Kick from session
    // TODO: Implement actual kick
}

void AEndlessDriveLobbyGameMode::StartGame(const FString& MapName)
{
    if (!HasAuthority()) return;

    if (CurrentSettings.bRequireReadyToStart)
    {
        // Check all players ready
        for (const FLobbyPlayerInfo& Player : PlayerList)
        {
            if (!Player.bIsReady && !Player.bIsHost)
            {
                // Not all ready
                return;
            }
        }
    }

    // Start session
    if (SessionInterface.IsValid() && !CurrentSessionName.IsNone())
    {
        SessionInterface->StartSession(CurrentSessionName);
    }

    // Travel to gameplay map
    TravelToGameplay();
}

void AEndlessDriveLobbyGameMode::TravelToGameplay()
{
    if (!HasAuthority()) return;

    FString TravelURL = CurrentSettings.GameMap;
    TravelURL += TEXT("?listen");
    
    // Add lobby settings to URL
    TravelURL += FString::Printf(TEXT("?GameMode=%s"), *CurrentSettings.GameMap);
    TravelURL += FString::Printf(TEXT("?TimeOfDay=%d"), (int32)CurrentSettings.TimeOfDay);
    TravelURL += FString::Printf(TEXT("?Weather=%d"), (int32)CurrentSettings.Weather);
    TravelURL += FString::Printf(TEXT("?TrafficDensity=%d"), CurrentSettings.TrafficDensity);

    GetWorld()->ServerTravel(TravelURL);
}

void AEndlessDriveLobbyGameMode::SetLobbySettings(const FLobbySettings& Settings)
{
    if (!HasAuthority()) return;

    CurrentSettings = Settings;
    MaxPlayers = Settings.MaxPlayers;
    OnLobbySettingsChangedDelegate.Broadcast(Settings);
    BroadcastLobbyUpdate();
}

void AEndlessDriveLobbyGameMode::OnCreateSessionComplete(FName SessionName, bool bWasSuccessful)
{
    if (bWasSuccessful)
    {
        CurrentSessionName = SessionName;
        CurrentSession = SessionInterface->GetNamedSession(SessionName);
        bIsSessionActive = true;
        
        // Add host to player list
        if (APlayerController* HostPC = GetWorld()->GetFirstPlayerController())
        {
            FLobbyPlayerInfo HostInfo;
            HostInfo.PlayerName = HostPC->GetPlayerState<APlayerState>()->GetPlayerName();
            HostInfo.PlayerID = HostPC->GetPlayerState<APlayerState>()->GetPlayerId();
            HostInfo.bIsHost = true;
            HostInfo.bIsReady = true;
            HostInfo.SelectedVehicleID = TEXT("corvette_stingray");
            HostInfo.PlayerColor = FLinearColor(1.0f, 0.8f, 0.0f);
            HostInfo.PlayerIndex = 0;
            PlayerList.Add(HostInfo);
        }

        OnSessionCreatedDelegate.Broadcast(SessionName, true);
        BroadcastLobbyUpdate();
    }
    else
    {
        OnSessionCreatedDelegate.Broadcast(SessionName, false);
    }
}

void AEndlessDriveLobbyGameMode::OnFindSessionsComplete(bool bWasSuccessful)
{
    // Results available in SessionSearch->SearchResults
    // UI will handle display
}

void AEndlessDriveLobbyGameMode::OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
    if (Result == EOnJoinSessionCompleteResult::Success)
    {
        CurrentSessionName = SessionName;
        CurrentSession = SessionInterface->GetNamedSession(SessionName);
        bIsSessionActive = true;
        OnSessionJoinedDelegate.Broadcast(SessionName, true);
    }
    else
    {
        OnSessionJoinedDelegate.Broadcast(SessionName, false);
    }
}

void AEndlessDriveLobbyGameMode::OnDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{
    if (bWasSuccessful)
    {
        CurrentSessionName = NAME_None;
        CurrentSession = nullptr;
        bIsSessionActive = false;
        PlayerList.Empty();
        OnSessionDestroyedDelegate.Broadcast(SessionName);
        BroadcastLobbyUpdate();
    }
}

void AEndlessDriveLobbyGameMode::OnStartSessionComplete(FName SessionName, bool bWasSuccessful)
{
    if (bWasSuccessful)
    {
        OnGameStartingDelegate.Broadcast();
        TravelToGameplay();
    }
}

void AEndlessDriveLobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    if (!HasAuthority()) return;

    // Add player to lobby
    FLobbyPlayerInfo PlayerInfo;
    PlayerInfo.PlayerName = NewPlayer->GetPlayerState<APlayerState>()->GetPlayerName();
    PlayerInfo.PlayerID = NewPlayer->GetPlayerState<APlayerState>()->GetPlayerId();
    PlayerInfo.bIsHost = false;
    PlayerInfo.bIsReady = false;
    PlayerInfo.SelectedVehicleID = TEXT("corvette_stingray");
    PlayerInfo.PlayerColor = FLinearColor::MakeRandomColor();
    PlayerInfo.PlayerIndex = PlayerList.Num();
    PlayerInfo.Platform = EPlayerPlatform::PC;

    PlayerList.Add(PlayerInfo);
    OnPlayerJoinedDelegate.Broadcast(PlayerInfo);
    BroadcastLobbyUpdate();
}

void AEndlessDriveLobbyGameMode::Logout(AController* Exiting)
{
    Super::Logout(Exiting);

    if (!HasAuthority()) return;

    APlayerController* PC = Cast<APlayerController>(Exiting);
    if (!PC) return;

    // Remove player from list
    for (int32 i = PlayerList.Num() - 1; i >= 0; i--)
    {
        if (PlayerList[i].PlayerID == PC->GetPlayerState<APlayerState>()->GetPlayerId())
        {
            FString LeftPlayerID = PlayerList[i].PlayerID;
            PlayerList.RemoveAt(i);
            OnPlayerLeftDelegate.Broadcast(LeftPlayerID);
            BroadcastLobbyUpdate();
            break;
        }
    }
}

void AEndlessDriveLobbyGameMode::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AEndlessDriveLobbyGameMode, CurrentSettings);
    DOREPLIFETIME(AEndlessDriveLobbyGameMode, PlayerList);
    DOREPLIFETIME(AEndlessDriveLobbyGameMode, bIsSessionActive);
    DOREPLIFETIME(AEndlessDriveLobbyGameMode, MaxPlayers);
    DOREPLIFETIME(AEndlessDriveLobbyGameMode, LobbyWidgetClass);
}

void AEndlessDriveLobbyGameMode::UpdatePlayerList()
{
    // Called when player list changes
    BroadcastLobbyUpdate();
}

void AEndlessDriveLobbyGameMode::CheckAllPlayersReady()
{
    if (!CurrentSettings.bRequireReadyToStart) return;

    bool bAllReady = true;
    for (const FLobbyPlayerInfo& Player : PlayerList)
    {
        if (!Player.bIsReady)
        {
            bAllReady = false;
            break;
        }
    }

    // Enable/disable start button
    // This would be handled by the widget
}

void AEndlessDriveLobbyGameMode::BroadcastLobbyUpdate()
{
    // Force replication update
    if (HasAuthority())
    {
        // The replicated properties will automatically update clients
    }
}