// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

using UnrealBuildTool;

public class StarWarsUE59 : ModuleRules
{
	public StarWarsUE59(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		CppStandard = CppStandardVersion.Cpp20;

		PublicIncludePaths.AddRange(
			new string[]
			{
				ModuleDirectory
			}
		);

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore",
				"EnhancedInput",
				"AIModule",
				"GameplayTasks",
				"NavigationSystem",
				"GameplayAbilities",
				"GameplayTags",
				"Niagara",
				"NiagaraCore",
				"PhysicsCore",
				"Chaos",
				"UMG",
				"Slate",
				"SlateCore",
				"CommonUI",
				"AnimGraphRuntime",
				"ControlRig",
				"PoseSearch",
				"MotionTrajectory",
				"AudioMixer",
				"MetasoundEngine",
				"MetasoundFrontend",
				"AudioExtensions",
				"Json",
				"JsonUtilities"
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"RenderCore",
				"RHI",
				"ApplicationCore"
			}
		);
	}
}
