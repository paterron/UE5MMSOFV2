// Fill out your copyright notice in the Description page of Project Settings.
// Froschzeichen_paterron

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "DATA/SOFWeaponDefinition.h"
#include "DATA/SOFPlanetDefinition.h"
#include "DATA/SOFItemDefinition.h"
#include "DATA/SOFFactionDefinition.h"
#include "DATA/SOFCharacterDefinition.h"
#include "DATA/SOFQuestDefinition.h"
#include "DATA/SOFNpcDefinition.h"
#include "DATA/SOFProfessionDefinition.h"
#include "DATA/SOFMenuBackgroundDefinition.h"
#include "DATA/SOFLevelDefinition.h"

#include "SOFContentRegistry.generated.h"

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFContentRegistry : public UObject
{
	GENERATED_BODY()

public:
	// === Weapons ===
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterWeapon(const FString& ModId, USOFWeaponDefinition* WeaponDef);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterWeaponsFromMod(const FString& ModId);

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	TArray<USOFWeaponDefinition*> GetAllWeapons() const;

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	USOFWeaponDefinition* FindWeapon(FName WeaponId) const;

	// === Planets ===
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterPlanet(const FString& ModId, USOFPlanetDefinition* PlanetDef);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterPlanetsFromMod(const FString& ModId);

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	TArray<USOFPlanetDefinition*> GetAllPlanets() const;

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	USOFPlanetDefinition* FindPlanet(FName PlanetId) const;

	// === Items ===
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterItem(const FString& ModId, USOFItemDefinition* ItemDef);
	
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterItemsFromMod(const FString& ModId);
	
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	TArray<USOFItemDefinition*> GetAllItems() const;
	
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	USOFItemDefinition* FindItem(FName ItemId) const;

	// === Factions ===
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterFaction(const FString& ModId, USOFFactionDefinition* FactionDef);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterFactionsFromMod(const FString& ModId);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	TArray<USOFFactionDefinition*> GetAllFactions() const;

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	USOFFactionDefinition* FindFaction(FName FactionId) const;

	// === Characters ===
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterCharacter(const FString& ModId, USOFCharacterDefinition* CharacterDef);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterCharactersFromMod(const FString& ModId);

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	TArray<USOFCharacterDefinition*> GetAllCharacters() const;

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	USOFCharacterDefinition* FindCharacter(FName CharacterId) const;

	// === Quests ===
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterQuest(const FString& ModId, USOFQuestDefinition* QuestDef);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterQuestsFromMod(const FString& ModId);

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	TArray<USOFQuestDefinition*> GetAllQuests() const;

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	USOFQuestDefinition* FindQuest(FName QuestId) const;

	// === NPCs ===
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterNpc(const FString& ModId, USOFNpcDefinition* NpcDef);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterNpcsFromMod(const FString& ModId);

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	TArray<USOFNpcDefinition*> GetAllNpcs() const;

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	USOFNpcDefinition* FindNpc(FName NpcId) const;

	// === Professions ===
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterProfession(const FString& ModId, USOFProfessionDefinition* ProfessionDef);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterProfessionsFromMod(const FString& ModId);

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	TArray<USOFProfessionDefinition*> GetAllProfessions() const;

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	USOFProfessionDefinition* FindProfession(FName ProfessionId) const;

	// === Menu Backgrounds ===
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterMenuBackground(const FString& ModId, USOFMenuBackgroundDefinition* Def);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterMenuBackgroundsFromMod(const FString& ModId);

	// Gibt den Hintergrund mit der höchsten Priorität für den Typ zurück
	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	USOFMenuBackgroundDefinition* FindMenuBackground(ESOFMenuBackgroundType Type) const;

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	TArray<USOFMenuBackgroundDefinition*> GetAllMenuBackgrounds() const;

	// == Levels ==
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void RegisterLevel(const FString& ModId, USOFLevelDefinition* LevelDef);

	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterLevelsFromMod(const FString& ModId);

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	TArray<USOFLevelDefinition*> GetAllLevels() const;

	UFUNCTION(BlueprintPure, Category = "SOF|Registry")
	USOFLevelDefinition* FindLevel(FName LevelId) const;

	// Interactables
	void RegisterInteractable(const FString& ModId, USOFInteractableDefinition* Interactable);
	void UnregisterInteractablesFromMod(const FString& ModId);

	TArray<USOFInteractableDefinition*> GetAllInteractables() const;
	USOFInteractableDefinition* FindInteractable(FName InteractableId) const;


	/** Entfernt sämtlichen Content eines Mods */
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterAllFromMod(const FString& ModId);

private:
	// Key = ModId
	TMap<FString, TArray<TObjectPtr<USOFWeaponDefinition>>> WeaponsByMod;
	TMap<FString, TArray<TObjectPtr<USOFPlanetDefinition>>> PlanetsByMod;
	TMap<FString, TArray<TObjectPtr<USOFItemDefinition>>> ItemsByMod;
	TMap<FString, TArray<TObjectPtr<USOFFactionDefinition>>> FactionsByMod;
	TMap<FString, TArray<TObjectPtr<USOFCharacterDefinition>>> CharactersByMod;
	TMap<FString, TArray<TObjectPtr<USOFQuestDefinition>>> QuestsByMod;
	TMap<FString, TArray<TObjectPtr<USOFNpcDefinition>>> NpcsByMod;
	TMap<FString, TArray<TObjectPtr<USOFProfessionDefinition>>> ProfessionsByMod;
	TMap<FString, TArray<TObjectPtr<USOFMenuBackgroundDefinition>>> MenuBackgroundsByMod;
	TMap<FString, TArray<TObjectPtr<USOFLevelDefinition>>> LevelsByMod;

	TArray<TObjectPtr<USOFInteractableDefinition>> RegisteredInteractables;

	// Schnelle Lookup-Maps
	TMap<FName, TObjectPtr<USOFWeaponDefinition>> WeaponLookup;
	TMap<FName, TObjectPtr<USOFPlanetDefinition>> PlanetLookup;
	TMap<FName, TObjectPtr<USOFItemDefinition>> ItemLookup;
	TMap<FName, TObjectPtr<USOFFactionDefinition>> FactionLookup;
	TMap<FName, TObjectPtr<USOFCharacterDefinition>> CharacterLookup;
	TMap<FName, TObjectPtr<USOFQuestDefinition>> QuestLookup;
	TMap<FName, TObjectPtr<USOFNpcDefinition>> NpcLookup;
	TMap<FName, TObjectPtr<USOFProfessionDefinition>> ProfessionLookup;
	TMap<ESOFMenuBackgroundType, TObjectPtr<USOFMenuBackgroundDefinition>> BestBackgroundByType;
	TMap<FName, TObjectPtr<USOFLevelDefinition>> LevelLookup;
};