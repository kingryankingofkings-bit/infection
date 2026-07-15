// Willpower editor target. NEW OUTPUT (Batch 1).
using UnrealBuildTool;
using System.Collections.Generic;

public class WillpowerEditorTarget : TargetRules
{
	public WillpowerEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("Willpower");
	}
}
