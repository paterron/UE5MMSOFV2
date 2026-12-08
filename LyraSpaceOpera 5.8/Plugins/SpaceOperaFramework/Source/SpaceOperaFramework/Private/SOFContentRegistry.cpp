// Fill out your copyright notice in the Description page of Project Settings.


#include "SOFContentRegistry.h"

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

void USOFContentRegistry::UnregisterAllFromMod(const FString& ModId)
{
	UnregisterWeaponsFromMod(ModId);
	UnregisterPlanetsFromMod(ModId);
}