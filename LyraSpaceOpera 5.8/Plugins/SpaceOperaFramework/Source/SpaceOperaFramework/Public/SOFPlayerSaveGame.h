#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SOFPlayerSaveGame.generated.h"

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFPlayerSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, Category = "Save")
    FName CharacterId;

    UPROPERTY(VisibleAnywhere, Category = "Save")
    FName ProfessionId;

    UPROPERTY(VisibleAnywhere, Category = "Save")
    FString SlotName;

    UPROPERTY(VisibleAnywhere, Category = "Save")
    FDateTime LastSaved;

    UPROPERTY(VisibleAnywhere, Category = "Save")
    int32 PlayTimeSeconds = 0;

    UPROPERTY(VisibleAnywhere)
    int32 SaveVersion = 1; // Version

    UPROPERTY(VisibleAnywhere)
    FString Checksum;
};

// Speichern als JSON
/*struct FSOFPlayerSaveData
{
    FName CharacterId;
    FName ProfessionId;
    FString SaveSlotName;
    FDateTime LastSaved;
};

class FSOFPlayerSave
{
public:
    static bool Save(const FSOFPlayerSaveData& Data, const FString& SlotName = TEXT("Default"));
    static bool Load(FSOFPlayerSaveData& OutData, const FString& SlotName = TEXT("Default"));
    static bool Exists(const FString& SlotName = TEXT("Default"));
    static TArray<FString> GetAllSaveSlots();

private:
    static FString GetSavePath(const FString& SlotName);
};*/