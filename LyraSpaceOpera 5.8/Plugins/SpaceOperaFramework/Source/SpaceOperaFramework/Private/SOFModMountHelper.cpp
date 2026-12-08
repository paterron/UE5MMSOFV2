// Fill out your copyright notice in the Description page of Project Settings.


#include "SOFModMountHelper.h"
#include "IPlatformFilePak.h"
#include "Misc/PackageName.h"
#include "HAL/PlatformFileManager.h"

bool USOFModMountHelper::MountPak(const FString& PakFilePath, const FString& MountPoint, int32 PakOrder)
{
#if WITH_EDITOR
	// Im Editor normalerweise nicht mounten
	return false;
#else
	FPakPlatformFile* PakPlatform = (FPakPlatformFile*)(FPlatformFileManager::Get().FindPlatformFile(TEXT("PakFile")));
	if (!PakPlatform)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Could not get PakPlatformFile"));
		return false;
	}

	FString PlatformPath = PakFilePath;
	FPaths::MakePlatformFilename(PlatformPath);

	const bool bSuccess = PakPlatform->Mount(*PlatformPath, PakOrder, *MountPoint);
	if (bSuccess)
	{
		UE_LOG(LogTemp, Log, TEXT("SOF: Successfully mounted %s at %s"), *PakFilePath, *MountPoint);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Failed to mount %s"), *PakFilePath);
	}

	return bSuccess;
#endif
}

bool USOFModMountHelper::UnmountPak(const FString& PakFilePath)
{
	FPakPlatformFile* PakPlatform = (FPakPlatformFile*)(FPlatformFileManager::Get().FindPlatformFile(TEXT("PakFile")));
	if (!PakPlatform)
	{
		return false;
	}

	return PakPlatform->Unmount(*PakFilePath);
}

void USOFModMountHelper::RegisterMountPoint(const FString& RootPath, const FString& ContentPath)
{
	FPackageName::RegisterMountPoint(RootPath, ContentPath);
}

void USOFModMountHelper::UnregisterMountPoint(const FString& RootPath, const FString& ContentPath)
{
	FPackageName::UnRegisterMountPoint(RootPath, ContentPath);
}

bool USOFModMountHelper::IsPakMounted(const FString& PakFilePath)
{
	FPakPlatformFile* PakPlatform = (FPakPlatformFile*)(FPlatformFileManager::Get().FindPlatformFile(TEXT("PakFile")));
	if (!PakPlatform)
	{
		return false;
	}

	TArray<FString> MountedPaks;
	PakPlatform->GetMountedPakFilenames(MountedPaks);

	FString SearchPath = PakFilePath;
	FPaths::MakePlatformFilename(SearchPath);

	return MountedPaks.Contains(SearchPath);
}

FString USOFModMountHelper::GenerateMountPointForMod(const FString& ModId)
{
	// Einfache Version: "/ModId/"
	FString CleanId = ModId.Replace(TEXT("."), TEXT("_"));
	return FString::Printf(TEXT("/%s/"), *CleanId);
}