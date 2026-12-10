#include "DATA/SOFInteractableNpc.h"
#include "SOFQuestSubsystem.h"
#include "SOFModManager.h"
#include "SOFContentRegistry.h"
#include "DATA/SOFNpcDefinition.h"
#include "GameFramework/PlayerController.h"
#include "Engine/GameInstance.h"

ASOFInteractableNpc::ASOFInteractableNpc()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASOFInteractableNpc::BeginPlay()
{
	Super::BeginPlay();
}

void ASOFInteractableNpc::Interact(APlayerController* InteractingPlayer)
{
	if (!InteractingPlayer || NpcId.IsNone())
	{
		return;
	}

	UGameInstance* GI = GetGameInstance();
	if (!GI)
	{
		return;
	}

	USOFQuestSubsystem* QuestSys = GI->GetSubsystem<USOFQuestSubsystem>();
	USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>();

	if (!QuestSys || !ModManager || !ModManager->GetContentRegistry())
	{
		return;
	}

	USOFNpcDefinition* NpcDef = ModManager->GetContentRegistry()->FindNpc(NpcId);
	if (!NpcDef)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: NPC '%s' not found in registry"), *NpcId.ToString());
		return;
	}

	// Zuerst prüfen, ob eine aktive Quest abgegeben werden kann
	for (const FName& QuestId : NpcDef->QuestTurnInIds)
	{
		if (QuestSys->IsQuestActive(QuestId))
		{
			if (QuestSys->CompleteQuest(QuestId))
			{
				UE_LOG(LogTemp, Warning, TEXT("SOF: Turned in quest '%s' at NPC '%s'"), *QuestId.ToString(), *NpcId.ToString());
				return;
			}
		}
	}

	// Sonst eine neue Quest starten, falls verfügbar
	for (const FName& QuestId : NpcDef->QuestGiverIds)
	{
		if (!QuestSys->IsQuestActive(QuestId) && !QuestSys->IsQuestCompleted(QuestId))
		{
			if (QuestSys->StartQuest(QuestId))
			{
				UE_LOG(LogTemp, Warning, TEXT("SOF: Started quest '%s' from NPC '%s'"), *QuestId.ToString(), *NpcId.ToString());
				return;
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("SOF: No quest action available"));
}