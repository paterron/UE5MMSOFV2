#include "SOFPlayerSaveGame.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "HAL/PlatformFileManager.h"

// Speichern als JSON
/*
FString FSOFPlayerSave::GetSavePath(const FString& SlotName)
{
    return FPaths::ProjectSavedDir() / TEXT("SOF/Saves") / (SlotName + TEXT(".json"));
}

bool FSOFPlayerSave::Save(const FSOFPlayerSaveData& Data, const FString& SlotName)
{
    TSharedPtr<FJsonObject> Json = MakeShareable(new FJsonObject);

    Json->SetStringField(TEXT("CharacterId"), Data.CharacterId.ToString());
    Json->SetStringField(TEXT("ProfessionId"), Data.ProfessionId.ToString());
    Json->SetStringField(TEXT("SlotName"), SlotName);
    Json->SetStringField(TEXT("LastSaved"), FDateTime::Now().ToString());

    FString Output;
    TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Output);
    if (!FJsonSerializer::Serialize(Json.ToSharedRef(), Writer))
    {
        return false;
    }

    const FString Path = GetSavePath(SlotName);
    IFileManager::Get().MakeDirectory(*FPaths::GetPath(Path), true);

    return FFileHelper::SaveStringToFile(Output, *Path);
}

bool FSOFPlayerSave::Load(FSOFPlayerSaveData& OutData, const FString& SlotName)
{
    const FString Path = GetSavePath(SlotName);

    FString JsonString;
    if (!FFileHelper::LoadFileToString(JsonString, *Path))
    {
        return false;
    }

    TSharedPtr<FJsonObject> Json;
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);

    if (!FJsonSerializer::Deserialize(Reader, Json) || !Json.IsValid())
    {
        return false;
    }

    OutData.CharacterId = FName(*Json->GetStringField(TEXT("CharacterId")));
    OutData.ProfessionId = FName(*Json->GetStringField(TEXT("ProfessionId")));
    OutData.SaveSlotName = SlotName;

    FString DateStr;
    if (Json->TryGetStringField(TEXT("LastSaved"), DateStr))
    {
        FDateTime::Parse(DateStr, OutData.LastSaved);
    }

    return true;
}

bool FSOFPlayerSave::Exists(const FString& SlotName)
{
    return FPaths::FileExists(GetSavePath(SlotName));
}

TArray<FString> FSOFPlayerSave::GetAllSaveSlots()
{
    TArray<FString> Slots;
    const FString Dir = FPaths::ProjectSavedDir() / TEXT("SOF/Saves");

    IFileManager::Get().FindFiles(Slots, *(Dir / TEXT("*.json")), true, false);

    for (FString& Slot : Slots)
    {
        Slot = FPaths::GetBaseFilename(Slot);
    }

    return Slots;
}*/

/*
// Beispiel Verwendung JSON:

// Speichern
FSOFPlayerSaveData SaveData;
SaveData.CharacterId = CharacterSelection->GetSelectedCharacterId();
SaveData.ProfessionId = ProfessionSelection->GetSelectedProfessionId();

FSOFPlayerSave::Save(SaveData, TEXT("Slot1"));

// Laden
FSOFPlayerSaveData Loaded;
if (FSOFPlayerSave::Load(Loaded, TEXT("Slot1")))
{
    CharacterSelection->SelectCharacter(Loaded.CharacterId);
    ProfessionSelection->SelectProfession(Loaded.ProfessionId);
}

// Alle Slots auflisten
TArray<FString> Slots = FSOFPlayerSave::GetAllSaveSlots();

//JSON{
//    "CharacterId": "Manny",
//    "ProfessionId": "Soldier",
//    "SlotName": "Slot1",
//    "LastSaved": "2026-12-15T18:45:00.000Z"
//}
*/