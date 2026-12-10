// Fill out your copyright notice in the Description page of Project Settings.

#include "SOFLyraBridge.h"

#include "SOFModManager.h"
#include "SOFContentRegistry.h"
#include "DATA/SOFWeaponDefinition.h"

#include "Inventory/LyraInventoryManagerComponent.h"
#include "Inventory/LyraInventoryItemDefinition.h"
#include "Inventory/LyraInventoryItemInstance.h"
#include "Equipment/LyraQuickBarComponent.h"

#include "GameFramework/PlayerController.h"
#include "Engine/GameInstance.h"
#include "Engine/Engine.h"
#include "HAL/IConsoleManager.h"

void USOFLyraBridge::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	RegisterConsoleCommands();
	UE_LOG(LogTemp, Warning, TEXT("SOF: LyraBridge initialized"));
}

void USOFLyraBridge::Deinitialize()
{
	UnregisterConsoleCommands();
	Super::Deinitialize();
}

bool USOFLyraBridge::GiveWeaponToLocalPlayer(FName WeaponId)
{
	UGameInstance* GI = GetGameInstance();
	if (!GI)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: No GameInstance"));
		return false;
	}

	USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>();
	if (!ModManager)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ModManager subsystem not found"));
		return false;
	}

	USOFContentRegistry* Registry = ModManager->GetContentRegistry();
	if (!Registry)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ContentRegistry is null"));
		return false;
	}

	USOFWeaponDefinition* WeaponDef = Registry->FindWeapon(WeaponId);
	if (!WeaponDef)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Weapon '%s' not found in registry"), *WeaponId.ToString());
		return false;
	}

	if (WeaponDef->LyraInventoryItemDefinition.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Weapon '%s' has no LyraInventoryItemDefinition assigned"), *WeaponId.ToString());
		return false;
	}

	UClass* ItemClass = WeaponDef->LyraInventoryItemDefinition.LoadSynchronous();
	if (!ItemClass || !ItemClass->IsChildOf(ULyraInventoryItemDefinition::StaticClass()))
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Failed to load valid LyraInventoryItemDefinition for '%s'"), *WeaponId.ToString());
		return false;
	}

	APlayerController* PC = GI->GetFirstLocalPlayerController();
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: No local PlayerController"));
		return false;
	}

	ULyraInventoryManagerComponent* Inventory = PC->FindComponentByClass<ULyraInventoryManagerComponent>();
	if (!Inventory)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: No InventoryManagerComponent on PlayerController"));
		return false;
	}

	ULyraInventoryItemInstance* ItemInstance = Inventory->AddItemDefinition(ItemClass, 1);
	if (!ItemInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: AddItemDefinition failed for '%s'"), *WeaponId.ToString());
		return false;
	}

	// Put into QuickBar and equip
	if (ULyraQuickBarComponent* QuickBar = PC->FindComponentByClass<ULyraQuickBarComponent>())
	{
		const int32 FreeSlot = QuickBar->GetNextFreeItemSlot();
		if (FreeSlot != INDEX_NONE)
		{
			QuickBar->AddItemToSlot(FreeSlot, ItemInstance);
			QuickBar->SetActiveSlotIndex(FreeSlot);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("SOF: No free QuickBar slot"));
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF: Gave weapon '%s' to local player"), *WeaponId.ToString());
	return true;
}

void USOFLyraBridge::RegisterConsoleCommands()
{
	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.GiveWeapon"),
		TEXT("Give a registered SOF weapon to the local player"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
		{
			if (Args.Num() < 1)
			{
				UE_LOG(LogTemp, Warning, TEXT("Usage: SOF.GiveWeapon <WeaponId>"));
				return;
			}
			GiveWeaponToLocalPlayer(FName(*Args[0]));
		}),
		ECVF_Default
	));
}

void USOFLyraBridge::UnregisterConsoleCommands()
{
	for (IConsoleObject* Cmd : ConsoleCommands)
	{
		IConsoleManager::Get().UnregisterConsoleObject(Cmd);
	}
	ConsoleCommands.Empty();
}
