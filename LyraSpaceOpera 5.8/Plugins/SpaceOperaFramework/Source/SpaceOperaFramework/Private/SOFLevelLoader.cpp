// Fill out your copyright notice in the Description page of Project Settings.

#include "SOFLevelLoader.h"
#include "SOFModManager.h"
#include "SOFContentRegistry.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "SOFLevelLoader.h"

void USOFLevelLoader::TravelToPlanet(USOFPlanetDefinition* Planet)
{
	if (!Planet || Planet->Level.IsNull())
	{
		OnPlanetLoadFailed.Broadcast(Planet);
		return;
	}

	// Sicherheit: Nur laden, wenn das Level aus einem gemounteten Pak oder dem Hauptprojekt kommt
	FString LevelPath = Planet->Level.ToSoftObjectPath().ToString();

	// Optional: Whitelist / Prüfung, dass der Pfad mit /Game/ oder /PakChunk/ beginnt
	if (!LevelPath.StartsWith(TEXT("/Game/")) && !LevelPath.Contains(TEXT("/Mods/")))
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Blocked invalid level path: %s"), *LevelPath);
		OnPlanetLoadFailed.Broadcast(Planet);
		return;
	}

	PerformTravel(Planet);

	/*if (!Planet)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: TravelToPlanet called with null planet"));
		return;
	}

	if (Planet->Level.IsNull())
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Planet '%s' has no Level assigned"), *Planet->PlanetId.ToString());
		OnPlanetLoadFailed.Broadcast(Planet);
		return;
	}

	PerformTravel(Planet);*/
}

void USOFLevelLoader::TravelToPlanetById(FName PlanetId)
{
	USOFPlanetDefinition* Planet = nullptr;

	if (UGameInstance* GI = GetGameInstance())
	{
		if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
		{
			if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
			{
				Planet = Registry->FindPlanet(PlanetId);
			}
		}
	}

	if (!Planet)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Planet '%s' not found in registry"), *PlanetId.ToString());
		OnPlanetLoadFailed.Broadcast(nullptr);
		return;
	}

	TravelToPlanet(Planet);

	/*
	USOFModManager* ModManager = GetGameInstance()->GetSubsystem<USOFModManager>();
	USOFContentRegistry* Registry = ModManager ? ModManager->GetContentRegistry() : nullptr;

	if (!Registry)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ContentRegistry not available"));
		return;
	}

	USOFPlanetDefinition* Planet = Registry->FindPlanet(PlanetId);
	if (!Planet)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Planet '%s' not found in registry"), *PlanetId.ToString());
		return;
	}

	TravelToPlanet(Planet);*/
}

//void USOFLevelLoader::PerformTravel(USOFPlanetDefinition* Planet)
//{
//	CurrentPlanet = Planet;
//
//	// Soft Object Path des Levels auflösen
//	const FSoftObjectPath LevelPath = Planet->Level.ToSoftObjectPath();
//	const FString LevelName = LevelPath.GetLongPackageName();
//
//	if (LevelName.IsEmpty())
//	{
//		UE_LOG(LogTemp, Error, TEXT("SOF: Invalid level path for planet '%s'"), *Planet->PlanetId.ToString());
//		OnPlanetLoadFailed.Broadcast(Planet);
//		return;
//	}
//
//	UE_LOG(LogTemp, Log, TEXT("SOF: Traveling to planet '%s' -> %s"),
//		*Planet->PlanetId.ToString(), *LevelName);
//
//	// Klassisches OpenLevel (einfachste Variante)
//	UGameplayStatics::OpenLevel(this, FName(*LevelName));
//
//	// Event feuern (bei OpenLevel kommt man evtl. nicht mehr hier an – 
//	// besser später über PostLoadMap oder ein eigenes Notify-System)
//	OnPlanetLoaded.Broadcast(Planet);
//}

// Robustere Variante(mit Soft Object Loading)
// Falls der Level noch nicht im Speicher ist(besonders bei großen Mod - Levels), ist asynchrones Laden besser

void USOFLevelLoader::PerformTravel(USOFPlanetDefinition* Planet)
{
	CurrentPlanet = Planet;

	FString LevelName = Planet->Level.ToSoftObjectPath().GetLongPackageName();

	UE_LOG(LogTemp, Log, TEXT("SOF: Traveling to planet '%s' -> %s"),
		*Planet->PlanetId.ToString(), *LevelName);

	UGameplayStatics::OpenLevel(this, FName(*LevelName));

	OnPlanetLoaded.Broadcast(Planet);

	// Beispiel laden
	//LevelLoader->TravelToPlanetById(TEXT("NewEden"));


	/*CurrentPlanet = Planet;

	FSoftObjectPath LevelPath = Planet->Level.ToSoftObjectPath();

	// Asynchron laden
	FStreamableManager& Streamable = UAssetManager::GetStreamableManager();

	Streamable.RequestAsyncLoad(LevelPath, FStreamableDelegate::CreateLambda([this, Planet, LevelPath]()
		{
			const FString LevelName = LevelPath.GetLongPackageName();

			if (LevelName.IsEmpty())
			{
				OnPlanetLoadFailed.Broadcast(Planet);
				return;
			}

			UGameplayStatics::OpenLevel(this, FName(*LevelName));
			OnPlanetLoaded.Broadcast(Planet);
		}));*/
}

// Optional: Seamless Travel / Sublevel

// Beispiel für Load Stream Level
//ULevelStreaming* StreamingLevel = UGameplayStatics::GetStreamingLevel(this, FName(*LevelName));
//if (StreamingLevel)
//{
//	StreamingLevel->SetShouldBeLoaded(true);
//	StreamingLevel->SetShouldBeVisible(true);
//}

// Load Mod Level 
void USOFLevelLoader::TravelToLevelById(FName LevelId)
{
	USOFLevelDefinition* LevelDef = nullptr;

	if (UGameInstance* GI = GetGameInstance())
	{
		if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
		{
			if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
			{
				LevelDef = Registry->FindLevel(LevelId);
			}
		}
	}

	if (!LevelDef)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Level '%s' not found"), *LevelId.ToString());
		return;
	}

	TravelToLevel(LevelDef);
}

void USOFLevelLoader::TravelToLevel(USOFLevelDefinition* LevelDef)
{
	if (!LevelDef || LevelDef->Level.IsNull()) return;

	FString LevelPath = LevelDef->Level.ToSoftObjectPath().ToString();

	// Sicherheit: Nur erlaubte Pfade
	if (!LevelPath.StartsWith(TEXT("/Game/")) && !LevelPath.Contains(TEXT("/Mods/")))
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Blocked invalid level path: %s"), *LevelPath);
		return;
	}

	FString LevelName = LevelDef->Level.ToSoftObjectPath().GetLongPackageName();
	UE_LOG(LogTemp, Log, TEXT("SOF: Traveling to level '%s' -> %s"), *LevelDef->LevelId.ToString(), *LevelName);

	UGameplayStatics::OpenLevel(this, FName(*LevelName));
}
