# Endless Drive - Unreal Engine 5

![Endless Drive](https://img.shields.io/badge/Unreal%20Engine-5.4-blue)
![Platform](https://img.shields.io/badge/Platform-Android%20%7C%20Windows%20%7C%20Linux%20%7C%20Mac-lightgrey)
![Build](https://img.shields.io/badge/Build-CI%2FCD-green)
![License](https://img.shields.io/badge/License-Proprietary-red)

A next-generation open-world racing game built in Unreal Engine 5 featuring realistic car physics, HDR sky system, procedural environments, and multiplayer support.

## 🎮 Features

### 🚗 **8 Hypercars with Realistic Physics**
| Vehicle | Inspired By | Top Speed | Power |
|---------|-------------|-----------|-------|
| **Corvette C8 Stingray** | Chevrolet Corvette C8 | 312 km/h | 495 HP |
| Hyperion X1 | McLaren P1 | 350 km/h | 903 HP |
| Vultur SVJ | Lamborghini Aventador SVJ | 355 km/h | 770 HP |
| Ferrata Stradale | Ferrari SF90 | 340 km/h | 986 HP |
| Pfeil GT3 RS | Porsche 911 GT3 RS | 312 km/h | 518 HP |
| Regera Absolute | Koenigsegg Regera | 440 km/h | 1500 HP |
| Inferno R/T | Dodge Challenger Hellcat | 265 km/h | 717 HP |
| Apex SVR | Range Rover Sport SVR | 280 km/h | 575 HP |

- **Chaos Vehicle Physics** with custom simulation
- Detailed engine torque curves, gear ratios, suspension
- Active aerodynamics, tire temperature/wear simulation
- 4 camera modes: Chase, Hood, Cinematic, Drone

### 🌤️ **HDR Sky & Dynamic Weather**
- **Celestial calculations** for accurate sun/moon position
- **6 weather types**: Clear, Clouds, Rain, Thunderstorm, Fog, Snow
- **5 sky presets**: Morning, Noon, Golden Hour, Night, Storm
- Volumetric clouds, exponential fog, precipitation particles
- Post-process color grading (exposure, contrast, film grain)

### 🛣️ **Procedural Infinite Highway**
- Spline-based coastal road generation (200+ km)
- Coastal curves with elevation changes
- Instanced scenery: trees, rocks, grass, flowers, streetlights
- AI traffic system with lane management
- Guardrails, shoulders, dynamic LOD

### 🏁 **Multiplayer Lobby (8 Players)**
- Steam/LAN session management
- Server browser with ping
- Vehicle selection + color picker
- Ready system + host settings
- Seamless travel to gameplay

## 🚀 Quick Start

### Prerequisites
- **Unreal Engine 5.4+** with Android platform support
- **Android SDK** (API 33) + **NDK r25c+**
- **Java 17** (Temurin/OpenJDK)
- **Git LFS** for large assets

### Building

#### Linux/macOS
```bash
# Set environment variables
export UE5_PATH=/path/to/UnrealEngine/Engine/Binaries/Linux/UnrealBuildTool
export ANDROID_SDK_ROOT=$HOME/Android/Sdk
export ANDROID_NDK_ROOT=$HOME/Android/Sdk/ndk/25.2.9519653
export JAVA_HOME=/usr/lib/jvm/java-17-openjdk

# Build
chmod +x BuildAndroid.sh
./BuildAndroid.sh Shipping
```

#### Windows
```cmd
set UE5_PATH=C:\Program Files\Epic Games\UE_5.4\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe
set ANDROID_SDK_ROOT=%USERPROFILE%\AppData\Local\Android\Sdk
set ANDROID_NDK_ROOT=%USERPROFILE%\AppData\Local\Android\Sdk\ndk\25.2.9519653

BuildAndroid.bat Shipping
```

### GitHub Actions CI/CD
The repository includes a workflow for automated builds:
```yaml
# .github/workflows/android-build.yml
# Triggers on push, PR, tags, and manual dispatch
# Builds both Development and Shipping configurations
# Uploads APK as artifact, creates GitHub Release on tag
```

## 📁 Project Structure
```
EndlessDriveUE5/
├── Config/                    # Engine & game configuration
│   ├── DefaultEngine.ini
│   └── DefaultGame.ini
├── Source/EndlessDrive/       # C++ Source
│   ├── Public/
│   │   ├── Core/              # GameInstance, GameMode
│   │   ├── Vehicle/           # Chaos vehicle classes
│   │   ├── Lobby/             # Multiplayer lobby
│   │   ├── Environment/       # Sky, road, weather
│   │   └── UI/                # Lobby widgets
│   └── Private/               # Implementations
├── Content/                   # Assets
│   ├── Vehicles/
│   │   └── CorvetteStingray/  # GLTF import + configs
│   ├── Maps/
│   ├── Materials/
│   └── Effects/
├── BuildAndroid.sh            # Linux/macOS build script
├── BuildAndroid.bat           # Windows build script
├── Build.sh/.bat              # Desktop build scripts
└── EndlessDrive.uproject
```

## 🔧 Configuration

### Android (Config/DefaultEngine.ini)
- ARM64 architecture with ASTC texture compression
- Minimum SDK 24, Target SDK 33
- OpenGL ES 3.2 / Vulkan support
- Landscape orientation, fullscreen

### Graphics Quality Presets
| Preset | Shadows | Post-Process | Textures | Effects |
|--------|---------|--------------|----------|---------|
| Low | Off | Minimal | Low | Low |
| Medium | On | Medium | Medium | Medium |
| High | On | High | High | High |
| Ultra | On | Ultra | Ultra | Ultra |
| Cinematic | RT | Full | 4K | Max |

## 🎮 Controls
| Action | Keyboard | Gamepad |
|--------|----------|---------|
| Throttle | W / ↑ | RT / ↑ |
| Brake | S / ↓ | LT / ↓ |
| Steer | A/D / ←/→ | Left Stick |
| Handbrake | Space | RB |
| Shift Up | E | X |
| Shift Down | Q | Y |
| Camera | C | D-Pad Up |
| Horn | H | D-Pad Down |
| Cruise | C | D-Pad Right |

## 📱 Installation
1. Enable "Install Unknown Apps" in Android settings
2. Transfer `EndlessDrive.apk` to device
3. Install and launch
4. Grant storage permissions if prompted

## 🤝 Contributing
This is a proprietary project. For internal development:
1. Create feature branch from `develop`
2. Make changes with descriptive commits
3. Submit PR with description
4. Pass CI checks (build + basic tests)

## 📄 License
Proprietary - Endless Drive Team. All rights reserved.

## 🙏 Acknowledgments
- **Unreal Engine 5** by Epic Games
- **Chaos Physics** for vehicle simulation
- **Corvette C8 Stingray** model (imported GLTF)
- **Epic Games** for UE5 templates and documentation

---

**Built with ❤️ using Unreal Engine 5**