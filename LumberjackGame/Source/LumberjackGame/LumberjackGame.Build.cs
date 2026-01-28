using UnrealBuildTool;

public class LumberjackGame : ModuleRules {
    public LumberjackGame(ReadOnlyTargetRules Target) : base(Target) {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] { 
            "Core", 
            "CoreUObject", 
            "Engine", 
            "InputCore", 
            "EnhancedInput" 
        });

        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}
