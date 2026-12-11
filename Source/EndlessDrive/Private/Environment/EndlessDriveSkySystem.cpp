// Copyright 2024 Endless Drive Team. All Rights Reserved.

#include "Environment/EndlessDriveSkySystem.h"
#include "Engine/SkyAtmosphere.h"
#include "Engine/SkyLight.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/VolumetricCloud.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

UEndlessDriveSkySystem::UEndlessDriveSkySystem()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.1f;
    SetIsReplicatedByDefault(true);
}

void UEndlessDriveSkySystem::BeginPlay()
{
    Super::BeginPlay();

    // Find or create sky components
    AActor* Owner = GetOwner();
    if (!Owner) return;

    // Find existing components
    SkyAtmosphere = Owner->FindComponentByClass<USkyAtmosphere>();
    SkyLight = Owner->FindComponentByClass<USkyLight>();
    
    TArray<AActor*> Lights;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADirectionalLight::StaticClass(), Lights);
    for (AActor* Light : Lights)
    {
        ADirectionalLight* DirLight = Cast<ADirectionalLight>(Light);
        if (DirLight)
        {
            if (DirLight->LightType == LightType_Dir && DirLight->GetActorLabel().Contains(TEXT("Sun")))
            {
                SunLight = DirLight;
            }
            else if (DirLight->LightType == LightType_Dir && DirLight->GetActorLabel().Contains(TEXT("Moon")))
            {
                MoonLight = DirLight;
            }
            else if (!SunLight)
            {
                SunLight = DirLight;
            }
        }
    }

    HeightFog = Owner->FindComponentByClass<UExponentialHeightFog>();
    VolumetricCloud = Owner->FindComponentByClass<AVolumetricCloud>();

    // Initialize presets if empty
    if (SkyPresets.Num() == 0)
    {
        InitializeDefaultPresets();
    }

    // Apply initial preset
    if (SkyPresets.IsValidIndex(ActivePresetIndex))
    {
        ApplyPresetByIndex(ActivePresetIndex);
    }
    else
    {
        ApplyDefaultSettings();
    }

    // Update celestial positions
    UpdateCelestialPositions();
}

void UEndlessDriveSkySystem::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!GetWorld()) return;

    // Update game time
    float RealDeltaTime = DeltaTime * TimeSpeed;
    CurrentGameTimeHours += RealDeltaTime / 3600.0f;

    // Handle day rollover
    if (CurrentGameTimeHours >= 24.0f)
    {
        CurrentGameTimeHours -= 24.0f;
        CurrentDay++;
    }

    // Update celestial positions
    UpdateCelestialPositions();

    // Update sky components
    UpdateSkyAtmosphere(DeltaTime);
    UpdateSkyLight(DeltaTime);
    UpdateFog(DeltaTime);
    UpdateVolumetricClouds(DeltaTime);
    UpdatePrecipitation(DeltaTime);
    UpdateWeatherTransition(DeltaTime);

    // Broadcast time change
    OnTimeOfDayChanged.Broadcast(CurrentGameTimeHours);
}

void UEndlessDriveSkySystem::UpdateCelestialPositions()
{
    if (SunLight)
    {
        FVector SunDir = CalculateSunDirection(CurrentGameTimeHours);
        SunLight->SetActorRotation(SunDir.Rotation());
        SunLight->SetIntensity(FMath::Max(0.0f, SunDir.Z) * 100000.0f * SunMultiplier);
    }

    if (MoonLight)
    {
        FVector MoonDir = CalculateMoonDirection(CurrentGameTimeHours);
        MoonLight->SetActorRotation(MoonDir.Rotation());
        MoonLight->SetIntensity(FMath::Max(0.0f, MoonDir.Z) * 5000.0f * MoonMultiplier);
    }
}

FVector UEndlessDriveSkySystem::CalculateSunDirection(float Hours, float Latitude, float Longitude) const
{
    // Simplified sun position calculation
    float SolarTime = Hours + Longitude / 15.0f;
    float HourAngle = (SolarTime - 12.0f) * 15.0f * PI / 180.0f;
    float Declination = -23.44f * cos(2.0f * PI * (CurrentDay + 10.0f) / 365.0f) * PI / 180.0f;
    float LatRad = Latitude * PI / 180.0f;

    float SinAlt = sin(Declination) * sin(LatRad) + cos(Declination) * cos(LatRad) * cos(HourAngle);
    float Altitude = asin(SinAlt);
    float Azimuth = atan2(sin(HourAngle), cos(HourAngle) * sin(LatRad) - tan(Declination) * cos(LatRad));

    float x = cos(Altitude) * sin(Azimuth);
    float y = cos(Altitude) * cos(Azimuth);
    float z = sin(Altitude);

    return FVector(x, y, z).GetSafeNormal();
}

FVector UEndlessDriveSkySystem::CalculateMoonDirection(float Hours, float Latitude, float Longitude) const
{
    // Moon is roughly opposite to sun with some offset
    FVector SunDir = CalculateSunDirection(Hours, Latitude, Longitude);
    FVector MoonDir = -SunDir;
    MoonDir.Z += 0.2f; // Slightly higher
    return MoonDir.GetSafeNormal();
}

void UEndlessDriveSkySystem::UpdateSkyAtmosphere(float DeltaTime)
{
    if (!SkyAtmosphere) return;

    // Update atmosphere parameters based on time of day
    float SunAltitude = SunLight ? SunLight->GetActorForwardVector().Z : 0.0f;
    
    // Mie scattering - more during sunrise/sunset
    float MieMultiplier = 1.0f + 2.0f * exp(-FMath::Abs(SunAltitude - 0.1f) * 10.0f);
    SkyAtmosphere->MieScattering = MieScattering * MieMultiplier;
    
    // Rayleigh scattering - changes with sun angle
    SkyAtmosphere->RayleighScattering = RayleighScattering * FMath::Lerp(0.5f, 1.5f, FMath::Clamp(SunAltitude * 2.0f, 0.0f, 1.0f));
}

void UEndlessDriveSkySystem::UpdateSkyLight(float DeltaTime)
{
    if (!SkyLight) return;

    float SunAltitude = SunLight ? SunLight->GetActorForwardVector().Z : 0.0f;
    
    // Update sky light intensity and color based on sun position
    if (SunAltitude > 0.0f)
    {
        SkyLight->Intensity = FMath::Lerp(0.1f, 1.0f, SunAltitude) * SunMultiplier;
        SkyLight->LightColor = FLinearColor(1.0f, 0.95f, 0.85f);
    }
    else
    {
        SkyLight->Intensity = 0.05f * MoonMultiplier;
        SkyLight->LightColor = FLinearColor(0.6f, 0.65f, 0.8f);
    }

    SkyLight->RecaptureSky();
}

void UEndlessDriveSkySystem::UpdateFog(float DeltaTime)
{
    if (!HeightFog) return;

    float SunAltitude = SunLight ? SunLight->GetActorForwardVector().Z : 0.0f;
    
    // Fog density increases at night
    float FogMultiplier = FMath::Lerp(1.0f, 3.0f, 1.0f - FMath::Clamp(SunAltitude, 0.0f, 1.0f));
    HeightFog->FogDensity = FogDensity * FogMultiplier * WeatherIntensity;

    // Fog color shifts with time
    if (SunAltitude > 0.1f)
    {
        HeightFog->FogInscatteringColor = FLinearColor(0.6f, 0.7f, 0.85f);
    }
    else if (SunAltitude > -0.1f)
    {
        // Sunrise/sunset - orange fog
        HeightFog->FogInscatteringColor = FLinearColor(1.0f, 0.5f, 0.2f);
    }
    else
    {
        // Night - dark blue fog
        HeightFog->FogInscatteringColor = FLinearColor(0.1f, 0.15f, 0.3f);
    }
}

void UEndlessDriveSkySystem::UpdateVolumetricClouds(float DeltaTime)
{
    if (!VolumetricCloud) return;

    // Update cloud coverage and opacity based on weather
    switch (CurrentWeather)
    {
        case EWeatherType::Clear:
            VolumetricCloud->SetCloudCoverage(0.1f);
            break;
        case EWeatherType::FewClouds:
            VolumetricCloud->SetCloudCoverage(0.3f);
            break;
        case EWeatherType::Overcast:
            VolumetricCloud->SetCloudCoverage(0.9f);
            break;
        case EWeatherType::LightRain:
        case EWeatherType::HeavyRain:
        case EWeatherType::Thunderstorm:
            VolumetricCloud->SetCloudCoverage(1.0f);
            break;
        case EWeatherType::Fog:
            VolumetricCloud->SetCloudCoverage(0.0f);
            break;
    }
}

void UEndlessDriveSkySystem::UpdatePrecipitation(float DeltaTime)
{
    if (!PrecipitationSystem) return;

    float PrecipIntensity = 0.0f;
    
    switch (CurrentWeather)
    {
        case EWeatherType::LightRain:
            PrecipIntensity = 0.3f * WeatherIntensity;
            break;
        case EWeatherType::HeavyRain:
            PrecipIntensity = 0.8f * WeatherIntensity;
            break;
        case EWeatherType::Thunderstorm:
            PrecipIntensity = 1.0f * WeatherIntensity;
            break;
        case EWeatherType::Snow:
            PrecipIntensity = 0.5f * WeatherIntensity;
            break;
    }

    PrecipitationAmount = FMath::FInterpTo(PrecipitationAmount, PrecipIntensity, DeltaTime, 2.0f);
    
    if (PrecipitationAmount > 0.01f)
    {
        PrecipitationSystem->SetFloatParameter(TEXT("Intensity"), PrecipitationAmount);
        PrecipitationSystem->Activate();
    }
    else
    {
        PrecipitationSystem->Deactivate();
    }
}

void UEndlessDriveSkySystem::UpdateWeatherTransition(float DeltaTime)
{
    if (CurrentWeather != TargetWeather)
    {
        WeatherTransitionProgress += DeltaTime / 300.0f; // 5 minute transition
        WeatherTransitionProgress = FMath::Clamp(WeatherTransitionProgress, 0.0f, 1.0f);
        
        if (WeatherTransitionProgress >= 1.0f)
        {
            CurrentWeather = TargetWeather;
            WeatherTransitionProgress = 1.0f;
            OnWeatherChanged.Broadcast(CurrentWeather, TargetWeather);
        }
    }
}

void UEndlessDriveSkySystem::SetTimeOfDay(float Hours, float Minutes)
{
    CurrentGameTimeHours = FMath::Fmod(Hours + Minutes / 60.0f, 24.0f);
    UpdateCelestialPositions();
}

void UEndlessDriveSkySystem::SetTimeSpeed(float SpeedMultiplier)
{
    TimeSpeed = FMath::Max(0.0f, SpeedMultiplier);
}

FDateTime UEndlessDriveSkySystem::GetCurrentGameTime() const
{
    int32 Hours = FMath::FloorToInt(CurrentGameTimeHours);
    int32 Minutes = FMath::FloorToInt((CurrentGameTimeHours - Hours) * 60.0f);
    int32 Seconds = FMath::FloorToInt((CurrentGameTimeHours - Hours - Minutes / 60.0f) * 3600.0f);
    
    return FDateTime(2024, 1, CurrentDay, Hours, Minutes, Seconds);
}

void UEndlessDriveSkySystem::AdvanceTime(float Hours)
{
    CurrentGameTimeHours += Hours;
    if (CurrentGameTimeHours >= 24.0f)
    {
        CurrentGameTimeHours -= 24.0f;
        CurrentDay++;
    }
    UpdateCelestialPositions();
}

void UEndlessDriveSkySystem::SetWeather(EWeatherType WeatherType, float TransitionTime)
{
    TargetWeather = WeatherType;
    WeatherTransitionProgress = 0.0f;
}

void UEndlessDriveSkySystem::SetWeatherIntensity(float Intensity)
{
    WeatherIntensity = FMath::Clamp(Intensity, 0.0f, 2.0f);
}

void UEndlessDriveSkySystem::SetPrecipitation(float Amount)
{
    PrecipitationAmount = FMath::Clamp(Amount, 0.0f, 1.0f);
}

void UEndlessDriveSkySystem::ApplyPreset(const FString& PresetName)
{
    for (int32 i = 0; i < SkyPresets.Num(); i++)
    {
        if (SkyPresets[i].PresetName == PresetName)
        {
            ApplyPresetByIndex(i);
            return;
        }
    }
}

void UEndlessDriveSkySystem::ApplyPresetByIndex(int32 PresetIndex)
{
    if (!SkyPresets.IsValidIndex(PresetIndex)) return;

    const FSkyPreset& Preset = SkyPresets[PresetIndex];
    ActivePresetIndex = PresetIndex;

    // Apply time
    SetTimeOfDay(Preset.TimeOfDay, 0.0f);

    // Apply weather
    TargetWeather = Preset.Weather;
    WeatherIntensity = Preset.WeatherIntensity;
    WeatherTransitionProgress = 1.0f;
    CurrentWeather = Preset.Weather;

    // Apply atmosphere
    SunMultiplier = Preset.SunMultiplier;
    MieScattering = Preset.MieScattering;
    RayleighScattering = Preset.RayleighScattering;

    // Apply colors
    if (SunLight)
    {
        SunLight->LightColor = Preset.SunColor;
        SunLight->Intensity = Preset.SunIntensity;
    }

    if (MoonLight)
    {
        MoonLight->Intensity = Preset.MoonIntensity;
    }

    // Apply fog
    FogDensity = Preset.FogDensity;
    if (HeightFog)
    {
        HeightFog->FogDensity = Preset.FogDensity;
        HeightFog->FogInscatteringColor = Preset.FogColor;
    }

    // Apply clouds
    if (VolumetricCloud)
    {
        VolumetricCloud->SetCloudCoverage(Preset.CloudCoverage);
    }

    // Apply exposure
    // This would be applied to post-process volume

    OnPresetApplied.Broadcast(PresetIndex);
}

void UEndlessDriveSkySystem::InitializeDefaultPresets()
{
    // Morning Clear
    FSkyPreset Morning;
    Morning.PresetName = TEXT("Morning Clear");
    Morning.Description = TEXT("Crisp morning with clear skies");
    Morning.TimeOfDay = 8.0f;
    Morning.Weather = EWeatherType::Clear;
    Morning.SunMultiplier = 1.0f;
    Morning.MieScattering = 0.002f;
    Morning.RayleighScattering = 0.035f;
    Morning.SunColor = FLinearColor(1.0f, 0.9f, 0.7f);
    Morning.SkyZenith = FLinearColor(0.2f, 0.5f, 0.9f);
    Morning.SkyHorizon = FLinearColor(0.8f, 0.9f, 1.0f);
    Morning.FogColor = FLinearColor(0.7f, 0.8f, 0.95f);
    Morning.FogDensity = 0.005f;
    Morning.CloudCoverage = 0.1f;
    Morning.SunIntensity = 80000.0f;
    Morning.AmbientColor = FLinearColor(0.2f, 0.3f, 0.5f);
    SkyPresets.Add(Morning);

    // Noon Clear
    FSkyPreset Noon;
    Noon.PresetName = TEXT("Noon Clear");
    Noon.Description = TEXT("Bright midday sun");
    Noon.TimeOfDay = 12.0f;
    Noon.Weather = EWeatherType::Clear;
    Noon.SunMultiplier = 1.2f;
    Noon.MieScattering = 0.003f;
    Noon.RayleighScattering = 0.0331f;
    Noon.SunColor = FLinearColor(1.0f, 1.0f, 0.95f);
    Noon.SkyZenith = FLinearColor(0.15f, 0.4f, 0.85f);
    Noon.SkyHorizon = FLinearColor(0.6f, 0.8f, 1.0f);
    Noon.FogColor = FLinearColor(0.6f, 0.7f, 0.85f);
    Noon.FogDensity = 0.01f;
    Noon.CloudCoverage = 0.15f;
    Noon.SunIntensity = 120000.0f;
    Noon.AmbientColor = FLinearColor(0.3f, 0.4f, 0.5f);
    SkyPresets.Add(Noon);

    // Golden Hour
    FSkyPreset GoldenHour;
    GoldenHour.PresetName = TEXT("Golden Hour");
    GoldenHour.Description = TEXT("Warm sunset lighting");
    GoldenHour.TimeOfDay = 18.5f;
    GoldenHour.Weather = EWeatherType::Clear;
    GoldenHour.SunMultiplier = 0.8f;
    GoldenHour.MieScattering = 0.008f;
    GoldenHour.RayleighScattering = 0.04f;
    GoldenHour.SunColor = FLinearColor(1.0f, 0.6f, 0.2f);
    GoldenHour.SkyZenith = FLinearColor(0.4f, 0.2f, 0.1f);
    GoldenHour.SkyHorizon = FLinearColor(1.0f, 0.5f, 0.1f);
    GoldenHour.FogColor = FLinearColor(1.0f, 0.5f, 0.2f);
    GoldenHour.FogDensity = 0.015f;
    GoldenHour.CloudCoverage = 0.3f;
    GoldenHour.SunIntensity = 50000.0f;
    GoldenHour.AmbientColor = FLinearColor(0.5f, 0.3f, 0.1f);
    SkyPresets.Add(GoldenHour);

    // Night Clear
    FSkyPreset Night;
    Night.PresetName = TEXT("Night Clear");
    Night.Description = TEXT("Starry night with moonlight");
    Night.TimeOfDay = 23.0f;
    Night.Weather = EWeatherType::Clear;
    Night.SunMultiplier = 0.0f;
    Night.MieScattering = 0.001f;
    Night.RayleighScattering = 0.02f;
    Night.SunColor = FLinearColor(0.2f, 0.2f, 0.3f);
    Night.SkyZenith = FLinearColor(0.02f, 0.02f, 0.05f);
    Night.SkyHorizon = FLinearColor(0.05f, 0.05f, 0.1f);
    Night.FogColor = FLinearColor(0.05f, 0.05f, 0.1f);
    Night.FogDensity = 0.02f;
    Night.CloudCoverage = 0.1f;
    Night.SunIntensity = 0.0f;
    Night.MoonIntensity = 5000.0f;
    Night.AmbientColor = FLinearColor(0.02f, 0.02f, 0.05f);
    SkyPresets.Add(Night);

    // Rain
    FSkyPreset Rain;
    Rain.PresetName = TEXT("Rainy");
    Rain.Description = TEXT("Overcast with rain");
    Rain.TimeOfDay = 14.0f;
    Rain.Weather = EWeatherType::LightRain;
    Rain.WeatherIntensity = 0.6f;
    Rain.SunMultiplier = 0.3f;
    Rain.MieScattering = 0.01f;
    Rain.RayleighScattering = 0.03f;
    Rain.SunColor = FLinearColor(0.7f, 0.7f, 0.8f);
    Rain.SkyZenith = FLinearColor(0.3f, 0.35f, 0.4f);
    Rain.SkyHorizon = FLinearColor(0.5f, 0.5f, 0.55f);
    Rain.FogColor = FLinearColor(0.4f, 0.45f, 0.5f);
    Rain.FogDensity = 0.03f;
    Rain.CloudCoverage = 0.9f;
    Rain.SunIntensity = 20000.0f;
    Rain.AmbientColor = FLinearColor(0.2f, 0.2f, 0.25f);
    SkyPresets.Add(Rain);

    ActivePresetIndex = 1; // Default to Noon
}

void UEndlessDriveSkySystem::ApplyDefaultSettings()
{
    if (SkyPresets.IsValidIndex(ActivePresetIndex))
    {
        ApplyPresetByIndex(ActivePresetIndex);
    }
}

void UEndlessDriveSkySystem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(UEndlessDriveSkySystem, CurrentGameTimeHours);
    DOREPLIFETIME(UEndlessDriveSkySystem, TimeSpeed);
    DOREPLIFETIME(UEndlessDriveSkySystem, CurrentDay);
    DOREPLIFETIME(UEndlessDriveSkySystem, CurrentWeather);
    DOREPLIFETIME(UEndlessDriveSkySystem, TargetWeather);
    DOREPLIFETIME(UEndlessDriveSkySystem, WeatherIntensity);
    DOREPLIFETIME(UEndlessDriveSkySystem, WeatherTransitionProgress);
    DOREPLIFETIME(UEndlessDriveSkySystem, PrecipitationAmount);
    DOREPLIFETIME(UEndlessDriveSkySystem, ActivePresetIndex);
}