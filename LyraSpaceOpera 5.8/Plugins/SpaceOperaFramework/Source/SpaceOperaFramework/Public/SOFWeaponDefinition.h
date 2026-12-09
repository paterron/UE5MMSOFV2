// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFWeaponDefinition.generated.h"

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFWeaponDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Eindeutige ID der Waffe (z.B. "LaserRifle_Mk2") */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	FName WeaponId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TSoftObjectPtr<USkeletalMesh> Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TSoftObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	float Damage = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	float FireRate = 1.0f;			// Schüsse pro Sekunde

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	int32 MagazineSize = 30;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	float ReloadTime = 2.0f;

	/** Optionaler Lua-Script-Name (relativ zum Mod), z.B. "weapons/laser_rifle.lua" */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Logic")
	FString LuaScript;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	TArray<FName> Tags;

	/** Optional: Lyra Inventory Item Definition, die beim Geben verwendet wird */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lyra")
	TSoftClassPtr<UObject> LyraInventoryItemDefinition;

	// Für Primary Data Asset System
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("SOFWeapon", WeaponId);
	}
};