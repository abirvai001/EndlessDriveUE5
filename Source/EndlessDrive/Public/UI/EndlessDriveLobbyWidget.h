// Copyright 2024 Endless Drive Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/EditableTextBox.h"
#include "Components/ComboBoxString.h"
#include "Components/ScrollBox.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "EndlessDriveLobbyWidget.generated.h"

class AEndlessDriveLobbyGameMode;
class UEndlessDriveLobbyWidget;
class UEndlessDrivePlayerListEntry;

/**
 * Main lobby widget - handles all lobby UI
 */
UCLASS()
class ENDLESSDRIVE_API UEndlessDriveLobbyWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;

    // Lobby Management
    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void InitializeLobby(AEndlessDriveLobbyGameMode* InGameMode);

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void RefreshServerList();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void CreateLobby();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void JoinSelectedServer();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void LeaveLobby();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void StartGame();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void ToggleReady();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void OnVehicleSelected(const FString& VehicleID);

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void OnColorSelected(const FLinearColor& Color);

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void UpdatePlayerList();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void UpdateLobbySettings();

    // UI State
    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void ShowMainMenu();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void ShowServerBrowser();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void ShowLobbyScreen();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void ShowVehicleSelection();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void ShowSettings();

    // Settings
    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void ApplyVideoSettings();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void ApplyAudioSettings();

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void ApplyControlSettings();

    // Events
    UPROPERTY(BlueprintAssignable, Category = "Lobby|Events")
    FOnLobbyStateChanged OnLobbyStateChanged;

protected:
    // UI Panels
    UPROPERTY(meta = (BindWidget))
    class UWidgetSwitcher* MainWidgetSwitcher;

    UPROPERTY(meta = (BindWidget))
    class UCanvasPanel* MainMenuPanel;

    UPROPERTY(meta = (BindWidget))
    class UCanvasPanel* ServerBrowserPanel;

    UPROPERTY(meta = (BindWidget))
    class UCanvasPanel* LobbyPanel;

    UPROPERTY(meta = (BindWidget))
    class UCanvasPanel* VehicleSelectionPanel;

    UPROPERTY(meta = (BindWidget))
    class UCanvasPanel* SettingsPanel;

    // Main Menu Buttons
    UPROPERTY(meta = (BindWidget))
    UButton* BtnCreateLobby;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnJoinLobby;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnSettings;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnQuit;

    // Server Browser
    UPROPERTY(meta = (BindWidget))
    UButton* BtnRefreshServers;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnBackFromBrowser;

    UPROPERTY(meta = (BindWidget))
    UScrollBox* ServerListScrollBox;

    UPROPERTY(meta = (BindWidget))
    class UUserWidget* ServerListEntryClass;

    // Lobby Screen
    UPROPERTY(meta = (BindWidget))
    UTextBlock* LobbyNameText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* PlayerCountText;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnReady;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* ReadyText;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnStartGame;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnLeaveLobby;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnVehicleSelect;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnLobbySettings;

    UPROPERTY(meta = (BindWidget))
    UScrollBox* PlayerListScrollBox;

    UPROPERTY(meta = (BindWidget))
    class UUserWidget* PlayerListEntryClass;

    // Vehicle Selection
    UPROPERTY(meta = (BindWidget))
    UButton* BtnBackFromVehicleSelect;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnConfirmVehicle;

    UPROPERTY(meta = (BindWidget))
    UScrollBox* VehicleListScrollBox;

    UPROPERTY(meta = (BindWidget))
    class UUserWidget* VehicleEntryClass;

    UPROPERTY(meta = (BindWidget))
    UImage* VehiclePreviewImage;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* VehicleNameText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* VehicleStatsText;

    UPROPERTY(meta = (BindWidget))
    class UComboBoxString* ColorPickerComboBox;

    // Settings
    UPROPERTY(meta = (BindWidget))
    UButton* BtnBackFromSettings;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnApplySettings;

    UPROPERTY(meta = (BindWidget))
    class UComboBoxString* ResolutionComboBox;

    UPROPERTY(meta = (BindWidget))
    class UComboBoxString* QualityComboBox;

    UPROPERTY(meta = (BindWidget))
    class UComboBoxString* VSyncComboBox;

    UPROPERTY(meta = (BindWidget))
    UProgressBar* MasterVolumeSlider;

    UPROPERTY(meta = (BindWidget))
    UProgressBar* MusicVolumeSlider;

    UPROPERTY(meta = (BindWidget))
    UProgressBar* SFXVolumeSlider;

    UPROPERTY(meta = (BindWidget))
    class UComboBoxString* ControlSchemeComboBox;

    UPROPERTY(meta = (BindWidget))
    UButton* BtnRemapControls;

    // Game Mode Reference
    UPROPERTY()
    AEndlessDriveLobbyGameMode* LobbyGameMode;

    // State
    UPROPERTY()
    bool bIsHost;

    UPROPERTY()
    bool bIsReady;

    UPROPERTY()
    FString SelectedVehicleID;

    UPROPERTY()
    FLinearColor SelectedColor;

    // Delegates
    void OnCreateLobbyClicked();
    void OnJoinLobbyClicked();
    void OnSettingsClicked();
    void OnQuitClicked();
    void OnRefreshServersClicked();
    void OnBackFromBrowserClicked();
    void OnReadyClicked();
    void OnStartGameClicked();
    void OnLeaveLobbyClicked();
    void OnVehicleSelectClicked();
    void OnBackFromVehicleSelectClicked();
    void OnConfirmVehicleClicked();
    void OnBackFromSettingsClicked();
    void OnApplySettingsClicked();
    void OnVehicleEntrySelected(UUserWidget* Entry);
    void OnColorPickerChanged(const FString& SelectedItem);
    void OnResolutionChanged(const FString& SelectedItem);
    void OnQualityChanged(const FString& SelectedItem);

    // Helper functions
    void PopulateVehicleList();
    void PopulateColorPicker();
    void PopulateResolutionList();
    void PopulateQualityList();
    void AddPlayerToList(const FLobbyPlayerInfo& PlayerInfo);
    void ClearPlayerList();
    void UpdateReadyButton();
    void SetLobbyState(ELobbyUIState NewState);
    void LoadSettings();
    void SaveSettings();

    // Lobby UI States
    UENUM(BlueprintType)
    enum class ELobbyUIState : uint8
    {
        MainMenu,
        ServerBrowser,
        Lobby,
        VehicleSelection,
        Settings
    };
};

/**
 * Player list entry widget
 */
UCLASS()
class ENDLESSDRIVE_API UEndlessDrivePlayerListEntry : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(meta = (BindWidget))
    UTextBlock* PlayerNameText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* VehicleNameText;

    UPROPERTY(meta = (BindWidget))
    UImage* ReadyIndicator;

    UPROPERTY(meta = (BindWidget))
    UImage* HostIndicator;

    UPROPERTY(meta = (BindWidget))
    UImage* ColorIndicator;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* PingText;

    UPROPERTY(meta = (BindWidget))
    UButton* KickButton;

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void SetPlayerInfo(const FLobbyPlayerInfo& InPlayerInfo, bool bIsLocalPlayer, bool bIsHostPlayer);

protected:
    UPROPERTY()
    FLobbyPlayerInfo PlayerInfo;

    UPROPERTY()
    bool bIsLocal;

    UPROPERTY()
    bool bIsHostPlayer;
};

/**
 * Vehicle list entry widget
 */
UCLASS()
class ENDLESSDRIVE_API UEndlessDriveVehicleEntry : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(meta = (BindWidget))
    UImage* VehicleThumbnail;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* VehicleNameText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* VehicleClassText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* TopSpeedText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* AccelerationText;

    UPROPERTY(meta = (BindWidget))
    UButton* SelectButton;

    UPROPERTY(meta = (BindWidget))
    UImage* SelectionHighlight;

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void SetVehicleData(const FVehicleDisplayData& InVehicleData);

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void SetSelected(bool bSelected);

protected:
    UPROPERTY()
    FVehicleDisplayData VehicleData;

    UPROPERTY()
    bool bIsSelected;
};

/**
 * Vehicle display data for UI
 */
USTRUCT(BlueprintType)
struct FVehicleDisplayData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    FString VehicleID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    FString VehicleName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    FString VehicleClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    int32 TopSpeedKmh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    float ZeroToHundredTime;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    int32 Horsepower;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    int32 TorqueNm;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    FString DriveType;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    TSoftObjectPtr<UTexture2D> ThumbnailImage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    TSoftObjectPtr<UStaticMesh> PreviewMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
    FLinearColor DefaultColor;
};

/**
 * Server list entry widget
 */
UCLASS()
class ENDLESSDRIVE_API UEndlessDriveServerEntry : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(meta = (BindWidget))
    UTextBlock* ServerNameText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* MapNameText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* PlayerCountText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* PingText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* GameModeText;

    UPROPERTY(meta = (BindWidget))
    UImage* ServerIcon;

    UPROPERTY(meta = (BindWidget))
    UButton* JoinButton;

    UFUNCTION(BlueprintCallable, Category = "Lobby|UI")
    void SetServerData(const FOnlineSessionSearchResult& InResult);

protected:
    UPROPERTY()
    FOnlineSessionSearchResult ServerResult;
};

// Delegate
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLobbyStateChanged, UEndlessDriveLobbyWidget::ELobbyUIState, NewState);