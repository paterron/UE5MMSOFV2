// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#include "SOFModManager.h"
#include "SOFModMountHelper.h"
#include "SOFContentRegistry.h"
#include "DATA/SOFWeaponDefinition.h"
#include "DATA/SOFPlanetDefinition.h"

#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "HAL/PlatformFileManager.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"

#include "HAL/IConsoleManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

//#include "Inventory/LyraInventoryManagerComponent.h"
//#include "Inventory/LyraInventoryItemDefinition.h"
//#include "Equipment/LyraQuickBarComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "SOFQuestSubsystem.h"
#include "SOFLevelLoader.h"

#include "INTERACTABLES/SOFInteractableActor.h"
//#include "INTERACTABLES/SOFInteractableNPC.h"
#include "INTERACTABLES/SOFSpaceship.h"
#include "INTERACTABLES/SOFTerminal.h"
#include "INTERACTABLES/SOFDoor.h"
#include "INTERACTABLES/SOFElevator.h"
#include "DATA/SOFInteractableDefinition.h"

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

	// Interactables ← neu
	UAssetManager::Get().ScanPathsForPrimaryAssets(
		FPrimaryAssetType(TEXT("SOFInteractable")),
		TArray<FString>{ TEXT("/Game") },
		USOFInteractableDefinition::StaticClass(),
		false, false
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
	// Ohne Pak in PIE testen
	FoundMods.Empty();
	LoadOrder.Empty();

	const FString ModsPath = FPaths::ProjectDir() / ModsDirectory;
	UE_LOG(LogTemp, Warning, TEXT("SOF: Scanning mods in: %s"), *ModsPath);

	IFileManager& FileManager = IFileManager::Get();
	TArray<FString> ModFolders;
	FileManager.FindFiles(ModFolders, *(ModsPath / TEXT("*")), false, true);

	for (const FString& FolderName : ModFolders)
	{
		const FString FullModPath = ModsPath / FolderName;
		FSOFModInfo ModInfo;

		if (!LoadModManifest(FullModPath, ModInfo))
		{
			continue;
		}

		// Optional: .pak merken, aber nicht verlangen
		TArray<FString> PakFiles;
		FileManager.FindFiles(PakFiles, *(FullModPath / TEXT("*.pak")), true, false);
		if (PakFiles.Num() > 0)
		{
			ModInfo.PakPath = FullModPath / PakFiles[0];
		}

		ModInfo.MountPoint = USOFModMountHelper::GenerateMountPointForMod(ModInfo.ModId);
		FoundMods.Add(ModInfo.ModId, ModInfo);

		UE_LOG(LogTemp, Warning, TEXT("SOF: Found mod '%s' (%s) pak=%s"),
			*ModInfo.DisplayName,
			*ModInfo.ModId,
			ModInfo.PakPath.IsEmpty() ? TEXT("none") : *ModInfo.PakPath);
	}

	// Nach dem Befüllen von FoundMods:
	for (const auto& Pair : FoundMods)
	{
		LoadOrder.Add(Pair.Key);
	}

	// Optional: Sortierung beibehalten oder aus Config laden


	UE_LOG(LogTemp, Warning, TEXT("SOF: Scan complete. Found %d mods"), FoundMods.Num());


	/* 
	// Pak version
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
	*/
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
	// ohne Pak in PIE testen
	if (ModInfo.bIsMounted)
	{
		return true;
	}

	// Dev ohne Pak
	if (ModInfo.PakPath.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Dev mode – enable without pak (%s)"), *ModInfo.ModId);
		ModInfo.bIsMounted = true;
		return true;
	}

	// Später: echter Pak-Mount (im Editor bei dir i.d.R. eh deaktiviert)
	const bool bSuccess = USOFModMountHelper::MountPak(ModInfo.PakPath, ModInfo.MountPoint);
	if (bSuccess)
	{
		ModInfo.bIsMounted = true;
	}
	return bSuccess;
	
	/*
	// Pak version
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
	*/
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
	// ohne Pak in PIE testen
	if (!ContentRegistry)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ContentRegistry is null"));
		return;
	}

	// Dev: alles unter /Game scannen (später enger machen, z.B. /Game/SOF/)
	const FString SearchRoot = TEXT("/Game");

	// Weapons
	TArray<USOFWeaponDefinition*> Weapons =
		LoadAssetsOfType<USOFWeaponDefinition>(SearchRoot, FName("SOFWeapon"));
	for (USOFWeaponDefinition* Weapon : Weapons)
	{
		ContentRegistry->RegisterWeapon(ModInfo.ModId, Weapon);
	}

	// Planets
	TArray<USOFPlanetDefinition*> Planets =
		LoadAssetsOfType<USOFPlanetDefinition>(SearchRoot, FName("SOFPlanet"));
	for (USOFPlanetDefinition* Planet : Planets)
	{
		ContentRegistry->RegisterPlanet(ModInfo.ModId, Planet);
	}

	// Items
	TArray<USOFItemDefinition*> Items =
		LoadAssetsOfType<USOFItemDefinition>(SearchRoot, FName("SOFItem"));
	for (USOFItemDefinition* Item : Items)
	{
		ContentRegistry->RegisterItem(ModInfo.ModId, Item);
	}

	// Factions
	TArray<USOFFactionDefinition*> Factions =
		LoadAssetsOfType<USOFFactionDefinition>(SearchRoot, FName("SOFFaction"));
	for (USOFFactionDefinition* Faction : Factions)
	{
		ContentRegistry->RegisterFaction(ModInfo.ModId, Faction);
	}

	// Characters
	TArray<USOFCharacterDefinition*> Characters =
		LoadAssetsOfType<USOFCharacterDefinition>(SearchRoot, FName("SOFCharacter"));
	for (USOFCharacterDefinition* Character : Characters)
	{
		ContentRegistry->RegisterCharacter(ModInfo.ModId, Character);
	}

	// Quests
	TArray<USOFQuestDefinition*> Quests =
		LoadAssetsOfType<USOFQuestDefinition>(SearchRoot, FName("SOFQuest"));
	for (USOFQuestDefinition* Quest : Quests)
	{
		ContentRegistry->RegisterQuest(ModInfo.ModId, Quest);
	}

	// NPCs
	TArray<USOFNpcDefinition*> Npcs =
		LoadAssetsOfType<USOFNpcDefinition>(SearchRoot, FName("SOFNpc"));

	for (USOFNpcDefinition* Npc : Npcs)
	{
		ContentRegistry->RegisterNpc(ModInfo.ModId, Npc);
	}

	// Professions
	TArray<USOFProfessionDefinition*> Professions =
		LoadAssetsOfType<USOFProfessionDefinition>(SearchRoot, FName("SOFProfession"));
	for (USOFProfessionDefinition* Prof : Professions)
	{
		ContentRegistry->RegisterProfession(ModInfo.ModId, Prof);
	}

	// Menu Backgrounds
	TArray<USOFMenuBackgroundDefinition*> Backgrounds =
		LoadAssetsOfType<USOFMenuBackgroundDefinition>(SearchRoot, FName("SOFMenuBackground"));

	for (USOFMenuBackgroundDefinition* Bg : Backgrounds)
	{
		ContentRegistry->RegisterMenuBackground(ModInfo.ModId, Bg);
	}

	// Mod Level
	TArray<USOFLevelDefinition*> Levels =
		LoadAssetsOfType<USOFLevelDefinition>(SearchRoot, FName("SOFLevel"));
	for (USOFLevelDefinition* Lev : Levels)
	{
		ContentRegistry->RegisterLevel(ModInfo.ModId, Lev);
	}

	// Interactables
	TArray<USOFInteractableDefinition*> Interactables =
		LoadAssetsOfType<USOFInteractableDefinition>(SearchRoot, FName("SOFInteractable"));

	for (USOFInteractableDefinition* Interactable : Interactables)
	{
		ContentRegistry->RegisterInteractable(ModInfo.ModId, Interactable);
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF: Loaded ... %d interactables from mod %s"),
		Interactables.Num(), *ModInfo.ModId);


	UE_LOG(LogTemp, Warning, TEXT("SOF: Loaded %d weapons, %d planets, %d items, %d factions, %d characters, %d professions, %d quests, %d npcs, %d backgrounds from mod %s"),
		Weapons.Num(), Planets.Num(), Items.Num(), Factions.Num(), Characters.Num(), Professions.Num(), Quests.Num(), Npcs.Num(), Backgrounds.Num(), *ModInfo.ModId);

	//UE_LOG(LogTemp, Warning, TEXT("SOF: Dev load from %s ? %d weapons, %d planets (mod %s)"),
	//	*SearchRoot, Weapons.Num(), Planets.Num(), *ModInfo.ModId);

	/*
	// Pak version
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
	*/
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

void USOFModManager::TravelToPlanetById(FName PlanetId)
{
	if (!ContentRegistry)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ContentRegistry is null"));
		return;
	}

	USOFPlanetDefinition* Planet = ContentRegistry->FindPlanet(PlanetId);
	if (!Planet)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Planet '%s' not found. Enable the mod first."),
			*PlanetId.ToString());
		return;
	}

	if (Planet->Level.IsNull())
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Planet '%s' has no Level assigned"),
			*PlanetId.ToString());
		return;
	}

	const FSoftObjectPath LevelPath = Planet->Level.ToSoftObjectPath();
	const FString LevelName = LevelPath.GetAssetName(); // kurzer Name, oft reicht das
	const FString LongName = LevelPath.GetLongPackageName();

	UE_LOG(LogTemp, Warning, TEXT("SOF: Travel to planet '%s' → %s"),
		*PlanetId.ToString(), *LongName);

	UWorld* World = GetWorld();
	if (!World)
	{
		// Fallback über GameInstance
		if (UGameInstance* GI = GetGameInstance())
		{
			World = GI->GetWorld();
		}
	}

	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: No World for travel"));
		return;
	}

	// OpenLevel mit Package-Pfad ohne Prefix-Probleme
	UGameplayStatics::OpenLevel(World, FName(*LongName));
	// UGameplayStatics::OpenLevel(World, FName(*LevelName));
}

/*
bool USOFModManager::GiveWeaponToPlayer(FName WeaponId)
{
	if (!ContentRegistry)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ContentRegistry null"));
		return false;
	}

	USOFWeaponDefinition* WeaponDef = ContentRegistry->FindWeapon(WeaponId);
	if (!WeaponDef)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Weapon '%s' not found"), *WeaponId.ToString());
		return false;
	}

	if (WeaponDef->LyraInventoryItemDefinition.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Weapon '%s' has no LyraInventoryItemDefinition assigned"), *WeaponId.ToString());
		return false;
	}

	UClass* ItemClass = WeaponDef->LyraInventoryItemDefinition.LoadSynchronous();
	if (!ItemClass || !ItemClass->IsChildOf(ULyraInventoryItemDefinition::StaticClass()))
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Failed to load valid LyraInventoryItemDefinition for '%s'"), *WeaponId.ToString());
		return false;
	}

	UGameInstance* GI = GetGameInstance();
	if (!GI)
	{
		return false;
	}

	APlayerController* PC = GI->GetFirstLocalPlayerController();
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: No local PlayerController"));
		return false;
	}

	ULyraInventoryManagerComponent* Inventory = PC->FindComponentByClass<ULyraInventoryManagerComponent>();
	if (!Inventory)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: No InventoryManager on PlayerController"));
		return false;
	}

	ULyraInventoryItemInstance* ItemInstance = Inventory->AddItemDefinition(ItemClass, 1);
	if (!ItemInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: AddItemDefinition failed for '%s'"), *WeaponId.ToString());
		return false;
	}

	// Optional: in QuickBar legen und equippen
	ULyraQuickBarComponent* QuickBar = PC->FindComponentByClass<ULyraQuickBarComponent>();
	if (QuickBar)
	{
		const int32 FreeSlot = QuickBar->GetNextFreeItemSlot();
		if (FreeSlot != INDEX_NONE)
		{
			QuickBar->AddItemToSlot(FreeSlot, ItemInstance);
			QuickBar->SetActiveSlotIndex(FreeSlot);
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF: Gave weapon '%s' to player"), *WeaponId.ToString());
	return true;
}*/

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

	// Lists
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

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListItems"),
		TEXT("List registered items"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				if (!ContentRegistry) return;
				for (USOFItemDefinition* Item : ContentRegistry->GetAllItems())
				{
					if (Item)
					{
						UE_LOG(LogTemp, Warning, TEXT("Item: %s (%s)"),
							*Item->ItemId.ToString(), *Item->DisplayName.ToString());
					}
				}
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListFactions"),
		TEXT("List registered factions"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				if (!ContentRegistry) return;
				for (USOFFactionDefinition* Faction : ContentRegistry->GetAllFactions())
				{
					if (Faction)
					{
						UE_LOG(LogTemp, Warning, TEXT("Faction: %s (%s) Sympathy=%.1f"),
							*Faction->FactionId.ToString(), *Faction->DisplayName.ToString(), Faction->StartSympathy);
					}
				}
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListCharacters"),
		TEXT("List registered characters"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				if (!ContentRegistry) return;
				for (USOFCharacterDefinition* Char : ContentRegistry->GetAllCharacters())
				{
					if (Char)
					{
						UE_LOG(LogTemp, Warning, TEXT("Character: %s (%s)"),
							*Char->CharacterId.ToString(), *Char->DisplayName.ToString());
					}
				}
			}),
		ECVF_Default
	));

	// Quests
	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.StartQuest"),
		TEXT("Start a quest by ID"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
			{
				if (Args.Num() < 1)
				{
					UE_LOG(LogTemp, Warning, TEXT("Usage: SOF.StartQuest <QuestId>"));
					return;
				}

				if (UGameInstance* GI = GetGameInstance())
				{
					if (USOFQuestSubsystem* QuestSys = GI->GetSubsystem<USOFQuestSubsystem>())
					{
						QuestSys->StartQuest(FName(*Args[0]));
					}
				}
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.CompleteQuest"),
		TEXT("Complete a quest by ID"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
			{
				if (Args.Num() < 1)
				{
					UE_LOG(LogTemp, Warning, TEXT("Usage: SOF.CompleteQuest <QuestId>"));
					return;
				}

				if (UGameInstance* GI = GetGameInstance())
				{
					if (USOFQuestSubsystem* QuestSys = GI->GetSubsystem<USOFQuestSubsystem>())
					{
						QuestSys->CompleteQuest(FName(*Args[0]));
					}
				}
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.GiveToken"),
		TEXT("Give a token to the player"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
			{
				if (Args.Num() < 1)
				{
					UE_LOG(LogTemp, Warning, TEXT("Usage: SOF.GiveToken <TokenId> [Amount]"));
					return;
				}

				const int32 Amount = (Args.Num() >= 2) ? FCString::Atoi(*Args[1]) : 1;

				if (UGameInstance* GI = GetGameInstance())
				{
					if (USOFQuestSubsystem* QuestSys = GI->GetSubsystem<USOFQuestSubsystem>())
					{
						QuestSys->GiveToken(FName(*Args[0]), Amount);
					}
				}
			}),
		ECVF_Default
	));

	// === NPCs ===
	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListNpcs"),
		TEXT("List all registered NPCs"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				if (UGameInstance* GI = GetGameInstance())
				{
					if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
					{
						if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
						{
							TArray<USOFNpcDefinition*> Npcs = Registry->GetAllNpcs();
							UE_LOG(LogTemp, Warning, TEXT("=== SOF NPCs (%d) ==="), Npcs.Num());
							for (USOFNpcDefinition* Npc : Npcs)
							{
								if (Npc)
								{
									UE_LOG(LogTemp, Warning, TEXT("%s - %s"), *Npc->NpcId.ToString(), *Npc->DisplayName.ToString());
								}
							}
						}
					}
				}
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.InteractNpc"),
		TEXT("Interact with an NPC by ID (simulates interaction)"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
			{
				if (Args.Num() < 1)
				{
					UE_LOG(LogTemp, Warning, TEXT("Usage: SOF.InteractNpc <NpcId>"));
					return;
				}

				// Einfache Simulation: Suche den NPC im Level und rufe Interact auf
				// Oder direkt die Quest-Logik triggern
				if (UGameInstance* GI = GetGameInstance())
				{
					if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
					{
						if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
						{
							USOFNpcDefinition* NpcDef = Registry->FindNpc(FName(*Args[0]));
							if (NpcDef)
							{
								UE_LOG(LogTemp, Warning, TEXT("SOF: Simulating interaction with %s"), *NpcDef->NpcId.ToString());
								// Hier könntest du die gleiche Logik wie in ASOFInteractableNpc::Interact ausführen
							}
							else
							{
								UE_LOG(LogTemp, Warning, TEXT("SOF: NPC not found"));
							}
						}
					}
				}
			}),
		ECVF_Default
	));

	/*ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListTokens"),
		TEXT("List all current tokens"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				if (UGameInstance* GI = GetGameInstance())
				{
					if (USOFQuestSubsystem* QuestSys = GI->GetSubsystem<USOFQuestSubsystem>())
					{
						UE_LOG(LogTemp, Warning, TEXT("=== SOF Tokens ==="));
						// Tokens sind private – entweder public machen oder eine List-Funktion hinzufügen
						// Temporär: einfach loggen, dass die Funktion existiert
						UE_LOG(LogTemp, Warning, TEXT("Use SOF.GiveToken to add tokens"));
					}
				}
			}),
		ECVF_Default
	));*/

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListTokens"),
		TEXT("List all current tokens"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				if (UGameInstance* GI = GetGameInstance())
				{
					if (USOFQuestSubsystem* QuestSys = GI->GetSubsystem<USOFQuestSubsystem>())
					{
						QuestSys->LogAllTokens();
					}
				}
			}),
		ECVF_Default
	));

	// === Load Mod Level ===
	IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.TravelToLevel"),
		TEXT("Travel to a registered level by ID"),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
			{
				if (Args.Num() < 1) return;

				if (UWorld* World = GEngine->GetCurrentPlayWorld())
				{
					if (UGameInstance* GI = World->GetGameInstance())
					{
						if (USOFLevelLoader* Loader = GI->GetSubsystem<USOFLevelLoader>())
						{
							Loader->TravelToLevelById(FName(*Args[0]));
						}
					}
				}
			})
	);

	// === Interactables ===
	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.ListInteractables"),
		TEXT("List all registered interactables"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				if (!ContentRegistry) return;

				TArray<USOFInteractableDefinition*> Interactables = ContentRegistry->GetAllInteractables();
				UE_LOG(LogTemp, Warning, TEXT("=== SOF Interactables (%d) ==="), Interactables.Num());

				for (USOFInteractableDefinition* Def : Interactables)
				{
					if (!Def) continue;

					const FString ClassName = Def->ActorClass.IsNull()
						? TEXT("none")
						: Def->ActorClass.GetAssetName();

					UE_LOG(LogTemp, Warning, TEXT("  %s → %s"),
						*Def->InteractableId.ToString(),
						*ClassName);
				}
			}),
		ECVF_Default
	));

	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.SpawnInteractables"),
		TEXT("Spawn all registered interactables"),
		FConsoleCommandDelegate::CreateLambda([this]()
			{
				//SpawnInteractablesFromMod(TEXT(""));
				// Entfernt – Spawns laufen jetzt über SOFLevelSpawnSubsystem beim Level-Load
			}),
		ECVF_Default
	));

	// Actions
	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.TravelPlanet"),
		TEXT("Travel to a registered planet by id"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
			{
				if (Args.Num() < 1)
				{
					UE_LOG(LogTemp, Warning, TEXT("Usage: SOF.TravelPlanet <PlanetId>"));
					return;
				}
				TravelToPlanetById(FName(*Args[0]));
			}),
		ECVF_Default
	));

	/*ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.GiveWeapon"),
		TEXT("Give a registered SOF weapon to the local player"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
			{
				if (Args.Num() < 1)
				{
					UE_LOG(LogTemp, Warning, TEXT("Usage: SOF.GiveWeapon <WeaponId>"));
					return;
				}
				GiveWeaponToPlayer(FName(*Args[0]));
			}),
		ECVF_Default
	));*/
}

void USOFModManager::UnregisterConsoleCommands()
{
	for (IConsoleObject* Cmd : ConsoleCommands)
	{
		IConsoleManager::Get().UnregisterConsoleObject(Cmd);
	}
	ConsoleCommands.Empty();
}

// === Mods Loading Order
bool USOFModManager::MoveModUp(const FString& ModId)
{
	const int32 Index = LoadOrder.IndexOfByKey(ModId);
	if (Index <= 0) // nicht gefunden oder schon ganz oben
	{
		return false;
	}

	LoadOrder.Swap(Index, Index - 1);
	UE_LOG(LogTemp, Log, TEXT("SOF: Moved mod %s up"), *ModId);
	return true;
}

bool USOFModManager::MoveModDown(const FString& ModId)
{
	const int32 Index = LoadOrder.IndexOfByKey(ModId);
	if (Index == INDEX_NONE || Index >= LoadOrder.Num() - 1)
	{
		return false;
	}

	LoadOrder.Swap(Index, Index + 1);
	UE_LOG(LogTemp, Log, TEXT("SOF: Moved mod %s down"), *ModId);
	return true;
}

TArray<FSOFModInfo> USOFModManager::GetFoundModsOrdered() const
{
	TArray<FSOFModInfo> Result;
	for (const FString& ModId : LoadOrder)
	{
		if (const FSOFModInfo* Info = FoundMods.Find(ModId))
		{
			Result.Add(*Info);
		}
	}
	return Result;
}

// Speicher & Laden
void USOFModManager::SaveModConfiguration()
{
	TSharedPtr<FJsonObject> RootObject = MakeShareable(new FJsonObject);

	// Enabled Mods
	TArray<TSharedPtr<FJsonValue>> EnabledArray;
	for (const FString& ModId : LoadOrder)
	{
		if (const FSOFModInfo* Info = FoundMods.Find(ModId))
		{
			if (Info->bIsEnabled)
			{
				EnabledArray.Add(MakeShareable(new FJsonValueString(ModId)));
			}
		}
	}
	RootObject->SetArrayField(TEXT("EnabledMods"), EnabledArray);

	// Load Order (komplette Reihenfolge)
	TArray<TSharedPtr<FJsonValue>> OrderArray;
	for (const FString& ModId : LoadOrder)
	{
		OrderArray.Add(MakeShareable(new FJsonValueString(ModId)));
	}
	RootObject->SetArrayField(TEXT("LoadOrder"), OrderArray);

	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(RootObject.ToSharedRef(), Writer);

	const FString ConfigPath = FPaths::ProjectSavedDir() / TEXT("Mods/modconfig.json");
	FFileHelper::SaveStringToFile(OutputString, *ConfigPath);

	UE_LOG(LogTemp, Log, TEXT("SOF: Saved mod configuration to %s"), *ConfigPath);

	/*TSharedPtr<FJsonObject> Root = MakeShareable(new FJsonObject);

	TArray<TSharedPtr<FJsonValue>> EnabledArray;
	for (const auto& Pair : FoundMods)
	{
		if (Pair.Value.bIsEnabled)
		{
			EnabledArray.Add(MakeShareable(new FJsonValueString(Pair.Key)));
		}
	}
	Root->SetArrayField(TEXT("EnabledMods"), EnabledArray);

	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(Root.ToSharedRef(), Writer);

	const FString Path = FPaths::ProjectSavedDir() / TEXT("Mods/modconfig.json");
	FFileHelper::SaveStringToFile(OutputString, *Path);*/
}

void USOFModManager::LoadModConfiguration()
{
	const FString ConfigPath = FPaths::ProjectSavedDir() / TEXT("Mods/modconfig.json");

	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *ConfigPath))
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: No mod config found at %s"), *ConfigPath);
		return;
	}

	TSharedPtr<FJsonObject> RootObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);

	if (!FJsonSerializer::Deserialize(Reader, RootObject) || !RootObject.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Failed to parse mod config"));
		return;
	}

	// Load Order wiederherstellen
	const TArray<TSharedPtr<FJsonValue>>* OrderArray;
	if (RootObject->TryGetArrayField(TEXT("LoadOrder"), OrderArray))
	{
		TArray<FString> SavedOrder;
		for (const TSharedPtr<FJsonValue>& Value : *OrderArray)
		{
			FString ModId;
			if (Value->TryGetString(ModId) && FoundMods.Contains(ModId))
			{
				SavedOrder.Add(ModId);
			}
		}

		// Neue Mods, die nicht in der gespeicherten Order sind, anhängen
		for (const auto& Pair : FoundMods)
		{
			if (!SavedOrder.Contains(Pair.Key))
			{
				SavedOrder.Add(Pair.Key);
			}
		}

		LoadOrder = SavedOrder;
	}

	UE_LOG(LogTemp, Log, TEXT("SOF: Loaded mod configuration"));

	/*const FString Path = FPaths::ProjectSavedDir() / TEXT("Mods/modconfig.json");
	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *Path)) return;

	TSharedPtr<FJsonObject> Root;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid()) return;

	const TArray<TSharedPtr<FJsonValue>>* EnabledArray;
	if (Root->TryGetArrayField(TEXT("EnabledMods"), EnabledArray))
	{
		for (const auto& Pair : FoundMods)
		{
			DisableMod(Pair.Key); // erst alles aus
		}

		for (const TSharedPtr<FJsonValue>& Value : *EnabledArray)
		{
			if (Value->Type == EJson::String)
			{
				EnableMod(Value->AsString());
			}
		}
	}*/
}

void USOFModManager::ApplySavedConfiguration()
{
	LoadModConfiguration();

	const FString ConfigPath = FPaths::ProjectSavedDir() / TEXT("Mods/modconfig.json");
	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *ConfigPath))
	{
		return;
	}

	TSharedPtr<FJsonObject> RootObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (!FJsonSerializer::Deserialize(Reader, RootObject) || !RootObject.IsValid())
	{
		return;
	}

	// Zuerst alle deaktivieren
	DisableAllMods();

	// Dann die gespeicherten in der richtigen Reihenfolge aktivieren
	const TArray<TSharedPtr<FJsonValue>>* EnabledArray;
	if (RootObject->TryGetArrayField(TEXT("EnabledMods"), EnabledArray))
	{
		for (const TSharedPtr<FJsonValue>& Value : *EnabledArray)
		{
			FString ModId;
			if (Value->TryGetString(ModId))
			{
				EnableMod(ModId);
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("SOF: Applied saved mod configuration"));

	/*
	// Erst scannen, damit FoundMods aktuell ist
	ScanForMods();

	const FString Path = FPaths::ProjectSavedDir() / TEXT("Mods/modconfig.json");
	FString JsonString;

	if (!FFileHelper::LoadFileToString(JsonString, *Path))
	{
		UE_LOG(LogTemp, Log, TEXT("SOF: No saved mod configuration found at %s"), *Path);
		return;
	}

	TSharedPtr<FJsonObject> Root;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);

	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Failed to parse mod configuration"));
		return;
	}

	// Alle Mods erst deaktivieren
	for (const auto& Pair : FoundMods)
	{
		DisableMod(Pair.Key);
	}

	// Gespeicherte Mods aktivieren
	const TArray<TSharedPtr<FJsonValue>>* EnabledArray = nullptr;
	if (Root->TryGetArrayField(TEXT("EnabledMods"), EnabledArray))
	{
		for (const TSharedPtr<FJsonValue>& Value : *EnabledArray)
		{
			if (Value.IsValid() && Value->Type == EJson::String)
			{
				const FString ModId = Value->AsString();
				if (FoundMods.Contains(ModId))
				{
					EnableMod(ModId);
					UE_LOG(LogTemp, Log, TEXT("SOF: Restored enabled mod: %s"), *ModId);
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("SOF: Saved mod not found: %s"), *ModId);
				}
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("SOF: Applied saved mod configuration"));*/
}

// Interactable Objects
/*
notfalls, wenn man die funktionen noch braucht, nur noch durchreichen
if (USOFLevelSpawnSubsystem* SpawnSys = GetGameInstance()->GetSubsystem<USOFLevelSpawnSubsystem>())
	{
		SpawnSys->SpawnLevelContent(LevelDef);
	}
*/


/*void USOFModManager::SpawnInteractablesFromMod(const FString& ModId)
{
	UWorld* World = GetWorld();
	if (!World || !ContentRegistry) return;

	int32 SpawnedCount = 0;

	for (USOFInteractableDefinition* Def : ContentRegistry->GetAllInteractables())
	{
		if (!Def || Def->ActorClass.IsNull()) continue;

		UClass* ActorClass = Def->ActorClass.LoadSynchronous();
		if (!ActorClass) continue;

		// Position aus dem Data Asset
		const FVector Location = Def->SpawnLocation;
		const FRotator Rotation = Def->SpawnRotation;

		ASOFInteractableActor* Spawned = World->SpawnActor<ASOFInteractableActor>(
			ActorClass,
			Location,
			Rotation
		);

		if (Spawned)
		{
			UE_LOG(LogTemp, Log, TEXT("SOF: Spawned '%s' at %s"),
				*Def->InteractableId.ToString(),
				*Location.ToString());
			SpawnedCount++;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF: Spawned %d interactables"), SpawnedCount);
	*/
	/*
	UWorld* World = GetWorld();
	if (!World || !ContentRegistry) return;

	int32 SpawnedCount = 0;

	for (USOFInteractableDefinition* Def : ContentRegistry->GetAllInteractables())
	{
		if (!Def || Def->ActorClass.IsNull()) continue;

		UClass* ActorClass = Def->ActorClass.LoadSynchronous();
		if (!ActorClass) continue;

		ASOFInteractableActor* Spawned = World->SpawnActor<ASOFInteractableActor>(
			ActorClass,
			FVector(SpawnedCount * 200.f, 0, 200), // hard codiert !!!
			FRotator::ZeroRotator
		);

		if (Spawned)
		{
			UE_LOG(LogTemp, Log, TEXT("SOF: Spawned '%s'"), *Def->InteractableId.ToString());
			SpawnedCount++;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF: Spawned %d interactables"), SpawnedCount)*/


	/*
	UWorld* World = GetWorld();
	if (!World) return;

	// Data Asset laden
	USOFInteractableDefinition* Def = LoadObject<USOFInteractableDefinition>(
		nullptr,
		TEXT("/Game/SOF/DA_Interactable_Door.DA_Interactable_Door")
	);

	if (!Def)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: DA_Interactable_Door not found"));
		return;
	}

	if (!Def->ActorClass)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ActorClass is null in DA_Interactable_Door"));
		return;
	}

	// Spawn
	ASOFInteractableActor* Spawned = World->SpawnActor<ASOFInteractableActor>(
		Def->ActorClass,
		FVector(0, 0, 200),
		FRotator::ZeroRotator
	);

	if (Spawned)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Spawned '%s' from Data Asset"), *Def->InteractableId.ToString());
	}*/

	/*
	UWorld* World = GetWorld();
	if (!World || !ContentRegistry) return;

	// Alle Interactables des Mods holen
	for (USOFInteractableDefinition* Def : ContentRegistry->GetAllInteractables())
	{
		if (!Def || !Def->ActorClass) continue;

		World->SpawnActor<ASOFInteractableActor>(
			Def->ActorClass,
			FVector(0, 0, 200),
			FRotator::ZeroRotator
		);

		UE_LOG(LogTemp, Log, TEXT("SOF: Spawned %s"), *Def->InteractableId.ToString());
	}*/

	/*
	UWorld* World = GetWorld();
	if (!World) return;

	// Test-Spawn einer Door
	FVector Location = FVector(0, 0, 200);
	FRotator Rotation = FRotator::ZeroRotator;

	ASOFDoor* Door = World->SpawnActor<ASOFDoor>(
		ASOFDoor::StaticClass(),
		Location,
		Rotation
	);

	if (Door)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Spawned TestDoor at %s"), *Location.ToString());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Failed to spawn TestDoor"));
	}

	// Später: echte Interactables aus Registry laden
	// if (USOFContentRegistry* Registry = GetContentRegistry())
	// {
	//     for (USOFInteractableDefinition* Def : Registry->GetAllInteractables())
	//     {
	//         SpawnInteractableFromDefinition(Def);
	//     }
	// }*/


	/*
	// test spawn
	TArray<FSOFInteractableSpawn> Spawns;

	// Test-Eintrag (kannst du später entfernen)
	FSOFInteractableSpawn TestSpawn;
	TestSpawn.InteractableId = FName(TEXT("TestDoor"));
	TestSpawn.Location = FVector(0, 0, 100);
	TestSpawn.Rotation = FRotator::ZeroRotator;
	Spawns.Add(TestSpawn);

	for (const FSOFInteractableSpawn& Spawn : Spawns)
	{
		UE_LOG(LogTemp, Log, TEXT("SOF: Would spawn %s at %s"),
			*Spawn.InteractableId.ToString(), *Spawn.Location.ToString());
	}

	// Beispiel: Interactables aus einer Liste im Mod laden
	// Hier musst du deine bestehende Mod-Datenstruktur anpassen
	// (z. B. aus mod.json oder einem Data Asset)
	*/



	/*
	TArray<FSOFInteractableSpawn> Spawns; // <- Hier deine Daten einlesen

	for (const FSOFInteractableSpawn& Spawn : Spawns)
	{
		// Definition suchen
		USOFInteractableDefinition* Def =  xxxxxxx ; // Registry->FindInteractable(Spawn.InteractableId) //;
		if (!Def || Def->ActorClass.IsNull()) continue;

		UClass* ActorClass = Def->ActorClass.LoadSynchronous();
		if (!ActorClass) continue;

		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AActor* Spawned = GetWorld()->SpawnActor<AActor>(ActorClass, Spawn.Location, Spawn.Rotation, Params);
		if (!Spawned) continue;

		// Spezialfall: Spaceship-Module anwenden
		if (Def->InteractableType == ESOFInteractableType::Spaceship)
		{
			if (ASOFSpaceship* Ship = Cast<ASOFSpaceship>(Spawned))
			{
				for (const auto& Module : Def->SpaceshipModules)
				{
					Ship->AddModule(Module.Key, Module.Value);
				}
				Ship->BuildShip();
			}
		}

		UE_LOG(LogTemp, Log, TEXT("SOF: Spawned interactable '%s' at %s"),
			*Spawn.InteractableId.ToString(), *Spawn.Location.ToString());
	}*/
//}

// sauberer
/*void USOFModManager::SpawnInteractablesForLevel(USOFLevelDefinition* LevelDef)
{
	if (!LevelDef || !GetWorld() || !ContentRegistry) return;

	UWorld* World = GetWorld();

	for (const FSOFSpawnPoint& Spawn : LevelDef->InteractableSpawnPoints)
	{
		// InteractableId fehlt in FSOFSpawnPoint – wir nehmen den MarkerName als Id
		USOFInteractableDefinition* Def = ContentRegistry->FindInteractable(Spawn.MarkerName);
		if (!Def || Def->ActorClass.IsNull()) continue;

		UClass* ActorClass = Def->ActorClass.LoadSynchronous();
		if (!ActorClass) continue;

		World->SpawnActor<ASOFInteractableActor>(
			ActorClass,
			Spawn.Location,
			Spawn.Rotation
		);
	}
}*/


// Interactables
/*void USOFModManager::SpawnInteractablesForProfession(USOFProfessionDefinition* Profession)
{
	if (!Profession) return;

	// Variante A: Über ModId der Profession
	if (!Profession->ProfessionId.IsNone())
	{
		SpawnInteractablesFromMod(Profession->ProfessionId.ToString());
		//SpawnInteractablesForLevel(Profession->ProfessionId.ToString());
		return;
	}

	// Variante B: Falls die Profession selbst eine Liste von Interactables enthält
	// (du müsstest das Data Asset entsprechend erweitern)
	UE_LOG(LogTemp, Log, TEXT("SOF: Spawning interactables for profession %s"), *Profession->ProfessionId.ToString());
}*/

/*void USOFModManager::SpawnInteractablesFromMod(const FString& ModId)
{
	if (ModId.IsEmpty()) return;

	UWorld* World = GetWorld();
	if (!World) return;

	USOFContentRegistry* Registry = GetContentRegistry();
	if (!Registry) return;

	// Beispiel: Alle NPCs des Mods spawnen
	for (USOFNpcDefinition* NpcDef : Registry->GetAllNpcs())
	{
		if (!NpcDef || NpcDef->NpcId != ModId) continue;

		SpawnNpcFromDefinition(NpcDef);
	}

	// Beispiel: Alle Terminals / Doors / Elevators spawnen
	// (Hier musst du die entsprechende Liste aus der Registry holen)
	// for (USOFInteractableDefinition* Def : Registry->GetAllInteractables())
	// {
	//     if (Def && Def->ModId == ModId)
	//     {
	//         SpawnInteractableFromDefinition(Def);
	//     }
	// }

	UE_LOG(LogTemp, Log, TEXT("SOF: Finished spawning interactables for mod %s"), *ModId);
}*/

/*void USOFModManager::SpawnNpcFromDefinition(USOFNpcDefinition* NpcDef)
{
	if (!NpcDef || !GetWorld()) return;

	// Spawn-Position aus der Definition lesen
	//FVector SpawnLocation = NpcDef->SpawnLocation;
	//FRotator SpawnRotation = NpcDef->SpawnRotation;

	// Actor spawnen
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	*/
	/*ASOFInteractableNpc* Npc = GetWorld()->SpawnActor<ASOFInteractableNpc>(
		ASOFInteractableNpc::StaticClass(),
		SpawnLocation,
		SpawnRotation,
		SpawnParams
	);*/

	/*if (Npc)
	{
		// Definition an den NPC übergeben
		Npc->InitializeFromDefinition(NpcDef);
		UE_LOG(LogTemp, Log, TEXT("SOF: Spawned NPC %s"), *NpcDef->NpcId.ToString());
	}*/
//}

/*void USOFModManager::SpawnInteractableFromDefinition(USOFInteractableDefinition* Def)
{
	if (!Def || !GetWorld()) return;

	UClass* ActorClass = Def->ActorClass.LoadSynchronous();
	if (!ActorClass) return;

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	*/

	/*AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(
		ActorClass,
		Def->SpawnLocation,
		Def->SpawnRotation,
		SpawnParams
	);*/

	/*if (SpawnedActor)
	{
		// Optional: Initialisierung aufrufen
		if (ASOFInteractableActor* Interactable = Cast<ASOFInteractableActor>(SpawnedActor))
		{
			Interactable->InitializeFromDefinition(Def);
		}
		UE_LOG(LogTemp, Log, TEXT("SOF: Spawned interactable %s"), *Def->InteractableId.ToString());
	}*/
//}