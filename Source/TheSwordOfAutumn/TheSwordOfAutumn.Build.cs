// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TheSwordOfAutumn : ModuleRules
{
	public TheSwordOfAutumn(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"TheSwordOfAutumn",
			"TheSwordOfAutumn/Variant_Platforming",
			"TheSwordOfAutumn/Variant_Combat",
			"TheSwordOfAutumn/Variant_Combat/AI",
			"TheSwordOfAutumn/Variant_SideScrolling",
			"TheSwordOfAutumn/Variant_SideScrolling/Gameplay",
			"TheSwordOfAutumn/Variant_SideScrolling/AI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
