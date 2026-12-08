// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "SOFModMountHelper.generated.h"

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFModMountHelper : public UObject
{
	GENERATED_BODY()

public:
	/** Mountet eine Pak-Datei und gibt Erfolg zurück */
	UFUNCTION(BlueprintCallable, Category = "SOF|Mount")
	static bool MountPak(const FString& PakFilePath, const FString& MountPoint, int32 PakOrder = 0);

	UFUNCTION(BlueprintCallable, Category = "SOF|Mount")
	static bool UnmountPak(const FString& PakFilePath);

	UFUNCTION(BlueprintCallable, Category = "SOF|Mount")
	static void RegisterMountPoint(const FString& RootPath, const FString& ContentPath);

	UFUNCTION(BlueprintCallable, Category = "SOF|Mount")
	static void UnregisterMountPoint(const FString& RootPath, const FString& ContentPath);

	UFUNCTION(BlueprintPure, Category = "SOF|Mount")
	static bool IsPakMounted(const FString& PakFilePath);

	/** Erzeugt einen sauberen Mount Point aus der ModId, z.B. "/MyCoolMod/" */
	UFUNCTION(BlueprintPure, Category = "SOF|Mount")
	static FString GenerateMountPointForMod(const FString& ModId);
};