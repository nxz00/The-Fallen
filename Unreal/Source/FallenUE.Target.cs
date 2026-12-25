using UnrealBuildTool;
public class FallenUETarget : TargetRules {
    public FallenUETarget(TargetInfo Target) : base(Target) {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        ExtraModuleNames.Add("FallenUE");
    }
}
