#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SOFPlayerSaveGame.h"
#include "SOFSaveManager.generated.h"

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFSaveManager : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "SOF|Save")
    bool SaveGame(const FString& SlotName = TEXT("Default"));

    UFUNCTION(BlueprintCallable, Category = "SOF|Save")
    bool LoadGame(const FString& SlotName = TEXT("Default"));

    UFUNCTION(BlueprintPure, Category = "SOF|Save")
    bool DoesSaveExist(const FString& SlotName = TEXT("Default")) const;

    UFUNCTION(BlueprintCallable, Category = "SOF|Save")
    TArray<FString> GetAllSaveSlots() const;

    UFUNCTION(BlueprintCallable, Category = "SOF|Save")
    bool DeleteSave(const FString& SlotName);

    UPROPERTY()
    TObjectPtr<USOFPlayerSaveGame> CurrentSave;

private:
    static const FString SaveDirectory;
};