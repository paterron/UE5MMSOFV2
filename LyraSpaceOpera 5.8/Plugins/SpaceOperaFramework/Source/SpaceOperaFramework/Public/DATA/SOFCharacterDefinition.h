#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFCharacterDefinition.generated.h"

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFCharacterDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// === Identity ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FName CharacterId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	TSoftObjectPtr<UTexture2D> Portrait;

	// === Pawn ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pawn")
	TSoftClassPtr<APawn> CharacterClass;

	// === Lyra-Daten als generische Soft Pointers ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lyra")
	TArray<TSoftObjectPtr<UObject>> AbilitySets;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lyra")
	TSoftObjectPtr<UObject> InputConfig;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lyra")
	TSoftClassPtr<UObject> DefaultCameraMode;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lyra")
	TSoftObjectPtr<UObject> TagRelationshipMapping;

	// === Cosmetics ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cosmetics")
	TArray<TSoftClassPtr<UObject>> CharacterParts;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lyra")
	TSoftObjectPtr<UObject> LyraPawnData;   // hier die echte LyraPawnData reinziehen

	// === Tags ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	TArray<FName> Tags;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("SOFCharacter", CharacterId);
	}
};