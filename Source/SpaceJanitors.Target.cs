using UnrealBuildTool;
public class SpaceJanitorsTarget : TargetRules
{
    public SpaceJanitorsTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
        ExtraModuleNames.Add("SpaceJanitors");
    }
}
