// Copyright 2024 Endless Drive Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/SkyAtmosphere.h"
#include "Engine/SkyLight.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "EndlessDriveSkySystem.generated.h"

class UMaterialInterface;
class UTextureCube;
class UNiagaraComponent;

/**
 * Advanced sky and atmosphere system for Endless Drive
 * Features: HDR sky, dynamic time of day, weather, volumetric clouds
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ENDLESSDRIVE_API UEndlessDriveSkySystem : public UActorComponent
{
    GENERATED_BODY()

public:
    UEndlessDriveSkySystem();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    // Time Control
    UFUNCTION(BlueprintCallable, Category = "Sky|Time")
    void SetTimeOfDay(float Hours, float Minutes);

    UFUNCTION(BlueprintCallable, Category = "Sky|Time")
    void SetTimeSpeed(float SpeedMultiplier);

    UFUNCTION(BlueprintCallable, Category = "Sky|Time")
    FDateTime GetCurrentGameTime() const;

    UFUNCTION(BlueprintCallable, Category = "Sky|Time")
    void AdvanceTime(float Hours);

    // Weather Control
    UFUNCTION(BlueprintCallable, Category = "Sky|Weather")
    void SetWeather(EWeatherType WeatherType, float TransitionTime = 300.0f);

    UFUNCTION(BlueprintCallable, Category = "Sky|Weather")
    void SetWeatherIntensity(float Intensity);

    UFUNCTION(BlueprintCallable, Category = "Sky|Weather")
    void SetPrecipitation(float Amount);

    // Presets
    UFUNCTION(BlueprintCallable, Category = "Sky|Presets")
    void ApplyPreset(const FString& PresetName);

    UFUNCTION(BlueprintCallable, Category = "Sky|Presets")
    void ApplyPresetByIndex(int32 PresetIndex);

    // Sky Components Access
    UFUNCTION(BlueprintCallable, Category = "Sky|Components")
    USkyAtmosphere* GetSkyAtmosphere() const { return SkyAtmosphere; }

    UFUNCTION(BlueprintCallable, Category = "Sky|Components")
    USkyLight* GetSkyLight() const { return SkyLight; }

    UFUNCTION(BlueprintCallable, Category = "Sky|Components")
    ADirectionalLight* GetSunLight() const { return SunLight; }

    UFUNCTION(BlueprintCallable, Category = "Sky|Components")
    AExponentialHeightFog* GetFog() const { return HeightFog; }

    // Events
    UPROPERTY(BlueprintAssignable, Category = "Sky|Events")
    FOnTimeOfDayChanged OnTimeOfDayChanged;

    UPROPERTY(BlueprintAssignable, Category = "Sky|Events")
    FOnWeatherChanged OnWeatherChanged;

    UPROPERTY(BlueprintAssignable, Category = "Sky|Events")
    FOnPresetApplied OnPresetApplied;

protected:
    // Sky components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sky|Components", meta = (AllowPrivateAccess = "true"))
    USkyAtmosphere* SkyAtmosphere;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sky|Components", meta = (AllowPrivateAccess = "true"))
    USkyLight* SkyLight;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sky|Components", meta = (AllowPrivateAccess = "true"))
    ADirectionalLight* SunLight;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sky|Components", meta = (AllowPrivateAccess = "true"))
    ADirectionalLight* MoonLight;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sky|Components", meta = (AllowPrivateAccess = "true"))
    AExponentialHeightFog* HeightFog;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sky|Components", meta = (AllowPrivateAccess = "true"))
    AVolumetricCloud* VolumetricCloud;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sky|Components", meta = (AllowPrivateAccess = "true"))
    UNiagaraComponent* StarField;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sky|Components", meta = (AllowPrivateAccess = "true"))
    UNiageraComponent* PrecipitationSystem;

    // Time state
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Sky|Time", meta = (AllowPrivateAccess = "true"))
    float CurrentGameTimeHours = 12.0f;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Sky|Time", meta = (AllowPrivateAccess = "true"))
    float TimeSpeed = 60.0f; // 1 real second = 60 game seconds (1 minute)

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Sky|Time", meta = (AllowPrivateAccess = "true"))
    int32 CurrentDay = 1;

    // Weather state
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Sky|Weather", meta = (AllowPrivateAccess = "true"))
    EWeatherType CurrentWeather = EWeatherType::Clear;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Sky|Weather", meta = (AllowPrivateAccess = "true"))
    EWeatherType TargetWeather = EWeatherType::Clear;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Sky|Weather", meta = (AllowPrivateAccess = "true"))
    float WeatherIntensity = 1.0f;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Sky|Weather", meta = (AllowPrivateAccess = "true"))
    float WeatherTransitionProgress = 1.0f;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Sky|Weather", meta = (AllowPrivateAccess = "true"))
    float PrecipitationAmount = 0.0f;

    // Presets
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Presets")
    TArray<FSkyPreset> SkyPresets;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Sky|Presets", meta = (AllowPrivateAccess = "true"))
    int32 ActivePresetIndex = 0;

    // HDR Sky settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|HDR")
    TSoftObjectPtr<UTextureCube> HDRISkyTexture;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|HDR")
    float HDRIIntensity = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|HDR")
    float HDRIRotation = 0.0f;

    // Atmosphere settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Atmosphere")
    float SunMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Atmosphere")
    float MoonMultiplier = 0.1f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Atmosphere")
    float MieScattering = 0.003f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Atmosphere")
    float RayleighScattering = 0.0331f;

    // Fog settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Fog")
    float FogDensity = 0.01f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Fog")
    FLinearColor FogInscatteringColor = FLinearColor(0.6f, 0.7f, 0.8f);

    // Cloud settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Clouds")
    float CloudCoverage = 0.3f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Clouds")
    float CloudAltitude = 5000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky|Clouds")
    float CloudSpeed = 5.0f;

    // Sun/Moon position calculation
    void UpdateCelestialPositions();
    void UpdateSkyAtmosphere(float DeltaTime);
    void UpdateSkyLight(float DeltaTime);
    void UpdateFog(float DeltaTime);
    void UpdateVolumetricClouds(float DeltaTime);
    void UpdatePrecipitation(float DeltaTime);
    void UpdateWeatherTransition(float DeltaTime);

    // Color grading
    void UpdatePostProcessColorGrading();

    // Helpers
    FVector CalculateSunDirection(float Hours, float Latitude = 34.0f, float Longitude = -118.0f) const;
    FVector CalculateMoonDirection(float Hours, float Latitude = 34.0f, float Longitude = -118.0f) const;
    FLinearColor CalculateSkyColor(float SunAltitude) const;
    float CalculateExposure(float SunAltitude) const;

    // Replication
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

/**
 * Sky preset data structure
 */
USTRUCT(BlueprintType)
struct FSkyPreset
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset")
    FString PresetName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset")
    FString Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset")
    float TimeOfDay = 12.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset")
    EWeatherType Weather = EWeatherType::Clear;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset")
    float WeatherIntensity = 1.0f;

    // Atmosphere
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Atmosphere")
    float SunMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Atmosphere")
    float MieScattering = 0.003f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Atmosphere")
    float RayleighScattering = 0.0331f;

    // Colors
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Colors")
    FLinearColor SunColor = FLinearColor(1.0f, 0.95f, 0.85f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Colors")
    FLinearColor SkyZenith = FLinearColor(0.2f, 0.5f, 0.9f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Colors")
    FLinearColor SkyHorizon = FLinearColor(0.6f, 0.8f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Colors")
    FLinearColor FogColor = FLinearColor(0.6f, 0.7f, 0.8f);

    // Fog
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Fog")
    float FogDensity = 0.01f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Fog")
    float FogStartDistance = 1000.0f;

    // Clouds
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Clouds")
    float CloudCoverage = 0.3f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Clouds")
    float CloudOpacity = 0.7f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Clouds")
    FLinearColor CloudColor = FLinearColor(1.0f, 1.0f, 1.0f);

    // Lighting
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Lighting")
    float SunIntensity = 100000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Lighting")
    float MoonIntensity = 5000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Lighting")
    FLinearColor AmbientColor = FLinearColor(0.1f, 0.15f, 0.2f);

    // Exposure
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Exposure")
    float MinExposure = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Exposure")
    float MaxExposure = 2.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|Exposure")
    float ExposureCompensation = 0.0f;

    // Post Process
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|PostProcess")
    float Temperature = 6500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|PostProcess")
    float Tint = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|PostProcess")
    float Contrast = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|PostProcess")
    float Saturation = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|PostProcess")
    float Gamma = 2.2f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|PostProcess")
    float VignetteIntensity = 0.3f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|PostProcess")
    float FilmGrainIntensity = 0.02f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset|PostProcess")
    float ChromaticAberration = 0.0f;
};

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimeOfDayChanged, float, GameTimeHours);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWeatherChanged, EWeatherType, OldWeather, EWeatherType, NewWeather);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPresetApplied, int32, PresetIndex);