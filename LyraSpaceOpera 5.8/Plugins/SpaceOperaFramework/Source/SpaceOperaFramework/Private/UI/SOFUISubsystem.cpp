#include "UI/SOFUISubsystem.h"
#include "UI/SOFMainMenuWidget.h"
#include "UI/SOFMenuStyle.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"
#include "Engine/AssetManager.h"
#include "UI/SOFModManagerWidget.h"
#include "UI/SOFCharacterSelectionWidget.h"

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

    // Texture hier laden (jetzt ist die Engine bereit)
    UTexture2D* LogoTex = LoadObject<UTexture2D>(nullptr, TEXT("/Game/UI/Menu/Art/T_UI_MapTile_NoIcon.T_UI_MapTile_NoIcon"));
    if (!LogoTex)
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF Logo not found"));
    }

    MainMenuWidget = SNew(SSOFMainMenuWidget)
        .LogoTexture(LogoTex)

        .OnPlayClicked(FSimpleDelegate::CreateLambda([this]()
            { 
                UE_LOG(LogTemp, Log, TEXT("Play clicked"));
                this->ShowCharacterSelectionMenu();
            }))

        .OnOptionsClicked(FSimpleDelegate::CreateLambda([]() { UE_LOG(LogTemp, Log, TEXT("Options clicked")); }))

        .OnModManagerClicked(FSimpleDelegate::CreateLambda([this]()
            {
                UE_LOG(LogTemp, Log, TEXT("Mod Manager clicked"));
                this->ShowModManagerMenu();
            }))

        .OnCreditsClicked(FSimpleDelegate::CreateLambda([]() { UE_LOG(LogTemp, Log, TEXT("Credits clicked")); }))
        .OnQuitClicked(FSimpleDelegate::CreateLambda([]() { FPlatformMisc::RequestExit(false); }));

    if (GEngine && GEngine->GameViewport)
    {
        GEngine->GameViewport->AddViewportWidgetContent(MainMenuWidget.ToSharedRef(), 100);
    }
}

void USOFUISubsystem::ShowModManagerMenu()
{
    TArray<FSOFModEntry> DummyMods;
    DummyMods.Add({ TEXT("SOFSoldierPrologMod.pak"), TEXT("C:/Mods/SOFSoldierPrologMod.pak"), true });
    DummyMods.Add({ TEXT("QuestNPC_Rose.pak"), TEXT("C:/Mods/QuestNPC_Rose.pak"), true });
    DummyMods.Add({ TEXT("ExampleTotalConversion.pak"), TEXT("C:/Mods/ExampleTotalConversion.pak"), false });

    ModManagerWidget = SNew(SSOFModManagerWidget)
        .InitialMods(DummyMods)
        .OnClose(FSimpleDelegate::CreateLambda([this]()
            {
                CloseModManager();
            }));

    if (GEngine && GEngine->GameViewport)
    {
        HideMainMenu();
        GEngine->GameViewport->AddViewportWidgetContent(ModManagerWidget.ToSharedRef(), 200);
    }

 
 /*  TArray<FSOFModEntry> DummyMods;
    DummyMods.Add({ TEXT("ExampleMod.pak"), TEXT("C:/Mods/ExampleMod.pak"), true });
    DummyMods.Add({ TEXT("AnotherMod.pak"), TEXT("C:/Mods/AnotherMod.pak"), false });

    TSharedRef<SSOFModManagerWidget> ModWidget = SNew(SSOFModManagerWidget)
        .InitialMods(DummyMods)
        .OnClose(FSimpleDelegate::CreateLambda([this, ModWidget]()
            {
                // Mod Manager schließen und Main Menu wieder zeigen
                if (GEngine && GEngine->GameViewport)
                {
                    // Hier den ModWidget entfernen
                    GEngine->GameViewport->RemoveViewportWidgetContent(ModWidget);
                }
                ShowMainMenu();
            }));

    if (GEngine && GEngine->GameViewport)
    {
        HideMainMenu();
        GEngine->GameViewport->AddViewportWidgetContent(ModWidget, 200);
    }*/
}

void USOFUISubsystem::CloseModManager()
{
    if (ModManagerWidget.IsValid() && GEngine && GEngine->GameViewport)
    {
        GEngine->GameViewport->RemoveViewportWidgetContent(ModManagerWidget.ToSharedRef());
        ModManagerWidget.Reset();
    }

    ShowMainMenu();
}

void USOFUISubsystem::ShowCharacterSelectionMenu()
{
    TArray<FSOFCharacterEntry> Chars;
    Chars.Add({ TEXT("Quinn"), TEXT("Quinn"), TEXT("Quinn Fluff") });
    Chars.Add({ TEXT("Manny"), TEXT("Manny"), TEXT("Manny") });
    Chars.Add({ TEXT("Vivian"), TEXT("Vivian"), TEXT("Vivian") });
    Chars.Add({ TEXT("Renegade"), TEXT("Renegade"), TEXT("Renegade") });

    TSharedRef<SSOFCharacterSelectionWidget> Widget = SNew(SSOFCharacterSelectionWidget)
        .Characters(Chars)
        .OnBack(FSimpleDelegate::CreateLambda([this]() { /* zurück zum Main Menu */ }))
        .OnContinue(FSimpleDelegate::CreateLambda([this]() { /* Spiel starten */ }));

    if (GEngine && GEngine->GameViewport)
    {
        HideMainMenu();
        GEngine->GameViewport->AddViewportWidgetContent(Widget, 150);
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