#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class SSOFMainMenuWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SSOFMainMenuWidget) {}
        SLATE_ARGUMENT(UTexture2D*, LogoTexture)
        SLATE_EVENT(FSimpleDelegate, OnPlayClicked)
        SLATE_EVENT(FSimpleDelegate, OnOptionsClicked)
        SLATE_EVENT(FSimpleDelegate, OnModManagerClicked)
        SLATE_EVENT(FSimpleDelegate, OnCreditsClicked)
        SLATE_EVENT(FSimpleDelegate, OnQuitClicked)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);

private:
    TSharedRef<SWidget> MakeMenuButton(const FText& Label, FSimpleDelegate Callback);

    UTexture2D* LogoTexture = nullptr;

    // Für die Glow-Animation
    struct FButtonGlow
    {
        TSharedPtr<SBorder> Border;
        float CurrentAlpha = 0.f;
        float TargetAlpha = 0.f;
    };
    TArray<FButtonGlow> ButtonGlows;

    virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;
};