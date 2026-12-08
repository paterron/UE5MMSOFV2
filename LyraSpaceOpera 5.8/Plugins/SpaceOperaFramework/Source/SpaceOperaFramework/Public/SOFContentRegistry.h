// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "SOFWeaponDefinition.h"
#include "SOFPlanetDefinition.h"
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

	/** Entfernt sämtlichen Content eines Mods */
	UFUNCTION(BlueprintCallable, Category = "SOF|Registry")
	void UnregisterAllFromMod(const FString& ModId);

private:
	// Key = ModId
	TMap<FString, TArray<TObjectPtr<USOFWeaponDefinition>>> WeaponsByMod;
	TMap<FString, TArray<TObjectPtr<USOFPlanetDefinition>>> PlanetsByMod;

	// Schnelle Lookup-Maps
	TMap<FName, TObjectPtr<USOFWeaponDefinition>> WeaponLookup;
	TMap<FName, TObjectPtr<USOFPlanetDefinition>> PlanetLookup;
};