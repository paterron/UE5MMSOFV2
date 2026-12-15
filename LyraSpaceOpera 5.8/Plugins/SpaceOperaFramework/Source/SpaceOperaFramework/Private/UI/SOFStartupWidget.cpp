#include "UI/SOFStartupWidget.h"
#include "UI/SOFButton.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"

FOnSaveLoadRequested OnLoadSaveDelegate;

void SSOFStartupWidget::Construct(const FArguments& InArgs)
{
    SaveEntries = InArgs._SaveEntries;
    OnNewGameDelegate = InArgs._OnNewGame;
    OnContinueDelegate = InArgs._OnContinue;
    OnBackDelegate = InArgs._OnBack;
    OnLoadSaveDelegate = InArgs._OnLoadSave;

    ChildSlot
    [
        SNew(SOverlay)

        // Linkes Panel
        + SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(40, 0, 0, 0)
        [
            SNew(SBox)
            .WidthOverride(360.f)
            [
                SNew(SBorder)
                .Padding(24.f)
                .BorderBackgroundColor(FLinearColor(0.02f, 0.04f, 0.08f, 0.82f))
                .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                [
                    SNew(SVerticalBox)

                    + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 16)
                    [
                        SNew(STextBlock)
                        .Text(FText::FromString("START GAME"))
                        .Font(FCoreStyle::GetDefaultFontStyle("Bold", 22))
                        .ColorAndOpacity(FLinearColor::White)
                    ]

                    // New Game
                    + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                    [
                        SNew(SSOFButton)
                        .Text(FText::FromString("NEW GAME"))
                        .bPrimary(true)
                        .OnClicked(this, &SSOFStartupWidget::OnNewGameClicked)
                    ]

                    // Continue
                    + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                    [
                        SNew(SSOFButton)
                        .Text(FText::FromString("CONTINUE"))
                        .OnClicked(this, &SSOFStartupWidget::OnContinueClicked)
                    ]

                    // Save List Label
                    + SVerticalBox::Slot().AutoHeight().Padding(0, 16, 0, 6)
                    [
                        SNew(STextBlock)
                        .Text(FText::FromString("LOAD"))
                        .Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
                        .ColorAndOpacity(FLinearColor(0.7f, 0.8f, 0.9f))
                    ]

                    // Scrollable Save List
                    + SVerticalBox::Slot().FillHeight(1.f).MaxHeight(420.f) // Maximale Größe der Speicherständeliste
                    [
                        SNew(SScrollBox)
                        + SScrollBox::Slot()
                        [
                            SAssignNew(SaveListBox, SVerticalBox)
                        ]
                    ]
                ]
            ]
        ]

        // Back Button unten rechts
        + SOverlay::Slot()
        .HAlign(HAlign_Right)
        .VAlign(VAlign_Bottom)
        .Padding(0.f, 0.f, 40.f, 40.f)
        [
            SNew(SSOFButton)
            .Text(FText::FromString("BACK"))
            .OnClicked(this, &SSOFStartupWidget::OnBackClicked)
        ]
    ];

    RebuildSaveList();
}

void SSOFStartupWidget::RebuildSaveList()
{
    if (!SaveListBox.IsValid()) return;

    SaveListBox->ClearChildren();

    for (int32 i = 0; i < SaveEntries.Num(); ++i)
    {
        const FSOFSaveEntry& Entry = SaveEntries[i];

        SaveListBox->AddSlot()
        .AutoHeight()
        .Padding(0, 3)
        [
            SNew(SSOFButton)
            .Text(FText::FromString(Entry.DisplayName))
            .OnClicked_Lambda([this, i]()
            {
                return OnSaveEntryClicked(i);
            })
        ];
    }

    if (SaveEntries.Num() == 0)
    {
        SaveListBox->AddSlot()
        .AutoHeight()
        .Padding(0, 8)
        [
            SNew(STextBlock)
            .Text(FText::FromString("No saved games"))
            .Font(FCoreStyle::GetDefaultFontStyle("Italic", 14))
            .ColorAndOpacity(FLinearColor(0.5f, 0.5f, 0.55f))
            .Justification(ETextJustify::Center)
        ];
    }
}

FReply SSOFStartupWidget::OnNewGameClicked()
{
    OnNewGameDelegate.ExecuteIfBound();
    return FReply::Handled();
}

FReply SSOFStartupWidget::OnContinueClicked()
{
    OnContinueDelegate.ExecuteIfBound();
    return FReply::Handled();
}

FReply SSOFStartupWidget::OnBackClicked()
{
    OnBackDelegate.ExecuteIfBound();
    return FReply::Handled();
}

FReply SSOFStartupWidget::OnSaveEntryClicked(int32 Index)
{
    //if (SaveEntries.IsValidIndex(Index))
    //{
    //    UE_LOG(LogTemp, Log, TEXT("SOF: Load save %s"), *SaveEntries[Index].SlotName);
        // Hier später den eigentlichen Load-Callback aufrufen
    //}
    if (SaveEntries.IsValidIndex(Index))
    {
        OnLoadSaveDelegate.ExecuteIfBound(SaveEntries[Index].SlotName);
    }

    return FReply::Handled();
}