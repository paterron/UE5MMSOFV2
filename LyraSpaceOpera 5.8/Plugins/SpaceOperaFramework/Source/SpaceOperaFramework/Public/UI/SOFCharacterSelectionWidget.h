#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

struct FSOFCharacterEntry
{
    FString DisplayName;
    FString InternalId;
    FString Description;
};

class SSOFCharacterSelectionWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SSOFCharacterSelectionWidget) {}
        SLATE_ARGUMENT(TArray<FSOFCharacterEntry>, Characters)
        SLATE_EVENT(FSimpleDelegate, OnBack)
        SLATE_EVENT(FSimpleDelegate, OnContinue)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);

private:
    TArray<FSOFCharacterEntry> Characters;
    int32 SelectedIndex = 0;

    TSharedPtr<SVerticalBox> CharacterListBox;
    TSharedPtr<STextBlock> SelectedNameText;

    void RebuildList();
    TSharedRef<SWidget> MakeCharacterButton(int32 Index);
    void SelectCharacter(int32 Index);

    FReply OnBackClicked();
    FReply OnContinueClicked();

    FSimpleDelegate OnBackDelegate;
    FSimpleDelegate OnContinueDelegate;
};