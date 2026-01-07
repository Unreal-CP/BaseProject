// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BaseProject : ModuleRules
{
	public BaseProject(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(new string[] {
			"BaseProject",
            "BaseProject/QuickStart",
        });

        PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject",
			"Engine", 
			"InputCore", 
			"EnhancedInput",
			"Http",
			"Json",
			"JsonUtilities"});
	}
}
