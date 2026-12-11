#!/bin/bash
# Endless Drive UE5 Android Build Script
# Usage: ./BuildAndroid.sh [Development|Shipping] [Clean]

set -e

PROJECT_PATH="/home/og/.gemini/antigravity/scratch/EndlessDriveUE5/EndlessDrive.uproject"
UE5_PATH="${UE5_PATH:-/home/og/UnrealEngine/Engine/Binaries/Linux/UnrealBuildTool}"
CONFIGURATION="${1:-Shipping}"
CLEAN="${2:-false}"

# Android SDK/NDK paths (adjust as needed)
ANDROID_SDK_ROOT="${ANDROID_SDK_ROOT:-/home/og/Android/Sdk}"
ANDROID_NDK_ROOT="${ANDROID_NDK_ROOT:-/home/og/Android/Sdk/ndk/25.2.9519653}"
ANDROID_API_LEVEL=33
MIN_SDK_VERSION=24
TARGET_SDK_VERSION=33

echo "========================================="
echo "Endless Drive UE5 Android Build Script"
echo "========================================="
echo "Configuration: $CONFIGURATION"
echo "Clean: $CLEAN"
echo "Android SDK: $ANDROID_SDK_ROOT"
echo "Android NDK: $ANDROID_NDK_ROOT"
echo "API Level: $ANDROID_API_LEVEL"
echo "========================================="

# Check if UE5 is installed
if [ ! -f "$UE5_PATH" ]; then
    echo "ERROR: UnrealBuildTool not found at $UE5_PATH"
    echo "Set UE5_PATH environment variable to your Unreal Engine 5 installation"
    echo "Example: export UE5_PATH=/home/og/UnrealEngine/Engine/Binaries/Linux/UnrealBuildTool"
    exit 1
fi

# Check Android SDK/NDK
if [ ! -d "$ANDROID_SDK_ROOT" ]; then
    echo "ERROR: Android SDK not found at $ANDROID_SDK_ROOT"
    echo "Set ANDROID_SDK_ROOT environment variable"
    exit 1
fi

if [ ! -d "$ANDROID_NDK_ROOT" ]; then
    echo "ERROR: Android NDK not found at $ANDROID_NDK_ROOT"
    echo "Set ANDROID_NDK_ROOT environment variable"
    exit 1
fi

export ANDROID_SDK_ROOT
export ANDROID_NDK_ROOT
export ANDROID_HOME="$ANDROID_SDK_ROOT"

# Clean if requested
if [ "$CLEAN" = "Clean" ] || [ "$CLEAN" = "clean" ]; then
    echo "Cleaning previous builds..."
    rm -rf "/home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Binaries/Android"
    rm -rf "/home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Intermediate/Android"
    rm -rf "/home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Saved/StagedBuilds/Android"
    echo "Clean complete."
fi

# Generate project files
echo "Generating project files..."
"$UE5_PATH" -projectfiles -project="$PROJECT_PATH" -game -engine -progress

# Build for Android
echo "Building $CONFIGURATION for Android (ARM64)..."
"$UE5_PATH" EndlessDrive Android "$CONFIGURATION" -project="$PROJECT_PATH" -waitmutex -verbose -2022 -TargetPlatform=Android -Architecture=ARM64

# Check build result
if [ $? -ne 0 ]; then
    echo "========================================="
    echo "BUILD FAILED!"
    echo "========================================="
    exit 1
fi

echo "========================================="
echo "BUILD SUCCESSFUL!"
echo "========================================="

# Package for Android
echo "Packaging for Android..."
PACKAGE_DIR="/home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Builds/Android"

# Use Unreal Automation Tool for packaging
UE5_AUTOMATION_TOOL="/home/og/UnrealEngine/Engine/Binaries/DotNET/UnrealBuildTool/UnrealBuildTool.exe"
if [ ! -f "$UE5_AUTOMATION_TOOL" ]; then
    # Try Linux path
    UE5_AUTOMATION_TOOL="/home/og/UnrealEngine/Engine/Binaries/Linux/UnrealBuildTool"
fi

# Use RunUAT for packaging
UE5_RUNUAT="/home/og/UnrealEngine/Engine/Build/BatchFiles/RunUAT.sh"
if [ ! -f "$UE5_RUNUAT" ]; then
    UE5_RUNUAT="/home/og/UnrealEngine/Engine/Build/BatchFiles/RunUAT.sh"
fi

if [ -f "$UE5_RUNUAT" ]; then
    echo "Running UAT for Android packaging..."
    "$UE5_RUNUAT" BuildCookRun \
        -project="$PROJECT_PATH" \
        -platform=Android \
        -clientconfig="$CONFIGURATION" \
        -serverconfig="$CONFIGURATION" \
        -build \
        -cook \
        -compressed \
        -pak \
        -prereqs \
        -stage \
        -archive \
        -archivedirectory="$PACKAGE_DIR" \
        -package \
        -ue4exe=UnrealEditor \
        -clean \
        -utf8output \
        -nocompileeditor \
        -nop4 \
        -targetplatform=Android \
        -cookflavor=ASTC \
        -buildversion=1.0.0 \
        -packageversion=1.0.0 \
        -distribution
else
    echo "WARNING: RunUAT.sh not found. Skipping full packaging."
    echo "APK will be in: /home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Binaries/Android/"
fi

# Check for generated APK
APK_PATH=$(find "/home/og/.gemini/antigravity/scratch/EndlessDriveUE5" -name "*.apk" -type f 2>/dev/null | head -1)

if [ -n "$APK_PATH" ]; then
    echo "========================================="
    echo "APK GENERATED SUCCESSFULLY!"
    echo "========================================="
    echo "APK Location: $APK_PATH"
    echo "Size: $(du -h "$APK_PATH" | cut -f1)"
    
    # Copy to workspace for easy access
    cp "$APK_PATH" "/home/og/.zcode/workspace/draft-08927a38-cf63-493e-864d-f7d1537fc017/EndlessDrive-Android.apk"
    echo "Copied to: /home/og/.zcode/workspace/draft-08927a38-cf63-493e-864d-f7d1537fc017/EndlessDrive-Android.apk"
else
    echo "WARNING: APK not found in expected locations."
    echo "Check: /home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Binaries/Android/"
    echo "Or: /home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Builds/Android/"
fi