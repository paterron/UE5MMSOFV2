// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#pragma once

#include "Engine/AssetManager.h"
#include "AssetRegistry/AssetRegistryModule.h"

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SOFModInfo.h"
#include "DATA/SOFInteractableSpawn.h"
#include "DATA/SOFNpcDefinition.h"
#include "DATA/SOFInteractableDefinition.h"

#include "SOFModManager.generated.h"

class USOFContentRegistry;
class USOFLevelDefinition;

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFModManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Debug / Test */
	void RegisterConsoleCommands();
	void UnregisterConsoleCommands();

	/** Scannt den Mods-Ordner und liest alle mod.json */
	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	void ScanForMods();

	UFUNCTION(BlueprintPure, Category = "SOF|Mods")
	TArray<FSOFModInfo> GetFoundMods() const;

	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	bool EnableMod(const FString& ModId);

	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	bool DisableMod(const FString& ModId);

	UFUNCTION(BlueprintPure, Category = "SOF|Mods")
	bool IsModEnabled(const FString& ModId) const;

	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	void EnableAllMods();

	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	void DisableAllMods();

	UFUNCTION(BlueprintPure, Category = "SOF|Mods")
	USOFContentRegistry* GetContentRegistry() const { return ContentRegistry; }

	// Data Definitions
	UFUNCTION(BlueprintCallable, Category = "SOF|Level")
	void TravelToPlanetById(FName PlanetId);

	//UFUNCTION(BlueprintCallable, Category = "SOF|Weapons")
	//bool GiveWeaponToPlayer(FName WeaponId);

	// Mods Loading Order
	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	bool MoveModUp(const FString& ModId);

	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	bool MoveModDown(const FString& ModId);

	UFUNCTION(BlueprintPure, Category = "SOF|Mods")
	TArray<FString> GetLoadOrder() const { return LoadOrder; }

	// Liefert die Mods in der aktuellen Load-Order
	UFUNCTION(BlueprintPure, Category = "SOF|Mods")
	TArray<FSOFModInfo> GetFoundModsOrdered() const;

	// Speicher & Laden
	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	void SaveModConfiguration();

	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	void LoadModConfiguration();

	UFUNCTION(BlueprintCallable, Category = "SOF|Mods")
	void ApplySavedConfiguration();

	// Interactable Objects
	//UFUNCTION(BlueprintCallable, Category = "SOF|Spawn")
	//void SpawnInteractablesFromMod(const FString& ModId);

	// Interactables
	// Spawnt alle Interactables, die zu einer bestimmten Profession / einem Mod gehören
	//UFUNCTION(BlueprintCallable, Category = "SOF|ModManager")
	//void SpawnInteractablesForProfession(USOFProfessionDefinition* Profession);

	//void SpawnNpcFromDefinition(USOFNpcDefinition* NpcDef);
	//void SpawnInteractableFromDefinition(USOFInteractableDefinition* Def);

	//void SpawnInteractablesForLevel(USOFLevelDefinition* LevelDef);

protected:
	bool LoadModManifest(const FString& ModDirectory, FSOFModInfo& OutInfo);
	bool MountMod(FSOFModInfo& ModInfo);
	bool UnmountMod(FSOFModInfo& ModInfo);
	void RegisterModContent(const FSOFModInfo& ModInfo);
	void UnregisterModContent(const FSOFModInfo& ModInfo);

	/** Lädt alle relevanten Primary Data Assets eines Mods */
	void LoadAndRegisterDataAssets(const FSOFModInfo& ModInfo);

	/** Hilfsfunktion: Sucht Assets eines bestimmten Typs unter dem Mount Point */
	template<typename T>
	TArray<T*> LoadAssetsOfType(const FString& MountPoint, FName AssetType);

private:
	UPROPERTY()
	TMap<FString, FSOFModInfo> FoundMods;

	// Reihenfolge der Mods (Load Order)
	UPROPERTY()
	TArray<FString> LoadOrder;

	UPROPERTY()
	TObjectPtr<USOFContentRegistry> ContentRegistry;

	/** Relativer Pfad zum Mods-Ordner (z.B. "Mods") */
	FString ModsDirectory = TEXT("Mods");

	// Debug / Test: Konsolenbefehle registrieren
	TArray<IConsoleObject*> ConsoleCommands;
};