// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class SpaceOperaFramework : ModuleRules
{
    public SpaceOperaFramework(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "PakFile",
            "Json",
            "JsonUtilities",
            "AssetRegistry"
            
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "Slate",
            "SlateCore",
            "UMG"
        });
    }
}