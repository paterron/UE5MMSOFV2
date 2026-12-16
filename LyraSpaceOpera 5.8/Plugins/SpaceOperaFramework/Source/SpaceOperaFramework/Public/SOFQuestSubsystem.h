#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DATA/SOFQuestDefinition.h"
#include "SOFQuestSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSOFQuestStarted, USOFQuestDefinition*, Quest);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSOFQuestCompleted, USOFQuestDefinition*, Quest);

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFQuestSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	//UFUNCTION(BlueprintCallable, Category = "SOF|Quest")
	//bool StartQuest(FName QuestId);

	UFUNCTION(BlueprintCallable, Category = "SOF|Quest")
	bool CompleteQuest(FName QuestId);

	//UFUNCTION(BlueprintPure, Category = "SOF|Quest")
	//bool IsQuestActive(FName QuestId) const;

	UFUNCTION(BlueprintPure, Category = "SOF|Quest")
	bool IsQuestCompleted(FName QuestId) const;

	UFUNCTION(BlueprintCallable, Category = "SOF|Quest")
	void GiveToken(FName TokenId, int32 Amount = 1);

	UFUNCTION(BlueprintPure, Category = "SOF|Quest")
	int32 GetTokenCount(FName TokenId) const;

	UFUNCTION(BlueprintCallable, Category = "SOF|Quest")
	bool HasRequiredTokens(const USOFQuestDefinition* Quest) const;

	UPROPERTY(BlueprintAssignable)
	FOnSOFQuestStarted OnQuestStarted;

	UPROPERTY(BlueprintAssignable)
	FOnSOFQuestCompleted OnQuestCompleted;

	UFUNCTION(BlueprintCallable)
	void LogAllTokens() const;

	// Quests
	UFUNCTION(BlueprintCallable, Category = "SOF|Quest")
	bool StartQuest(FName QuestId);

	UFUNCTION(BlueprintPure, Category = "SOF|Quest")
	bool IsQuestActive(FName QuestId) const;

	UFUNCTION(BlueprintCallable, Category = "SOF|Quest")
	void CompleteObjective(FName QuestId, FName ObjectiveId);

protected:
	UPROPERTY()
	TSet<FName> ActiveQuests;

	UPROPERTY()
	TSet<FName> CompletedQuests;

	UPROPERTY()
	TMap<FName, int32> Tokens;
};