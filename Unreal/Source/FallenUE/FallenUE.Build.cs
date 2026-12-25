using UnrealBuildTool;
public class FallenUE : ModuleRules {
    public FallenUE(ReadOnlyTargetRules Target) : base(Target) {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] {"Core","CoreUObject","Engine","InputCore","ProceduralMeshComponent"});
    }
}
