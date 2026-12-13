#include "SOFSubsystemAccess.h"
#include "SOFModManager.h"
#include "SOFContentRegistry.h"
#include "SOFQuestSubsystem.h"
#include "UI/SOFUISubsystem.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

USOFModManager* FSOFSubsystemAccess::GetModManager(const UObject* WorldContext)
{
	if (!WorldContext) return nullptr;
	UWorld* World = WorldContext->GetWorld();
	if (!World) return nullptr;
	UGameInstance* GI = World->GetGameInstance();
	return GI ? GI->GetSubsystem<USOFModManager>() : nullptr;
}

USOFModManager* FSOFSubsystemAccess::GetModManager()
{
	if (GEngine && GEngine->GameViewport)
	{
		if (UWorld* World = GEngine->GameViewport->GetWorld())
		{
			if (UGameInstance* GI = World->GetGameInstance())
			{
				return GI->GetSubsystem<USOFModManager>();
			}
		}
	}
	return nullptr;
}

// Analog für die anderen Subsystems...