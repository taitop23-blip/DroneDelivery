using UnrealBuildTool;
using System.IO;

public class HW06 : ModuleRules
{
    public HW06(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "NavigationSystem",
            "UMG",
            "AIModule",      
			"GameplayTasks"   
		});

        PrivateDependencyModuleNames.AddRange(new string[] {
            "Slate",
            "SlateCore"
        });

        PublicIncludePaths.AddRange(
            new string[] {
                ModuleDirectory,
                Path.Combine(ModuleDirectory, "Actor"),
                Path.Combine(ModuleDirectory, "Components"),  
				Path.Combine(ModuleDirectory, "Framework"),
                Path.Combine(ModuleDirectory, "Framework/AI"),
				Path.Combine(ModuleDirectory, "Pawn"),
                Path.Combine(ModuleDirectory, "TriggerBox"),
                Path.Combine(ModuleDirectory, "UI")
            }
        );
    }
}