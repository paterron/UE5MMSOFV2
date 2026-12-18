// Fill out your copyright notice in the Description page of Project Settings.

#include "SOFContentRegistry.h"
#include "DATA/SOFWeaponDefinition.h"
#include "DATA/SOFPlanetDefinition.h"
#include "DATA/SOFItemDefinition.h"
#include "DATA/SOFFactionDefinition.h"
#include "DATA/SOFQuestDefinition.h"
#include "DATA/SOFNpcDefinition.h"
#include "DATA/SOFProfessionDefinition.h"
#include "DATA/SOFLevelDefinition.h"
#include "DATA/SOFInteractableDefinition.h"

// === Weapons ===
void USOFContentRegistry::RegisterWeapon(const FString& ModId, USOFWeaponDefinition* WeaponDef)
{
	if (!WeaponDef || WeaponDef->WeaponId.IsNone())
	{
		return;
	}

	WeaponsByMod.FindOrAdd(ModId).Add(WeaponDef);
	WeaponLookup.Add(WeaponDef->WeaponId, WeaponDef);

	UE_LOG(LogTemp, Log, TEXT("SOF: Registered weapon '%s' from mod %s"), *WeaponDef->WeaponId.ToString(), *ModId);
}

void USOFContentRegistry::UnregisterWeaponsFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFWeaponDefinition>>* Weapons = WeaponsByMod.Find(ModId))
	{
		for (USOFWeaponDefinition* Weapon : *Weapons)
		{
			if (Weapon)
			{
				WeaponLookup.Remove(Weapon->WeaponId);
			}
		}
		WeaponsByMod.Remove(ModId);
	}
}

TArray<USOFWeaponDefinition*> USOFContentRegistry::GetAllWeapons() const
{
	TArray<USOFWeaponDefinition*> Result;
	Result.Reserve(WeaponLookup.Num());
	for (const TPair<FName, TObjectPtr<USOFWeaponDefinition>>& Pair : WeaponLookup)
	{
		Result.Add(Pair.Value.Get());
	}
	return Result;
}

USOFWeaponDefinition* USOFContentRegistry::FindWeapon(FName WeaponId) const
{
	if (const TObjectPtr<USOFWeaponDefinition>* Found = WeaponLookup.Find(WeaponId))
	{
		return *Found;
	}
	return nullptr;
}

// === Planets ===
void USOFContentRegistry::RegisterPlanet(const FString& ModId, USOFPlanetDefinition* PlanetDef)
{
	if (!PlanetDef || PlanetDef->PlanetId.IsNone())
	{
		return;
	}

	PlanetsByMod.FindOrAdd(ModId).Add(PlanetDef);
	PlanetLookup.Add(PlanetDef->PlanetId, PlanetDef);

	UE_LOG(LogTemp, Log, TEXT("SOF: Registered planet '%s' from mod %s"), *PlanetDef->PlanetId.ToString(), *ModId);
}

void USOFContentRegistry::UnregisterPlanetsFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFPlanetDefinition>>* Planets = PlanetsByMod.Find(ModId))
	{
		for (USOFPlanetDefinition* Planet : *Planets)
		{
			if (Planet)
			{
				PlanetLookup.Remove(Planet->PlanetId);
			}
		}
		PlanetsByMod.Remove(ModId);
	}
}

TArray<USOFPlanetDefinition*> USOFContentRegistry::GetAllPlanets() const
{
	TArray<USOFPlanetDefinition*> Result;
	//PlanetLookup.GenerateValueArray(Result);
	Result.Reserve(PlanetLookup.Num());
	for (const TPair<FName, TObjectPtr<USOFPlanetDefinition>>& Pair : PlanetLookup)
	{
		Result.Add(Pair.Value.Get());
	}
	return Result;

}

USOFPlanetDefinition* USOFContentRegistry::FindPlanet(FName PlanetId) const
{
	if (const TObjectPtr<USOFPlanetDefinition>* Found = PlanetLookup.Find(PlanetId))
	{
		return *Found;
	}
	return nullptr;
}

// === Items ===
void USOFContentRegistry::RegisterItem(const FString& ModId, USOFItemDefinition* ItemDef)
{
	if (!ItemDef || ItemDef->ItemId.IsNone()) return;

	ItemsByMod.FindOrAdd(ModId).Add(ItemDef);
	ItemLookup.Add(ItemDef->ItemId, ItemDef);
	UE_LOG(LogTemp, Log, TEXT("SOF: Registered item '%s' from mod %s"), *ItemDef->ItemId.ToString(), *ModId);
}

void USOFContentRegistry::UnregisterItemsFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFItemDefinition>>* Items = ItemsByMod.Find(ModId))
	{
		for (USOFItemDefinition* Item : *Items)
		{
			if (Item) ItemLookup.Remove(Item->ItemId);
		}
		ItemsByMod.Remove(ModId);
	}
}

TArray<USOFItemDefinition*> USOFContentRegistry::GetAllItems() const
{
	TArray<USOFItemDefinition*> Result;
	//ItemLookup.GenerateValueArray(Result);
	Result.Reserve(ItemLookup.Num());
	for (const TPair<FName, TObjectPtr<USOFItemDefinition>>& Pair : ItemLookup)
	{
		Result.Add(Pair.Value.Get());
	}
	return Result;
}

USOFItemDefinition* USOFContentRegistry::FindItem(FName ItemId) const
{
	if (const TObjectPtr<USOFItemDefinition>* Found = ItemLookup.Find(ItemId))
		return *Found;
	return nullptr;
}

// === Factions ===
void USOFContentRegistry::RegisterFaction(const FString& ModId, USOFFactionDefinition* FactionDef)
{
	if (!FactionDef || FactionDef->FactionId.IsNone()) return;

	FactionsByMod.FindOrAdd(ModId).Add(FactionDef);
	FactionLookup.Add(FactionDef->FactionId, FactionDef);
	UE_LOG(LogTemp, Log, TEXT("SOF: Registered faction '%s' from mod %s"), *FactionDef->FactionId.ToString(), *ModId);
}

void USOFContentRegistry::UnregisterFactionsFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFFactionDefinition>>* Factions = FactionsByMod.Find(ModId))
	{
		for (USOFFactionDefinition* Faction : *Factions)
		{
			if (Faction) FactionLookup.Remove(Faction->FactionId);
		}
		FactionsByMod.Remove(ModId);
	}
}

TArray<USOFFactionDefinition*> USOFContentRegistry::GetAllFactions() const
{
	TArray<USOFFactionDefinition*> Result;
	//FactionLookup.GenerateValueArray(Result);
	Result.Reserve(FactionLookup.Num());
	for (const TPair<FName, TObjectPtr<USOFFactionDefinition>>& Pair : FactionLookup)
	{
		Result.Add(Pair.Value.Get());
	}
	return Result;
}

USOFFactionDefinition* USOFContentRegistry::FindFaction(FName FactionId) const
{
	if (const TObjectPtr<USOFFactionDefinition>* Found = FactionLookup.Find(FactionId))
		return *Found;
	return nullptr;
}

// === Characters ===
void USOFContentRegistry::RegisterCharacter(const FString& ModId, USOFCharacterDefinition* CharacterDef)
{
	if (!CharacterDef || CharacterDef->CharacterId.IsNone()) return;

	CharactersByMod.FindOrAdd(ModId).Add(CharacterDef);
	CharacterLookup.Add(CharacterDef->CharacterId, CharacterDef);
	UE_LOG(LogTemp, Log, TEXT("SOF: Registered character '%s' from mod %s"), *CharacterDef->CharacterId.ToString(), *ModId);
}

void USOFContentRegistry::UnregisterCharactersFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFCharacterDefinition>>* Characters = CharactersByMod.Find(ModId))
	{
		for (USOFCharacterDefinition* Char : *Characters)
		{
			if (Char) CharacterLookup.Remove(Char->CharacterId);
		}
		CharactersByMod.Remove(ModId);
	}
}

TArray<USOFCharacterDefinition*> USOFContentRegistry::GetAllCharacters() const
{
	TArray<USOFCharacterDefinition*> Result;
	//CharacterLookup.GenerateValueArray(Result);
	Result.Reserve(CharacterLookup.Num());
	for (const TPair<FName, TObjectPtr<USOFCharacterDefinition>>& Pair : CharacterLookup)
	{
		Result.Add(Pair.Value.Get());
	}
	return Result;
}

USOFCharacterDefinition* USOFContentRegistry::FindCharacter(FName CharacterId) const
{
	if (const TObjectPtr<USOFCharacterDefinition>* Found = CharacterLookup.Find(CharacterId))
		return *Found;
	return nullptr;
}

// === Quests ===
void USOFContentRegistry::RegisterQuest(const FString& ModId, USOFQuestDefinition* QuestDef)
{
	if (!QuestDef || QuestDef->QuestId.IsNone()) return;

	QuestsByMod.FindOrAdd(ModId).Add(QuestDef);
	QuestLookup.Add(QuestDef->QuestId, QuestDef);

	UE_LOG(LogTemp, Log, TEXT("SOF: Registered quest '%s' from mod %s"),
		*QuestDef->QuestId.ToString(), *ModId);
}

void USOFContentRegistry::UnregisterQuestsFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFQuestDefinition>>* Quests = QuestsByMod.Find(ModId))
	{
		for (USOFQuestDefinition* Quest : *Quests)
		{
			if (Quest)
			{
				QuestLookup.Remove(Quest->QuestId);
			}
		}
		QuestsByMod.Remove(ModId);
	}
}

TArray<USOFQuestDefinition*> USOFContentRegistry::GetAllQuests() const
{
	TArray<USOFQuestDefinition*> Result;
	//QuestLookup.GenerateValueArray(Result);
	Result.Reserve(QuestLookup.Num());
	for (const TPair<FName, TObjectPtr<USOFQuestDefinition>>& Pair : QuestLookup)
	{
		Result.Add(Pair.Value.Get());
	}
	return Result;
}

USOFQuestDefinition* USOFContentRegistry::FindQuest(FName QuestId) const
{
	if (const TObjectPtr<USOFQuestDefinition>* Found = QuestLookup.Find(QuestId))
	{
		return *Found;
	}
	return nullptr;
}

// === NPCs ===
void USOFContentRegistry::RegisterNpc(const FString& ModId, USOFNpcDefinition* NpcDef)
{
	if (!NpcDef || NpcDef->NpcId.IsNone()) return;

	NpcsByMod.FindOrAdd(ModId).Add(NpcDef);
	NpcLookup.Add(NpcDef->NpcId, NpcDef);

	UE_LOG(LogTemp, Log, TEXT("SOF: Registered NPC '%s' from mod %s"),
		*NpcDef->NpcId.ToString(), *ModId);
}

void USOFContentRegistry::UnregisterNpcsFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFNpcDefinition>>* Npcs = NpcsByMod.Find(ModId))
	{
		for (USOFNpcDefinition* Npc : *Npcs)
		{
			if (Npc)
			{
				NpcLookup.Remove(Npc->NpcId);
			}
		}
		NpcsByMod.Remove(ModId);
	}
}

TArray<USOFNpcDefinition*> USOFContentRegistry::GetAllNpcs() const
{
	TArray<USOFNpcDefinition*> Result;
	//NpcLookup.GenerateValueArray(Result);
	Result.Reserve(NpcLookup.Num());
	for (const TPair<FName, TObjectPtr<USOFNpcDefinition>>& Pair : NpcLookup)
	{
		Result.Add(Pair.Value.Get());
	}
	return Result;
}

USOFNpcDefinition* USOFContentRegistry::FindNpc(FName NpcId) const
{
	if (const TObjectPtr<USOFNpcDefinition>* Found = NpcLookup.Find(NpcId))
	{
		return *Found;
	}
	return nullptr;
}

// === Professions ===
void USOFContentRegistry::RegisterProfession(const FString& ModId, USOFProfessionDefinition* ProfessionDef)
{
	if (!ProfessionDef || ProfessionDef->ProfessionId.IsNone()) return;

	ProfessionsByMod.FindOrAdd(ModId).Add(ProfessionDef);
	ProfessionLookup.Add(ProfessionDef->ProfessionId, ProfessionDef);

	UE_LOG(LogTemp, Log, TEXT("SOF: Registered profession '%s' from mod %s"),
		*ProfessionDef->ProfessionId.ToString(), *ModId);
}

void USOFContentRegistry::UnregisterProfessionsFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFProfessionDefinition>>* Profs = ProfessionsByMod.Find(ModId))
	{
		for (USOFProfessionDefinition* Prof : *Profs)
		{
			if (Prof)
			{
				ProfessionLookup.Remove(Prof->ProfessionId);
			}
		}
		ProfessionsByMod.Remove(ModId);
	}
}

TArray<USOFProfessionDefinition*> USOFContentRegistry::GetAllProfessions() const
{
	TArray<USOFProfessionDefinition*> Result;
	//ProfessionLookup.GenerateValueArray(Result);
	Result.Reserve(ProfessionLookup.Num());
	for (const TPair<FName, TObjectPtr<USOFProfessionDefinition>>& Pair : ProfessionLookup)
	{
		Result.Add(Pair.Value.Get());
	}
	return Result;
}

USOFProfessionDefinition* USOFContentRegistry::FindProfession(FName ProfessionId) const
{
	if (const TObjectPtr<USOFProfessionDefinition>* Found = ProfessionLookup.Find(ProfessionId))
	{
		return *Found;
	}
	return nullptr;
}

// === Menu Backgrounds ===
void USOFContentRegistry::RegisterMenuBackground(const FString& ModId, USOFMenuBackgroundDefinition* Def)
{
	if (!Def || Def->BackgroundId.IsNone()) return;

	MenuBackgroundsByMod.FindOrAdd(ModId).Add(Def);

	// Besten Eintrag pro Typ merken
	if (USOFMenuBackgroundDefinition* Existing = BestBackgroundByType.FindRef(Def->BackgroundType))
	{
		if (Def->Priority > Existing->Priority)
		{
			BestBackgroundByType.Add(Def->BackgroundType, Def);
		}
	}
	else
	{
		BestBackgroundByType.Add(Def->BackgroundType, Def);
	}

	UE_LOG(LogTemp, Log, TEXT("SOF: Registered menu background '%s' (%s) from mod %s"),
		*Def->BackgroundId.ToString(),
		*UEnum::GetValueAsString(Def->BackgroundType),
		*ModId);
}

void USOFContentRegistry::UnregisterMenuBackgroundsFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFMenuBackgroundDefinition>>* Backgrounds = MenuBackgroundsByMod.Find(ModId))
	{
		for (USOFMenuBackgroundDefinition* Def : *Backgrounds)
		{
			if (Def)
			{
				// Best-Eintrag neu berechnen falls nötig
				if (BestBackgroundByType.FindRef(Def->BackgroundType) == Def)
				{
					BestBackgroundByType.Remove(Def->BackgroundType);
				}
			}
		}
		MenuBackgroundsByMod.Remove(ModId);
	}
}

USOFMenuBackgroundDefinition* USOFContentRegistry::FindMenuBackground(ESOFMenuBackgroundType Type) const
{
	if (const TObjectPtr<USOFMenuBackgroundDefinition>* Found = BestBackgroundByType.Find(Type))
	{
		return *Found;
	}
	return nullptr;
}

TArray<USOFMenuBackgroundDefinition*> USOFContentRegistry::GetAllMenuBackgrounds() const
{
	TArray<USOFMenuBackgroundDefinition*> Result;
	for (const auto& Pair : MenuBackgroundsByMod)
	{
		for (USOFMenuBackgroundDefinition* Def : Pair.Value)
		{
			if (Def) Result.Add(Def);
		}
	}
	return Result;
}

// === Levels ==
void USOFContentRegistry::RegisterLevel(const FString& ModId, USOFLevelDefinition* LevelDef)
{
	if (!LevelDef || LevelDef->LevelId.IsNone()) return;

	LevelsByMod.FindOrAdd(ModId).Add(LevelDef);
	LevelLookup.Add(LevelDef->LevelId, LevelDef);
}

void USOFContentRegistry::UnregisterLevelsFromMod(const FString& ModId)
{
	if (TArray<TObjectPtr<USOFLevelDefinition>>* Levels = LevelsByMod.Find(ModId))
	{
		for (USOFLevelDefinition* Def : *Levels)
		{
			if (Def)
			{
				LevelLookup.Remove(Def->LevelId);
			}
		}
		LevelsByMod.Remove(ModId);
	}
}

TArray<USOFLevelDefinition*> USOFContentRegistry::GetAllLevels() const
{
	TArray<USOFLevelDefinition*> Result;
	for (const auto& Pair : LevelLookup)
	{
		if (Pair.Value)
		{
			Result.Add(Pair.Value);
		}
	}
	return Result;
}

USOFLevelDefinition* USOFContentRegistry::FindLevel(FName LevelId) const
{
	if (const TObjectPtr<USOFLevelDefinition>* Found = LevelLookup.Find(LevelId))
	{
		return Found->Get();
	}
	return nullptr;
}

// Unregister all
void USOFContentRegistry::UnregisterAllFromMod(const FString& ModId)
{
	UnregisterWeaponsFromMod(ModId);
	UnregisterPlanetsFromMod(ModId);
	UnregisterItemsFromMod(ModId);
	UnregisterFactionsFromMod(ModId);
	UnregisterCharactersFromMod(ModId);
	UnregisterQuestsFromMod(ModId);
	UnregisterNpcsFromMod(ModId);
	UnregisterProfessionsFromMod(ModId);
	UnregisterMenuBackgroundsFromMod(ModId);
	UnregisterLevelsFromMod(ModId);

	UnregisterInteractablesFromMod(ModId);
}

// Interactables
void USOFContentRegistry::RegisterInteractable(const FString& ModId, USOFInteractableDefinition* Interactable)
{
	if (!Interactable) return;
	RegisteredInteractables.AddUnique(Interactable);
	UE_LOG(LogTemp, Log, TEXT("SOF: Registered interactable '%s' from mod %s"),
		*Interactable->InteractableId.ToString(), *ModId);
}

void USOFContentRegistry::UnregisterInteractablesFromMod(const FString& ModId)
{
	// Optional: später nach ModId filtern
	RegisteredInteractables.RemoveAll([](const TObjectPtr<USOFInteractableDefinition>& Item)
		{
			return !Item;
		});
}

TArray<USOFInteractableDefinition*> USOFContentRegistry::GetAllInteractables() const
{
	TArray<USOFInteractableDefinition*> Result;
	for (const auto& Item : RegisteredInteractables)
	{
		if (Item) Result.Add(Item);
	}
	return Result;
}

USOFInteractableDefinition* USOFContentRegistry::FindInteractable(FName InteractableId) const
{
	for (const auto& Item : RegisteredInteractables)
	{
		if (Item && Item->InteractableId == InteractableId)
		{
			return Item;
		}
	}
	return nullptr;
}

/*void USOFContentRegistry::UnregisterInteractablesFromMod(const FString& ModId)
{
	// Einfache Variante: alle entfernen (später nach ModId filtern)
	RegisteredInteractables.Empty();
	UE_LOG(LogTemp, Log, TEXT("SOF: Unregistered interactables from mod %s"), *ModId);
}*/