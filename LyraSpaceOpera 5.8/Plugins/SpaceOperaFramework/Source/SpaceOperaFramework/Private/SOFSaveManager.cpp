#include "SOFSaveManager.h"
#include "Kismet/GameplayStatics.h"
#include "SOFCharacterSelectionSubsystem.h"
#include "SOFProfessionSelectionSubsystem.h"

const FString USOFSaveManager::SaveDirectory = TEXT("SOF/Saves");

bool USOFSaveManager::SaveGame(const FString& SlotName)
{
    if (!CurrentSave)
    {
        CurrentSave = Cast<USOFPlayerSaveGame>(UGameplayStatics::CreateSaveGameObject(USOFPlayerSaveGame::StaticClass()));
    }

    if (!CurrentSave) return false;

    // Daten aus den Subsystemen holen
    if (UGameInstance* GI = GetGameInstance())
    {
        if (USOFCharacterSelectionSubsystem* CharSys = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
        {
            CurrentSave->CharacterId = CharSys->GetSelectedCharacterId();
        }

        if (USOFProfessionSelectionSubsystem* ProfSys = GI->GetSubsystem<USOFProfessionSelectionSubsystem>())
        {
            CurrentSave->ProfessionId = ProfSys->GetSelectedProfessionId();
        }
    }

    CurrentSave->SlotName = SlotName;
    CurrentSave->LastSaved = FDateTime::Now();

    const FString FullSlot = SaveDirectory / SlotName;
    return UGameplayStatics::SaveGameToSlot(CurrentSave, FullSlot, 0);
}

bool USOFSaveManager::LoadGame(const FString& SlotName)
{
    const FString FullSlot = SaveDirectory / SlotName;

    if (!UGameplayStatics::DoesSaveGameExist(FullSlot, 0))
    {
        return false;
    }

    CurrentSave = Cast<USOFPlayerSaveGame>(UGameplayStatics::LoadGameFromSlot(FullSlot, 0));
    if (!CurrentSave) return false;

    // Daten anwenden
    if (UGameInstance* GI = GetGameInstance())
    {
        if (USOFCharacterSelectionSubsystem* CharSys = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
        {
            CharSys->SelectCharacter(CurrentSave->CharacterId);
        }

        if (USOFProfessionSelectionSubsystem* ProfSys = GI->GetSubsystem<USOFProfessionSelectionSubsystem>())
        {
            ProfSys->SelectProfession(CurrentSave->ProfessionId);
        }
    }

    return true;
}

bool USOFSaveManager::DoesSaveExist(const FString& SlotName) const
{
    return UGameplayStatics::DoesSaveGameExist(SaveDirectory / SlotName, 0);
}

TArray<FString> USOFSaveManager::GetAllSaveSlots() const
{
    TArray<FString> Slots;
    const FString Dir = FPaths::ProjectSavedDir() / TEXT("SaveGames") / SaveDirectory;

    IFileManager::Get().FindFiles(Slots, *(Dir / TEXT("*.sav")), true, false);

    for (FString& Slot : Slots)
    {
        Slot = FPaths::GetBaseFilename(Slot);
    }

    return Slots;
}

bool USOFSaveManager::DeleteSave(const FString& SlotName)
{
    return UGameplayStatics::DeleteGameInSlot(SaveDirectory / SlotName, 0);
}

FString USOFSaveManager::GetNextFreeSlotName() const
{
    TArray<FString> Existing = GetAllSaveSlots();

    for (int32 i = 1; i <= 99; ++i)
    {
        const FString Candidate = FString::Printf(TEXT("Slot%d"), i);
        if (!Existing.Contains(Candidate))
        {
            return Candidate;
        }
    }

    // Fallback
    return FString::Printf(TEXT("Slot_%s"), *FGuid::NewGuid().ToString().Left(8));
}