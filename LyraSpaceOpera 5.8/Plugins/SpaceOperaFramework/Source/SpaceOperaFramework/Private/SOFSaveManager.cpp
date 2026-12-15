#include "SOFSaveManager.h"
#include "Kismet/GameplayStatics.h"
#include "SOFCharacterSelectionSubsystem.h"
#include "SOFProfessionSelectionSubsystem.h"
#include "Misc/SecureHash.h"

const FString USOFSaveManager::SaveDirectory = TEXT("SOF/Saves");

bool USOFSaveManager::SaveGame(const FString& SlotName)
{
    /*if (!CurrentSave)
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
    return UGameplayStatics::SaveGameToSlot(CurrentSave, FullSlot, 0);*/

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
    CurrentSave->SaveVersion = 1;

    // Checksum berechnen und setzen
    CurrentSave->Checksum = CalculateChecksum(CurrentSave);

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

bool USOFSaveManager::TryLoadGame(const FString& SlotName, FString& OutError)
{
    /*const FString FullSlot = SaveDirectory / SlotName;

    if (!UGameplayStatics::DoesSaveGameExist(FullSlot, 0))
    {
        OutError = TEXT("Save does not exist");
        return false;
    }

    USaveGame* Loaded = UGameplayStatics::LoadGameFromSlot(FullSlot, 0);
    if (!Loaded)
    {
        OutError = TEXT("Failed to load save (possibly corrupted)");
        return false;
    }

    USOFPlayerSaveGame* Save = Cast<USOFPlayerSaveGame>(Loaded);
    if (!Save)
    {
        OutError = TEXT("Save is not a valid SOFPlayerSaveGame");
        return false;
    }

    // Basis-Validierung
    if (Save->CharacterId.IsNone())
    {
        OutError = TEXT("Save is missing CharacterId");
        return false;
    }

    CurrentSave = Save;

    // Daten anwenden
    if (UGameInstance* GI = GetGameInstance())
    {
        if (USOFCharacterSelectionSubsystem* CharSys = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
        {
            CharSys->SelectCharacter(Save->CharacterId);
        }

        if (USOFProfessionSelectionSubsystem* ProfSys = GI->GetSubsystem<USOFProfessionSelectionSubsystem>())
        {
            ProfSys->SelectProfession(Save->ProfessionId);
        }
    }

    OutError.Empty();
    return true;*/

    const FString FullSlot = SaveDirectory / SlotName;

    if (!UGameplayStatics::DoesSaveGameExist(FullSlot, 0))
    {
        OutError = TEXT("Save does not exist");
        return false;
    }

    USaveGame* Loaded = UGameplayStatics::LoadGameFromSlot(FullSlot, 0);
    if (!Loaded)
    {
        OutError = TEXT("Failed to load save (possibly corrupted)");
        return false;
    }

    USOFPlayerSaveGame* Save = Cast<USOFPlayerSaveGame>(Loaded);
    if (!Save)
    {
        OutError = TEXT("Save is not a valid SOFPlayerSaveGame");
        return false;
    }

    // Checksum prüfen
    if (!ValidateChecksum(Save))
    {
        OutError = TEXT("Save checksum mismatch (corrupted or tampered)");
        return false;
    }

    // Basis-Validierung
    if (Save->CharacterId.IsNone())
    {
        OutError = TEXT("Save is missing CharacterId");
        return false;
    }

    CurrentSave = Save;

    // Daten anwenden
    if (UGameInstance* GI = GetGameInstance())
    {
        if (USOFCharacterSelectionSubsystem* CharSys = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
        {
            CharSys->SelectCharacter(Save->CharacterId);
        }

        if (USOFProfessionSelectionSubsystem* ProfSys = GI->GetSubsystem<USOFProfessionSelectionSubsystem>())
        {
            ProfSys->SelectProfession(Save->ProfessionId);
        }
    }

    OutError.Empty();
    return true;
}


bool USOFSaveManager::ValidateSave(const FString& SlotName) const
{
    /*const FString FullSlot = SaveDirectory / SlotName;

    if (!UGameplayStatics::DoesSaveGameExist(FullSlot, 0))
        return false;

    USaveGame* Loaded = UGameplayStatics::LoadGameFromSlot(FullSlot, 0);
    if (!Loaded) return false;

    USOFPlayerSaveGame* Save = Cast<USOFPlayerSaveGame>(Loaded);
    if (!Save) return false;

    // Mindestanforderung
    return !Save->CharacterId.IsNone();*/

    const FString FullSlot = SaveDirectory / SlotName;

    if (!UGameplayStatics::DoesSaveGameExist(FullSlot, 0))
        return false;

    USaveGame* Loaded = UGameplayStatics::LoadGameFromSlot(FullSlot, 0);
    if (!Loaded) return false;

    USOFPlayerSaveGame* Save = Cast<USOFPlayerSaveGame>(Loaded);
    if (!Save) return false;

    if (Save->CharacterId.IsNone())
        return false;

    return ValidateChecksum(Save);
}

void USOFSaveManager::DeleteCorruptedSaves()
{
    TArray<FString> Slots = GetAllSaveSlots();

    for (const FString& Slot : Slots)
    {
        if (!ValidateSave(Slot))
        {
            UE_LOG(LogTemp, Warning, TEXT("SOF: Deleting corrupted save: %s"), *Slot);
            DeleteSave(Slot);
        }
    }
}

// === Checksum ===
FString USOFSaveManager::CalculateChecksum(const USOFPlayerSaveGame* Save)
{
    if (!Save) return TEXT("");

    FString Raw = FString::Printf(TEXT("%s|%s|%d"),
        *Save->CharacterId.ToString(),
        *Save->ProfessionId.ToString(),
        Save->SaveVersion);

    return FMD5::HashAnsiString(*Raw);
}

bool USOFSaveManager::ValidateChecksum(const USOFPlayerSaveGame* Save) const
{
    if (!Save) return false;

    const FString Expected = CalculateChecksum(Save);
    return Save->Checksum == Expected;
}