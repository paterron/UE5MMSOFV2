#pragma once

#include "CoreMinimal.h"
#include "SOFModManager.h"

class USOFModManager;
class USOFContentRegistry;
class USOFQuestSubsystem;
class USOFUISubsystem;
// weitere Subsystems hier

class SPACEOPERAFRAMEWORK_API FSOFSubsystemAccess
{
public:
	static USOFModManager* GetModManager(const UObject* WorldContext);
	static USOFContentRegistry* GetContentRegistry(const UObject* WorldContext);
	static USOFQuestSubsystem* GetQuestSubsystem(const UObject* WorldContext);
	static USOFUISubsystem* GetUISubsystem(const UObject* WorldContext);

	// Optional: ohne WorldContext, wenn du sicher bist
	static USOFModManager* GetModManager();
};