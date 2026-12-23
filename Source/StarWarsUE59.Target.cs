// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class StarWarsUE59Target : TargetRules
{
	public StarWarsUE59Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("StarWarsUE59");
	}
}
