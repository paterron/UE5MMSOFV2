#include "UI/SOFCharacterSelectionWidget.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"
#include "UI/SOFMenuStyle.h"

void SSOFCharacterSelectionWidget::Construct(const FArguments& InArgs)
{
    Characters = InArgs._Characters;
    OnBackDelegate = InArgs._OnBack;
    OnContinueDelegate = InArgs._OnContinue;

    if (Characters.Num() == 0)
    {
        Characters.Add({ TEXT("Quinn"), TEXT("Quinn"), TEXT("Default Protagonist") });
    }

    ChildSlot
    [
        SNew(SOverlay)

        + SOverlay::Slot()
        [
            SNew(SImage)
            .Image(FCoreStyle::Get().GetBrush("WhiteBrush"))
            .ColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.15f))
        ]

        + SOverlay::Slot()
        .HAlign(HAlign_Left)
        .VAlign(VAlign_Center)
        .Padding(40.f, 0.f)
        [
            SNew(SBox)
            .WidthOverride(320.f)
            [
                SNew(SBorder)
                .Padding(20.f)
                .BorderBackgroundColor(FLinearColor(0.02f, 0.04f, 0.08f, 0.82f))
                .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                [
                    SNew(SVerticalBox)

                    + SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
                    [
                        SNew(STextBlock)
                        .Text(FText::FromString("Bring profile to life"))
                        .Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
                        .ColorAndOpacity(FLinearColor::White)
                    ]

                    + SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 16)
                    [
                        SNew(STextBlock)
                        .Text(FText::FromString("Please confirm identity"))
                        .Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
                        .ColorAndOpacity(FLinearColor(0.8f, 0.85f, 0.9f))
                    ]

                    + SVerticalBox::Slot().FillHeight(1.f)
                    [
                        SNew(SScrollBox)
                        + SScrollBox::Slot()
                        [
                            SAssignNew(CharacterListBox, SVerticalBox)
                        ]
                    ]

                    + SVerticalBox::Slot().AutoHeight().Padding(0, 16, 0, 0)
                    [
                        SAssignNew(SelectedNameText, STextBlock)
                        .Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
                        .ColorAndOpacity(FLinearColor::White)
                        .Justification(ETextJustify::Center)
                    ]
                ]
            ]
        ]

        + SOverlay::Slot()
        .HAlign(HAlign_Right)
        .VAlign(VAlign_Center)
        .Padding(0.f, 0.f, 60.f, 0.f)
        [
            SNew(SBox)
            .WidthOverride(420.f)
            .HeightOverride(600.f)
            [
                SNew(SBorder)
                .BorderBackgroundColor(FLinearColor(0.f, 0.f, 0.f, 0.25f))
                .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                [
                    SNew(STextBlock)
                    .Text(FText::FromString("Character Preview\n(3D Mesh here)"))
                    .Font(FCoreStyle::GetDefaultFontStyle("Regular", 16))
                    .ColorAndOpacity(FLinearColor(0.7f, 0.8f, 0.9f))
                    .Justification(ETextJustify::Center)
                ]
            ]
        ]

        + SOverlay::Slot()
        .HAlign(HAlign_Right)
        .VAlign(VAlign_Bottom)
        .Padding(0.f, 0.f, 40.f, 30.f)
        [
            SNew(SHorizontalBox)
            + SHorizontalBox::Slot().AutoWidth().Padding(8, 0)
            [
                SNew(SButton)
                .ContentPadding(FMargin(24, 10))
                .Text(FText::FromString("BACK"))
                .OnClicked(this, &SSOFCharacterSelectionWidget::OnBackClicked)
            ]
            + SHorizontalBox::Slot().AutoWidth().Padding(8, 0)
            [
                SNew(SButton)
                .ContentPadding(FMargin(24, 10))
                .Text(FText::FromString("CONTINUE"))
                .OnClicked(this, &SSOFCharacterSelectionWidget::OnContinueClicked)
            ]
        ]
    ];

    RebuildList();
    SelectCharacter(0);
}

void SSOFCharacterSelectionWidget::RebuildList()
{
    if (!CharacterListBox.IsValid()) return;

    CharacterListBox->ClearChildren();

    for (int32 i = 0; i < Characters.Num(); ++i)
    {
        CharacterListBox->AddSlot()
        .AutoHeight()
        .Padding(0, 4)
        [
            MakeCharacterButton(i)
        ];
    }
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
    RebuildList();

    if (SelectedNameText.IsValid())
    {
        SelectedNameText->SetText(FText::FromString(Characters[Index].DisplayName));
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