// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DATA/SOFPlanetDefinition.h"
#include "SOFLevelLoader.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSOFPlanetLoaded, USOFPlanetDefinition*, Planet);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSOFPlanetLoadFailed, USOFPlanetDefinition*, Planet);

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFLevelLoader : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Lädt den Level eines Planeten (Open Level) */
	UFUNCTION(BlueprintCallable, Category = "SOF|Level")
	void TravelToPlanet(USOFPlanetDefinition* Planet);

	/** Lädt den Level über die PlanetId */
	UFUNCTION(BlueprintCallable, Category = "SOF|Level")
	void TravelToPlanetById(FName PlanetId);

	/** Gibt den aktuell geladenen Planeten zurück (falls gesetzt) */
	UFUNCTION(BlueprintPure, Category = "SOF|Level")
	USOFPlanetDefinition* GetCurrentPlanet() const { return CurrentPlanet; }

	UPROPERTY(BlueprintAssignable, Category = "SOF|Level")
	FOnSOFPlanetLoaded OnPlanetLoaded;

	UPROPERTY(BlueprintAssignable, Category = "SOF|Level")
	FOnSOFPlanetLoadFailed OnPlanetLoadFailed;

	// Load Mod Level
	UFUNCTION(BlueprintCallable, Category = "SOF|Level")
	void TravelToLevel(USOFLevelDefinition* LevelDef);

	UFUNCTION(BlueprintCallable, Category = "SOF|Level")
	void TravelToLevelById(FName LevelId);

protected:
	void PerformTravel(USOFPlanetDefinition* Planet);

private:
	UPROPERTY()
	TObjectPtr<USOFPlanetDefinition> CurrentPlanet;
};