@echo off
REM Endless Drive UE5 Build Script for Windows
REM Usage: Build.bat [Development|Shipping] [Windows|Linux|Mac|Android|IOS] [Clean]

set PROJECT_PATH=%~dp0EndlessDrive.uproject
set UE5_PATH=C:\Program Files\Epic Games\UE_5.4\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe
set CONFIGURATION=%~1
set PLATFORM=%~2
set CLEAN=%~3

if "%CONFIGURATION%"=="" set CONFIGURATION=Development
if "%PLATFORM%"=="" set PLATFORM=Win64
if "%CLEAN%"=="" set CLEAN=false

echo =========================================
echo Endless Drive UE5 Build Script
echo =========================================
echo Configuration: %CONFIGURATION%
echo Platform: %PLATFORM%
echo Clean: %CLEAN%
echo =========================================

REM Check if UE5 is installed
if not exist "%UE5_PATH%" (
    echo ERROR: UnrealBuildTool not found at %UE5_PATH%
    echo Please set UE5_PATH to your Unreal Engine 5 installation
    exit /b 1
)

REM Clean if requested
if /I "%CLEAN%"=="Clean" (
    echo Cleaning previous builds...
    if exist "%~dp0Binaries" rmdir /s /q "%~dp0Binaries"
    if exist "%~dp0Intermediate" rmdir /s /q "%~dp0Intermediate"
    if exist "%~dp0Saved" rmdir /s /q "%~dp0Saved"
    echo Clean complete.
)

REM Generate project files
echo Generating project files...
"%UE5_PATH%" -projectfiles -project="%PROJECT_PATH%" -game -engine -progress

REM Build the project
echo Building %CONFIGURATION% for %PLATFORM%...
"%UE5_PATH%" EndlessDrive %PLATFORM% %CONFIGURATION% -project="%PROJECT_PATH%" -waitmutex -verbose -2022

if errorlevel 1 (
    echo =========================================
    echo BUILD FAILED!
    echo =========================================
    exit /b 1
)

echo =========================================
echo BUILD SUCCESSFUL!
echo =========================================
echo Binary location: %~dp0Binaries\%PLATFORM%\

REM Package if Shipping
if /I "%CONFIGURATION%"=="Shipping" (
    echo Packaging for %PLATFORM%...
    "C:\Program Files\Epic Games\UE_5.4\Engine\Binaries\DotNET\UnrealPak\UnrealPak.exe" "%PROJECT_PATH%" -platform=%PLATFORM% -configuration=Shipping -build -cook -compressed -pak -archive -archivedirectory=%~dp0Builds\%PLATFORM%
    
    if errorlevel 1 (
        echo =========================================
        echo PACKAGING FAILED!
        echo =========================================
        exit /b 1
    )
    
    echo =========================================
    echo PACKAGING COMPLETE!
    echo =========================================
    echo Package location: %~dp0Builds\%PLATFORM%\
)