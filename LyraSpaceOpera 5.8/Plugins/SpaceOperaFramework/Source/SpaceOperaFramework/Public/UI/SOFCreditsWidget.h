#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

struct FSOFCreditEntry
{
    FString Role;
    FString Name;
};

class SSOFCreditsWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SSOFCreditsWidget) {}
        SLATE_ARGUMENT(TArray<FSOFCreditEntry>, Credits)
        SLATE_EVENT(FSimpleDelegate, OnFinished)
        SLATE_EVENT(FSimpleDelegate, OnSkip)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);
    virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;

private:
    TArray<FSOFCreditEntry> Credits;
    TSharedPtr<SScrollBox> ScrollBox;
    TSharedPtr<SVerticalBox> CreditsBox;

    FSimpleDelegate OnFinishedDelegate;
    FSimpleDelegate OnSkipDelegate;

    float ScrollSpeed = 40.f;          // Pixel pro Sekunde
    float CurrentScroll = 0.f;
    bool bFinished = false;

    FReply OnSkipClicked();
};