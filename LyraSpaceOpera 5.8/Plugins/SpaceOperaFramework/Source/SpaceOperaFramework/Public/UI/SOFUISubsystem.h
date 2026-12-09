#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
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

    UFUNCTION(BlueprintCallable, Category = "SOF|UI")
    void HideMainMenu();

private:
    TSharedPtr<SSOFMainMenuWidget> MainMenuWidget;
};