// Fill out your copyright notice in the Description page of Project Settings.


#include "SOFModManager.h"
#include "SOFModMountHelper.h"
#include "SOFContentRegistry.h"
#include "SOFWeaponDefinition.h"
#include "SOFPlanetDefinition.h"

#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "HAL/PlatformFileManager.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"

#include "HAL/IConsoleManager.h"


// Standardverzeichnisse für das Scannen von Assets
//static const TArray<FString> ScanDirectories = {
//	TEXT("/Game"),
//	TEXT("/Game/Data/Planets")
//};

void USOFModManager::Initialize(FSubsystemCollectionBase& Collection)
{
	// Primary Asset Type Registrierung im Ordner /Game/Data/Items

	// Entspricht ("SOFWeapon")
	UAssetManager::Get().ScanPathsForPrimaryAssets(
		FPrimaryAssetType(TEXT("SOFWeapon")),
		TArray<FString>{ TEXT("/Game") },
		USOFWeaponDefinition::StaticClass(),
		false,
		false
	);

	// Entspricht ("SOFPlanet")
	UAssetManager::Get().ScanPathsForPrimaryAssets(
		FPrimaryAssetType(TEXT("SOFPlanet")),
		TArray<FString>{ TEXT("/Game") },
		USOFPlanetDefinition::StaticClass(),
		false, // bHasBlueprintClasses=False
		false  // bIsEditorOnly=False
	);

	// Debug / Test
	UE_LOG(LogTemp, Warning, TEXT("SOF: ModManager Initialize"));

	Super::Initialize(Collection);

	ContentRegistry = NewObject<USOFContentRegistry>(this);

	// Debug / Test
	RegisterConsoleCommands();

	ScanForMods();
}

void USOFModManager::Deinitialize()
{
	// Debug / Test
	UnregisterConsoleCommands();

	DisableAllMods();
	Super::Deinitialize();
}

void USOFModManager::ScanForMods()
{
	FoundMods.Empty();

	const FString ModsPath = FPaths::ProjectDir() / ModsDirectory;

	IFileManager& FileManager = IFileManager::Get();
	TArray<FString> ModFolders;
	FileManager.FindFiles(ModFolders, *(ModsPath / TEXT("*")), false, true);

	for (const FString& FolderName : ModFolders)
	{
		const FString FullModPath = ModsPath / FolderName;
		FSOFModInfo ModInfo;

		if (LoadModManifest(FullModPath, ModInfo))
		{
			// Pak-Datei suchen (einfache Variante: erste .pak im Ordner)
			TArray<FString> PakFiles;
			FileManager.FindFiles(PakFiles, *(FullModPath / TEXT("*.pak")), true, false);

			if (PakFiles.Num() > 0)
			{
				ModInfo.PakPath = FullModPath / PakFiles[0];
				ModInfo.MountPoint = USOFModMountHelper::GenerateMountPointForMod(ModInfo.ModId);
				FoundMods.Add(ModInfo.ModId, ModInfo);

				UE_LOG(LogTemp, Log, TEXT("SOF: Found mod '%s' (%s)"), *ModInfo.DisplayName, *ModInfo.ModId);
			}
		}
	}
}

bool USOFModManager::LoadModManifest(const FString& ModDirectory, FSOFModInfo& OutInfo)
{
	const FString ManifestPath = ModDirectory / TEXT("mod.json");

	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *ManifestPath))
	{
		return false;
	}

	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);

	if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
	{
		return false;
	}

	OutInfo.ModId = JsonObject->GetStringField(TEXT("id"));
	OutInfo.DisplayName = JsonObject->GetStringField(TEXT("name"));
	OutInfo.Version = JsonObject->GetStringField(TEXT("version"));
	OutInfo.Author = JsonObject->GetStringField(TEXT("author"));
	OutInfo.Description = JsonObject->GetStringField(TEXT("description"));

	return !OutInfo.ModId.IsEmpty();
}

bool USOFModManager::EnableMod(const FString& ModId)
{
	FSOFModInfo* Mod = FoundMods.Find(ModId);
	if (!Mod || Mod->bIsEnabled)
	{
		return false;
	}

	if (!MountMod(*Mod))
	{
		return false;
	}

	RegisterModContent(*Mod);
	Mod->bIsEnabled = true;

	UE_LOG(LogTemp, Log, TEXT("SOF: Enabled mod %s"), *ModId);
	return true;
}

bool USOFModManager::DisableMod(const FString& ModId)
{
	FSOFModInfo* Mod = FoundMods.Find(ModId);
	if (!Mod || !Mod->bIsEnabled)
	{
		return false;
	}

	UnregisterModContent(*Mod);
	UnmountMod(*Mod);
	Mod->bIsEnabled = false;

	UE_LOG(LogTemp, Log, TEXT("SOF: Disabled mod %s"), *ModId);
	return true;
}

bool USOFModManager::IsModEnabled(const FString& ModId) const
{
	const FSOFModInfo* Mod = FoundMods.Find(ModId);
	return Mod && Mod->bIsEnabled;
}

void USOFModManager::EnableAllMods()
{
	for (auto& Pair : FoundMods)
	{
		EnableMod(Pair.Key);
	}
}

void USOFModManager::DisableAllMods()
{
	for (auto& Pair : FoundMods)
	{
		DisableMod(Pair.Key);
	}
}

TArray<FSOFModInfo> USOFModManager::GetFoundMods() const
{
	TArray<FSOFModInfo> Result;
	FoundMods.GenerateValueArray(Result);
	return Result;
}

bool USOFModManager::MountMod(FSOFModInfo& ModInfo)
{
	if (ModInfo.bIsMounted)
	{
		return true;
	}

	const bool bSuccess = USOFModMountHelper::MountPak(ModInfo.PakPath, ModInfo.MountPoint);
	if (bSuccess)
	{
		// Hier später noch den echten Content-Pfad registrieren
		// USOFModMountHelper::RegisterMountPoint(ModInfo.MountPoint, ContentPath);
		ModInfo.bIsMounted = true;
	}

	return bSuccess;
}

bool USOFModManager::UnmountMod(FSOFModInfo& ModInfo)
{
	if (!ModInfo.bIsMounted)
	{
		return true;
	}

	const bool bSuccess = USOFModMountHelper::UnmountPak(ModInfo.PakPath);
	if (bSuccess)
	{
		ModInfo.bIsMounted = false;
	}

	return bSuccess;
}

// In RegisterModContent:
void USOFModManager::RegisterModContent(const FSOFModInfo& ModInfo)
{
	// Später: Hier die Data Assets des Mods laden und registrieren.
	// Beispiel (sobald Asset Loading steht):
	// for (USOFWeaponDefinition* Weapon : LoadedWeapons)
	// {
	//     ContentRegistry->RegisterWeapon(ModInfo.ModId, Weapon);
	// }

	if (!ContentRegistry)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ContentRegistry is null"));
		return;
	}

	LoadAndRegisterDataAssets(ModInfo);
}

// In UnregisterModContent:
void USOFModManager::UnregisterModContent(const FSOFModInfo& ModInfo)
{
	if (ContentRegistry)
	{
		ContentRegistry->UnregisterAllFromMod(ModInfo.ModId);
	}
}

// -------------------------------------------------
// Hauptfunktion: Assets finden und registrieren
// -------------------------------------------------
void USOFModManager::LoadAndRegisterDataAssets(const FSOFModInfo& ModInfo)
{
	// Waffen laden
	TArray<USOFWeaponDefinition*> Weapons = LoadAssetsOfType<USOFWeaponDefinition>(
		ModInfo.MountPoint,
		FName("SOFWeapon")
	);

	for (USOFWeaponDefinition* Weapon : Weapons)
	{
		ContentRegistry->RegisterWeapon(ModInfo.ModId, Weapon);
	}

	// Planeten laden
	TArray<USOFPlanetDefinition*> Planets = LoadAssetsOfType<USOFPlanetDefinition>(
		ModInfo.MountPoint,
		FName("SOFPlanet")
	);

	for (USOFPlanetDefinition* Planet : Planets)
	{
		ContentRegistry->RegisterPlanet(ModInfo.ModId, Planet);
	}

	UE_LOG(LogTemp, Log, TEXT("SOF: Loaded %d weapons and %d planets from mod %s"),
		Weapons.Num(), Planets.Num(), *ModInfo.ModId);
}

// -------------------------------------------------
// Generische Lade-Funktion
// -------------------------------------------------
template<typename T>
TArray<T*> USOFModManager::LoadAssetsOfType(const FString& MountPoint, FName AssetType)
{
	TArray<T*> Result;

	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
	IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

	// Wichtig: Damit Assets aus neu gemounteten Paks gefunden werden
	AssetRegistry.ScanPathsSynchronous({ MountPoint }, true);

	TArray<FAssetData> AssetDataList;
	AssetRegistry.GetAssetsByClass(T::StaticClass()->GetClassPathName(), AssetDataList, true);

	for (const FAssetData& AssetData : AssetDataList)
	{
		// Nur Assets behalten, die unter dem Mount Point des Mods liegen
		const FString PackagePath = AssetData.PackageName.ToString();

		if (!PackagePath.StartsWith(MountPoint))
		{
			continue;
		}

		// Asset synchron laden
		T* LoadedAsset = Cast<T>(AssetData.GetAsset());
		if (LoadedAsset)
		{
			Result.Add(LoadedAsset);
		}
		else
		{
			// Fallback über Soft Object Path
			FSoftObjectPath SoftPath = AssetData.ToSoftObjectPath();
			UObject* Obj = SoftPath.TryLoad();
			if (T* Typed = Cast<T>(Obj))
			{
				Result.Add(Typed);
			}
		}
	}

	return Result;
}

//Verbesserte Version der generischen Funktion(robuster)

//template<typename T>
//TArray<T*> USOFModManager::LoadAssetsOfType(const FString& MountPoint, FName AssetType)
//{
//	TArray<T*> Result;
//
//	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
//	IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();
//
//	// Neu gemountete Pfade scannen
//	TArray<FString> PathsToScan;
//	PathsToScan.Add(MountPoint);
//	AssetRegistry.ScanPathsSynchronous(PathsToScan, /*bForceRescan=*/true);
//
//	FARFilter Filter;
//	Filter.ClassPaths.Add(T::StaticClass()->GetClassPathName());
//	Filter.bRecursivePaths = true;
//	Filter.PackagePaths.Add(FName(*MountPoint));
//
//	TArray<FAssetData> AssetDataList;
//	AssetRegistry.GetAssets(Filter, AssetDataList);
//
//	for (const FAssetData& AssetData : AssetDataList)
//	{
//		UObject* Loaded = AssetData.GetAsset();
//		if (T* TypedAsset = Cast<T>(Loaded))
//		{
//			Result.Add(TypedAsset);
//		}
//	}
//
//	return Result;
//}

// debug / Test: Konsolenbefehle registrieren
void USOFModManager::RegisterConsoleCommands()
{
	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ScanMods"),
		TEXT("Scan for SOF mods"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				ScanForMods();
				UE_LOG(LogTemp, Warning, TEXT("SOF: Scan complete. Found %d mods"), FoundMods.Num());
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.EnableMod"),
		TEXT("Enable a mod by id"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
			{
				if (Args.Num() < 1)
				{
					UE_LOG(LogTemp, Warning, TEXT("Usage: SOF.EnableMod <ModId>"));
					return;
				}
				EnableMod(Args[0]);
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListMods"),
		TEXT("List found mods"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				for (const auto& Pair : FoundMods)
				{
					const FSOFModInfo& M = Pair.Value;
					UE_LOG(LogTemp, Warning, TEXT("SOF Mod: %s | %s | mounted=%d enabled=%d"),
						*M.ModId, *M.DisplayName, M.bIsMounted, M.bIsEnabled);
				}
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListWeapons"),
		TEXT("List registered weapons"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				if (!ContentRegistry) return;
				for (USOFWeaponDefinition* W : ContentRegistry->GetAllWeapons())
				{
					if (W)
					{
						UE_LOG(LogTemp, Warning, TEXT("Weapon: %s (%s)"),
							*W->WeaponId.ToString(), *W->DisplayName.ToString());
					}
				}
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListPlanets"),
		TEXT("List registered planets"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				if (!ContentRegistry) return;
				for (USOFPlanetDefinition* P : ContentRegistry->GetAllPlanets())
				{
					if (P)
					{
						UE_LOG(LogTemp, Warning, TEXT("Planet: %s (%s)"),
							*P->PlanetId.ToString(), *P->DisplayName.ToString());
					}
				}
			}),
		ECVF_Default
	));
}

void USOFModManager::UnregisterConsoleCommands()
{
	for (IConsoleObject* Cmd : ConsoleCommands)
	{
		IConsoleManager::Get().UnregisterConsoleObject(Cmd);
	}
	ConsoleCommands.Empty();
}