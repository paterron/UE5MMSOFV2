#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFNpcDefinition.generated.h"

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFNpcDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// === Identity ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FName NpcId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	TSoftObjectPtr<UTexture2D> Portrait;

	// === Visuals (MetaHuman oder normales Mesh) ===
	/** MetaHuman- oder NPC-Blueprint, der gespawnt werden soll */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visuals")
	TSoftClassPtr<AActor> NpcActorClass;

	/** Fallback: normales Skeletal Mesh, falls kein Actor Class gesetzt ist */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visuals")
	TSoftObjectPtr<USkeletalMesh> Mesh;

	// === Quests ===
	/** Quests, die dieser NPC geben kann */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quests")
	TArray<FName> QuestGiverIds;

	/** Quests, die bei diesem NPC abgegeben werden können */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quests")
	TArray<FName> QuestTurnInIds;

	// === Tags ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	TArray<FName> Tags;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("SOFNpc", NpcId);
	}
};