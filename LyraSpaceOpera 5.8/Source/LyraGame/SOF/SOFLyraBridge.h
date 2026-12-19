// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SOFCharacterSelectionSubsystem.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"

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

	/** Apply the currently selected SOF character to the local player. */
	UFUNCTION(BlueprintCallable, Category = "SOF|Character")
	void ApplySelectedCharacterToPlayer();

	UFUNCTION(BlueprintCallable, Category = "SOF|Preview")
	void ApplyPreviewCharacterParts(AActor* PreviewActor, USOFCharacterDefinition* CharacterDef);

	UFUNCTION()
	void OnPreviewRequested(AActor* PreviewActor, USOFCharacterDefinition* CharacterDef);

	// Button Press Interaction, z.B. E
	UFUNCTION()
	void OnInteractPressed();

	UPROPERTY()
	TObjectPtr<UInputAction> InteractAction;

	void SetupEnhancedInput();
	void SetupEnhancedInteract(APlayerController* PC);

	void BindInteractInput();

	UFUNCTION()
	void OnProfessionLevelStreamed();

protected:
	void RegisterConsoleCommands();
	void UnregisterConsoleCommands();

	UFUNCTION()
	void OnCharacterSelected(USOFCharacterDefinition* SelectedCharacter);

	UFUNCTION()
	void OnProfessionSelected(USOFProfessionDefinition* SelectedProfession);

private:
	// Button Press Interaction, z.B. E
	//void BindInteractInput();
	void TryBindInteractInput();

	TArray<IConsoleObject*> ConsoleCommands;
};
