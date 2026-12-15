#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

struct FSOFSaveEntry
{
    FString SlotName;
    FString DisplayName;
    FString DateTime;
};

DECLARE_DELEGATE_OneParam(FOnSaveLoadRequested, const FString& /*SlotName*/);

class SSOFStartupWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SSOFStartupWidget) {}
        SLATE_ARGUMENT(TArray<FSOFSaveEntry>, SaveEntries)
        SLATE_EVENT(FSimpleDelegate, OnNewGame)
        SLATE_EVENT(FSimpleDelegate, OnContinue)
        SLATE_EVENT(FOnClicked, OnLoadClicked)          // optional, falls du den Index brauchst
        SLATE_EVENT(FSimpleDelegate, OnBack)
        SLATE_EVENT(FOnSaveLoadRequested, OnLoadSave)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);   

private:
    TArray<FSOFSaveEntry> SaveEntries;
    TSharedPtr<SVerticalBox> SaveListBox;

    FSimpleDelegate OnNewGameDelegate;
    FSimpleDelegate OnContinueDelegate;
    FSimpleDelegate OnBackDelegate;

    FReply OnNewGameClicked();
    FReply OnContinueClicked();
    FReply OnBackClicked();
    FReply OnSaveEntryClicked(int32 Index);

    void RebuildSaveList();
};