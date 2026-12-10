#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFCharacterDefinition.generated.h"

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFCharacterDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	FName CharacterId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	TSoftObjectPtr<UTexture2D> Portrait;

	/** MetaHuman / Character Blueprint oder Pawn-Klasse */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	TSoftClassPtr<APawn> CharacterClass;

	/** Optional: Lyra Pawn Data, falls du die Lyra-Experience-Logik nutzen willst */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lyra")
	TSoftObjectPtr<UObject> LyraPawnData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	TArray<FName> Tags;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("SOFCharacter", CharacterId);
	}
};