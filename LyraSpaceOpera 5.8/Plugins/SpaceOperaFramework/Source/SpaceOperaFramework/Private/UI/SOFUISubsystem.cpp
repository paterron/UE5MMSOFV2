#include "UI/SOFUISubsystem.h"
#include "UI/SOFMainMenuWidget.h"
#include "UI/SOFMenuStyle.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"

void USOFUISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    FSOFMenuStyle::Initialize();

    if (UGameInstance* GI = GetGameInstance())
    {
        FTimerHandle TimerHandle;
        GI->GetTimerManager().SetTimer(TimerHandle, this, &USOFUISubsystem::ShowMainMenu, 1.0f, false);
    }
}

void USOFUISubsystem::Deinitialize()
{
    HideMainMenu();
    FSOFMenuStyle::Shutdown();
    Super::Deinitialize();
}

void USOFUISubsystem::ShowMainMenu()
{
    if (MainMenuWidget.IsValid())
    {
        return;
    }

    MainMenuWidget = SNew(SSOFMainMenuWidget)
        .OnPlayClicked(FSimpleDelegate::CreateLambda([]() { UE_LOG(LogTemp, Log, TEXT("Play clicked")); }))
        .OnOptionsClicked(FSimpleDelegate::CreateLambda([]() { UE_LOG(LogTemp, Log, TEXT("Options clicked")); }))
        .OnModManagerClicked(FSimpleDelegate::CreateLambda([]() { UE_LOG(LogTemp, Log, TEXT("Mod Manager clicked")); }))
        .OnCreditsClicked(FSimpleDelegate::CreateLambda([]() { UE_LOG(LogTemp, Log, TEXT("Credits clicked")); }))
        .OnQuitClicked(FSimpleDelegate::CreateLambda([]() { FPlatformMisc::RequestExit(false); }));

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