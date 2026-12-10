#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DATA/SOFProfessionDefinition.h"
#include "SOFProfessionSelectionSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSOFProfessionSelected, USOFProfessionDefinition*, SelectedProfession);

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFProfessionSelectionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "SOF|Profession")
	void SelectProfession(FName ProfessionId);

	UFUNCTION(BlueprintPure, Category = "SOF|Profession")
	USOFProfessionDefinition* GetSelectedProfession() const { return SelectedProfession; }

	UFUNCTION(BlueprintPure, Category = "SOF|Profession")
	FName GetSelectedProfessionId() const;

	UPROPERTY(BlueprintAssignable)
	FOnSOFProfessionSelected OnProfessionSelected;

protected:
	UPROPERTY()
	TObjectPtr<USOFProfessionDefinition> SelectedProfession;
};