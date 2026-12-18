// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DATA/SOFLevelDefinition.h"
#include "SOFLevelSpawnSubsystem.generated.h"

class USOFLevelDefinition;

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFLevelSpawnSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "SOF|Level")
	void SpawnLevelContent(USOFLevelDefinition* LevelDef);

	void GetSpawnTransform(const FSOFSpawnPoint& SpawnPoint, FVector& OutLocation, FRotator& OutRotation) const;

protected:
	void SpawnNPCs(USOFLevelDefinition* LevelDef);
	void SpawnInteractables(USOFLevelDefinition* LevelDef);

	AActor* FindSpawnMarker(FName MarkerName) const;
};