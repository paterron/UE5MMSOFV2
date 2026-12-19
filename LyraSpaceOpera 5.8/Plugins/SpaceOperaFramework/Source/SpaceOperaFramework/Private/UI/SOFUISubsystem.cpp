// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#include "UI/SOFUISubsystem.h"
#include "UI/SOFMainMenuWidget.h"
#include "UI/SOFStartupWidget.h"
#include "UI/SOFCreditsWidget.h"
#include "UI/SOFMenuStyle.h"

#include "DATA/SOFProfessionDefinition.h"

#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"
#include "Engine/AssetManager.h"
#include "Engine/LevelStreamingDynamic.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Engine/StaticMeshActor.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "CommonActivatableWidget.h"
#include "CommonUIExtensions.h"
#include "PrimaryGameLayout.h"
#include <EngineMinimal.h>
#include <GameUIManagerSubsystem.h>

#if WITH_EDITOR
#include "Editor/EditorEngine.h"
#endif

#include "UI/SOFModManagerWidget.h"
#include "UI/SOFCharacterSelectionWidget.h"
#include "UI/SOFProfessionSelectionWidget.h"

#include "SOFModManager.h"
#include "SOFSubsystemAccess.h"
#include "SOFContentRegistry.h"

#include "DATA/SOFCharacterDefinition.h"
#include "DATA/SOFProfessionDefinition.h"
#include "DATA/SOFMenuBackgroundDefinition.h"
#include "DATA/SOFQuestDefinition.h"
#include "SOFQuestSubsystem.h"
#include "SOFLevelSpawnSubsystem.h"

#include "SOFCharacterSelectionSubsystem.h"
#include "SOFProfessionSelectionSubsystem.h"

#include "SOFSaveManager.h"
#include "SOFLevelLoader.h"

//#include "LyraGame/SOF/SOFLyraBridge.h"

// 
void USOFUISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    FSOFMenuStyle::Initialize();

    if (UGameInstance* GI = GetGameInstance())
    {
        FTimerHandle TimerHandle;
        GI->GetTimerManager().SetTimer(TimerHandle, this, &USOFUISubsystem::ShowMainMenu, 1.0f, false);
    }

	// Fade weg machen, falls noch aktiv
    /*if (UWorld* World = GetWorld())
    {
        if (APlayerController* PC = World->GetFirstPlayerController())
        {
            if (PC->PlayerCameraManager)
            {
                PC->PlayerCameraManager->SetManualCameraFade(1.f, FLinearColor::Black, false);
            }
        }
    }*/

    //if (UCommonActivatableWidgetStack* MenuStack = GetLayerStack(FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"))))
    //{
    //    MenuStack->OnDisplayedWidgetChanged().AddUObject(this, &USOFUISubsystem::OnMenuLayerWidgetChanged);
    //}

    /*
    // Standard-Overlay/Pause-Menü bei ESC hooken 
    UCommonActivatableWidgetStack* MenuStack = GetLayerStack(FGameplayTag::RequestGameplayTag(FName("UI.Layer.Modal")));

    TSubclassOf<UCommonActivatableWidget> EscapeMenuClass = LoadClass<UCommonActivatableWidget>(
        nullptr,
        TEXT("/Game/UI/Hud/W_LyraGameMenu.W_LyraGameMenu.W_LyraGameMenu_C"));

    UCommonActivatableWidget* EscWidget = MenuStack->AddWidget<UCommonActivatableWidget>(EscapeMenuClass);
    if (EscWidget)
    {
        //EscWidget->OnDeactivated().RemoveAll(this);
        EscWidget->OnDeactivated().AddUObject(this, &USOFUISubsystem::OnLyraEscDeactivated);
    }*/


    /*
    // Standard-Overlay/Pause-Menü bei ESC hooken
    // 1.0f = alle 1.0 Sekunden
    // true = Endlosschleife (bis StopOneSecondTick oder ClearTimer)
    // 0.0f = Startverzögerung (nutze 1.0f, wenn der erste Aufruf erst nach 1 Sekunde kommen soll)
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(OneSecondTickTimerHandle);
        World->GetTimerManager().SetTimer(
            OneSecondTickTimerHandle,
            this,
            &USOFUISubsystem::HookLyraEscWidget,
            1.0f,
            true,
            1.0f
        );
    }*/

    // Init Modmanger HACK!!!
    /*if (USOFModManager* ModManager = FSOFSubsystemAccess::GetModManager())
    {
        ModManager->ScanForMods();
        ModManager->EnableMod(TEXT("com.sof.examplefrontier"));

        //ModManager->SaveModConfiguration();
    }*/

    // Corrupte Speicherstände löschen
    if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
    {
        SaveMgr->DeleteCorruptedSaves();
    }
}

void USOFUISubsystem::HookLyraEscWidget()
{
    // Standard-Overlay/Pause-Menü bei ESC hooken
    //UCommonActivatableWidgetStack* MenuStack = GetLayerStack(FGameplayTag::RequestGameplayTag(FName("UI.Layer.Modal")));
    UCommonActivatableWidgetStack* MenuStack = GetLayerStack(FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu")));

    if (UCommonActivatableWidget* ActiveWidget = MenuStack->GetActiveWidget())
    {
        TSubclassOf<UCommonActivatableWidget> EscapeMenuClass = LoadClass<UCommonActivatableWidget>(
            nullptr,
            TEXT("/Game/UI/Hud/W_LyraGameMenu.W_LyraGameMenu.W_LyraGameMenu_C"));

        TSubclassOf<UCommonActivatableWidget> SettingsMenuClass = LoadClass<UCommonActivatableWidget>(
            nullptr,
            TEXT("/Game/UI/Settings/W_LyraSettingScreen.W_LyraSettingScreen_C"));  

        if ((ActiveWidget->GetClass() == EscapeMenuClass) or 
            (ActiveWidget->GetClass() == SettingsMenuClass)) // optionaler Abgleich mit deiner geladenen Klasse
        {
            UE_LOG(LogTemp, Warning, TEXT("SOF Hook EscWidget"));

            if (!bOpenMainMenu)
            //if (!ActiveWidget->OnDeactivated().IsBound())
            {
                ActiveWidget->OnDeactivated().RemoveAll(this);
                ActiveWidget->OnDeactivated().AddUObject(this, &USOFUISubsystem::OnLyraEscDeactivated);
            }
        }
    }

    //UCommonActivatableWidget* EscWidget = MenuStack->AddWidget<UCommonActivatableWidget>(EscapeMenuClass);
    //if (EscWidget)
    //{
    //    //EscWidget->OnDeactivated().RemoveAll(this);
    //    EscWidget->OnDeactivated().AddUObject(this, &USOFUISubsystem::OnLyraEscDeactivated);
    //}
}


/*
void USOFUISubsystem::OnMenuLayerWidgetChanged(UCommonActivatableWidget* NewWidget)
{
    // Wenn unser Wrapper wieder oben liegt → Input zurückholen
    if (NewWidget == MainMenuWrapper)
    {
        SetMenuInputMode(true);
        // ggf. nochmal Activate + Focus setzen wie zuvor
    }
}*/

void USOFUISubsystem::Deinitialize()
{
    HideMainMenu();
	HideCharacterSelectionMenu();
	HideProfessionSelectionMenu();
	HideModManagerMenu();

    FSOFMenuStyle::Shutdown();
    Super::Deinitialize();
}

// === Main Menu ===
void USOFUISubsystem::ShowMainMenu()
{
    // Init Modmanger HACK!!!
    if (!bModManagerInit)
    {
        if (USOFModManager* ModManager = FSOFSubsystemAccess::GetModManager())
        {
            ModManager->ScanForMods();
            //ModManager->EnableMod(TEXT("com.sof.examplefrontier"));

            //ModManager->LoadModConfiguration();
            ModManager->ApplySavedConfiguration();
        }
        bModManagerInit = true;
    }



    if (!OneSecondTickTimerHandle.IsValid())
    {
        // Standard-Overlay/Pause-Menü bei ESC hooken
        // 1.0f = alle 1.0 Sekunden
        // true = Endlosschleife (bis StopOneSecondTick oder ClearTimer)
        // 0.0f = Startverzögerung (nutze 1.0f, wenn der erste Aufruf erst nach 1 Sekunde kommen soll)
        if (UWorld* World = GetWorld())
        {
            World->GetTimerManager().ClearTimer(OneSecondTickTimerHandle);
            World->GetTimerManager().SetTimer(
                OneSecondTickTimerHandle,
                this,
                &USOFUISubsystem::HookLyraEscWidget,
                0.1f,
                true,
                1.0f
            );
        }
    }



    //if (MainMenuWidget.IsValid()) return;
    //if (MainMenuWidget && MainMenuWidget->IsActivated()) return;
    if (MainMenuWrapper && MainMenuWrapper->IsActivated()) return;

    LoadMenuBackgroundByType(ESOFMenuBackgroundType::FrontEnd, TEXT("/Game/SOF/L_SOFFrontEnd"));

    // Statt B_Hero_Default spawnen:
    //ASOFPreviewCharacter* Preview = World->SpawnActor<ASOFPreviewCharacter>(...);
    //if (Preview)
    //{
    //    Preview->SetupPreview(CharacterDef->CharacterParts);
    //}

    
    /*
    // temporär!!! Mods scannen und Beispiel-Mod laden test only!!!
    if (UGameInstance* GI = GetGameInstance())
    {
        if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
        {
            ModManager->ScanForMods();
            ModManager->EnableMod(TEXT("com.sof.examplefrontier"));

            // Optional: Hintergrund aus dem Mod laden
            if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
            {
                if (USOFMenuBackgroundDefinition* Bg = Registry->FindMenuBackground(ESOFMenuBackgroundType::FrontEnd))
                {
                    if (!Bg->BackgroundLevel.IsNull())
                    {
                        FString Path = Bg->BackgroundLevel.ToSoftObjectPath().GetLongPackageName();
                        LoadMenuBackground(Path);
                    }
                    else
                    {
                        LoadMenuBackground(TEXT("/Game/SOF/L_SOFFrontEnd"));
                        UE_LOG(LogTemp, Warning, TEXT("SOF: Menu background '%s' has no BackgroundLevel assigned"), *Bg->BackgroundId.ToString());
                    }
                }
            }
        }
    }*/


    // Standard - Hintergrund
    //LoadMenuBackground(TEXT("/Game/SOF/L_SOFFrontEnd"));

 

    //if (USOFContentRegistry* Registry = ...)
    //{
        // z.B. ein SOFMenuBackgroundDefinition mit Soft Object Path zum Level
    //    LoadMenuBackground(ModBackgroundPath);
    //}


    // Texture hier laden (jetzt ist die Engine bereit)
    UTexture2D* LogoTex = LoadObject<UTexture2D>(nullptr, TEXT("/Game/UI/Menu/Art/T_UI_MapTile_NoIcon.T_UI_MapTile_NoIcon"));
    if (!LogoTex)
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF Logo not found"));
    }

    // Main Menu
    /*MainMenuWidget = SNew(SSOFMainMenuWidget)
        .LogoTexture(LogoTex)

        .OnPlayClicked(FSimpleDelegate::CreateLambda([this]()
            { 
                UE_LOG(LogTemp, Log, TEXT("Play clicked"));

                HideMainMenu();
                this->ShowCharacterSelectionMenu();
            }))

        .OnOptionsClicked(FSimpleDelegate::CreateLambda([this]() 
            { 
                UE_LOG(LogTemp, Log, TEXT("Options clicked")); 
                this->OpenLyraOptions();
            }))

        .OnModManagerClicked(FSimpleDelegate::CreateLambda([this]()
            {
                UE_LOG(LogTemp, Log, TEXT("Mod Manager clicked"));

                HideMainMenu();
                this->ShowModManagerMenu();
            }))

        .OnCreditsClicked(FSimpleDelegate::CreateLambda([]() 
            { 
                UE_LOG(LogTemp, Log, TEXT("Credits clicked")); 
            }))

        .OnQuitClicked(FSimpleDelegate::CreateLambda([]() 
            { 
#if WITH_EDITOR
                // Im Editor nur PIE beenden
                if (GEditor)
                {
                    GEditor->RequestEndPlayMap();
                }
#else
                FPlatformMisc::RequestExit(false);
#endif
            }));*/

	// Widget anzeigen
    //if (GEngine && GEngine->GameViewport)
    //{
    //    GEngine->GameViewport->AddViewportWidgetContent(MainMenuWidget.ToSharedRef(), -1000000);
    //}

  
    // Generic Wrapper Version
    MainMenuWidget = SNew(SSOFMainMenuWidget)
        .LogoTexture(LogoTex)
        .OnPlayClicked(FSimpleDelegate::CreateLambda([this]()
            {
                // Startup
                HideMainMenu();
                ShowStartupMenu();
            }))
        .OnOptionsClicked(FSimpleDelegate::CreateLambda([this]()
            {
                // Options
                OpenLyraOptions();
            }))
        .OnModManagerClicked(FSimpleDelegate::CreateLambda([this]()
            {
                // Mod Manager
                HideMainMenu();
                ShowModManagerMenu();
            }))
        .OnCreditsClicked(FSimpleDelegate::CreateLambda([this]()
            {
                // Credits
                HideMainMenu();
                ShowCreditsMenu();
            }))
        .OnQuitClicked(FSimpleDelegate::CreateLambda([this]()
            {
                // Quit
                if (UGameInstance* GameInst = GetGameInstance())
                {
                    if (APlayerController* Controller = GameInst->GetFirstLocalPlayerController())
                    {
                        UKismetSystemLibrary::QuitGame(this, Controller, EQuitPreference::Quit, false);
                        return;
                    }
                }
                FGenericPlatformMisc::RequestExit(false);
            }));

    // Widget anzeigen
    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    PushSlateToLayer(MenuLayer, MainMenuWidget.ToSharedRef(), MainMenuWrapper);



    /*
    APlayerController* PC2 = GetGameInstance()->GetFirstLocalPlayerController();
    if (!PC2) return;

    ULocalPlayer* LocalPlayer = PC2->GetLocalPlayer();
    if (!LocalPlayer) return;

    FString Path = MainMenuWidget->GetClass()->GetPathName();

    UClass* MainMenuClass = LoadClass<UCommonActivatableWidget>(
        nullptr, TEXT("/Game/UI/W_SOFMainMenu.W_SOFMainMenu_C")); // dein Main Menu Widget

    if (MainMenuClass)
    {
        UCommonUIExtensions::PushContentToLayer_ForPlayer(
            LocalPlayer,
            FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu")),
            MainMenuClass
        );
    }*/


    /*
    UGameInstance* GI = GetGameInstance();
    if (!GI) return;

    APlayerController* PC = GI->GetFirstLocalPlayerController();
    if (!PC) return;

    ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
    if (!LocalPlayer) return;

    UCommonActivatableWidget* PushedWidget = UCommonUIExtensions::PushContentToLayer_ForPlayer(
        LocalPlayer,
        FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu")),
        USOFMainMenuWrapper::StaticClass()
    );

    USOFMainMenuWrapper* MenuWrapper = Cast<USOFMainMenuWrapper>(PushedWidget);
    if (!MenuWrapper) return;

    MenuWrapper->Configure(
        LogoTex,
        FSimpleDelegate::CreateLambda([this]()
            {
                HideMainMenu();
                ShowCharacterSelectionMenu();
            }),
        FSimpleDelegate::CreateLambda([this]()
            {
                OpenLyraOptions();
            }),
        FSimpleDelegate::CreateLambda([this]()
            {
                HideMainMenu();
                ShowModManagerMenu();
            }),
        FSimpleDelegate::CreateLambda([]()
            {
                UE_LOG(LogTemp, Log, TEXT("SOF: Credits clicked"));
            }),
        FSimpleDelegate::CreateLambda([this]()
            {
                if (UGameInstance* GameInst = GetGameInstance())
                {
                    if (APlayerController* Controller = GameInst->GetFirstLocalPlayerController())
                    {
                        UKismetSystemLibrary::QuitGame(this, Controller, EQuitPreference::Quit, false);
                        return;
                    }
                }
                FGenericPlatformMisc::RequestExit(false);
            })
    );

    MainMenuWidget = MenuWrapper;
    */






    // Input auf UI umstellen
    /*if (UGameInstance* GI2 = GetGameInstance())
    {
        if (APlayerController* PC2 = GI2->GetFirstLocalPlayerController())
        {
            FInputModeUIOnly InputMode;
            InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            //InputMode.SetWidgetToFocus(MainMenuWrapper->TakeWidget());
            PC2->SetInputMode(InputMode);
            PC2->bShowMouseCursor = true;

            PC2->SetShowMouseCursor(true);
            PC2->bEnableClickEvents = true;
            PC2->bEnableMouseOverEvents = true;
        }
    }*/

    if (UWorld* World = GetWorld())
    {
        //World->GetTimerManager().SetTimerForNextTick(
        //    FTimerDelegate::CreateUObject(this, &USOFUISubsystem::ApplyMainMenuCursorAndFocus)
        //);

        World->GetTimerManager().ClearTimer(CursorRefreshTimerHandle);
        World->GetTimerManager().SetTimer(
            CursorRefreshTimerHandle,
            this,
            &USOFUISubsystem::ApplyMainMenuCursorAndFocus,
            0.05f, // <-- Hier steht die Verzögerung in Sekunden
            false  // false = nur einmal ausführen, true = wiederholen
        );
    }
    else
    {
        ApplyMainMenuCursorAndFocus();
    }


        //if (APawn* Pawn = PC->GetPawn())
        //{
        //    Pawn->DisableInput(PC);
        //}


        //if (APlayerController* PC = GI->GetFirstLocalPlayerController())
        //{
        //    FInputModeGameOnly InputMode;
        //    PC->SetInputMode(InputMode);
        //    PC->bShowMouseCursor = false;
        //}

    // Kamera-Schwenk starten
    CameraPanTime = 0.f;
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimer(
            CameraTimerHandle,
            this,
            &USOFUISubsystem::UpdateMenuCamera,
            0.016f, // ~60 FPS
            true
        );
    }

    // Sicher ist Sicher
    SetMenuInputMode(true);
    //DebugLayers();
}

// === Character Selection Menu ===
void USOFUISubsystem::ShowCharacterSelectionMenu()
{
    //if (CharacterSelectionWidget.IsValid()) return;
    //if (!CharacterSelectionWidget.IsValid())
    //{
    //    CharacterSelectionWidget = SNew(SSOFCharacterSelectionWidget);
    //}
    if (CharacterSelectionWrapper && CharacterSelectionWrapper->IsActivated()) return;

    //const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    //PushSlateToLayer(MenuLayer, CharacterSelectionWidget.ToSharedRef(), CharacterSelectionWrapper);

    LoadMenuBackgroundByType(ESOFMenuBackgroundType::CharacterSelection, TEXT("/Game/SOF/L_SOFCharacterSelection"));

    // Nach dem Anzeigen des Widgets die erste Preview spawnen
    //PreviewSelectedCharacter();

    /*
    // Optional: Hintergrund aus dem Mod laden
    if (UGameInstance* GI = GetGameInstance())
    {
        if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
        {
            if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
            {
                if (USOFMenuBackgroundDefinition* Bg = Registry->FindMenuBackground(ESOFMenuBackgroundType::CharacterSelection))
                {
                    if (!Bg->BackgroundLevel.IsNull())
                    {
                        FString Path = Bg->BackgroundLevel.ToSoftObjectPath().GetLongPackageName();
                        LoadMenuBackground(Path);
                    }
                    else
                    {
                        LoadMenuBackground(TEXT("/Game/SOF/L_SOFCharacterSelection"));
                        UE_LOG(LogTemp, Warning, TEXT("SOF: Menu background '%s' has no BackgroundLevel assigned"), *Bg->BackgroundId.ToString());
                    }
                }
            }
        }
	}   */

    // Characters
    TArray<FSOFCharacterEntry> Chars;
    if (UGameInstance* GI = GetGameInstance())
    {
        if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
        {
            if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
            {
                for (USOFCharacterDefinition* Def : Registry->GetAllCharacters())
                {
                    if (!Def) continue;

                    FSOFCharacterEntry Entry;
                    Entry.DisplayName = Def->DisplayName.ToString();
                    Entry.CharacterId = Def->CharacterId;
                    Entry.Description = Def->Description.ToString();
                    Entry.Portrait = Def->Portrait;
                    Chars.Add(Entry);
                }
            }
        }
    }

    if (Chars.Num() == 0)
    {
        Chars.Add({ TEXT("Quinn"), FName("Quinn"), TEXT("Default female protagonist"), nullptr });
        Chars.Add({ TEXT("Manny"), FName("Manny"), TEXT("Default male protagonist"), nullptr });
    }

    // Characters List
    CharacterSelectionWidget = SNew(SSOFCharacterSelectionWidget)
        .Characters(Chars);

    // Back Button
    CharacterSelectionWidget->OnBackDelegate = FSimpleDelegate::CreateLambda([this]()
    {
        // Widget schließen
        HideCharacterSelectionMenu();

		// Back to Main Menu
        //ShowMainMenu();
        ShowStartupMenu();
    });

    // Continue Button
    CharacterSelectionWidget->OnContinueDelegate = FSimpleDelegate::CreateLambda([this]()
        {
            if (!CharacterSelectionWidget.IsValid()) return;

            const FName SelectedId = CharacterSelectionWidget->GetSelectedCharacterId();
            if (SelectedId.IsNone()) return;

            // Charakter speichern
            if (UGameInstance* GI = GetGameInstance())
            {
                if (USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
                {
                    Selection->SelectCharacter(SelectedId);
                }
            }

            // Widget schließen
            HideCharacterSelectionMenu();

            // Profession Selection öffnen
            ShowProfessionSelectionMenu();    
        });

	// Widget anzeigen
    //if (GEngine && GEngine->GameViewport)
    //{
        //HideMainMenu();
    //    GEngine->GameViewport->AddViewportWidgetContent(CharacterSelectionWidget.ToSharedRef(), 150);
    //}

    //HideMainMenu();

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    PushSlateToLayer(MenuLayer, CharacterSelectionWidget.ToSharedRef(), CharacterSelectionWrapper);
}

// === Profession Selection Menu ===
void USOFUISubsystem::ShowProfessionSelectionMenu()
{
    //if (ProfessionSelectionWidget.IsValid()) return;
    
    //if(!ProfessionSelectionWidget.IsValid())
    //{
    //    ProfessionSelectionWidget = SNew(SSOFProfessionSelectionWidget);
    //}
    if (ProfessionSelectionWrapper && ProfessionSelectionWrapper->IsActivated()) return;


    //const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    //PushSlateToLayer(MenuLayer, ProfessionSelectionWidget.ToSharedRef(), ProfessionSelectionWrapper);

    LoadMenuBackgroundByType(ESOFMenuBackgroundType::ProfessionSelection, TEXT("/Game/SOF/L_SOFProfessionSelection"));

    // Professions
    TArray<FSOFProfessionEntry> Entries;
    if (UGameInstance* GI = GetGameInstance())
    {
        if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
        {
            if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
            {
                for (USOFProfessionDefinition* Def : Registry->GetAllProfessions())
                {
                    if (!Def) continue;

                    FSOFProfessionEntry Entry;
                    Entry.DisplayName = Def->DisplayName.ToString();
                    Entry.ProfessionId = Def->ProfessionId;
                    Entry.Description = Def->Description.ToString();
                    Entry.Portrait = Def->Portrait;
                    Entries.Add(Entry);
                }
            }
        }
    }

    if (Entries.Num() == 0)
    {
        Entries.Add({ TEXT("Soldier"), FName("Soldier"), TEXT("Frontline combat specialist"), nullptr });
    }

    // Professions List
    ProfessionSelectionWidget = SNew(SSOFProfessionSelectionWidget)
        .Professions(Entries);

    // Back Button
    ProfessionSelectionWidget->OnBackDelegate = FSimpleDelegate::CreateLambda([this]()
    {
        // Widget schließen
        HideProfessionSelectionMenu();

		// Back to Character Selection
        ShowCharacterSelectionMenu();
    });

	// Continue Button
    ProfessionSelectionWidget->OnContinueDelegate = FSimpleDelegate::CreateLambda([this]()
    {
        if (!ProfessionSelectionWidget.IsValid()) return;

        const FName SelectedId = ProfessionSelectionWidget->GetSelectedProfessionId();
        if (SelectedId.IsNone()) return;

        USOFProfessionDefinition* Profession = nullptr;

		// Profession speichern
        if (UGameInstance* GI = GetGameInstance())
        {
            if (USOFProfessionSelectionSubsystem* Selection = GI->GetSubsystem<USOFProfessionSelectionSubsystem>())
            {
                Selection->SelectProfession(SelectedId);
                Profession = Selection->GetSelectedProfession();
            }
        }

        // Speichern
        //if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
        //{
        //    SaveMgr->SaveGame(TEXT("Slot1"));
        //}

        // Neuen freien Save - Slot anlegen und speichern
        if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
        {
            const FString NewSlot = SaveMgr->GetNextFreeSlotName();
            if (SaveMgr->SaveGame(NewSlot))
            {
                UE_LOG(LogTemp, Log, TEXT("SOF: Created new save slot: %s"), *NewSlot);
            }
        }

        /*
        // Laden
        if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
        {
            SaveMgr->LoadGame(TEXT("Slot1"));
        }

        // Alle Slots
        TArray<FString> Slots = SaveMgr->GetAllSaveSlots();
        */


        // Widget schließen
        HideProfessionSelectionMenu();


        // Weiter zum Level-Start 
        // --> (wird in der Bridge über OnProfessionSelected abgefangen)
            
        // Input auf UI umstellen
        /*if (UGameInstance* GI = GetGameInstance())
        {
            if (APlayerController* PC = GI->GetFirstLocalPlayerController())
            {
                FInputModeUIOnly InputMode;
                InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways); // oder LockOnCapture
                PC->SetInputMode(InputMode);
                PC->bShowMouseCursor = false;

                if (APawn* Pawn = PC->GetPawn())
                {
                    Pawn->EnableInput(PC);
                }
            }
        }*/

        // Hook beenden
        //if (OneSecondTickTimerHandle.IsValid())
        if (UWorld* World = GetWorld())
        {
            World->GetTimerManager().ClearTimer(OneSecondTickTimerHandle);
        }

        // Professssion Start Level laden
        /*if (Profession && !Profession->StartLevelId.IsNone())
        {
            if (USOFLevelLoader* LevelLoader = GetGameInstance()->GetSubsystem<USOFLevelLoader>())
            {
                LevelLoader->TravelToLevelById(Profession->StartLevelId);

                //LoadLevel()???
                //LevelLoader->LoadModLevel(Profession->StartLevelId);
            }
        }*/

        StartGameWithProfessionLevel();


        // Starter-Quest starten
        if (Profession && !Profession->StarterQuestId.IsNone())
        {
            if (USOFQuestSubsystem* QuestSys = GetGameInstance()->GetSubsystem<USOFQuestSubsystem>())
            {
                QuestSys->StartQuest(Profession->StarterQuestId);
            }
        }

    });

	// Widget anzeigen
    //if (GEngine && GEngine->GameViewport)
    //{
    //    GEngine->GameViewport->AddViewportWidgetContent(ProfessionSelectionWidget.ToSharedRef(), 150);
    //}

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    PushSlateToLayer(MenuLayer, ProfessionSelectionWidget.ToSharedRef(), ProfessionSelectionWrapper);

}

// === Load Menu Background Level ===
void USOFUISubsystem::LoadMenuBackgroundByType(ESOFMenuBackgroundType BackgroundType,const FString& DefaultPath)
{
	// debug without pak hack!!!
    /*if (ModManagerHack == nullptr)
    {
        if (UGameInstance* GI = GetGameInstance())
        {
            ModManagerHack = GI->GetSubsystem<USOFModManager>();
            if (ModManagerHack != nullptr)
            {
                ModManagerHack->ScanForMods();
                ModManagerHack->EnableMod(TEXT("com.sof.examplefrontier"));
            }
        }
    }*/
    
    //if (ModManagerHack != nullptr)
    if (USOFModManager* ModManager = FSOFSubsystemAccess::GetModManager())
    {
        // Hintergrund aus dem Mod laden
        if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
        {
            if (USOFMenuBackgroundDefinition* Bg = Registry->FindMenuBackground(BackgroundType))
            {
                if (!Bg->BackgroundLevel.IsNull())
                {
                    FString Path = Bg->BackgroundLevel.ToSoftObjectPath().GetLongPackageName();
                    LoadMenuBackground(Path);
                }
                else
                {
                    LoadMenuBackground(DefaultPath);
                    UE_LOG(LogTemp, Warning, TEXT("SOF: Menu background '%s' has no BackgroundLevel assigned"), *Bg->BackgroundId.ToString());
                }
            }
        }
    }
}

void USOFUISubsystem::LoadMenuBackground(const FString& LevelPath)
{
    // Vorherigen Hintergrund entladen
    UnloadMenuBackground();

    UWorld* World = GetWorld();
    if (!World) return;

    // Schneller Fade von Schwarz auf Normal(0.3 Sekunden)
    //if (APlayerController* PC1 = GetWorld()->GetFirstPlayerController())
    //{
    //    PC1->PlayerCameraManager->StartCameraFade(0.f, 0.f, 0.2f, FLinearColor::Black);
    //}   
    
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        PC->PlayerCameraManager->StopCameraFade();
        PC->PlayerCameraManager->SetManualCameraFade(0.f, FLinearColor::Black, false);
    }

    bool bSuccess = false;
    ULevelStreamingDynamic* StreamingLevel = ULevelStreamingDynamic::LoadLevelInstance(
        World,
        LevelPath,
        FVector::ZeroVector,
        FRotator::ZeroRotator,
        bSuccess
    );

    if (bSuccess && StreamingLevel)
    {
        StreamingLevel->SetShouldBeLoaded(true);
        StreamingLevel->SetShouldBeVisible(true);
        StreamingLevel->OnLevelShown.AddDynamic(this, &USOFUISubsystem::OnBackgroundLevelShown);

		CurrentMenuBackground = StreamingLevel;

        UE_LOG(LogTemp, Warning, TEXT("SOF: Loading background level..."));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("SOF: Failed to start loading background level"));
    }


   /*
    UWorld* World = GetWorld();
    if (!World) return;

    bool bSuccess = false;
    ULevelStreamingDynamic* StreamingLevel = ULevelStreamingDynamic::LoadLevelInstance(
        World,
        LevelPath,
        FVector::ZeroVector,
        FRotator::ZeroRotator,
        bSuccess
    );

    if (bSuccess && StreamingLevel)
    {
        StreamingLevel->SetShouldBeLoaded(true);
        StreamingLevel->SetShouldBeVisible(true);

        // Delegate richtig binden
        StreamingLevel->OnLevelLoaded.AddDynamic(this, &USOFUISubsystem::OnBackgroundLevelLoaded);

        UE_LOG(LogTemp, Warning, TEXT("SOF: Started loading background level"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("SOF: Failed to load background level"));
    }*/
}

void USOFUISubsystem::UnloadMenuBackground()
{
    if (!CurrentMenuBackground) return;

    CurrentMenuBackground->SetShouldBeVisible(false);
    CurrentMenuBackground->SetShouldBeLoaded(false);

    // Optional: auf das Unload - Event warten
    //CurrentMenuBackground->OnLevelUnloaded.AddDynamic(this, &USOFUISubsystem::OnBackgroundLevelUnloaded);

    UE_LOG(LogTemp, Warning, TEXT("SOF: Unloading menu background"));

    CurrentMenuBackground = nullptr;
}

void USOFUISubsystem::OnBackgroundLevelLoaded()
{
    FTimerHandle TimerHandle;
    GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]()
        {
            SearchAndApplyPlayerStart();
        }, 0.02f, false);

    // Level ist geladen, jetzt Npc etc laden
    //if (USOFLevelDefinition* LevelDef = GetCurrentLevelDefinition())
    //{
    //    if (USOFLevelSpawnSubsystem* SpawnSys = GetGameInstance()->GetSubsystem<USOFLevelSpawnSubsystem>())
    //    {
    //        SpawnSys->SpawnLevelContent(LevelDef);
    //    }
    //}

    /*
    UWorld* World = GetWorld();
    if (!World) return;

    APlayerController* PC = World->GetFirstPlayerController();
    if (!PC) return;

    // Player Start im Streaming Level suchen
    APlayerStart* BackgroundPlayerStart = nullptr;

    for (TActorIterator<APlayerStart> It(World); It; ++It)
    {
        UE_LOG(LogTemp, Warning, TEXT("Found PlayerStart: %s in level %s"),
            *It->GetName(),
            *It->GetLevel()->GetOuter()->GetName());


        APlayerStart* PS = *It;
        // Nur Player Starts aus dem Streaming Level nehmen (nicht aus dem Persistent Level)
        if (PS && PS->GetLevel() != World->PersistentLevel)
        {
            BackgroundPlayerStart = PS;
            break;
        }
    }

    if (BackgroundPlayerStart)
    {
        FVector NewLocation = BackgroundPlayerStart->GetActorLocation();
        FRotator NewRotation = BackgroundPlayerStart->GetActorRotation();

        // Position und Rotation übernehmen
        if (APawn* Pawn = PC->GetPawn())
        {
            Pawn->SetActorLocation(NewLocation);
            Pawn->SetActorRotation(NewRotation);
        }

        PC->SetControlRotation(NewRotation);

        UE_LOG(LogTemp, Warning, TEXT("SOF: Applied PlayerStart from background level"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF: No PlayerStart found in background level"));
    }*/


    /*
    UE_LOG(LogTemp, Warning, TEXT("SOF: Background level loaded"));

    // Player neu starten, nachdem Collision da ist
    if (UGameInstance* GI = GetGameInstance())
    {
        if (APlayerController* PC = GI->GetFirstLocalPlayerController())
        {
            PC->ServerRestartPlayer();
        }
    }*/
}

void USOFUISubsystem::SearchAndApplyPlayerStart()
{
    UWorld* World = GetWorld();
    if (!World) return;

    int32 Count = 0;
    for (TActorIterator<APlayerStart> It(World); It; ++It)
    {
        Count++;
        UE_LOG(LogTemp, Warning, TEXT("PlayerStart: %s | Level: %s"),
            *It->GetName(),
            It->GetLevel() ? *It->GetLevel()->GetOuter()->GetName() : TEXT("null"));
    }

    UE_LOG(LogTemp, Warning, TEXT("Total PlayerStarts found: %d"), Count);

    // Set
    APlayerController* PC = World->GetFirstPlayerController();
    if (!PC) return;

    // Player Start im Streaming Level suchen
    APlayerStart* BackgroundPlayerStart = nullptr;

    for (TActorIterator<APlayerStart> It(World); It; ++It)
    {
        UE_LOG(LogTemp, Warning, TEXT("Found PlayerStart: %s in level %s"),
            *It->GetName(),
            *It->GetLevel()->GetOuter()->GetName());


        APlayerStart* PS = *It;
        // Nur Player Starts aus dem Streaming Level nehmen (nicht aus dem Persistent Level)
        if (PS && PS->GetLevel() != World->PersistentLevel)
        {
            BackgroundPlayerStart = PS;
            break;
        }
    }

    if (BackgroundPlayerStart)
    {
        FVector NewLocation = BackgroundPlayerStart->GetActorLocation();
        FRotator NewRotation = BackgroundPlayerStart->GetActorRotation();

        // Position und Rotation übernehmen
        if (APawn* Pawn = PC->GetPawn())
        {
            Pawn->SetActorLocation(NewLocation);
            Pawn->SetActorRotation(NewRotation);
        }

        PC->SetControlRotation(NewRotation);

        UE_LOG(LogTemp, Warning, TEXT("SOF: Applied PlayerStart from background level"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF: No PlayerStart found in background level"));
    }
}


void USOFUISubsystem::OnBackgroundLevelShown()
{
    UE_LOG(LogTemp, Warning, TEXT("SOF: Background level shown – searching for PlayerStart"));
    WaitForPlayerStart();
}

void USOFUISubsystem::WaitForPlayerStart()
{
    if (FindAndApplyPlayerStart())
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF: PlayerStart applied"));
        return;
    }

    // Noch nicht gefunden → in 0.1s nochmal prüfen
    FTimerHandle Handle;
    GetWorld()->GetTimerManager().SetTimer(Handle, this, &USOFUISubsystem::WaitForPlayerStart, 0.1f, false);
}

bool USOFUISubsystem::FindAndApplyPlayerStart()
{
    UWorld* World = GetWorld();
    if (!World) return false;

    APlayerController* PC = World->GetFirstPlayerController();
    if (!PC) return false;

    //PC->PlayerCameraManager->StartCameraFade(0.f, 0.f, 0.2f, FLinearColor::Black);
    //PC->PlayerCameraManager->StopCameraFade();
    //PC->PlayerCameraManager->SetManualCameraFade(0.f, FLinearColor::Black, false);

    for (TActorIterator<APlayerStart> It(World); It; ++It)
    {
        APlayerStart* PS = *It;
        if (PS && PS->GetLevel() != World->PersistentLevel)
        {
            FVector Loc = PS->GetActorLocation();
            FRotator Rot = PS->GetActorRotation();

            if (APawn* Pawn = PC->GetPawn())
            {
                Pawn->SetActorLocation(Loc);
                Pawn->SetActorRotation(Rot);
            }
            PC->SetControlRotation(Rot);

            // Schneller Fade von Schwarz auf Normal(0.3 Sekunden)
            //if (APlayerController* PC1 = GetWorld()->GetFirstPlayerController())
            //{
            //    PC1->PlayerCameraManager->StartCameraFade(0.f, 0.f, 0.2f, FLinearColor::Black);
            //

            if (APawn* Pawn = PC->GetPawn())
            {
                Pawn->SetActorHiddenInGame(true);
                Pawn->SetActorEnableCollision(false);
            }

            return true;
        }
    }

    return false;
}


void USOFUISubsystem::UpdateMenuCamera()
{
    APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
    if (!PC) return;

    CameraPanTime += 0.016f;

    // Sanfter Rotations-Schwenk (links ↔ rechts)
    const float MaxYaw = 25.f;        // maximaler Winkel nach links/rechts
    const float PanSpeed = 0.2f;      // Geschwindigkeit

    float Yaw = FMath::Sin(CameraPanTime * PanSpeed) * MaxYaw;

    FRotator NewRotation = FRotator(-8.f, Yaw, 0.f); // leicht nach unten + Yaw-Schwenk
    PC->SetControlRotation(NewRotation);

    /*
    APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
    if (!PC) return;

    CameraPanTime += 0.016f;

    // Sanfter Sinus-Schwenk (links ? rechts)
    const float PanRange = 800.f;          // wie weit nach links/rechts
    const float PanSpeed = 0.15f;          // Geschwindigkeit
    const float Height = 180.f;            // Kamerahöhe
    const float Distance = 600.f;          // Abstand zum Mittelpunkt

    float OffsetX = FMath::Sin(CameraPanTime * PanSpeed) * PanRange;

    FVector CamLocation = FVector(OffsetX, -Distance, Height);
    FRotator CamRotation = FRotator(-10.f, 0.f, 0.f); // leicht nach unten schauen

    PC->SetControlRotation(CamRotation);
    if (APawn* Pawn = PC->GetPawn())
    {
        Pawn->SetActorLocation(CamLocation);
    }
    else
    {
        // Falls kein Pawn: View Target auf einen unsichtbaren Actor oder direkt setzen
        PC->SetViewTarget(PC);
    }*/
}

// === Preview Selected Character (CharacterSelectionWidget) ===
void USOFUISubsystem::PreviewSelectedCharacter()
{/*
    // Spawn Cube Test
    UWorld* World2 = GetWorld();
    if (!World2) return;

    // === SCHNELLTEST: Cube bei 0,0,0 ===
    FActorSpawnParameters Params2;
    Params2.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    AStaticMeshActor* Cube = World2->SpawnActor<AStaticMeshActor>(
        AStaticMeshActor::StaticClass(),
        FVector::ZeroVector,
        FRotator::ZeroRotator,
        Params2
    );

    if (Cube && Cube->GetStaticMeshComponent())
    {
        // AStaticMeshActor ist standardmäßig Static -> für Bewegung/Verschieben auf Movable setzen
        Cube->GetStaticMeshComponent()->SetMobility(EComponentMobility::Movable);

        UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
        if (CubeMesh)
        {
            Cube->GetStaticMeshComponent()->SetStaticMesh(CubeMesh);
        }
    }


    // Alte Preview entfernen
    if (PreviewCharacter)
    {
        PreviewCharacter->Destroy();
        PreviewCharacter = nullptr;
    }

    UGameInstance* GI = GetGameInstance();
    if (!GI) return;

    USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>();
    if (!Selection) return;

    USOFCharacterDefinition* CharacterDef = Selection->GetSelectedCharacter();
    if (!CharacterDef || CharacterDef->CharacterClass.IsNull()) return;

    UClass* CharClass = CharacterDef->CharacterClass.LoadSynchronous();
    if (!CharClass) return;

    UWorld* World = GetWorld();
    if (!World) return;

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    PreviewCharacter = World->SpawnActor<AActor>(CharClass, PreviewSpawnLocation, PreviewSpawnRotation, Params);

    if (PreviewCharacter)
    {
        // Optional: Animation oder Pose setzen
        UE_LOG(LogTemp, Log, TEXT("SOF: Preview spawned for %s"), *CharacterDef->CharacterId.ToString());
    }*/



    if (PreviewCharacter)
    {
        PreviewCharacter->Destroy();
        PreviewCharacter = nullptr;
    }

    UGameInstance* GI = GetGameInstance();
    if (!GI)
    {
        UE_LOG(LogTemp, Error, TEXT("SOF Preview: No GI"));
        return;
    }

    USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>();
    if (!Selection || !Selection->GetSelectedCharacter())
    {
        UE_LOG(LogTemp, Error, TEXT("SOF Preview: No character selected"));
        return;
    }

    USOFCharacterDefinition* Def = Selection->GetSelectedCharacter();
    UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Trying to spawn %s"), *Def->CharacterId.ToString());

    if (Def->CharacterClass.IsNull())
    {
        UE_LOG(LogTemp, Error, TEXT("SOF Preview: CharacterClass is null"));
        return;
    }

    UClass* CharClass = Def->CharacterClass.LoadSynchronous();
    if (!CharClass)
    {
        UE_LOG(LogTemp, Error, TEXT("SOF Preview: LoadSynchronous failed"));
        return;
    }

    UWorld* World = GetWorld();
    if (!World) return;

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    PreviewCharacter = World->SpawnActor<AActor>(CharClass, FVector(0.f, 0.f, 50.f), FRotator(0.f, 180.f, 0.f), Params);

    if (PreviewCharacter)
    {
        PreviewCharacter->SetActorHiddenInGame(false);
        PreviewCharacter->SetActorScale3D(FVector(1.f));
        UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Spawned %s at %s"), *PreviewCharacter->GetName(), *PreviewCharacter->GetActorLocation().ToString());

        // Parts
        if(PreviewCharacter)
        {
            PreviewCharacter->SetActorHiddenInGame(false);
            PreviewCharacter->SetActorEnableCollision(false);

            // Delegate feuern – Bridge hört zu
            if (UGameInstance* GI2 = GetGameInstance())
            {
                if (USOFCharacterSelectionSubsystem* Sel = GI2->GetSubsystem<USOFCharacterSelectionSubsystem>())
                {
                    Sel->OnPreviewRequested.Broadcast(PreviewCharacter, Def);
                }
            }

            UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Spawned and requested parts"));
        }





        /*if (PreviewCharacter)
        {
            if (USOFLyraBridge* Bridge = GI->GetSubsystem<USOFLyraBridge>())
            {
                Bridge->ApplyPreviewCharacterParts(PreviewCharacter, Def);
            }
        }*/


        /*if (PreviewCharacter)
        {
            if (ULyraPawnComponent_CharacterParts* PartsComp = PreviewCharacter->FindComponentByClass<ULyraPawnComponent_CharacterParts>())
            {
                for (const TSoftClassPtr<UObject>& SoftPart : Def->CharacterParts)
                {
                    if (UClass* PartClass = SoftPart.LoadSynchronous())
                    {
                        FLyraCharacterPart NewPart;
                        NewPart.PartClass = PartClass;
                        PartsComp->AddCharacterPart(NewPart);
                    }
                }
                UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Applied character parts"));
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("SOF Preview: No CharacterParts component"));
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("SOF Preview: SpawnActor returned null"));
        }*/
    }
}

// == Startup Menu ===
void USOFUISubsystem::ShowStartupMenu()
{
    if (StartupWrapper && StartupWrapper->IsActivated()) return;

    LoadMenuBackgroundByType(ESOFMenuBackgroundType::Startup, TEXT("/Game/SOF/L_SOFStartup"));

    TArray<FSOFSaveEntry> Saves;
    // TODO: echte Saves laden
    // Saves.Add({ TEXT("Slot1"), TEXT("Save 1 - Station Alpha"), TEXT("2026-12-15") });
    /*if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
    {
        TArray<FString> SlotNames = SaveMgr->GetAllSaveSlots();

        for (const FString& SlotName : SlotNames)
        {
            FSOFSaveEntry Entry;
            Entry.SlotName = SlotName;
            Entry.DisplayName = SlotName;

            // Optional: Datum aus dem Save holen
            if (UGameplayStatics::DoesSaveGameExist(TEXT("SOF/Saves/") + SlotName, 0))
            {
                if (USOFPlayerSaveGame* Save = Cast<USOFPlayerSaveGame>(
                    UGameplayStatics::LoadGameFromSlot(TEXT("SOF/Saves/") + SlotName, 0)))
                {
                    Entry.DisplayName = FString::Printf(TEXT("%s  (%s)"),
                        *SlotName,
                        *Save->LastSaved.ToString(TEXT("%d.%m.%Y %H:%M")));
                }
            }

            Saves.Add(Entry);
        }
    }*/
    // Echte Saves laden
    if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
    {
        TArray<FString> SlotNames = SaveMgr->GetAllSaveSlots();

        for (const FString& SlotName : SlotNames)
        {
            FSOFSaveEntry Entry;
            Entry.SlotName = SlotName;
            Entry.DisplayName = SlotName;

            // Datum aus dem Save holen
            const FString FullSlot = TEXT("SOF/Saves/") + SlotName;
            if (UGameplayStatics::DoesSaveGameExist(FullSlot, 0))
            {
                if (USOFPlayerSaveGame* Save = Cast<USOFPlayerSaveGame>(
                    UGameplayStatics::LoadGameFromSlot(FullSlot, 0)))
                {
                    Entry.DisplayName = FString::Printf(TEXT("%s   %s"),
                        *SlotName,
                        *Save->LastSaved.ToString(TEXT("%d.%m.%Y %H:%M")));
                }
            }

            Saves.Add(Entry);
        }
    }

    StartupWidget = SNew(SSOFStartupWidget)
        .SaveEntries(Saves)
        .OnNewGame(FSimpleDelegate::CreateLambda([this]()
            {
                HideStartupMenu();
                ShowCharacterSelectionMenu();
            }))
        .OnContinue(FSimpleDelegate::CreateLambda([this]()
            {
                // Continue Logik
                // Laden
                //if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
                //{
                //    SaveMgr->LoadGame(TEXT("Slot1"));
                //}
                
                // Continue = letzten Save laden
                if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
                {
                    TArray<FString> Slots = SaveMgr->GetAllSaveSlots();
                    if (Slots.Num() > 0)
                    {
                        SaveMgr->LoadGame(Slots.Last());
                        HideStartupMenu();
                        // TODO: Level starten
                    }
                }
            }))
        .OnLoadSave(FOnSaveLoadRequested::CreateLambda([this](const FString& SlotName)
            {
                /*if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
                {
                    if (SaveMgr->LoadGame(SlotName))
                    {
                        HideStartupMenu();
                        // TODO: Level starten / Continue Flow
                        UE_LOG(LogTemp, Log, TEXT("SOF: Loaded save %s"), *SlotName);
                    }
                    else
                    {
                        UE_LOG(LogTemp, Warning, TEXT("SOF: Failed to load save %s"), *SlotName);
                    }
                }*/

                if (USOFSaveManager* SaveMgr = GetGameInstance()->GetSubsystem<USOFSaveManager>())
                {
                    FString Error;
                    if (SaveMgr->TryLoadGame(SlotName, Error))
                    {
                        HideStartupMenu();
                        UE_LOG(LogTemp, Log, TEXT("SOF: Loaded save %s"), *SlotName);
                        // TODO: Level starten
                    }
                    else
                    {
                        UE_LOG(LogTemp, Error, TEXT("SOF: Load failed for %s: %s"), *SlotName, *Error);
                        // Optional: Slot löschen oder Benutzer warnen
                        SaveMgr->DeleteSave(SlotName);
                    }
                }
            }))
        .OnBack(FSimpleDelegate::CreateLambda([this]()
            {
                HideStartupMenu();
                ShowMainMenu();
            }));

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    PushSlateToLayer(MenuLayer, StartupWidget.ToSharedRef(), StartupWrapper);
}

// === Show Credits Menu === 
void USOFUISubsystem::ShowCreditsMenu()
{
    if (CreditsWrapper && CreditsWrapper->IsActivated()) return;

    LoadMenuBackgroundByType(ESOFMenuBackgroundType::Credits, TEXT("/Game/SOF/L_SOFCredits"));

    TArray<FSOFCreditEntry> Credits;
    Credits.Add({ TEXT("Lead Developer"), TEXT("Froschzeichen_paterron") });
    Credits.Add({ TEXT("Game Design"), TEXT("Your Name") });
    Credits.Add({ TEXT("Special Thanks"), TEXT("Community") });

    CreditsWidget = SNew(SSOFCreditsWidget)
        .Credits(Credits)
        .OnFinished(FSimpleDelegate::CreateLambda([this]()
            {
                HideCreditsMenu();
                ShowMainMenu();
            }))
        .OnSkip(FSimpleDelegate::CreateLambda([this]()
            {
                HideCreditsMenu();
                ShowMainMenu();
            }));

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    PushSlateToLayer(MenuLayer, CreditsWidget.ToSharedRef(), CreditsWrapper);
}

// === Hide ===
void USOFUISubsystem::HideMainMenu()
{
    // Timer stoppen
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(CameraTimerHandle);
    }

    UnloadMenuBackground();

    //if (MainMenuWidget.IsValid() && GEngine && GEngine->GameViewport)
    //if (MainMenuWidget && MainMenuWidget->IsActivated() && GEngine && GEngine->GameViewport)
    //{
    //    GEngine->GameViewport->RemoveViewportWidgetContent(MainMenuWidget.ToSharedRef());
    //    MainMenuWidget.Reset();
    //}

    if (!MainMenuWrapper) return;

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    RemoveSlateFromLayer(MenuLayer, MainMenuWrapper);
    MainMenuWidget.Reset();
}

void USOFUISubsystem::HideCharacterSelectionMenu()
{
    UnloadMenuBackground();

    //if (CharacterSelectionWidget.IsValid() && GEngine && GEngine->GameViewport)
    //{
    //    GEngine->GameViewport->RemoveViewportWidgetContent(CharacterSelectionWidget.ToSharedRef());
    //    CharacterSelectionWidget.Reset();
    //}

    if (!CharacterSelectionWrapper) return;

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    RemoveSlateFromLayer(MenuLayer, CharacterSelectionWrapper);
    CharacterSelectionWidget.Reset();
}

void USOFUISubsystem::HideProfessionSelectionMenu()
{
    UnloadMenuBackground();

    //if (ProfessionSelectionWidget.IsValid() && GEngine && GEngine->GameViewport)
    //{
    //    GEngine->GameViewport->RemoveViewportWidgetContent(ProfessionSelectionWidget.ToSharedRef());
    //    ProfessionSelectionWidget.Reset();
    //}

    if (!ProfessionSelectionWrapper) return;

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    RemoveSlateFromLayer(MenuLayer, ProfessionSelectionWrapper);
    ProfessionSelectionWidget.Reset();
}

void USOFUISubsystem::HideModManagerMenu()
{
    UnloadMenuBackground();

    //if (ModManagerWidget.IsValid() && GEngine && GEngine->GameViewport)
    //{
    //    GEngine->GameViewport->RemoveViewportWidgetContent(ModManagerWidget.ToSharedRef());
    //    ModManagerWidget.Reset();
    //}

    if (!ModManagerWrapper) return;

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    RemoveSlateFromLayer(MenuLayer, ModManagerWrapper);
    ModManagerWidget.Reset();
}

void USOFUISubsystem::HideStartupMenu()
{
    UnloadMenuBackground();

    if (!StartupWrapper) return;

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    RemoveSlateFromLayer(MenuLayer, StartupWrapper);
    StartupWidget.Reset();
}

void USOFUISubsystem::HideCreditsMenu()
{
    UnloadMenuBackground();

    if (!CreditsWrapper) return;

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    RemoveSlateFromLayer(MenuLayer, CreditsWrapper);
    CreditsWidget.Reset();
}

// === Mod Manager Menu ===
void USOFUISubsystem::ShowModManagerMenu()
{
    //if (!ModManagerSlateWidget.IsValid())
    //    ModManagerSlateWidget = SNew(SSOFModManagerWidget);

    if (ModManagerWrapper && ModManagerWrapper->IsActivated()) return;

    // DEBUG test data
    //TArray<FSOFModEntry> DummyMods;
    //DummyMods.Add({ TEXT("SOFSoldierPrologMod.pak"), TEXT("C:/Mods/SOFSoldierPrologMod.pak"), true });
    //DummyMods.Add({ TEXT("QuestNPC_Rose.pak"), TEXT("C:/Mods/QuestNPC_Rose.pak"), true });
    //DummyMods.Add({ TEXT("ExampleTotalConversion.pak"), TEXT("C:/Mods/ExampleTotalConversion.pak"), false });

    TArray<FSOFModInfo> Mods;
    if (USOFModManager* ModManager = FSOFSubsystemAccess::GetModManager())
        Mods = ModManager->GetFoundMods();

    ModManagerWidget = SNew(SSOFModManagerWidget)
        //.InitialMods(DummyMods)
        .InitialMods(Mods)
        .OnClose(FSimpleDelegate::CreateLambda([this]()
            {
                //CloseModManager();
                HideModManagerMenu();
                ShowMainMenu();
            }));

    // Widget anzeigen
    //if (GEngine && GEngine->GameViewport)
    //    GEngine->GameViewport->AddViewportWidgetContent(ModManagerWidget.ToSharedRef(), 200);

    const FGameplayTag MenuLayer = FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu"));
    PushSlateToLayer(MenuLayer, ModManagerWidget.ToSharedRef(), ModManagerWrapper);
}

// Options Menu (Lyra Settings Screen)
void USOFUISubsystem::OpenLyraOptions()
{
    // Hauptmenü vorübergehend aus dem Layer nehmen, damit Lyras Modal/Menu-Stack
    // ungestört Eingaben und Fokus übernimmt (parallel im selben System).
    HideMainMenu();

    UGameInstance* GI = GetGameInstance();
    if (!GI)
    {
        return;
    }

    APlayerController* PC = GI->GetFirstLocalPlayerController();
    if (!PC)
    {
        return;
    }

    ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
    if (!LocalPlayer)
    {
        return;
    }

    // Passe den Klassenpfad an das Lyra-Settings-Widget deines Projekts an, z. B.:
    // /Game/UI/Settings/W_LyraSettingScreen.W_LyraSettingScreen_C
    TSubclassOf<UCommonActivatableWidget> SettingsClass = LoadClass<UCommonActivatableWidget>(
        nullptr, TEXT("/Game/UI/Settings/W_LyraSettingScreen.W_LyraSettingScreen_C"));

    if (!SettingsClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF: Lyra settings widget class not found, reopening MainMenu"));
        ShowMainMenu();
        return;
    }

    UCommonActivatableWidgetStack* MenuStack = GetLayerStack(FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu")));
    if (!MenuStack)
    {
        ShowMainMenu();
        return;
    }

    UCommonActivatableWidget* SettingsWidget = MenuStack->AddWidget<UCommonActivatableWidget>(SettingsClass);
    if (SettingsWidget)
    {
        SettingsWidget->OnDeactivated().AddUObject(this, &USOFUISubsystem::OnLyraSettingsDeactivated);
        bOpenMainMenu = true;
    }




    /*
    APlayerController* PC = GetGameInstance()->GetFirstLocalPlayerController();
    if (!PC) return;

    ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
    if (!LocalPlayer) return;

    // Lyra Settings Class
    UClass* SettingsClass = LoadClass<UCommonActivatableWidget>(
        nullptr, TEXT("/Game/UI/Settings/W_LyraSettingScreen.W_LyraSettingScreen_C"));

    if (SettingsClass)
    {
        // Korrekt in den Stack pushen
        UCommonUIExtensions::PushContentToLayer_ForPlayer(
            LocalPlayer,
            FGameplayTag::RequestGameplayTag(FName("UI.Layer.Modal")),
            SettingsClass
        );

        //HideMainMenu();
    }*/




    /*
    UWorld* World = GetWorld();
    if (!World) return;

    APlayerController* PC = World->GetFirstPlayerController();
    if (!PC) return;

    // Pfad zum Lyra Settings Widget (anpassen falls nötig)
    TSubclassOf<UUserWidget> SettingsClass = LoadClass<UUserWidget>(
        nullptr,
        TEXT("/Game/UI/Settings/W_LyraSettingScreen.W_LyraSettingScreen_C")
    );

    if (!SettingsClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF: Lyra Settings widget not found"));
        return;
    }

    UUserWidget* SettingsWidget = CreateWidget<UUserWidget>(PC, SettingsClass);
    if (SettingsWidget)
    {
        SettingsWidget->AddToViewport(300);
        UE_LOG(LogTemp, Log, TEXT("SOF: Opened Lyra Options"));

        // Auf Deactivated hooken
        if (UCommonActivatableWidget* Activatable = Cast<UCommonActivatableWidget>(SettingsWidget))
        {
            Activatable->OnDeactivated().AddUObject(this, &USOFUISubsystem::OnLyraSettingsDeactivated);
        }
    }*/


    /*// Zum Schließen (z.B. eigener Back-Button oder ESC)
if (CurrentSettingsWidget)
{
	CurrentSettingsWidget->RemoveFromParent();
	CurrentSettingsWidget = nullptr;
}*/

    /*
    if (ULyraUIManagerSubsystem * UIManager = GetGameInstance()->GetSubsystem<ULyraUIManagerSubsystem>())
    {
        TSubclassOf<UCommonActivatableWidget> SettingsClass = LoadClass<UCommonActivatableWidget>(
            nullptr, TEXT("/Game/UI/Settings/W_LyraSettingScreen.W_LyraSettingScreen_C"));

        if (SettingsClass)
        {
            UIManager->PushWidgetToLayer(SettingsClass);
        }
    }*/
}
void USOFUISubsystem::OnLyraSettingsDeactivated()
{
    UE_LOG(LogTemp, Log, TEXT("SOF: Lyra Settings closed"));

    // Hier Main Menu wieder öffnen
    ShowMainMenu();
    bOpenMainMenu = false;
    
    
    // Input + Fokus explizit zurückholen
    SetMenuInputMode(true);

    //if (MainMenuWrapper)
    {
        // Falls der Wrapper noch im Stack ist, neu aktivieren
        //if (!MainMenuWrapper->IsActivated())
        //{
        //    MainMenuWrapper->ActivateWidget();
        //}

        if (UWorld* World = GetWorld())
        {
            //World->GetTimerManager().SetTimerForNextTick(
            //    FTimerDelegate::CreateUObject(this, &USOFUISubsystem::ApplyMainMenuCursorAndFocus)
            //);

            World->GetTimerManager().ClearTimer(CursorRefreshTimerHandle);
            World->GetTimerManager().SetTimer(
                CursorRefreshTimerHandle,
                this,
                &USOFUISubsystem::ApplyMainMenuCursorAndFocus,
                0.05f, // <-- Hier steht die Verzögerung in Sekunden
                false  // false = nur einmal ausführen, true = wiederholen
            );
        }
        else
        {
            ApplyMainMenuCursorAndFocus();
        }

        /*
        // Fokus auf den Wrapper setzen
        if (UGameInstance* GI = GetGameInstance())
        {
            if (APlayerController* PC = GI->GetFirstLocalPlayerController())
            {
                PC->SetShowMouseCursor(true);
                PC->bEnableClickEvents = true;
                PC->bEnableMouseOverEvents = true;

                FInputModeUIOnly InputMode;
                InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
                InputMode.SetWidgetToFocus(MainMenuWrapper->TakeWidget());
                PC->SetInputMode(InputMode);
            }
        }*/
    }

    // Standard-Overlay/Pause-Menü bei ESC hooken 
    /*UCommonActivatableWidgetStack* MenuStack = GetLayerStack(FGameplayTag::RequestGameplayTag(FName("UI.Layer.Modal")));

    TSubclassOf<UCommonActivatableWidget> EscapeMenuClass = LoadClass<UCommonActivatableWidget>(
        nullptr,
        TEXT("/Game/UI/Hud/W_LyraGameMenu.W_LyraGameMenu.W_LyraGameMenu_C"));

    UCommonActivatableWidget* EscWidget = MenuStack->AddWidget<UCommonActivatableWidget>(EscapeMenuClass);
    if (EscWidget)
    {
        //EscWidget->OnDeactivated().RemoveAll(this);
        EscWidget->OnDeactivated().AddUObject(this, &USOFUISubsystem::OnLyraEscDeactivated);
    }*/

}

void USOFUISubsystem::OnLyraEscDeactivated()
{
    UE_LOG(LogTemp, Log, TEXT("SOF: Esc Settings closed"));

    // Hier Main Menu wieder öffnen
    //ShowMainMenu();

    // Input + Fokus explizit zurückholen
    SetMenuInputMode(true);

    //if (MainMenuWrapper)
    {
        // Falls der Wrapper noch im Stack ist, neu aktivieren
        //if (!MainMenuWrapper->IsActivated())
        //{
        //    MainMenuWrapper->ActivateWidget();
        //}

        if (UWorld* World = GetWorld())
        {
            //World->GetTimerManager().SetTimerForNextTick(
            //    FTimerDelegate::CreateUObject(this, &USOFUISubsystem::ApplyMainMenuCursorAndFocus)
            //);

            World->GetTimerManager().ClearTimer(CursorRefreshTimerHandle);
            World->GetTimerManager().SetTimer(
                CursorRefreshTimerHandle,
                this,
                &USOFUISubsystem::ApplyMainMenuCursorAndFocus,
                0.05f, // <-- Hier steht die Verzögerung in Sekunden
                false  // false = nur einmal ausführen, true = wiederholen
            );
        }
        else
        {
            ApplyMainMenuCursorAndFocus();
        }

        /*
        // Fokus auf den Wrapper setzen
        if (UGameInstance* GI = GetGameInstance())
        {
            if (APlayerController* PC = GI->GetFirstLocalPlayerController())
            {
                PC->SetShowMouseCursor(true);
                PC->bEnableClickEvents = true;
                PC->bEnableMouseOverEvents = true;

                FInputModeUIOnly InputMode;
                InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
                InputMode.SetWidgetToFocus(MainMenuWrapper->TakeWidget());
                PC->SetInputMode(InputMode);
            }
        }*/
    }
}

// === MainMenuWrapper ===
/*
void USOFMainMenuWrapper::Construct(const FArguments& InArgs)
{
    if (InArgs._LogoTexture)
    {
        LogoBrush = MakeShared<FSlateBrush>();
        LogoBrush->SetResourceObject(InArgs._LogoTexture);
        LogoBrush->ImageSize = FVector2D(
            InArgs._LogoTexture->GetSizeX(),
            InArgs._LogoTexture->GetSizeY()
        );
    }

    TSharedRef<SVerticalBox> MenuList = SNew(SVerticalBox);

    auto AddMenuButton = [&MenuList](const FText& Label, const FSimpleDelegate& OnClicked)
        {
            MenuList->AddSlot()
                .AutoHeight()
                .Padding(0.f, 6.f)
                [
                    SNew(SBox)
                        .WidthOverride(280.f)
                        .HeightOverride(48.f)
                        [
                            SNew(SButton)
                                .HAlign(HAlign_Center)
                                .VAlign(VAlign_Center)
                                .OnClicked_Lambda([OnClicked]() -> FReply
                                    {
                                        OnClicked.ExecuteIfBound();
                                        return FReply::Handled();
                                    })
                                [
                                    SNew(STextBlock)
                                        .Text(Label)
                                ]
                        ]
                ];
        };

    if (LogoBrush.IsValid())
    {
        MenuList->AddSlot()
            .AutoHeight()
            .HAlign(HAlign_Center)
            .Padding(0.f, 0.f, 0.f, 24.f)
            [
                SNew(SBox)
                    .WidthOverride(320.f)
                    .HeightOverride(120.f)
                    [
                        SNew(SImage)
                            .Image(LogoBrush.Get())
                    ]
            ];
    }

    AddMenuButton(FText::FromString(TEXT("xPlay")), InArgs._OnPlayClicked);
    AddMenuButton(FText::FromString(TEXT("Options")), InArgs._OnOptionsClicked);
    AddMenuButton(FText::FromString(TEXT("Mod Manager")), InArgs._OnModManagerClicked);
    AddMenuButton(FText::FromString(TEXT("Credits")), InArgs._OnCreditsClicked);
    AddMenuButton(FText::FromString(TEXT("Quit")), InArgs._OnQuitClicked);

    ChildSlot
        [
            SNew(SBorder)
                .HAlign(HAlign_Left)
                .VAlign(VAlign_Center)
                .Padding(64.f, 0.f, 0.f, 0.f)
                .BorderBackgroundColor(FLinearColor(0.f, 0.f, 0.f, 0.f))
                [
                    MenuList
                ]
        ];
}

void USOFMainMenuWrapper::Configure(
    UTexture2D* InLogoTexture,
    FSimpleDelegate InOnPlay,
    FSimpleDelegate InOnOptions,
    FSimpleDelegate InOnModManager,
    FSimpleDelegate InOnCredits,
    FSimpleDelegate InOnQuit)
{
    LogoTexture = InLogoTexture;
    OnPlayClicked = MoveTemp(InOnPlay);
    OnOptionsClicked = MoveTemp(InOnOptions);
    OnModManagerClicked = MoveTemp(InOnModManager);
    OnCreditsClicked = MoveTemp(InOnCredits);
    OnQuitClicked = MoveTemp(InOnQuit);

    // Falls RebuildWidget() schon gelaufen ist, neu aufbauen
    if (GetCachedWidget().IsValid())
    {
        SynchronizeProperties();
    }
}

TSharedRef<SWidget> USOFMainMenuWrapper::RebuildWidget()
{
    return SNew(SSOFMainMenuWidget)
        .LogoTexture(LogoTexture)
        .OnPlayClicked(OnPlayClicked)
        .OnOptionsClicked(OnOptionsClicked)
        .OnModManagerClicked(OnModManagerClicked)
        .OnCreditsClicked(OnCreditsClicked)
        .OnQuitClicked(OnQuitClicked);
}
*/

// MenuWrapper
UCommonActivatableWidgetStack* USOFUISubsystem::GetLayerStack(FGameplayTag LayerTag) const
{
    if (!LayerTag.IsValid())
    {
        return nullptr;
    }

    UGameInstance* GI = GetGameInstance();
    if (!GI)
    {
        return nullptr;
    }

    APlayerController* PC = GI->GetFirstLocalPlayerController();
    if (!PC)
    {
        return nullptr;
    }

    UPrimaryGameLayout* RootLayout = UPrimaryGameLayout::GetPrimaryGameLayout(PC);
    if (!RootLayout)
    {
        return nullptr;
    }

    return Cast<UCommonActivatableWidgetStack>(RootLayout->GetLayerWidget(LayerTag));
}

USOFGenericSlateWrapper* USOFUISubsystem::PushSlateToLayer(
    FGameplayTag LayerTag,
    TSharedRef<SWidget> SlateWidget,
    TObjectPtr<USOFGenericSlateWrapper>& OutWrapperSlot)
{
    UCommonActivatableWidgetStack* Stack = GetLayerStack(LayerTag);
    if (!Stack)
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF: Layer stack not found for tag '%s'"), *LayerTag.ToString());
        return nullptr;
    }

    RemoveSlateFromLayer(LayerTag, OutWrapperSlot);

    // 1. Widget selbst erzeugen
    USOFGenericSlateWrapper* Wrapper = CreateWidget<USOFGenericSlateWrapper>(
        GetGameInstance(),
        USOFGenericSlateWrapper::StaticClass()
    );

    if (!Wrapper)
    {
        UE_LOG(LogTemp, Error, TEXT("SOF: Failed to CreateWidget GenericSlateWrapper"));
        return nullptr;
    }

    // 2. Content SOFORT setzen (vor jedem Rebuild)
    Wrapper->SetSlateContent(SlateWidget);
    Wrapper->SetDesiredInputConfigOverride(
        FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture));

    // 3. Erst jetzt zum Stack hinzufügen
    Stack->AddWidgetInstance(*Wrapper);

    OutWrapperSlot = Wrapper;
    SetMenuInputMode(true);
    return Wrapper;
}

void USOFUISubsystem::RemoveSlateFromLayer(
    FGameplayTag LayerTag,
    TObjectPtr<USOFGenericSlateWrapper>& InOutWrapperSlot)
{
    if (!InOutWrapperSlot)
    {
        return;
    }

    if (UCommonActivatableWidgetStack* Stack = GetLayerStack(LayerTag))
    {
        Stack->RemoveWidget(*InOutWrapperSlot);
    }
    else
    {
        InOutWrapperSlot->DeactivateWidget();
    }

    InOutWrapperSlot->ClearSlateContent();
    InOutWrapperSlot = nullptr;
}

void USOFUISubsystem::SetMenuInputMode(bool bEnableMenuInput)
{
    UGameInstance* GI = GetGameInstance();
    if (!GI)
    {
        return;
    }

    if (APlayerController* PC = GI->GetFirstLocalPlayerController())
    {
        PC->SetShowMouseCursor(bEnableMenuInput);

        if (bEnableMenuInput)
        {
            FInputModeUIOnly InputMode;
            InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            PC->SetInputMode(InputMode);
        }
        else
        {
            FInputModeGameOnly InputMode;
            PC->SetInputMode(InputMode);
        }
    }
}

/*
void USOFUISubsystem::DebugLayers()
{
    TArray<FGameplayTag> Layers = {
        FGameplayTag::RequestGameplayTag(FName("UI.Layer.Menu")),
        FGameplayTag::RequestGameplayTag(FName("UI.Layer.Modal")),
        FGameplayTag::RequestGameplayTag(FName("UI.Layer.GameMenu")),
        FGameplayTag::RequestGameplayTag(FName("UI.Layer.Game"))
    };

    for (const FGameplayTag& Tag : Layers)
    {
        if (UCommonActivatableWidgetStack* Stack = GetLayerStack(Tag))
        {
            UCommonActivatableWidget* Displayed = Stack->GetActiveWidget();
            UE_LOG(LogTemp, Warning, TEXT("SOF Layer %s → Displayed: %s"),
                *Tag.ToString(),
                Displayed ? *Displayed->GetName() : TEXT("none"));
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Layer %s → Stack null"), *Tag.ToString());
        }
    }
}*/

/*void USOFUISubsystem::ForceRestoreMainMenuInput()
{
    if (!MainMenuWrapper || !MainMenuWrapper->IsActivated())
    {
        return;
    }

    SetMenuInputMode(true);

    if (UGameInstance* GI = GetGameInstance())
    {
        if (APlayerController* PC = GI->GetFirstLocalPlayerController())
        {
            PC->SetShowMouseCursor(true);

            FInputModeUIOnly InputMode;
            InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            InputMode.SetWidgetToFocus(MainMenuWrapper->TakeWidget());
            PC->SetInputMode(InputMode);
        }
    }

    UE_LOG(LogTemp, Log, TEXT("SOF: Forced MainMenu input restore"));
}*/

void USOFUISubsystem::ApplyMainMenuCursorAndFocus()
{
    UGameInstance* GI = GetGameInstance();
    if (!GI)
    {
        return;
    }

    APlayerController* PC = GI->GetFirstLocalPlayerController();
    if (!PC)
    {
        return;
    }

    PC->bShowMouseCursor = true;
    PC->SetShowMouseCursor(true);
    PC->bEnableClickEvents = true;
    PC->bEnableMouseOverEvents = true;

    FInputModeUIOnly InputMode;
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    if (MainMenuWidget.IsValid())
    {
        InputMode.SetWidgetToFocus(MainMenuWidget);
    }
    else if (MainMenuWrapper)
    {
        InputMode.SetWidgetToFocus(MainMenuWrapper->TakeWidget());
    }
    PC->SetInputMode(InputMode);

    if (FSlateApplication::IsInitialized() && MainMenuWidget.IsValid())
    {
        FSlateApplication::Get().SetKeyboardFocus(MainMenuWidget.ToSharedRef(), EFocusCause::SetDirectly);
    }

    UE_LOG(LogTemp, Log, TEXT("SOF: Applied MainMenu cursor=%d"), PC->ShouldShowMouseCursor() ? 1 : 0);
}


// SOFUISubsystem.cpp
void USOFUISubsystem::StartGameWithProfessionLevel()
{
    // Version 1 mit Timer
    /*UGameInstance* GI = GetGameInstance();
    if (!GI) return;

    // 1. Leeres Starter-Level laden
    UGameplayStatics::OpenLevel(GI, FName(TEXT("L_SOFMapStarter")));

    // 2. Nach dem Level-Load das Mod-Level streamen
    // Wir nutzen einen kurzen Timer, weil OpenLevel asynchron ist
    if (UWorld* World = GetWorld())
    {
        FTimerHandle TimerHandle;
        World->GetTimerManager().SetTimer(TimerHandle, [this]()
            {
                StreamProfessionLevel();
            }, 0.5f, false);
    }*/

    // Version 2 mit Callback
    UGameInstance* GI = GetGameInstance();
    if (!GI) return;

    // Profession-Level-Pfad vorbereiten
    PendingStreamLevelPath.Empty();

    if (USOFProfessionSelectionSubsystem* ProfSelection = GI->GetSubsystem<USOFProfessionSelectionSubsystem>())
    {
        if (USOFProfessionDefinition* Profession = ProfSelection->GetSelectedProfession())
        {
            // Variante A: Direkt aus dem Data Asset
            //if (!Profession->StartLevel.IsNull())
            //{
            //    PendingStreamLevelPath = Profession->StartLevel.ToSoftObjectPath().GetLongPackageName();
            //}
            // Variante B: Über LevelId + Registry
            //else 
            if (!Profession->StartLevelId.IsNone())
            {
                if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
                {
                    if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
                    {
                        if (USOFLevelDefinition* LevelDef = Registry->FindLevel(Profession->StartLevelId))
                        {
                            SetCurrentLevelDefinition(LevelDef);

                            PendingStreamLevelPath = LevelDef->Level.ToSoftObjectPath().GetLongPackageName();
                        }
                    }
                }
            }
        }
    }

    if (PendingStreamLevelPath.IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF: No start level defined for selected profession"));
        return;
    }

    // Delegate einmalig binden
    BindPostLoadMapDelegate();

    // Starter-Level laden
    UGameplayStatics::OpenLevel(GI, FName(TEXT("L_SOFMapStarter")));
}

void USOFUISubsystem::StreamProfessionLevel()
{
    UGameInstance* GI = GetGameInstance();
    if (!GI) return;

    USOFProfessionSelectionSubsystem* ProfSelection = GI->GetSubsystem<USOFProfessionSelectionSubsystem>();
    if (!ProfSelection) return;

    USOFProfessionDefinition* Profession = ProfSelection->GetSelectedProfession();
    if (!Profession) return;

    FString LevelPath;

    // Variante A: Direkt aus dem Data Asset
    //if (!Profession->StartLevel.IsNull())
    //{
    //    LevelPath = Profession->StartLevel.ToSoftObjectPath().GetLongPackageName();
    //}
    // Variante B: Über LevelId + Registry
    //else 
    if (!Profession->StartLevelId.IsNone())
    {
        if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
        {
            if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
            {
                if (USOFLevelDefinition* LevelDef = Registry->FindLevel(Profession->StartLevelId))
                {
                    LevelPath = LevelDef->Level.ToSoftObjectPath().GetLongPackageName();
                }
            }
        }
    }

    if (LevelPath.IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("SOF: No start level defined for profession"));
        return;
    }

    // Level streamen
    if (USOFLevelLoader* LevelLoader = GI->GetSubsystem<USOFLevelLoader>())
    {
        // Falls dein LevelLoader eine direkte Pfad-Funktion hat, nutze die.
        // Ansonsten kannst du hier auch direkt LoadLevelInstance aufrufen:
        bool bSuccess = false;
        ULevelStreamingDynamic* StreamingLevel = ULevelStreamingDynamic::LoadLevelInstance(
            GetWorld(),
            LevelPath,
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            bSuccess
        );

        if (bSuccess && StreamingLevel)
        {
            StreamingLevel->SetShouldBeLoaded(true);
            StreamingLevel->SetShouldBeVisible(true);
            UE_LOG(LogTemp, Log, TEXT("SOF: Streaming profession level: %s"), *LevelPath);
        }
    }
}

//
void USOFUISubsystem::BindPostLoadMapDelegate()
{
    // Vorheriges Binding entfernen (falls vorhanden)
    FCoreUObjectDelegates::PostLoadMapWithWorld.RemoveAll(this);

    // Neu binden
    FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &USOFUISubsystem::OnStarterLevelLoaded);
}

void USOFUISubsystem::OnStarterLevelLoaded(UWorld* LoadedWorld)
{
    /*
    // Nur reagieren, wenn wir wirklich auf das Starter-Level warten
    if (PendingStreamLevelPath.IsEmpty()) return;

    // Delegate wieder entfernen (einmalig)
    FCoreUObjectDelegates::PostLoadMapWithWorld.RemoveAll(this);

    UE_LOG(LogTemp, Log, TEXT("SOF: Starter level loaded, streaming %s"), *PendingStreamLevelPath);

    // Mod-Level streamen
    bool bSuccess = false;
    ULevelStreamingDynamic* StreamingLevel = ULevelStreamingDynamic::LoadLevelInstance(
        LoadedWorld,
        PendingStreamLevelPath,
        FVector::ZeroVector,
        FRotator::ZeroRotator,
        bSuccess
    );

    if (bSuccess && StreamingLevel)
    {
        StreamingLevel->SetShouldBeLoaded(true);
        StreamingLevel->SetShouldBeVisible(true);

        // Optional: Auf OnLevelLoaded des Streaming-Levels warten
        StreamingLevel->OnLevelLoaded.AddDynamic(this, &USOFUISubsystem::OnProfessionLevelStreamed);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("SOF: Failed to stream profession level: %s"), *PendingStreamLevelPath);
    }

    PendingStreamLevelPath.Empty();*/

    if (PendingStreamLevelPath.IsEmpty()) return;

    FCoreUObjectDelegates::PostLoadMapWithWorld.RemoveAll(this);

    UE_LOG(LogTemp, Log, TEXT("SOF: Starter level loaded, streaming %s"), *PendingStreamLevelPath);

    bool bSuccess = false;
    ULevelStreamingDynamic* StreamingLevel = ULevelStreamingDynamic::LoadLevelInstance(
        LoadedWorld,
        PendingStreamLevelPath,
        FVector::ZeroVector,
        FRotator::ZeroRotator,
        bSuccess
    );

    if (bSuccess && StreamingLevel)
    {
        StreamingLevel->SetShouldBeLoaded(true);
        StreamingLevel->SetShouldBeVisible(true);

        // Wichtig: Callback binden
        StreamingLevel->OnLevelLoaded.AddDynamic(this, &USOFUISubsystem::OnProfessionLevelStreamed);

        // Falls das Level schon geladen ist → direkt aufrufen
        if (StreamingLevel->IsLevelLoaded())
        {
            OnProfessionLevelStreamed();
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("SOF: Failed to stream profession level: %s"), *PendingStreamLevelPath);
    }

    PendingStreamLevelPath.Empty();

    // Input auf GameMode
    // SetInputMode(FInputModeGameOnly())  
}

void USOFUISubsystem::OnProfessionLevelStreamed()
{
    UE_LOG(LogTemp, Log, TEXT("SOF: Profession level fully streamed"));

    // Hier kannst du z. B.:
    // - PlayerStart aus dem gestreamten Level suchen
    // - Input auf Game umstellen
    // - Start-Quest starten
    // - etc.

    // 1. Spieler an den PlayerStart des gestreamten Levels verschieben
    MovePlayerToStreamedLevelStart();

    // 2. Interactables spawnen
    SpawnInteractablesForCurrentProfession();

    // Load Level Content
    /*if (USOFLevelDefinition* LevelDef = GetCurrentLevelDefinition())
    {
        if (USOFLevelSpawnSubsystem* SpawnSys = GetGameInstance()->GetSubsystem<USOFLevelSpawnSubsystem>())
        {
            SpawnSys->SpawnLevelContent(LevelDef);
        }
    }*/

    // Level ist geladen, jetzt Npc etc laden
    if (USOFLevelDefinition* LevelDef = GetCurrentLevelDefinition())
    {
        if (USOFLevelSpawnSubsystem* SpawnSys = GetGameInstance()->GetSubsystem<USOFLevelSpawnSubsystem>())
        {
            SpawnSys->SpawnLevelContent(LevelDef);
        }
    }

    // 3. Optional: Start-Quest starten
    StartProfessionQuest();

    // 4. Interact - Input binden(E - Taste)
    //if (USOFLyraBridge* Bridge = GetGameInstance()->GetSubsystem<USOFLyraBridge>())
    //{
    //    Bridge->BindInteractInput();
    //}

    // Input auf Game umstellen
    SetMenuInputMode(false);
}

//
void USOFUISubsystem::MovePlayerToStreamedLevelStart()
{
    UWorld* World = GetWorld();
    if (!World) return;

    APlayerController* PC = World->GetFirstPlayerController();
    if (!PC) return;

    APawn* Pawn = PC->GetPawn();
    if (!Pawn) return;

    // PlayerStart im gestreamten Level suchen (nicht im Persistent Level)
    for (TActorIterator<APlayerStart> It(World); It; ++It)
    {
        APlayerStart* Start = *It;
        if (Start && Start->GetLevel() != World->PersistentLevel)
        {
            Pawn->SetActorLocation(Start->GetActorLocation());
            Pawn->SetActorRotation(Start->GetActorRotation());
            PC->SetControlRotation(Start->GetActorRotation());

            UE_LOG(LogTemp, Log, TEXT("SOF: Moved player to streamed level PlayerStart"));
            return;
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("SOF: No PlayerStart found in streamed level"));
}

void USOFUISubsystem::SpawnInteractablesForCurrentProfession()
{
    UGameInstance* GI = GetGameInstance();
    if (!GI) return;

    USOFProfessionSelectionSubsystem* ProfSelection = GI->GetSubsystem<USOFProfessionSelectionSubsystem>();
    if (!ProfSelection) return;

    USOFProfessionDefinition* Profession = ProfSelection->GetSelectedProfession();
    if (!Profession) return;

    // Variante A: Interactables über den ModManager spawnen
    if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
    {
        // Hier kannst du eine Funktion im ModManager aufrufen,
        // die alle Interactables des aktuellen Mods / der Profession spawnt
        // ModManager->SpawnInteractablesFromMod(Profession->ModId);
        // oder
        //ModManager->SpawnInteractablesForProfession(Profession);
        // Entfernt – Interactables werden jetzt über die LevelDefinition gespawnt
    }

    // Variante B: Direkt über die Registry
    if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
    {
        if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
        {
            // Beispiel: Alle Interactables des Mods der Profession spawnen
            // (Du brauchst hier eine passende Funktion in der Registry oder im ModManager)
            UE_LOG(LogTemp, Log, TEXT("SOF: Spawning interactables for profession %s"), *Profession->ProfessionId.ToString());
        }
    }
}

void USOFUISubsystem::StartProfessionQuest()
{
    UGameInstance* GI = GetGameInstance();
    if (!GI) return;

    USOFProfessionSelectionSubsystem* ProfSelection = GI->GetSubsystem<USOFProfessionSelectionSubsystem>();
    if (!ProfSelection) return;

    USOFProfessionDefinition* Profession = ProfSelection->GetSelectedProfession();
    if (!Profession || Profession->StarterQuestId.IsNone()) return;

    if (USOFQuestSubsystem* QuestSys = GI->GetSubsystem<USOFQuestSubsystem>())
    {
        QuestSys->StartQuest(Profession->StarterQuestId);
        UE_LOG(LogTemp, Log, TEXT("SOF: Started starter quest %s"), *Profession->StarterQuestId.ToString());
    }
}


void USOFUISubsystem::SetCurrentLevelDefinition(USOFLevelDefinition* LevelDef)
{
    CurrentLevelDefinition = LevelDef;
}

USOFLevelDefinition* USOFUISubsystem::GetCurrentLevelDefinition() const
{
    return CurrentLevelDefinition;
}
