#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DATA/SOFCharacterDefinition.h"
#include "SOFCharacterSelectionSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSOFCharacterSelected, USOFCharacterDefinition*, SelectedCharacter);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSOFPreviewRequested, AActor*, PreviewActor, USOFCharacterDefinition*, CharacterDef);

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFCharacterSelectionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "SOF|Character")
	void SelectCharacter(FName CharacterId);

	UFUNCTION(BlueprintPure, Category = "SOF|Character")
	USOFCharacterDefinition* GetSelectedCharacter() const { return SelectedCharacter; }

	UFUNCTION(BlueprintPure, Category = "SOF|Character")
	FName GetSelectedCharacterId() const;

	UPROPERTY(BlueprintAssignable, Category = "SOF|Character")
	FOnSOFCharacterSelected OnCharacterSelected;

	UPROPERTY(BlueprintAssignable, Category = "SOF|Preview")
	FOnSOFPreviewRequested OnPreviewRequested;

protected:
	UPROPERTY()
	TObjectPtr<USOFCharacterDefinition> SelectedCharacter;
};