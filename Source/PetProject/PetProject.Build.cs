// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class PetProject : ModuleRules
{
	public PetProject(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "CommonInput", "CommonUI", "DeveloperSettings", "FieldNotification", "ModelViewViewModel", "Slate", "SlateCore", "UMG" });

		PrivateDependencyModuleNames.AddRange(new string[] {  "AnimationCore", "GameplayAbilities", "GameplayTags", "GameplayTasks", "AIModule", "NavigationSystem", "StateTreeModule", "GameplayStateTreeModule" });

        PublicDefinitions.Add("ALLOW_LOG_FILE=1");
        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
    }
}
