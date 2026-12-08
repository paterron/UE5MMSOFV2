// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SOFModInfo.generated.h"

USTRUCT(BlueprintType)
struct SPACEOPERAFRAMEWORK_API FSOFModInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "SOF|Mod")
	FString ModId;

	UPROPERTY(BlueprintReadOnly, Category = "SOF|Mod")
	FString DisplayName;

	UPROPERTY(BlueprintReadOnly, Category = "SOF|Mod")
	FString Version;

	UPROPERTY(BlueprintReadOnly, Category = "SOF|Mod")
	FString Author;

	UPROPERTY(BlueprintReadOnly, Category = "SOF|Mod")
	FString Description;

	/** Vollständiger Pfad zur .pak Datei */
	UPROPERTY(BlueprintReadOnly, Category = "SOF|Mod")
	FString PakPath;

	/** z.B. "/MyCoolMod/" */
	UPROPERTY(BlueprintReadOnly, Category = "SOF|Mod")
	FString MountPoint;

	UPROPERTY(BlueprintReadOnly, Category = "SOF|Mod")
	bool bIsMounted = false;

	UPROPERTY(BlueprintReadOnly, Category = "SOF|Mod")
	bool bIsEnabled = false;
};
