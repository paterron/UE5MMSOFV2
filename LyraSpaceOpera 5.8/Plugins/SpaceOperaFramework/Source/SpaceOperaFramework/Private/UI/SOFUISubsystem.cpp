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
#include "UI/SOFProfessionSelectionWidget.h"

#include "SOFModManager.h"
#include "SOFContentRegistry.h"

#include "DATA/SOFCharacterDefinition.h"
#include "DATA/SOFProfessionDefinition.h"

#include "SOFCharacterSelectionSubsystem.h"
#include "SOFProfessionSelectionSubsystem.h"
//#include "SOF/SOFLyraBridge.h"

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

// === Character Selection Menu ===
void USOFUISubsystem::ShowCharacterSelectionMenu()
{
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

            /*
            // Kein direkter Aufruf von LyraBridge mehr !!!
            if (!SelectionWidget.IsValid()) return;

            const FName SelectedId = SelectionWidget->GetSelectedCharacterId();
            if (SelectedId.IsNone()) return;

            if (UGameInstance* GI = GetGameInstance())
            {
                if (USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
                {
                    Selection->SelectCharacter(SelectedId);
                    UE_LOG(LogTemp, Warning, TEXT("SOF: Character confirmed -> %s"), *SelectedId.ToString());
                }
            }

            // Widget schließen
            if (GEngine && GEngine->GameViewport)
            {
                GEngine->GameViewport->RemoveViewportWidgetContent(SelectionWidget.ToSharedRef());
            }*/


            /*if (!SelectionWidget.IsValid()) return;

            const FName SelectedId = SelectionWidget->GetSelectedCharacterId();
            if (SelectedId.IsNone()) return;

            UGameInstance* GI = GetGameInstance();
            if (!GI) return;

            // 1. Auswahl speichern
            if (USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
            {
                Selection->SelectCharacter(SelectedId);
                UE_LOG(LogTemp, Warning, TEXT("SOF: Character confirmed -> %s"), *SelectedId.ToString());
            }

            // 2. Widget schließen
            if (GEngine && GEngine->GameViewport)
            {
                GEngine->GameViewport->RemoveViewportWidgetContent(SelectionWidget.ToSharedRef());
            }

            // 3. Ersten verfügbaren Planet laden
            FName PlanetToLoad = NAME_None;

            if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
            {
                if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
                {
                    TArray<USOFPlanetDefinition*> Planets = Registry->GetAllPlanets();
                    if (Planets.Num() > 0 && Planets[0])
                    {
                        PlanetToLoad = Planets[0]->PlanetId;
                    }
                }
            }

            if (!PlanetToLoad.IsNone())
            {
                if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
                {
                    ModManager->TravelToPlanetById(PlanetToLoad);
                    UE_LOG(LogTemp, Warning, TEXT("SOF: Traveling to planet %s"), *PlanetToLoad.ToString());
                }
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("SOF: No planet found to travel to"));
            }*/

            // 4. Charakter nach kurzer Verzögerung anwenden
            // (damit das Level Zeit hat zu laden)
            /*if (USOFLyraBridge* Bridge = GI->GetSubsystem<USOFLyraBridge>())
            {
                FTimerHandle TimerHandle;
                GI->GetTimerManager().SetTimer(TimerHandle, [Bridge]()
                    {
                        Bridge->ApplySelectedCharacterToPlayer();
                    }, 1.5f, false);
            }*/

            /*if (!SelectionWidget.IsValid()) return;

            const FName SelectedId = SelectionWidget->GetSelectedCharacterId();
            if (SelectedId.IsNone()) return;

            if (UGameInstance* GI = GetGameInstance())
            {
                if (USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
                {
                    Selection->SelectCharacter(SelectedId);
                    UE_LOG(LogTemp, Warning, TEXT("SOF: Character confirmed: %s"), *SelectedId.ToString());
                }
            }

            // Widget schließen
            if (GEngine && GEngine->GameViewport)
            {
                GEngine->GameViewport->RemoveViewportWidgetContent(SelectionWidget.ToSharedRef());
            }*/

            // Hier Level laden / ApplyCharacter
        });

    /*
    TSharedPtr<SSOFCharacterSelectionWidget> SelectionWidget;
    SelectionWidget = SNew(SSOFCharacterSelectionWidget)
        .Characters(Chars)
        .OnBack(FSimpleDelegate::CreateLambda([this]()
            {
                if (GEngine && GEngine->GameViewport)
                {
                    // Widget wird unten entfernt
                    //GEngine->GameViewport->RemoveViewportWidgetContent(SelectionWidget.ToSharedRef());
                }
                ShowMainMenu();
            }))
        .OnContinue(FSimpleDelegate::CreateLambda([this, SelectionWidget]()
            {
                if (!SelectionWidget.IsValid()) return;

                const FName SelectedId = SelectionWidget->GetSelectedCharacterId();
                if (SelectedId.IsNone()) return;

                if (UGameInstance* GI = GetGameInstance())
                {
                    if (USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
                    {
                        Selection->SelectCharacter(SelectedId);
                        UE_LOG(LogTemp, Warning, TEXT("SOF: Character confirmed: %s"), *SelectedId.ToString());
                    }
                }

                // Widget schließen
                if (GEngine && GEngine->GameViewport)
                {
                    GEngine->GameViewport->RemoveViewportWidgetContent(SelectionWidget.ToSharedRef());
                }

                // Hier Spiel starten / Level laden / ApplyCharacter aufrufen
                // z.B. SOF.ApplyCharacter oder Travel
            }));*/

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

    SelectionWidget->OnBackDelegate = FSimpleDelegate::CreateLambda([this]()
        {
            ShowCharacterSelectionMenu();
        });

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
        });

    if (GEngine && GEngine->GameViewport)
    {
        GEngine->GameViewport->AddViewportWidgetContent(SelectionWidget.ToSharedRef(), 150);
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