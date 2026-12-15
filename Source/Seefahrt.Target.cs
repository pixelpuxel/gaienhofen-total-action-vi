using UnrealBuildTool;
public class SeefahrtTarget : TargetRules
{
    public SeefahrtTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("Seefahrt");
    }
}
