#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFProfessionDefinition.generated.h"

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFProfessionDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// === Identity ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FName ProfessionId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	TSoftObjectPtr<UTexture2D> Portrait;

	// === Start Quest ===
	/** Origin / Starter Quest, die bei Spielstart automatisch gestartet wird */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Profession")
	FName StarterQuestId;

	// === Attributes ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	int32 Fitness = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	int32 Charisma = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	int32 Stealth = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	int32 Science = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	int32 Tech = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	int32 Weapons = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	int32 Psi = 0;

	// === Tags ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	TArray<FName> Tags;

	// Star conditions: StartLevel, StartQuest
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Profession")
	FName StartLevelId;

	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Profession")
	//FName StarterQuestId;


	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("SOFProfession", ProfessionId);
	}
};