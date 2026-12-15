#include "UI/SOFMenuStyle.h"
#include "Styling/SlateStyleRegistry.h"
#include "Styling/SlateTypes.h"
#include "Styling/CoreStyle.h"
#include "Brushes/SlateRoundedBoxBrush.h"

TSharedPtr<FSlateStyleSet> FSOFMenuStyle::StyleInstance = nullptr;
TSharedPtr<FSlateStyleSet> FSOFMenuStyle::SOFStyleInstance = nullptr;

void FSOFMenuStyle::Initialize()
{
    if (!StyleInstance.IsValid())
    {
        StyleInstance = MakeShareable(new FSlateStyleSet(GetStyleSetName()));

        // Abgerundeter Glow-Brush
        StyleInstance->Set("SOF.MenuButton.Glow", new FSlateRoundedBoxBrush(
            FLinearColor(0.25f, 0.7f, 1.0f, 1.0f),
            14.f
        ));

        StyleInstance->Set("SOF.MenuButton", FButtonStyle()
            .SetNormal(FSlateRoundedBoxBrush(FLinearColor(0.12f, 0.28f, 0.48f, 0.65f), 10.f))
            .SetHovered(FSlateRoundedBoxBrush(FLinearColor(0.30f, 0.65f, 1.0f, 0.85f), 10.f))
            .SetPressed(FSlateRoundedBoxBrush(FLinearColor(0.08f, 0.22f, 0.40f, 0.95f), 10.f))
            .SetNormalPadding(FMargin(0.f))
            .SetPressedPadding(FMargin(0.f))
        );

        StyleInstance->Set("SOF.MenuButtonText", FTextBlockStyle()
            .SetFont(FCoreStyle::GetDefaultFontStyle("Bold", 16))
            .SetColorAndOpacity(FLinearColor(0.85f, 0.95f, 1.f))
            .SetShadowOffset(FVector2D(0.f, 1.f))
            .SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.5f))
        );

        // SOF Style
        Create();

        //StyleInstance->Set("SOFButton", ButtonStyle);
        //StyleInstance->Set("SOFButtonPrimary", PrimaryButtonStyle);

        /*// Logo laden und registrieren
        if (UTexture2D* LogoTexture = LoadObject<UTexture2D>(nullptr, TEXT("//Game/UI/Menu/Art/T_UI_MapTile_NoIcon.T_UI_MapTile_NoIcon"))) //Game/UI/Menu/T_SOF_Logo.T_SOF_Logo"
        {
            UE_LOG(LogTemp, Log, TEXT("SOFLogo loaded successfully"));

            FSlateBrush* LogoBrush = new FSlateBrush();
            LogoBrush->SetResourceObject(LogoTexture);
            LogoBrush->ImageSize = FVector2D(280.f, 90.f);
            LogoBrush->DrawAs = ESlateBrushDrawType::Image;

            StyleInstance->Set("SOF.Logo", LogoBrush);
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("SOFLogo NOT found at path"));

            // Fallback
            StyleInstance->Set("SOF.Logo", new FSlateColorBrush(FLinearColor(0.3f, 0.7f, 1.f, 0.6f)));
        }*/

        FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance);
    }
}

void FSOFMenuStyle::Shutdown()
{
    if (StyleInstance.IsValid())
    {
        FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance);
        StyleInstance.Reset();
    }
}

const ISlateStyle& FSOFMenuStyle::Get()
{
    return *StyleInstance;
}

FName FSOFMenuStyle::GetStyleSetName()
{
    static FName StyleSetName(TEXT("SOFMenuStyle"));
    return StyleSetName;
}

const ISlateStyle& FSOFMenuStyle::GetSOFStyle()
{
    return *SOFStyleInstance;
}

FName FSOFMenuStyle::GetSOFStyleSetName()
{
    static FName StyleSetName(TEXT("SOFMenuStyle"));
    return StyleSetName;
}


void FSOFMenuStyle::Create()
{
    SOFStyleInstance = MakeShareable(new FSlateStyleSet(GetSOFStyleSetName()));

    // Text
    SOFStyleInstance->Set("SOF.MenuButtonText", FTextBlockStyle()
        .SetFont(FCoreStyle::GetDefaultFontStyle("Bold", 16))
        .SetColorAndOpacity(FLinearColor(0.85f, 0.95f, 1.f))
        .SetShadowOffset(FVector2D(0.f, 1.f))
        .SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.5f))
    );

    // Normaler Button
    FButtonStyle ButtonStyle = FButtonStyle()
        .SetNormal(FSlateRoundedBoxBrush(FLinearColor(0.12f, 0.28f, 0.48f, 0.65f), 10.0f))
        .SetHovered(FSlateRoundedBoxBrush(FLinearColor(0.30f, 0.65f, 1.00f, 0.85f), 10.0f))
        .SetPressed(FSlateRoundedBoxBrush(FLinearColor(0.08f, 0.22f, 0.40f, 0.95f), 10.0f))
        //.SetNormalPadding(FMargin(12, 6))
        //.SetPressedPadding(FMargin(12, 7, 12, 5));
        .SetNormalPadding(FMargin(0.f))
        .SetPressedPadding(FMargin(0.f));

    SOFStyleInstance->Set("SOFButton", ButtonStyle);

    // Primary Button
    FButtonStyle PrimaryButtonStyle = FButtonStyle()
        .SetNormal(FSlateRoundedBoxBrush(FLinearColor(0.20f, 0.50f, 0.85f, 0.90f), 10.0f))
        .SetHovered(FSlateRoundedBoxBrush(FLinearColor(0.35f, 0.70f, 1.00f, 0.95f), 10.0f))
        .SetPressed(FSlateRoundedBoxBrush(FLinearColor(0.15f, 0.40f, 0.70f, 1.00f), 10.0f))
        //.SetNormalPadding(FMargin(16, 8))
        //.SetPressedPadding(FMargin(16, 9, 16, 7));
        .SetNormalPadding(FMargin(0.f))
        .SetPressedPadding(FMargin(0.f));
     
    SOFStyleInstance->Set("SOFButtonPrimary", PrimaryButtonStyle);

    // Panel
    SOFStyleInstance->Set("SOFPanel", new FSlateRoundedBoxBrush(FLinearColor(0.02f, 0.04f, 0.08f, 0.82f), 8.0f));

    // Colors
    SOFStyleInstance->Set("SOF.Color.Primary", FLinearColor(0.25f, 0.70f, 1.00f));          // Hellblau
    SOFStyleInstance->Set("SOF.Color.PrimaryDark", FLinearColor(0.12f, 0.28f, 0.48f));
    SOFStyleInstance->Set("SOF.Color.PrimaryHover", FLinearColor(0.35f, 0.75f, 1.00f));

    SOFStyleInstance->Set("SOF.Color.Panel", FLinearColor(0.02f, 0.04f, 0.08f, 0.82f));
    SOFStyleInstance->Set("SOF.Color.PanelBorder", FLinearColor(0.15f, 0.25f, 0.35f, 0.6f));

    SOFStyleInstance->Set("SOF.Color.Text", FLinearColor(0.85f, 0.95f, 1.00f));
    SOFStyleInstance->Set("SOF.Color.TextSecondary", FLinearColor(0.65f, 0.75f, 0.85f));
    SOFStyleInstance->Set("SOF.Color.TextDisabled", FLinearColor(0.45f, 0.50f, 0.55f));

    SOFStyleInstance->Set("SOF.Color.Accent", FLinearColor(0.30f, 0.85f, 0.65f));          // Grünlich
    SOFStyleInstance->Set("SOF.Color.Warning", FLinearColor(1.00f, 0.65f, 0.20f));
    SOFStyleInstance->Set("SOF.Color.Error", FLinearColor(0.90f, 0.30f, 0.30f));
}