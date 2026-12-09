#include "UI/SOFUISubsystem.h"
#include "UI/SOFMainMenuWidget.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"

void USOFUISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    // Optional: Menü automatisch beim Start zeigen
    ShowMainMenu();
}

void USOFUISubsystem::Deinitialize()
{
    HideMainMenu();
    Super::Deinitialize();
}

void USOFUISubsystem::ShowMainMenu()
{
    if (MainMenuWidget.IsValid())
    {
        return; // schon sichtbar
    }

    MainMenuWidget = SNew(SSOFMainMenuWidget)
        .OnPlayClicked(FSimpleDelegate::CreateLambda([]()
        {
            UE_LOG(LogTemp, Log, TEXT("Play clicked"));
            // TODO: Level laden
        }))
        .OnOptionsClicked(FSimpleDelegate::CreateLambda([]()
        {
            UE_LOG(LogTemp, Log, TEXT("Options clicked"));
        }))
        .OnModManagerClicked(FSimpleDelegate::CreateLambda([]()
        {
            UE_LOG(LogTemp, Log, TEXT("Mod Manager clicked"));
            // TODO: Mod Manager öffnen
        }))
        .OnCreditsClicked(FSimpleDelegate::CreateLambda([]()
        {
            UE_LOG(LogTemp, Log, TEXT("Credits clicked"));
        }))
        .OnQuitClicked(FSimpleDelegate::CreateLambda([]()
        {
            FPlatformMisc::RequestExit(false);
        }));

    if (GEngine && GEngine->GameViewport)
    {
        GEngine->GameViewport->AddViewportWidgetContent(MainMenuWidget.ToSharedRef(), 100);
    }
}

void USOFUISubsystem::HideMainMenu()
{
    if (MainMenuWidget.IsValid() && GEngine && GEngine->GameViewport)
    {
        GEngine->GameViewport->RemoveViewportWidgetContent(MainMenuWidget.ToSharedRef());
        MainMenuWidget.Reset();
    }
}