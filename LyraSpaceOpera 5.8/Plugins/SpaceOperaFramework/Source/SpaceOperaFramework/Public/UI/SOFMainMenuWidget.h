#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class SSOFMainMenuWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SSOFMainMenuWidget) {}
        SLATE_EVENT(FSimpleDelegate, OnPlayClicked)
        SLATE_EVENT(FSimpleDelegate, OnOptionsClicked)
        SLATE_EVENT(FSimpleDelegate, OnModManagerClicked)
        SLATE_EVENT(FSimpleDelegate, OnCreditsClicked)
        SLATE_EVENT(FSimpleDelegate, OnQuitClicked)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);

private:
    TSharedRef<SWidget> MakeMenuButton(const FText& Label, FSimpleDelegate Callback);
};