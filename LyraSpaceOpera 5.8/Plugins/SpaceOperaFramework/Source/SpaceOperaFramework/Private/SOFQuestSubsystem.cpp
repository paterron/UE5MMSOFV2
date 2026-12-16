#include "SOFQuestSubsystem.h"
#include "SOFModManager.h"
#include "SOFContentRegistry.h"

/*
bool USOFQuestSubsystem::StartQuest(FName QuestId)
{
	if (ActiveQuests.Contains(QuestId) || CompletedQuests.Contains(QuestId))
		return false;

	UGameInstance* GI = GetGameInstance();
	if (!GI) return false;

	USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>();
	if (!ModManager || !ModManager->GetContentRegistry()) return false;

	USOFQuestDefinition* Quest = ModManager->GetContentRegistry()->FindQuest(QuestId);
	if (!Quest) return false;

	ActiveQuests.Add(QuestId);
	OnQuestStarted.Broadcast(Quest);

	UE_LOG(LogTemp, Warning, TEXT("SOF: Started quest '%s'"), *QuestId.ToString());
	return true;
}*/

bool USOFQuestSubsystem::CompleteQuest(FName QuestId)
{
	if (!ActiveQuests.Contains(QuestId)) return false;

	UGameInstance* GI = GetGameInstance();
	if (!GI) return false;

	USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>();
	if (!ModManager || !ModManager->GetContentRegistry()) return false;

	USOFQuestDefinition* Quest = ModManager->GetContentRegistry()->FindQuest(QuestId);
	if (!Quest) return false;

	if (!HasRequiredTokens(Quest))
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Missing required tokens for quest '%s'"), *QuestId.ToString());
		return false;
	}

	// Required Tokens abziehen
	for (const FName& Token : Quest->RequiredTokens)
	{
		if (int32* Count = Tokens.Find(Token))
		{
			(*Count)--;
			if (*Count <= 0)
			{
				Tokens.Remove(Token);
			}
		}
	}

	// Reward Tokens geben
	for (const FName& Token : Quest->RewardTokens)
	{
		GiveToken(Token, 1);
	}

	ActiveQuests.Remove(QuestId);
	CompletedQuests.Add(QuestId);
	OnQuestCompleted.Broadcast(Quest);

	UE_LOG(LogTemp, Warning, TEXT("SOF: Completed quest '%s'"), *QuestId.ToString());
	return true;


	/*
	if (!IsQuestActive(QuestId)) return false;

	ActiveQuests.Remove(QuestId);
	CompletedQuests.Add(QuestId);

	UE_LOG(LogTemp, Log, TEXT("SOF: Completed quest '%s'"), *QuestId.ToString());

	// OnQuestCompleted.Broadcast(...);  // falls benötigt
	return true;*/

	/*if (!ActiveQuests.Contains(QuestId)) return false;

	UGameInstance* GI = GetGameInstance();
	if (!GI) return false;

	USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>();
	if (!ModManager || !ModManager->GetContentRegistry()) return false;

	USOFQuestDefinition* Quest = ModManager->GetContentRegistry()->FindQuest(QuestId);
	if (!Quest) return false;

	if (!HasRequiredTokens(Quest))
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Missing required tokens for quest '%s'"), *QuestId.ToString());
		return false;
	}

	// Required Tokens abziehen
	for (const FName& Token : Quest->RequiredTokens)
	{
		if (int32* Count = Tokens.Find(Token))
		{
			(*Count)--;
			if (*Count <= 0)
			{
				Tokens.Remove(Token);
			}
		}
	}

	// Reward Tokens geben
	for (const FName& Token : Quest->RewardTokens)
	{
		GiveToken(Token, 1);
	}

	ActiveQuests.Remove(QuestId);
	CompletedQuests.Add(QuestId);
	OnQuestCompleted.Broadcast(Quest);

	UE_LOG(LogTemp, Warning, TEXT("SOF: Completed quest '%s'"), *QuestId.ToString());
	return true;*/
}

bool USOFQuestSubsystem::IsQuestActive(FName QuestId) const
{
	return ActiveQuests.Contains(QuestId);
}

bool USOFQuestSubsystem::IsQuestCompleted(FName QuestId) const
{
	return CompletedQuests.Contains(QuestId);
}

void USOFQuestSubsystem::GiveToken(FName TokenId, int32 Amount)
{
	Tokens.FindOrAdd(TokenId) += Amount;
	UE_LOG(LogTemp, Log, TEXT("SOF: Gave %d x token '%s'"), Amount, *TokenId.ToString());
}

int32 USOFQuestSubsystem::GetTokenCount(FName TokenId) const
{
	if (const int32* Count = Tokens.Find(TokenId))
	{
		return *Count;
	}
	return 0;
}

bool USOFQuestSubsystem::HasRequiredTokens(const USOFQuestDefinition* Quest) const
{
	if (!Quest) return false;

	for (const FName& Token : Quest->RequiredTokens)
	{
		if (GetTokenCount(Token) < 1)
		{
			return false;
		}
	}
	return true;
}

void USOFQuestSubsystem::LogAllTokens() const
{
	UE_LOG(LogTemp, Warning, TEXT("=== SOF Tokens ==="));

	if (Tokens.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("(no tokens)"));
		return;
	}

	for (const auto& Pair : Tokens)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s : %d"), *Pair.Key.ToString(), Pair.Value);
	}
}

bool USOFQuestSubsystem::StartQuest(FName QuestId)
{
	if (QuestId.IsNone()) return false;

	// Bereits aktiv?
	if (IsQuestActive(QuestId)) return true;

	USOFQuestDefinition* QuestDef = nullptr;

	if (UGameInstance* GI = GetGameInstance())
	{
		if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
		{
			if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
			{
				QuestDef = Registry->FindQuest(QuestId);
			}
		}
	}

	if (!QuestDef)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Quest '%s' not found"), *QuestId.ToString());
		return false;
	}

	// Quest als aktiv markieren
	ActiveQuests.Add(QuestId);

	UE_LOG(LogTemp, Log, TEXT("SOF: Started quest '%s'"), *QuestId.ToString());

	OnQuestStarted.Broadcast(QuestDef);
	return true;
}

void USOFQuestSubsystem::CompleteObjective(FName QuestId, FName ObjectiveId)
{
	UE_LOG(LogTemp, Log, TEXT("SOF: CompleteObjective '%s' on quest '%s'"),
		*ObjectiveId.ToString(), *QuestId.ToString());
}