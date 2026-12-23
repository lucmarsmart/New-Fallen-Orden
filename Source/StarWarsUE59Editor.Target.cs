// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class StarWarsUE59EditorTarget : TargetRules
{
	public StarWarsUE59EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("StarWarsUE59");
	}
}
