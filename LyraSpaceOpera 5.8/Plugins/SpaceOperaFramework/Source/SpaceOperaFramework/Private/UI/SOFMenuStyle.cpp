#include "UI/SOFMenuStyle.h"
#include "Styling/SlateStyleRegistry.h"
#include "Styling/SlateTypes.h"
#include "Styling/CoreStyle.h"
#include "Brushes/SlateRoundedBoxBrush.h"

TSharedPtr<FSlateStyleSet> FSOFMenuStyle::StyleInstance = nullptr;

void FSOFMenuStyle::Initialize()
{
    if (!StyleInstance.IsValid())
    {
        StyleInstance = MakeShareable(new FSlateStyleSet(GetStyleSetName()));

        // Abgerundeter Glow-Brush
        //StyleInstance->Set("SOF.MenuButton.Glow", FSlateRoundedBoxBrush(
        //    FLinearColor(0.25f, 0.7f, 1.0f, 1.0f), 14.f)
        //);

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