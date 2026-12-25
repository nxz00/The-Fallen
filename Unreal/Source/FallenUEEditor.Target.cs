using UnrealBuildTool;
public class FallenUEEditorTarget : TargetRules {
    public FallenUEEditorTarget(TargetInfo Target) : base(Target) {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        ExtraModuleNames.Add("FallenUE");
    }
}
