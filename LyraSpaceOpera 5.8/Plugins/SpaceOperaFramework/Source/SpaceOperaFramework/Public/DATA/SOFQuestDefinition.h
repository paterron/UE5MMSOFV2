#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFQuestDefinition.generated.h"

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFQuestDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	FName QuestId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	FText Description;

	/** Token, die man braucht, um die Quest abzuschlieﬂen */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest|Tokens")
	TArray<FName> RequiredTokens;

	/** Token, die man als Belohnung bekommt */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest|Tokens")
	TArray<FName> RewardTokens;

	/** Optional: NPC/Terminal, der die Quest gibt (Soft Reference) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest|NPC")
	TSoftObjectPtr<UObject> QuestGiver;

	/** Optional: NPC/Terminal, bei dem man abgibt */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest|NPC")
	TSoftObjectPtr<UObject> TurnInNPC;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("SOFQuest", QuestId);
	}
};