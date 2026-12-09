#include "UI/SOFMainMenuWidget.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SOverlay.h"               // <-- richtig, nicht Layout/
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"

#include "UI/SOFMenuStyle.h"


void SSOFMainMenuWidget::Construct(const FArguments& InArgs)
{
    ChildSlot
    [
        SNew(SOverlay)

        // Vollbild-Hintergrund (Platzhalter – wird in Schritt 2 ersetzt)
        + SOverlay::Slot()
        [
            SNew(SImage)
            .Image(FCoreStyle::Get().GetBrush("WhiteBrush"))
            .ColorAndOpacity(FLinearColor(0.05f, 0.08f, 0.12f, 1.f))
        ]

        // Zentrales Menü-Panel
        + SOverlay::Slot()
        .HAlign(HAlign_Center)
        .VAlign(VAlign_Center)
        [
            SNew(SBox)
            .WidthOverride(420.f)
            [
                SNew(SBorder)
                .Padding(24.f)
                .BorderBackgroundColor(FLinearColor(0.02f, 0.04f, 0.08f, 0.85f))
                .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                [
                    SNew(SVerticalBox)

                    + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 8)
                    [
                        SNew(STextBlock)
                        .Text(FText::FromString("Space Opera Framework (SOF)"))
                        .Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
                        .ColorAndOpacity(FLinearColor::White)
                    ]

                    // Logo-Platzhalter (später echtes Texture)
                    + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 8, 0, 24)
                    [
                        SNew(SBox).WidthOverride(280.f).HeightOverride(90.f)
                        [
                            SNew(SImage)
                            .Image(FCoreStyle::Get().GetBrush("WhiteBrush"))
                            .ColorAndOpacity(FLinearColor(0.3f, 0.7f, 1.f, 1.f))
                        ]
                    ]

                    + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                    [ MakeMenuButton(FText::FromString("PLAY"), InArgs._OnPlayClicked) ]

                    + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                    [ MakeMenuButton(FText::FromString("OPTIONS"), InArgs._OnOptionsClicked) ]

                    + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                    [ MakeMenuButton(FText::FromString("MOD MANAGER"), InArgs._OnModManagerClicked) ]

                    + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                    [ MakeMenuButton(FText::FromString("CREDITS"), InArgs._OnCreditsClicked) ]

                    + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                    [ MakeMenuButton(FText::FromString("QUIT"), InArgs._OnQuitClicked) ]
                ]
            ]
        ]
    ];
}

/*
// glow 1
TSharedRef<SWidget> SSOFMainMenuWidget::MakeMenuButton(const FText& Label, FSimpleDelegate Callback)
{
    return SNew(SBorder)
        .Padding(2.f)
        .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
        .BorderBackgroundColor(FLinearColor(0.2f, 0.6f, 1.0f, 0.0f))   // Glow wird bei Hover sichtbar
        [
            SNew(SButton)
                .ButtonStyle(&FSOFMenuStyle::Get().GetWidgetStyle<FButtonStyle>("SOF.MenuButton"))
                .HAlign(HAlign_Center)
                .VAlign(VAlign_Center)
                .ContentPadding(FMargin(0, 14))
                .OnHovered_Lambda([]() { /* optional später animieren *//*})
                .OnClicked_Lambda([Callback]()
                    {
                        Callback.ExecuteIfBound();
                        return FReply::Handled();
                    })
                [
                    SNew(STextBlock)
                        .Text(Label)
                        .TextStyle(&FSOFMenuStyle::Get().GetWidgetStyle<FTextBlockStyle>("SOF.MenuButtonText"))
                        .Justification(ETextJustify::Center)
                ]
        ];
}*/

TSharedRef<SWidget> SSOFMainMenuWidget::MakeMenuButton(const FText& Label, FSimpleDelegate Callback)
{
    TSharedPtr<SBorder> GlowBorder;

    return SAssignNew(GlowBorder, SBorder)
        .Padding(3.f)
        .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
        .BorderBackgroundColor(FLinearColor(0.15f, 0.5f, 1.0f, 0.0f))
        [
            SNew(SButton)
                .ButtonStyle(&FSOFMenuStyle::Get().GetWidgetStyle<FButtonStyle>("SOF.MenuButton"))
                .HAlign(HAlign_Center)
                .VAlign(VAlign_Center)
                .ContentPadding(FMargin(0, 14))
                .OnHovered_Lambda([GlowBorder]()
                    {
                        if (GlowBorder.IsValid())
                        {
                            GlowBorder->SetBorderBackgroundColor(FLinearColor(0.2f, 0.7f, 1.0f, 0.45f));
                        }
                    })
                .OnUnhovered_Lambda([GlowBorder]()
                    {
                        if (GlowBorder.IsValid())
                        {
                            GlowBorder->SetBorderBackgroundColor(FLinearColor(0.15f, 0.5f, 1.0f, 0.0f));
                        }
                    })
                .OnClicked_Lambda([Callback]()
                    {
                        Callback.ExecuteIfBound();
                        return FReply::Handled();
                    })
                [
                    SNew(STextBlock)
                        .Text(Label)
                        .TextStyle(&FSOFMenuStyle::Get().GetWidgetStyle<FTextBlockStyle>("SOF.MenuButtonText"))
                        .Justification(ETextJustify::Center)
                ]
        ];
}

