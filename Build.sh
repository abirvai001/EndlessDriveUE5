#!/bin/bash
# Endless Drive UE5 Build Script
# Usage: ./Build.sh [Development|Shipping] [Windows|Linux|Mac|Android|IOS] [Clean]

set -e

PROJECT_PATH="/home/og/.gemini/antigravity/scratch/EndlessDriveUE5/EndlessDrive.uproject"
UE5_PATH="/home/og/UnrealEngine/Engine/Binaries/Linux/UnrealBuildTool"
CONFIGURATION="${1:-Development}"
PLATFORM="${2:-Linux}"
CLEAN="${3:-false}"

echo "========================================="
echo "Endless Drive UE5 Build Script"
echo "========================================="
echo "Configuration: $CONFIGURATION"
echo "Platform: $PLATFORM"
echo "Clean: $CLEAN"
echo "========================================="

# Check if UE5 is installed
if [ ! -f "$UE5_PATH" ]; then
    echo "ERROR: UnrealBuildTool not found at $UE5_PATH"
    echo "Please set UE5_PATH to your Unreal Engine 5 installation"
    exit 1
fi

# Clean if requested
if [ "$CLEAN" = "Clean" ] || [ "$CLEAN" = "clean" ]; then
    echo "Cleaning previous builds..."
    rm -rf /home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Binaries
    rm -rf /home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Intermediate
    rm -rf /home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Saved
    echo "Clean complete."
fi

# Generate project files
echo "Generating project files..."
"$UE5_PATH" -projectfiles -project="$PROJECT_PATH" -game -engine -progress

# Build the project
echo "Building $CONFIGURATION for $PLATFORM..."
"$UE5_PATH" EndlessDrive "$PLATFORM" "$CONFIGURATION" -project="$PROJECT_PATH" -waitmutex -verbose -2022

# Check build result
if [ $? -eq 0 ]; then
    echo "========================================="
    echo "BUILD SUCCESSFUL!"
    echo "========================================="
    echo "Binary location: /home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Binaries/$PLATFORM/"
else
    echo "========================================="
    echo "BUILD FAILED!"
    echo "========================================="
    exit 1
fi

# Package if Shipping
if [ "$CONFIGURATION" = "Shipping" ]; then
    echo "Packaging for $PLATFORM..."
    /home/og/UnrealEngine/Engine/Binaries/Linux/UnrealPak /home/og/.gemini/antigravity/scratch/EndlessDriveUE5/EndlessDrive.uproject -platform=$PLATFORM -configuration=Shipping -build -cook -compressed -pak -archive -archivedirectory=/home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Builds/$PLATFORM
    
    if [ $? -eq 0 ]; then
        echo "========================================="
        echo "PACKAGING COMPLETE!"
        echo "========================================="
        echo "Package location: /home/og/.gemini/antigravity/scratch/EndlessDriveUE5/Builds/$PLATFORM/"
    fi
fi