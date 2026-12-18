// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#include "SOFLevelSpawnSubsystem.h"
#include "DATA/SOFLevelDefinition.h"
#include "DATA/SOFNpcDefinition.h"
#include "DATA/SOFInteractableDefinition.h"
#include "INTERACTABLES/SOFDoor.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Engine/TargetPoint.h"

void USOFLevelSpawnSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

void USOFLevelSpawnSubsystem::SpawnLevelContent(USOFLevelDefinition* LevelDef)
{
	if (!LevelDef) return;

	UE_LOG(LogTemp, Log, TEXT("SOF: Spawning content for level '%s'"), *LevelDef->LevelId.ToString());

	SpawnNPCs(LevelDef);
	SpawnInteractables(LevelDef);
}

void USOFLevelSpawnSubsystem::SpawnNPCs(USOFLevelDefinition* LevelDef)
{
	/*if (!GetWorld()) return;

	int32 MarkerIndex = 0;

	for (const TSoftObjectPtr<USOFNpcDefinition>& SoftNpc : LevelDef->NPCs)
	{
		USOFNpcDefinition* NpcDef = SoftNpc.LoadSynchronous();
		if (!NpcDef) continue;

		FVector SpawnLocation = FVector::ZeroVector;
		FRotator SpawnRotation = FRotator::ZeroRotator;

		// Marker suchen
		if (LevelDef->NpcSpawnMarkers.IsValidIndex(MarkerIndex))
		{
			if (AActor* Marker = FindSpawnMarker(LevelDef->NpcSpawnMarkers[MarkerIndex]))
			{
				SpawnLocation = Marker->GetActorLocation();
				SpawnRotation = Marker->GetActorRotation();
			}
		}

		// Fallback: PlayerStart
		if (SpawnLocation.IsNearlyZero())
		{
			for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
			{
				SpawnLocation = It->GetActorLocation();
				SpawnRotation = It->GetActorRotation();
				break;
			}
		}

		// NPC spawnen (hier musst du deine konkrete Spawn-Logik einsetzen)
		// Beispiel:
		// ASOFInteractableNpc* Npc = GetWorld()->SpawnActor<ASOFInteractableNpc>(...);
		// Npc->InitializeFromDefinition(NpcDef);

		UE_LOG(LogTemp, Log, TEXT("SOF: Spawned NPC '%s' at %s"), *NpcDef->NpcId.ToString(), *SpawnLocation.ToString());

		MarkerIndex++;
	}*/

	if (!GetWorld()) return;

	for (int32 i = 0; i < LevelDef->NPCs.Num(); i++)
	{
		USOFNpcDefinition* NpcDef = LevelDef->NPCs[i].LoadSynchronous();
		if (!NpcDef) continue;

		FVector SpawnLocation = FVector::ZeroVector;
		FRotator SpawnRotation = FRotator::ZeroRotator;

		// SpawnPoint auswerten
		if (LevelDef->NpcSpawnPoints.IsValidIndex(i))
		{
			const FSOFSpawnPoint& SpawnPoint = LevelDef->NpcSpawnPoints[i];
			GetSpawnTransform(SpawnPoint, SpawnLocation, SpawnRotation);
		}

		// Fallback
		if (SpawnLocation.IsNearlyZero())
		{
			for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
			{
				SpawnLocation = It->GetActorLocation();
				SpawnRotation = It->GetActorRotation();
				break;
			}
		}

		// TODO: Hier deinen echten NPC-Spawn einsetzen
		// Beispiel:
		// ASOFInteractableNpc* Npc = GetWorld()->SpawnActor<ASOFInteractableNpc>(...);
		// Npc->InitializeFromDefinition(NpcDef);

		UE_LOG(LogTemp, Log, TEXT("SOF: Spawned NPC '%s' at %s"), *NpcDef->NpcId.ToString(), *SpawnLocation.ToString());
	}
}

void USOFLevelSpawnSubsystem::GetSpawnTransform(const FSOFSpawnPoint& SpawnPoint, FVector& OutLocation, FRotator& OutRotation) const
{
	// 1. Marker suchen (Name oder Tag)
	if (!SpawnPoint.MarkerName.IsNone() || !SpawnPoint.MarkerTag.IsNone())
	{
		for (TActorIterator<AActor> It(GetWorld()); It; ++It)
		{
			AActor* Actor = *It;
			bool bMatch = false;

			if (!SpawnPoint.MarkerName.IsNone() && Actor->GetFName() == SpawnPoint.MarkerName)
				bMatch = true;

			if (!SpawnPoint.MarkerTag.IsNone() && Actor->ActorHasTag(SpawnPoint.MarkerTag))
				bMatch = true;

			if (bMatch)
			{
				OutLocation = Actor->GetActorLocation();
				OutRotation = Actor->GetActorRotation();
				return;
			}
		}
	}

	// 2. Direkte Position verwenden
	if (!SpawnPoint.Location.IsNearlyZero())
	{
		OutLocation = SpawnPoint.Location;
		OutRotation = SpawnPoint.Rotation;
	}
}

void USOFLevelSpawnSubsystem::SpawnInteractables(USOFLevelDefinition* LevelDef)
{
	// Debug Test
	/*ASOFDoor* Door = GetWorld()->SpawnActor<ASOFDoor>(
		ASOFDoor::StaticClass(),
		FVector(0, 0, 200),   // sichtbar vor dir
		FRotator::ZeroRotator
	);*/
	
	/*
	if (!GetWorld()) return;

	for (int32 i = 0; i < LevelDef->Interactables.Num(); i++)
	{
		USOFInteractableDefinition* InteractableDef = LevelDef->Interactables[i].LoadSynchronous();
		if (!InteractableDef) continue;

		FVector SpawnLocation = FVector::ZeroVector;
		FRotator SpawnRotation = FRotator::ZeroRotator;

		if (LevelDef->InteractableSpawnPoints.IsValidIndex(i))
		{
			const FSOFSpawnPoint& SpawnPoint = LevelDef->InteractableSpawnPoints[i];
			GetSpawnTransform(SpawnPoint, SpawnLocation, SpawnRotation);
		}

		UE_LOG(LogTemp, Log, TEXT("SOF: Spawned Interactable at %s"), *SpawnLocation.ToString());
	}*/

	/*if (!GetWorld()) return;

	for (int32 i = 0; i < LevelDef->Interactables.Num(); i++)
	{
		USOFInteractableDefinition* Def = LevelDef->Interactables[i].LoadSynchronous();
		if (!Def || Def->ActorClass.IsNull()) continue;

		UClass* ActorClass = Def->ActorClass.LoadSynchronous();
		if (!ActorClass) continue;

		FVector SpawnLocation = FVector::ZeroVector;
		FRotator SpawnRotation = FRotator::ZeroRotator;

		if (LevelDef->InteractableSpawnPoints.IsValidIndex(i))
		{
			GetSpawnTransform(LevelDef->InteractableSpawnPoints[i], SpawnLocation, SpawnRotation);
		}

		// Fallback
		if (SpawnLocation.IsNearlyZero())
		{
			SpawnLocation = FVector(i * 300.f, 0.f, 100.f);
		}

		if (AActor* Spawned = GetWorld()->SpawnActor<AActor>(ActorClass, SpawnLocation, SpawnRotation))
		{
			UE_LOG(LogTemp, Log, TEXT("SOF: Spawned Interactable '%s' at %s"),
				*Def->InteractableId.ToString(), *SpawnLocation.ToString());
		}
	}*/

	if (!GetWorld() || !LevelDef) return;

	for (int32 i = 0; i < LevelDef->Interactables.Num(); i++)
	{
		USOFInteractableDefinition* Def = LevelDef->Interactables[i].LoadSynchronous();
		if (!Def || Def->ActorClass.IsNull()) continue;

		UClass* ActorClass = Def->ActorClass.LoadSynchronous();
		if (!ActorClass) continue;

		FVector SpawnLocation = FVector::ZeroVector;
		FRotator SpawnRotation = FRotator::ZeroRotator;

		if (LevelDef->InteractableSpawnPoints.IsValidIndex(i))
		{
			GetSpawnTransform(LevelDef->InteractableSpawnPoints[i], SpawnLocation, SpawnRotation);
		}

		// Fallback, damit es wenigstens irgendwo erscheint
		if (SpawnLocation.IsNearlyZero())
		{
			SpawnLocation = FVector(i * 300.f, 0.f, 100.f);
		}

		if (AActor* Spawned = GetWorld()->SpawnActor<AActor>(ActorClass, SpawnLocation, SpawnRotation))
		{
			if (ASOFInteractableActor* Interactable = Cast<ASOFInteractableActor>(Spawned))
			{
				Interactable->InitializeFromDefinition(Def);
			}

			UE_LOG(LogTemp, Log, TEXT("SOF: Spawned Interactable '%s' at %s"),
				*Def->InteractableId.ToString(), *SpawnLocation.ToString());
		}
	}
}

/*void USOFLevelSpawnSubsystem::SpawnInteractables(USOFLevelDefinition* LevelDef)
{
	if (!GetWorld()) return;

	int32 MarkerIndex = 0;

	for (const TSoftObjectPtr<USOFInteractableDefinition>& SoftInteractable : LevelDef->Interactables)
	{
		USOFInteractableDefinition* InteractableDef = SoftInteractable.LoadSynchronous();
		if (!InteractableDef) continue;

		FVector SpawnLocation = FVector::ZeroVector;
		FRotator SpawnRotation = FRotator::ZeroRotator;

		if (LevelDef->InteractableSpawnMarkers.IsValidIndex(MarkerIndex))
		{
			if (AActor* Marker = FindSpawnMarker(LevelDef->InteractableSpawnMarkers[MarkerIndex]))
			{
				SpawnLocation = Marker->GetActorLocation();
				SpawnRotation = Marker->GetActorRotation();
			}
		}

		// Interactable spawnen
		UE_LOG(LogTemp, Log, TEXT("SOF: Spawned Interactable '%s'"), *InteractableDef->GetName());

		MarkerIndex++;
	}
}*/

AActor* USOFLevelSpawnSubsystem::FindSpawnMarker(FName MarkerName) const
{
	if (!GetWorld()) return nullptr;

	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (It->GetFName() == MarkerName || It->ActorHasTag(MarkerName))
		{
			return *It;
		}
	}

	return nullptr;
}