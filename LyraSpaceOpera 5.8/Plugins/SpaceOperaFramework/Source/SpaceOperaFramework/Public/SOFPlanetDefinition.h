// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFPlanetDefinition.generated.h"

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFPlanetDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Eindeutige ID (z.B. "NewEden") */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Planet")
	FName PlanetId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Planet")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Planet")
	FText Description;

	/** Der eigentliche Level, der geladen wird */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Planet")
	TSoftObjectPtr<UWorld> Level;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Planet")
	TSoftObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Properties")
	float Gravity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Properties")
	FString Atmosphere;				// z.B. "breathable", "none", "toxic"

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Properties")
	FString DangerLevel;

	/** Optionale Moons / Stationen etc. können später ergänzt werden */

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	TArray<FName> Tags;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("SOFPlanet", PlanetId);
	}
};