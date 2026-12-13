#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "SOFModInfo.h"

/*struct FSOFModEntry
{
    FString Name;
    FString Path;
    bool bEnabled = true;
};*/

class SSOFModManagerWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SSOFModManagerWidget) {}
        //SLATE_ARGUMENT(TArray<FSOFModEntry>, InitialMods)
        SLATE_ARGUMENT(TArray<FSOFModInfo>, InitialMods)
        SLATE_EVENT(FSimpleDelegate, OnClose)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);

private:
    //TArray<FSOFModEntry> Mods;
    TArray<FSOFModInfo> Mods;
    TSharedPtr<SVerticalBox> ModListBox;

    TSharedRef<SWidget> MakeModRow(int32 Index);
    void RebuildList();

    FReply OnUpClicked(int32 Index);
    FReply OnDownClicked(int32 Index);
    FReply OnInfoClicked(int32 Index);
    void OnCheckStateChanged(ECheckBoxState NewState, int32 Index);

    FReply OnRescanClicked();
    FReply OnMountClicked();
    FReply OnUnmountClicked();
    FReply OnCloseClicked();

    FSimpleDelegate OnCloseDelegate;
};