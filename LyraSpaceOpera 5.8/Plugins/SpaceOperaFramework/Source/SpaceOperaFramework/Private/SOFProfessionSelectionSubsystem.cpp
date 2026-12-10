#include "SOFProfessionSelectionSubsystem.h"
#include "SOFModManager.h"
#include "SOFContentRegistry.h"

void USOFProfessionSelectionSubsystem::SelectProfession(FName ProfessionId)
{
	UGameInstance* GI = GetGameInstance();
	if (!GI) return;

	USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>();
	if (!ModManager || !ModManager->GetContentRegistry()) return;

	USOFProfessionDefinition* Profession = ModManager->GetContentRegistry()->FindProfession(ProfessionId);
	if (!Profession)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Profession '%s' not found"), *ProfessionId.ToString());
		return;
	}

	SelectedProfession = Profession;
	OnProfessionSelected.Broadcast(Profession);

	UE_LOG(LogTemp, Warning, TEXT("SOF: Selected profession '%s'"), *ProfessionId.ToString());
}

FName USOFProfessionSelectionSubsystem::GetSelectedProfessionId() const
{
	return SelectedProfession ? SelectedProfession->ProfessionId : NAME_None;
}