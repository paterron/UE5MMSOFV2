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
#include "UI/SOFButton.h"


void SSOFMainMenuWidget::Construct(const FArguments& InArgs)
{
    LogoTexture = InArgs._LogoTexture;

    ChildSlot
        [
            SNew(SOverlay)

                // Kein vollflächiger Hintergrund mehr → transparent
                // (die 3D-Szene scheint durch)

                // Zentrales Menü-Panel
                +SOverlay::Slot()
                .HAlign(HAlign_Center)
                .VAlign(VAlign_Center)
                [
                    SNew(SBox)
                        .WidthOverride(420.f)
                        [
                            SNew(SBorder)
                                .Padding(24.f)
                                .BorderBackgroundColor(FLinearColor(0.02f, 0.04f, 0.08f, 0.75f))  // etwas transparenter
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

                                        // Logo-Platzhalter
                                        + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 8, 0, 24)
                                        [
                                            SNew(SBox)
                                                .WidthOverride(280.f)
                                                .HeightOverride(140.f)
                                                [
                                                    SNew(SImage)
                                                        .Image_Lambda([this]() -> const FSlateBrush*
                                                            {
                                                                static FSlateBrush LogoBrush;
                                                                if (LogoTexture)
                                                                {
                                                                    LogoBrush.SetResourceObject(LogoTexture);
                                                                    LogoBrush.ImageSize = FVector2D(280.f, 140.f);
                                                                    LogoBrush.DrawAs = ESlateBrushDrawType::Image;
                                                                }
                                                                else
                                                                {
                                                                    LogoBrush = *FCoreStyle::Get().GetBrush("WhiteBrush");
                                                                    LogoBrush.TintColor = FSlateColor(FLinearColor(0.3f, 0.7f, 1.f, 0.6f));
                                                                }
                                                                return &LogoBrush;
                                                            })
                                                        .ColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, 0.85f))   // 85 % Deckkraft
                                                ]
                                        ]
                                        /*
                                        + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 8, 0, 24)
                                        [
                                            SNew(SBox)
                                                .WidthOverride(280.f)
                                                .HeightOverride(90.f)
                                                [
                                                    SNew(SImage)
                                                        .Image_Lambda([]() -> const FSlateBrush*
                                                            {
                                                                static FSlateBrush LogoBrush;
                                                                static bool bInitialized = false;

                                                                if (!bInitialized)
                                                                {
                                                                    if (UTexture2D* LogoTexture = LoadObject<UTexture2D>(nullptr, TEXT("//Game/UI/Menu/Art/T_UI_MapTile_NoIcon.T_UI_MapTile_NoIcon")))
                                                                    {
                                                                        LogoBrush.SetResourceObject(LogoTexture);
                                                                        LogoBrush.ImageSize = FVector2D(280.f, 90.f);
                                                                        LogoBrush.DrawAs = ESlateBrushDrawType::Image;
                                                                    }
                                                                    else
                                                                    {
                                                                        // Fallback falls Texture nicht gefunden
                                                                        LogoBrush = *FCoreStyle::Get().GetBrush("WhiteBrush");
                                                                        LogoBrush.TintColor = FSlateColor(FLinearColor(0.3f, 0.7f, 1.f, 0.6f));
                                                                    }
                                                                    bInitialized = true;
                                                                }
                                                                return &LogoBrush;
                                                            })
                                                ]
                                        ]*/

                                        /* + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 8, 0, 24)
                                        [
                                            SNew(SBox)
                                                .WidthOverride(280.f)
                                                .HeightOverride(90.f)
                                                [
                                                    SNew(SImage)
                                                        .Image(FSOFMenuStyle::Get().GetBrush("SOF.Logo"))
                                                ]
                                        ]*/

                                        /* + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 8, 0, 24)
                                        [
                                            SNew(SBox).WidthOverride(280.f).HeightOverride(90.f)
                                                [
                                                    SNew(SImage)
                                                        .Image(FCoreStyle::Get().GetBrush("WhiteBrush"))
                                                        .ColorAndOpacity(FLinearColor(0.3f, 0.7f, 1.f, 0.6f))
                                                ]
                                        ]*/

                                    + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                                        [MakeMenuButton(FText::FromString("PLAY"), InArgs._OnPlayClicked)]

                                        + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                                        [MakeMenuButton(FText::FromString("OPTIONS"), InArgs._OnOptionsClicked)]

                                        + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                                        [MakeMenuButton(FText::FromString("MOD MANAGER"), InArgs._OnModManagerClicked)]

                                        + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                                        [MakeMenuButton(FText::FromString("CREDITS"), InArgs._OnCreditsClicked)]

                                        + SVerticalBox::Slot().AutoHeight().Padding(0, 4)
                                        [MakeMenuButton(FText::FromString("QUIT"), InArgs._OnQuitClicked)]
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

/*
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
                            GlowBorder->SetBorderBackgroundColor(FLinearColor(0.3f, 0.75f, 1.0f, 0.6f));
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
}*/

void SSOFMainMenuWidget::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
    SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);

    const float Speed = 6.0f; // wie schnell der Glow fadet

    for (FButtonGlow& Glow : ButtonGlows)
    {
        if (Glow.Border.IsValid())
        {
            Glow.CurrentAlpha = FMath::FInterpTo(Glow.CurrentAlpha, Glow.TargetAlpha, InDeltaTime, Speed);

            FLinearColor Color(0.25f, 0.7f, 1.0f, Glow.CurrentAlpha);
            Glow.Border->SetBorderBackgroundColor(Color);
        }
    }
}

/*
TSharedRef<SWidget> SSOFMainMenuWidget::MakeMenuButton(const FText& Label, FSimpleDelegate Callback)
{
    FButtonGlow NewGlow;
    TSharedPtr<SBorder> GlowBorder;

    TSharedRef<SWidget> Button = SAssignNew(GlowBorder, SBorder)
        .Padding(4.f)
        .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
        .BorderBackgroundColor(FLinearColor(0.25f, 0.7f, 1.0f, 1.0f))
        [
            SNew(SButton)
                .ButtonStyle(&FSOFMenuStyle::Get().GetWidgetStyle<FButtonStyle>("SOF.MenuButton"))
                .HAlign(HAlign_Center)
                .VAlign(VAlign_Center)
                .ContentPadding(FMargin(0, 14))
                .OnHovered_Lambda([this, Index = ButtonGlows.Num()]()
                    {
                        if (ButtonGlows.IsValidIndex(Index))
                        {
                            ButtonGlows[Index].TargetAlpha = 0.55f;
                        }
                    })
                .OnUnhovered_Lambda([this, Index = ButtonGlows.Num()]()
                    {
                        if (ButtonGlows.IsValidIndex(Index))
                        {
                            ButtonGlows[Index].TargetAlpha = 0.0f;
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

    NewGlow.Border = GlowBorder;
    ButtonGlows.Add(NewGlow);

    return Button;
}*/


TSharedRef<SWidget> SSOFMainMenuWidget::MakeMenuButton(const FText& Label, FSimpleDelegate Callback)
{
    FButtonGlow NewGlow;
    TSharedPtr<SBorder> GlowBorder;

    TSharedRef<SWidget> Button = SAssignNew(GlowBorder, SBorder)
        .Padding(5.f)
        .BorderImage(FSOFMenuStyle::Get().GetBrush("SOF.MenuButton.Glow"))
        .BorderBackgroundColor(FLinearColor(0.25f, 0.7f, 1.0f, 0.0f))
        [
            SNew(SButton)
                .ButtonStyle(&FSOFMenuStyle::Get().GetWidgetStyle<FButtonStyle>("SOF.MenuButton"))
                .HAlign(HAlign_Center)
                .VAlign(VAlign_Center)
                .ContentPadding(FMargin(0, 14))
                .OnHovered_Lambda([this, Index = ButtonGlows.Num()]()
                    {
                        if (ButtonGlows.IsValidIndex(Index))
                        {
                            ButtonGlows[Index].TargetAlpha = 0.65f;
                        }
                    })
                .OnUnhovered_Lambda([this, Index = ButtonGlows.Num()]()
                    {
                        if (ButtonGlows.IsValidIndex(Index))
                        {
                            ButtonGlows[Index].TargetAlpha = 0.0f;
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

    NewGlow.Border = GlowBorder;
    ButtonGlows.Add(NewGlow);

    return Button;
}

