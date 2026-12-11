@echo off
REM Endless Drive UE5 Android Build Script for Windows
REM Usage: BuildAndroid.bat [Development|Shipping] [Clean]

set PROJECT_PATH=%~dp0EndlessDrive.uproject
set UE5_PATH=C:\Program Files\Epic Games\UE_5.4\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe
set CONFIGURATION=%~1
set CLEAN=%~2

if "%CONFIGURATION%"=="" set CONFIGURATION=Shipping
if "%CLEAN%"=="" set CLEAN=false

REM Android SDK/NDK paths (adjust as needed)
set ANDROID_SDK_ROOT=%ANDROID_SDK_ROOT%
set ANDROID_NDK_ROOT=%ANDROID_NDK_ROOT%
set ANDROID_API_LEVEL=33
set MIN_SDK_VERSION=24
set TARGET_SDK_VERSION=33

echo =========================================
echo Endless Drive UE5 Android Build Script
echo =========================================
echo Configuration: %CONFIGURATION%
echo Clean: %CLEAN%
echo Android SDK: %ANDROID_SDK_ROOT%
echo Android NDK: %ANDROID_NDK_ROOT%
echo =========================================

REM Check if UE5 is installed
if not exist "%UE5_PATH%" (
    echo ERROR: UnrealBuildTool not found at %UE5_PATH%
    echo Please set UE5_PATH to your Unreal Engine 5 installation
    exit /b 1
)

REM Check Android SDK/NDK
if not defined ANDROID_SDK_ROOT (
    echo ERROR: ANDROID_SDK_ROOT environment variable not set
    exit /b 1
)
if not defined ANDROID_NDK_ROOT (
    echo ERROR: ANDROID_NDK_ROOT environment variable not set
    exit /b 1
)

if not exist "%ANDROID_SDK_ROOT%" (
    echo ERROR: Android SDK not found at %ANDROID_SDK_ROOT%
    exit /b 1
)
if not exist "%ANDROID_NDK_ROOT%" (
    echo ERROR: Android NDK not found at %ANDROID_NDK_ROOT%
    exit /b 1
)

REM Clean if requested
if /I "%CLEAN%"=="Clean" (
    echo Cleaning previous builds...
    if exist "%~dp0Binaries\Android" rmdir /s /q "%~dp0Binaries\Android"
    if exist "%~dp0Intermediate\Android" rmdir /s /q "%~dp0Intermediate\Android"
    if exist "%~dp0Saved\StagedBuilds\Android" rmdir /s /q "%~dp0Saved\StagedBuilds\Android"
    echo Clean complete.
)

REM Generate project files
echo Generating project files...
"%UE5_PATH%" -projectfiles -project="%PROJECT_PATH%" -game -engine -progress

REM Build for Android
echo Building %CONFIGURATION% for Android (ARM64)...
"%UE5_PATH%" EndlessDrive Android %CONFIGURATION% -project="%PROJECT_PATH%" -waitmutex -verbose -2022 -TargetPlatform=Android -Architecture=ARM64

if errorlevel 1 (
    echo =========================================
    echo BUILD FAILED!
    echo =========================================
    exit /b 1
)

echo =========================================
echo BUILD SUCCESSFUL!
echo =========================================

REM Package for Android
echo Packaging for Android...
set PACKAGE_DIR=%~dp0Builds\Android

REM Use RunUAT for packaging
set UE5_RUNUAT=C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\RunUAT.bat

if exist "%UE5_RUNUAT%" (
    echo Running UAT for Android packaging...
    "%UE5_RUNUAT%" BuildCookRun ^
        -project="%PROJECT_PATH%" ^
        -platform=Android ^
        -clientconfig=%CONFIGURATION% ^
        -serverconfig=%CONFIGURATION% ^
        -build ^
        -cook ^
        -compressed ^
        -pak ^
        -prereqs ^
        -stage ^
        -archive ^
        -archivedirectory="%PACKAGE_DIR%" ^
        -package ^
        -ue4exe=UnrealEditor ^
        -clean ^
        -utf8output ^
        -nocompileeditor ^
        -nop4 ^
        -targetplatform=Android ^
        -cookflavor=ASTC ^
        -buildversion=1.0.0 ^
        -packageversion=1.0.0 ^
        -distribution
) else (
    echo WARNING: RunUAT.bat not found. Skipping full packaging.
    echo APK will be in: %~dp0Binaries\Android\
)

REM Check for generated APK
for /r "%~dp0Binaries\Android" %%f in (*.apk) do (
    set APK_PATH=%%f
)
for /r "%~dp0Builds\Android" %%f in (*.apk) do (
    set APK_PATH=%%f
)

if defined APK_PATH (
    echo =========================================
    echo APK GENERATED SUCCESSFULLY!
    echo =========================================
    echo APK Location: %APK_PATH%
    for %%I in ("%APK_PATH%") do echo Size: %%~zI bytes
    
    REM Copy to workspace for easy access
    copy "%APK_PATH%" "%~dp0..\..\..\..\.zcode\workspace\draft-08927a38-cf63-493e-864d-f7d1537fc017\EndlessDrive-Android.apk" >nul
    echo Copied to workspace
) else (
    echo WARNING: APK not found in expected locations.
    echo Check: %~dp0Binaries\Android\
    echo Or: %~dp0Builds\Android\
)