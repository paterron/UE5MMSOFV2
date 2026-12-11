#include "UI/SOFUISubsystem.h"
#include "UI/SOFMainMenuWidget.h"
#include "UI/SOFMenuStyle.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"
#include "Engine/AssetManager.h"
#include "Engine/LevelStreamingDynamic.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Engine/StaticMeshActor.h"

#include "UI/SOFModManagerWidget.h"
#include "UI/SOFCharacterSelectionWidget.h"
#include "UI/SOFProfessionSelectionWidget.h"

#include "SOFModManager.h"
#include "SOFContentRegistry.h"

#include "DATA/SOFCharacterDefinition.h"
#include "DATA/SOFProfessionDefinition.h"
#include "DATA/SOFMenuBackgroundDefinition.h"

#include "SOFCharacterSelectionSubsystem.h"
#include "SOFProfessionSelectionSubsystem.h"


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


}

void USOFUISubsystem::Deinitialize()
{
    HideMainMenu();
    FSOFMenuStyle::Shutdown();
    Super::Deinitialize();
}

// === Main Menu ===
void USOFUISubsystem::ShowMainMenu()
{
    if (MainMenuWidget.IsValid())
    {
        return;
    }

    LoadMenuBackgroundByType(ESOFMenuBackgroundType::FrontEnd, TEXT("/xGame/SOF/L_SOFFrontEnd"));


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

    // Hintergrund laden (falls vorhanden)
    /*if (UGameInstance* GI = GetGameInstance())
    {
        if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
        {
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

    // Input auf UI umstellen
    if (UGameInstance* GI = GetGameInstance())
    {
        if (APlayerController* PC = GI->GetFirstLocalPlayerController())
        {
            FInputModeUIOnly InputMode;
            InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            PC->SetInputMode(InputMode);
            PC->bShowMouseCursor = true;
        }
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

}

// === Mod Manager Menu ===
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

// === Character Selection Menu ===
void USOFUISubsystem::ShowCharacterSelectionMenu()
{
    LoadMenuBackgroundByType(ESOFMenuBackgroundType::CharacterSelection, TEXT("/xGame/SOF/L_SOFCharacterSelection"));

    // Nach dem Anzeigen des Widgets die erste Preview spawnen
    PreviewSelectedCharacter();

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
        Chars.Add({ TEXT("Quinn"), FName("Quinn"), TEXT("Default test female Protagonist"), nullptr });
        Chars.Add({ TEXT("Manny"), FName("Manny"), TEXT("Default test male Protagonist"), nullptr });
    }

    // 1. Widget zuerst erzeugen und speichern
    TSharedPtr<SSOFCharacterSelectionWidget> SelectionWidget = SNew(SSOFCharacterSelectionWidget)
        .Characters(Chars);

    // 2. Delegates danach setzen (jetzt ist SelectionWidget gültig)
    SelectionWidget->OnBackDelegate = FSimpleDelegate::CreateLambda([this]()
        {
            ShowMainMenu();
        });

    // Continue Button
    SelectionWidget->OnContinueDelegate = FSimpleDelegate::CreateLambda([this, SelectionWidget]()
        {
            if (!SelectionWidget.IsValid()) return;

            const FName SelectedId = SelectionWidget->GetSelectedCharacterId();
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
            if (GEngine && GEngine->GameViewport)
            {
                GEngine->GameViewport->RemoveViewportWidgetContent(SelectionWidget.ToSharedRef());
            }

            // Profession Selection öffnen
            ShowProfessionSelectionMenu();    
        });

    if (GEngine && GEngine->GameViewport)
    {
        HideMainMenu();
        GEngine->GameViewport->AddViewportWidgetContent(SelectionWidget.ToSharedRef(), 150);
    }
}

// === Profession Selection Menu ===
void USOFUISubsystem::ShowProfessionSelectionMenu()
{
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

    TSharedPtr<SSOFProfessionSelectionWidget> SelectionWidget = SNew(SSOFProfessionSelectionWidget)
        .Professions(Entries);

    // Back Button
    SelectionWidget->OnBackDelegate = FSimpleDelegate::CreateLambda([this, SelectionWidget]()
        {
            // Widget schließen
            if (GEngine && GEngine->GameViewport)
            {
                GEngine->GameViewport->RemoveViewportWidgetContent(SelectionWidget.ToSharedRef());
            }

			// Back to Character Selection
            ShowCharacterSelectionMenu();
        });

	// Continue Button
    SelectionWidget->OnContinueDelegate = FSimpleDelegate::CreateLambda([this, SelectionWidget]()
        {
            if (!SelectionWidget.IsValid()) return;

            const FName SelectedId = SelectionWidget->GetSelectedProfessionId();
            if (SelectedId.IsNone()) return;

            if (UGameInstance* GI = GetGameInstance())
            {
                if (USOFProfessionSelectionSubsystem* Selection = GI->GetSubsystem<USOFProfessionSelectionSubsystem>())
                {
                    Selection->SelectProfession(SelectedId);
                }
            }

            if (GEngine && GEngine->GameViewport)
            {
                GEngine->GameViewport->RemoveViewportWidgetContent(SelectionWidget.ToSharedRef());
            }

            // Weiter zum Level-Start (wird in der Bridge über OnProfessionSelected abgefangen)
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


        });

    if (GEngine && GEngine->GameViewport)
    {
        GEngine->GameViewport->AddViewportWidgetContent(SelectionWidget.ToSharedRef(), 150);
    }
}

// === Hide Main Menu ===
void USOFUISubsystem::HideMainMenu()
{
    // Timer stoppen
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(CameraTimerHandle);
    }

    if (MainMenuWidget.IsValid() && GEngine && GEngine->GameViewport)
    {
        GEngine->GameViewport->RemoveViewportWidgetContent(MainMenuWidget.ToSharedRef());
        MainMenuWidget.Reset();
    }
}

// === Load Menu Background Level ===
void USOFUISubsystem::LoadMenuBackgroundByType(ESOFMenuBackgroundType BackgroundType,const FString& DefaultPath)
{
	// debug without pak hack!!!
    if (ModManagerHack == nullptr)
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
    }
    
    if (ModManagerHack != nullptr)
    {
        // Hintergrund aus dem Mod laden
        if (USOFContentRegistry* Registry = ModManagerHack->GetContentRegistry())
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
    if (!CurrentMenuBackground)
    {
        return;
    }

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