// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Engine/LevelStreamingDynamic.h"

#include "DATA/SOFMenuBackgroundDefinition.h"
#include "DATA/SOFProfessionDefinition.h"
#include "DATA/SOFLevelDefinition.h"
#include "SOFModManager.h"
#include "SOFSaveManager.h"

#include "UI/SOFModManagerWidget.h"
#include "UI/SOFCharacterSelectionWidget.h"
#include "UI/SOFProfessionSelectionWidget.h"
#include "UI/SOFStartupWidget.h"
#include "UI/SOFCreditsWidget.h"

#include "SOFGenericSlateWrapper.h"
#include <CommonActivatableWidget.h>
#include <UITag.h>

#include "SOFUISubsystem.generated.h"


class SSOFMainMenuWidget;
class UCommonActivatableWidgetStack;

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFUISubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    //void OnMenuLayerWidgetChanged(UCommonActivatableWidget* NewWidget);
    //void DebugLayers();
    virtual void Deinitialize() override;
    void ApplyMainMenuCursorAndFocus();
    void HookLyraEscWidget();

    UFUNCTION(BlueprintCallable, Category = "SOF|UI")
    void ShowMainMenu();
    void ShowCharacterSelectionMenu();
    void ShowProfessionSelectionMenu();
    void ShowModManagerMenu();
    void ShowStartupMenu();
    void ShowCreditsMenu();

    UFUNCTION(BlueprintCallable, Category = "SOF|UI")
    void HideMainMenu();
	void HideCharacterSelectionMenu();
	void HideProfessionSelectionMenu();
	void HideModManagerMenu();
    void HideStartupMenu();
    void HideCreditsMenu();

    //void OpenModManager();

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
    void OnLyraEscDeactivated();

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

    // Version 1 mit Timer
    UFUNCTION()
    void StartGameWithProfessionLevel();
    UFUNCTION()
    void StreamProfessionLevel();

    // Current level definition
    UPROPERTY()
    TObjectPtr<USOFLevelDefinition> CurrentLevelDefinition;

    UFUNCTION(BlueprintCallable)
    void SetCurrentLevelDefinition(USOFLevelDefinition* LevelDef);

    UFUNCTION(BlueprintPure)
    USOFLevelDefinition* GetCurrentLevelDefinition() const;


protected:
    // Version 2 mit Callback
    // Wird aufgerufen, sobald das Starter-Level fertig geladen ist
    void OnStarterLevelLoaded(UWorld* LoadedWorld);

    UFUNCTION()
    void OnProfessionLevelStreamed();

    // Speichert den Pfad des zu streamenden Levels zwischen
    FString PendingStreamLevelPath;

    // Bindet sich einmalig an den Delegate
    void BindPostLoadMapDelegate();

    // Sucht den PlayerStart im gestreamten Level und teleportiert den Spieler dorthin
    void MovePlayerToStreamedLevelStart();

    // Spawnt Interactables aus dem aktuellen Mod / der Profession
    void SpawnInteractablesForCurrentProfession();

    void StartProfessionQuest();


private:
    UCommonActivatableWidgetStack* GetLayerStack(FGameplayTag LayerTag) const;

    USOFGenericSlateWrapper* PushSlateToLayer(
        FGameplayTag LayerTag,
        TSharedRef<SWidget> SlateWidget,
        TObjectPtr<USOFGenericSlateWrapper>& OutWrapperSlot);

    void RemoveSlateFromLayer(
        FGameplayTag LayerTag,
        TObjectPtr<USOFGenericSlateWrapper>& InOutWrapperSlot);

    void SetMenuInputMode(bool bEnableMenuInput);

   

private:
    UPROPERTY()
    TObjectPtr<USOFGenericSlateWrapper> MainMenuWrapper = nullptr;

    UPROPERTY()
    TObjectPtr<USOFGenericSlateWrapper> CharacterSelectionWrapper = nullptr;

    UPROPERTY()
    TObjectPtr<USOFGenericSlateWrapper> ProfessionSelectionWrapper = nullptr;

    UPROPERTY()
    TObjectPtr<USOFGenericSlateWrapper> ModManagerWrapper = nullptr;

    UPROPERTY()
    TObjectPtr<USOFGenericSlateWrapper> StartupWrapper = nullptr;

    UPROPERTY()
    TObjectPtr<USOFGenericSlateWrapper> CreditsWrapper = nullptr;

    TSharedPtr<SSOFMainMenuWidget> MainMenuWidget;
    TSharedPtr<SSOFCharacterSelectionWidget> CharacterSelectionWidget;
    TSharedPtr<SSOFProfessionSelectionWidget> ProfessionSelectionWidget;
    TSharedPtr<SSOFModManagerWidget> ModManagerWidget;
    TSharedPtr<SSOFStartupWidget> StartupWidget;
    TSharedPtr<SSOFCreditsWidget> CreditsWidget;

    FTimerHandle CameraTimerHandle;
    float CameraPanTime = 0.f;

    // debugwithout pak hack!!!
    USOFModManager* ModManagerHack = nullptr;
    bool bModManagerInit = false;

    FTimerHandle CursorRefreshTimerHandle;

    // esc abfangen
    FTimerHandle OneSecondTickTimerHandle;
    bool bOpenMainMenu = false;
};


/*
UCLASS()
class SPACEOPERAFRAMEWORK_API USOFMainMenuWrapper : public UCommonActivatableWidget, public SCompoundWidget
{
    GENERATED_BODY()

public:
    SLATE_BEGIN_ARGS(USOFMainMenuWrapper)
        : _LogoTexture(nullptr)
        {
        }
        SLATE_ARGUMENT(UTexture2D*, LogoTexture)
        SLATE_EVENT(FSimpleDelegate, OnPlayClicked)
        SLATE_EVENT(FSimpleDelegate, OnOptionsClicked)
        SLATE_EVENT(FSimpleDelegate, OnModManagerClicked)
        SLATE_EVENT(FSimpleDelegate, OnCreditsClicked)
        SLATE_EVENT(FSimpleDelegate, OnQuitClicked)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);


    void Configure(
        UTexture2D* InLogoTexture,
        FSimpleDelegate InOnPlay,
        FSimpleDelegate InOnOptions,
        FSimpleDelegate InOnModManager,
        FSimpleDelegate InOnCredits,
        FSimpleDelegate InOnQuit);

protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;

private:
    TSharedPtr<FSlateBrush> LogoBrush;

    UPROPERTY()
    TObjectPtr<UTexture2D> LogoTexture = nullptr;

    FSimpleDelegate OnPlayClicked;
    FSimpleDelegate OnOptionsClicked;
    FSimpleDelegate OnModManagerClicked;
    FSimpleDelegate OnCreditsClicked;
    FSimpleDelegate OnQuitClicked;
};
*/