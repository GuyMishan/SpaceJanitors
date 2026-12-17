using UnrealBuildTool;
public class SpaceJanitorsEditorTarget : TargetRules
{
    public SpaceJanitorsEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
        ExtraModuleNames.Add("SpaceJanitors");
    }
}
