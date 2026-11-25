// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class PapugiGame : ModuleRules
{
    public PapugiGame(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(new string[] {
            ModuleDirectory
        });

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
            "GameplayAbilities", "GameplayTags", "GameplayTasks", "PCG",
            "Slate", "SlateCore", "AIModule", "NavigationSystem", "Niagara"
        });

        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}
