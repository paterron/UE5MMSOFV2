#include "UI/SOFCharacterSelectionWidget.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Images/SImage.h"
#include "Styling/CoreStyle.h"
#include "UI/SOFMenuStyle.h"
#include "Engine/Texture2D.h"
#include <UI/SOFUISubsystem.h>
#include <SOFCharacterSelectionSubsystem.h>
#include <UI/SOFProfessionSelectionWidget.h>

#include "UI/SOFButton.h"

void SSOFCharacterSelectionWidget::Construct(const FArguments& InArgs)
{
    Characters = InArgs._Characters;
    OnBackDelegate = InArgs._OnBack;
    OnContinueDelegate = InArgs._OnContinue;

    ChildSlot
        [
            SNew(SOverlay)

				// Linkes Panel
                + SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(40, 0, 0, 0)
                [
                    SNew(SImage)
                        .Image(FCoreStyle::Get().GetBrush("WhiteBrush"))
                        .ColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.15f)) // Transparenz
                ]

                + SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(40.f, 0.f)
                [
                    SNew(SBox)
                        .WidthOverride(360.f)
                        [
                            SNew(SBorder)
                                .Padding(20.f)
                                .BorderBackgroundColor(FLinearColor(0.02f, 0.04f, 0.08f, 0.82f))
                                .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                                [
                                    SNew(SVerticalBox)

                                        + SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
                                        [
											// Überschrift
                                            SNew(STextBlock)
                                                .Text(FText::FromString("Select Character"))
                                                .Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
                                                .ColorAndOpacity(FLinearColor::White)
                                        ]

                                        + SVerticalBox::Slot().FillHeight(1.f)
                                        [
											// Liste der Charaktere
                                            SNew(SScrollBox)
                                                + SScrollBox::Slot()
                                                [
                                                    SAssignNew(CharacterListBox, SVerticalBox)
                                                ]
                                        ]

                                    + SVerticalBox::Slot().AutoHeight().Padding(0, 12, 0, 4)
                                        [
											// Ausgewählter Charakter Name
                                            SAssignNew(SelectedNameText, STextBlock)
                                                .Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
                                                .ColorAndOpacity(FLinearColor::White)
                                                .Justification(ETextJustify::Center)
                                        ]

                                        + SVerticalBox::Slot().AutoHeight()
                                        [
											// Ausgewählter Charakter Beschreibung
                                            SAssignNew(SelectedDescriptionText, STextBlock)
                                                .Font(FCoreStyle::GetDefaultFontStyle("Regular", 18))
                                                .ColorAndOpacity(FLinearColor(0.75f, 0.8f, 0.85f))
                                                .AutoWrapText(true)
                                        ]
                                ]
                        ]
                ]

            + SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
                [
					// Ausgewähltes Portrait
                    SNew(SBox)
                        .WidthOverride(280.f)
                        .HeightOverride(360.f)
                        [
                            SAssignNew(SelectedPortraitImage, SImage)
                                .ColorAndOpacity(FLinearColor::White)
                        ]
                ]

			// Buttons unten rechts
            + SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Bottom).Padding(0.f, 0.f, 40.f, 40.f)
                [
                    SNew(SHorizontalBox)
                        + SHorizontalBox::Slot().AutoWidth().Padding(8, 0)
                        [
                            SNew(SSOFButton)
                                .Text(FText::FromString(TEXT("CONTINUE")))
                                .OnClicked(this, &SSOFCharacterSelectionWidget::OnContinueClicked)
                        ]
                        + SHorizontalBox::Slot().AutoWidth().Padding(8, 0)
                        [
                            SNew(SSOFButton)
                                .Text(FText::FromString(TEXT("BACK")))
                                .OnClicked(this, &SSOFCharacterSelectionWidget::OnBackClicked)
                        ]   
                ]
        ];

    RebuildList();

    // Default Auswahl
    if (Characters.Num() > 0)
    {
        SelectCharacter(0);
    }
}

void SSOFCharacterSelectionWidget::RebuildList()
{
    if (!CharacterListBox.IsValid()) return;

    CharacterListBox->ClearChildren();

    for (int32 i = 0; i < Characters.Num(); ++i)
    {
        const bool bSelected = (i == SelectedIndex);

        CharacterListBox->AddSlot().AutoHeight().Padding(0, 3)
            [
            SNew(SSOFButton)
                .Text(FText::FromString(Characters[i].DisplayName.ToUpper()))
                .OnClicked_Lambda([this, i]()
                    {
                        SelectCharacter(i);
                        return FReply::Handled();
                    })
                .bPrimary(bSelected)
            ];
    }

    /*
    if (!CharacterListBox.IsValid()) return;

    CharacterListBox->ClearChildren();

    for (int32 i = 0; i < Characters.Num(); ++i)
    {
        CharacterListBox->AddSlot().AutoHeight().Padding(0, 4)
            [
                MakeCharacterButton(i)
            ];
    }*/
}

TSharedRef<SWidget> SSOFCharacterSelectionWidget::MakeCharacterButton(int32 Index)
{
    const bool bSelected = (Index == SelectedIndex);

    return SNew(SButton)
        .ButtonStyle(&FSOFMenuStyle::Get().GetWidgetStyle<FButtonStyle>("SOF.MenuButton"))
        .ContentPadding(FMargin(0, 12))
        .OnClicked_Lambda([this, Index]()
            {
                SelectCharacter(Index);
                return FReply::Handled();
            })
        [
            SNew(STextBlock)
                .Text(FText::FromString(Characters[Index].DisplayName.ToUpper()))
                .Font(FCoreStyle::GetDefaultFontStyle("Bold", 15))
                .ColorAndOpacity(bSelected ? FLinearColor(0.4f, 0.8f, 1.f) : FLinearColor::White)
                .Justification(ETextJustify::Center)
        ];
}

void SSOFCharacterSelectionWidget::SelectCharacter(int32 Index)
{
    if (!Characters.IsValidIndex(Index)) return;

    SelectedIndex = Index;
    SelectedId = Characters[Index].CharacterId;
    RebuildList();

    const FSOFCharacterEntry& Entry = Characters[Index];

	// Text aktualisieren
    if (SelectedNameText.IsValid())
    {
        SelectedNameText->SetText(FText::FromString(Entry.DisplayName));
    }

    if (SelectedDescriptionText.IsValid())
    {
        SelectedDescriptionText->SetText(FText::FromString(Entry.Description));
    }

    // Async-sicheres Portrait-Laden
    if (SelectedPortraitImage.IsValid())
    {
        if (!Entry.Portrait.IsNull())
        {
            if (UTexture2D* Tex = Entry.Portrait.LoadSynchronous())
            {
                SelectedPortraitImage->SetImage(new FSlateImageBrush(Tex, FVector2D(256, 320)));
            }
            else
            {
                SelectedPortraitImage->SetImage(nullptr);
            }
        }
        else
        {
            SelectedPortraitImage->SetImage(nullptr);
        }
    }

	// Preview aktualisieren
    if (GEngine && GEngine->GameViewport)
    {
        if (UWorld* World = GEngine->GameViewport->GetWorld())
        {
            if (UGameInstance* GI = World->GetGameInstance())
            {
                if (USOFCharacterSelectionSubsystem* Sel = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
                {
                    Sel->SelectCharacter(SelectedId);
                }

                if (USOFUISubsystem* UI = GI->GetSubsystem<USOFUISubsystem>())
                {
                    UI->PreviewSelectedCharacter();
                }
            }
        }
    }
}

FReply SSOFCharacterSelectionWidget::OnBackClicked()
{
    OnBackDelegate.ExecuteIfBound();
    return FReply::Handled();
}

FReply SSOFCharacterSelectionWidget::OnContinueClicked()
{
    OnContinueDelegate.ExecuteIfBound();
    return FReply::Handled();
}

FName SSOFCharacterSelectionWidget::GetSelectedCharacterId() const
{
    if (Characters.IsValidIndex(SelectedIndex))
    {
        return Characters[SelectedIndex].CharacterId;
    }
    return NAME_None;
}