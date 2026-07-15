// Willpower game target. NEW OUTPUT (Batch 1).
using UnrealBuildTool;
using System.Collections.Generic;

public class WillpowerTarget : TargetRules
{
	public WillpowerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("Willpower");
	}
}
