#include "UI/SOFCreditsWidget.h"
#include "UI/SOFButton.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"

void SSOFCreditsWidget::Construct(const FArguments& InArgs)
{
    Credits = InArgs._Credits;
    OnFinishedDelegate = InArgs._OnFinished;
    OnSkipDelegate = InArgs._OnSkip;

    // Fallback Credits falls leer
    if (Credits.Num() == 0)
    {
        Credits.Add({ TEXT("Lead Developer"), TEXT("paterron") });
        Credits.Add({ TEXT("Framework"), TEXT("Space Opera Framework") });
        Credits.Add({ TEXT("Engine"), TEXT("Unreal Engine 5") });
        Credits.Add({ TEXT("Thanks"), TEXT("Epic Games") });
    }

    ChildSlot
    [
        SNew(SOverlay)

        // Dunkler Hintergrund
        + SOverlay::Slot()
        [
            SNew(SBorder)
            .BorderBackgroundColor(FLinearColor(0.01f, 0.02f, 0.04f, 0.32f)) // Transparenz
            .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
        ]

        // Credits Scroll
        + SOverlay::Slot()
        .HAlign(HAlign_Center)
        .VAlign(VAlign_Center)
        .Padding(0, 80)
        [
            SNew(SBox)
            .WidthOverride(500.f)
            .HeightOverride(600.f)
            [
                SAssignNew(ScrollBox, SScrollBox)
                .ScrollBarVisibility(EVisibility::Collapsed)
                + SScrollBox::Slot()
                [
                    SAssignNew(CreditsBox, SVerticalBox)
                ]
            ]
        ]

        // Skip Button unten rechts
        + SOverlay::Slot()
        .HAlign(HAlign_Right)
        .VAlign(VAlign_Bottom)
        .Padding(0.f, 0.f, 40.f, 40.f)
        [
            SNew(SSOFButton)
            .Text(FText::FromString("SKIP"))
            .OnClicked(this, &SSOFCreditsWidget::OnSkipClicked)
        ]
    ];

    // Credits aufbauen
    for (const FSOFCreditEntry& Entry : Credits)
    {
        CreditsBox->AddSlot()
        .AutoHeight()
        .Padding(0, 12)
        .HAlign(HAlign_Center)
        [
            SNew(SVerticalBox)
            + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
            [
                SNew(STextBlock)
                .Text(FText::FromString(Entry.Role.ToUpper()))
                .Font(FCoreStyle::GetDefaultFontStyle("Bold", 14))
                .ColorAndOpacity(FLinearColor(0.6f, 0.75f, 0.9f))
            ]
            + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 2)
            [
                SNew(STextBlock)
                .Text(FText::FromString(Entry.Name))
                .Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
                .ColorAndOpacity(FLinearColor::White)
            ]
        ];
    }

    // Extra Platz am Ende, damit es komplett rausscrollt
    CreditsBox->AddSlot().AutoHeight().Padding(0, 400)
    [
        SNew(SBox).HeightOverride(100.f)
    ];
}

void SSOFCreditsWidget::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
    SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);

    if (bFinished || !ScrollBox.IsValid()) return;

    CurrentScroll += ScrollSpeed * InDeltaTime;
    ScrollBox->SetScrollOffset(CurrentScroll);

    // Prüfen ob Ende erreicht
    const float MaxOffset = ScrollBox->GetScrollOffsetOfEnd();
    if (CurrentScroll >= MaxOffset)
    {
        bFinished = true;
        OnFinishedDelegate.ExecuteIfBound();
    }
}

FReply SSOFCreditsWidget::OnSkipClicked()
{
    bFinished = true;
    OnSkipDelegate.ExecuteIfBound();
    return FReply::Handled();
}