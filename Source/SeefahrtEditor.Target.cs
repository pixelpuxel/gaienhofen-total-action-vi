using UnrealBuildTool;
public class SeefahrtEditorTarget : TargetRules
{
    public SeefahrtEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("Seefahrt");
    }
}
