#include "SOFCharacterSelectionSubsystem.h"
#include "SOFModManager.h"
#include "SOFContentRegistry.h"

void USOFCharacterSelectionSubsystem::SelectCharacter(FName CharacterId)
{
	UGameInstance* GI = GetGameInstance();
	if (!GI) return;

	USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>();
	if (!ModManager || !ModManager->GetContentRegistry()) return;

	USOFCharacterDefinition* Character = ModManager->GetContentRegistry()->FindCharacter(CharacterId);
	if (!Character)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Character '%s' not found"), *CharacterId.ToString());
		return;
	}

	SelectedCharacter = Character;
	OnCharacterSelected.Broadcast(Character);

	UE_LOG(LogTemp, Warning, TEXT("SOF: Selected character '%s'"), *CharacterId.ToString());
}

FName USOFCharacterSelectionSubsystem::GetSelectedCharacterId() const
{
	return SelectedCharacter ? SelectedCharacter->CharacterId : NAME_None;
}