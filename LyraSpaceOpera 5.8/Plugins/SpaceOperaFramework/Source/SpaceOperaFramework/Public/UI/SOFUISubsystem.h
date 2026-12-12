#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Engine/LevelStreamingDynamic.h"
//#include <CommonActivatableWidget.h>

#include "DATA/SOFMenuBackgroundDefinition.h"
#include "SOFModManager.h"

#include "UI/SOFModManagerWidget.h"
#include "UI/SOFCharacterSelectionWidget.h"
#include "UI/SOFProfessionSelectionWidget.h"

#include "SOFUISubsystem.generated.h"

class SSOFMainMenuWidget;

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFUISubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintCallable, Category = "SOF|UI")
    void ShowMainMenu();
    void ShowCharacterSelectionMenu();
    void ShowProfessionSelectionMenu();
    void ShowModManagerMenu();

    UFUNCTION(BlueprintCallable, Category = "SOF|UI")
    void HideMainMenu();
	void HideCharacterSelectionMenu();
	void HideProfessionSelectionMenu();
	void HideModManagerMenu();

    void OpenModManager();
    void CloseModManager();

    void CreateMenuWidget(UTexture2D* LogoTex);
    void OnLogoLoaded();

    void LoadMenuBackgroundByType(ESOFMenuBackgroundType BackgroundType, const FString& DefaultPath);
    void LoadMenuBackground(const FString& LevelPath);
    void UnloadMenuBackground();

    UFUNCTION()
    void OnBackgroundLevelLoaded();

    UFUNCTION()
    void OnBackgroundLevelShown();

    UFUNCTION(BlueprintCallable, Category = "SOF|UI")
    void OpenLyraOptions();

    UFUNCTION()
    void OnLyraSettingsDeactivated();

    UFUNCTION()
    void UpdateMenuCamera();
    void SearchAndApplyPlayerStart();
    void WaitForPlayerStart();
    bool FindAndApplyPlayerStart();

    UPROPERTY()
    TObjectPtr<ULevelStreamingDynamic> CurrentMenuBackground;

    UFUNCTION(BlueprintCallable, Category = "SOF|UI")
    void PreviewSelectedCharacter();

    UPROPERTY()
    TObjectPtr<AActor> PreviewCharacter;

    FVector PreviewSpawnLocation = FVector(0.f, 0.f, 0.f);
    FRotator PreviewSpawnRotation = FRotator(0.f, 180.f, 0.f);

private:
    TSharedPtr<SSOFMainMenuWidget> MainMenuWidget;
    //UCommonActivatableWidget* MainMenuWidget;
    TSharedPtr<SSOFCharacterSelectionWidget> CharacterSelectionWidget;
    TSharedPtr<SSOFProfessionSelectionWidget> ProfessionSelectionWidget;
    TSharedPtr<SSOFModManagerWidget> ModManagerWidget;

    FTimerHandle CameraTimerHandle;
    float CameraPanTime = 0.f;

    // debugwithout pak hack!!!
    USOFModManager* ModManagerHack = nullptr;
};