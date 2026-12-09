// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SOFLyraBridge.generated.h"

class USOFWeaponDefinition;

/**
 * Bridge between Space Opera Framework and Lyra inventory/equipment.
 * Lives in the LyraGame module so it can freely call Lyra systems.
 */
UCLASS()
class LYRAGAME_API USOFLyraBridge : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Give a registered SOF weapon to the local player. */
	UFUNCTION(BlueprintCallable, Category = "SOF|Lyra")
	bool GiveWeaponToLocalPlayer(FName WeaponId);

protected:
	void RegisterConsoleCommands();
	void UnregisterConsoleCommands();

private:
	TArray<IConsoleObject*> ConsoleCommands;
};
