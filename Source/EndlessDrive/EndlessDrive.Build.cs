using UnrealBuildTool;

public class EndlessDrive : ModuleRules
{
    public EndlessDrive(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "ChaosVehicles",
            "PhysicsCore",
            "Niagara",
            "Water",
            "OnlineSubsystem",
            "OnlineSubsystemSteam",
            "OnlineSubsystemNull",
            "OnlineSubsystemUtils",
            "NetCore",
            "UMG",
            "Slate",
            "SlateCore",
            "GameplayTasks",
            "AIModule",
            "NavigationSystem"
        });

        PrivateDependencyModuleNames.AddRange(new string[] {
            "RenderCore",
            "RHI",
            "Projects"
        });

        // Enable C++17 features
        CppStandard = CppStandardVersion.Cpp17;
        
        // Optimize for shipping
        if (Target.Configuration == UnrealTargetConfiguration.Shipping)
        {
            bCompileWithStats = false;
            bUseUnityBuild = true;
            bUsePCHFiles = true;
        }
    }
}