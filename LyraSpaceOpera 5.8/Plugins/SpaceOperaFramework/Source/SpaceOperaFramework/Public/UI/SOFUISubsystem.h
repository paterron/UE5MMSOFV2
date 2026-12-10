#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "UI/SOFModManagerWidget.h"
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
    void ShowModManagerMenu();
    void ShowCharacterSelectionMenu();
    void ShowProfessionSelectionMenu();

    UFUNCTION(BlueprintCallable, Category = "SOF|UI")
    void HideMainMenu();

    void OpenModManager();
    void CloseModManager();

    void CreateMenuWidget(UTexture2D* LogoTex);
    void OnLogoLoaded();

private:
    TSharedPtr<SSOFMainMenuWidget> MainMenuWidget;
    TSharedPtr<SSOFModManagerWidget> ModManagerWidget;
};