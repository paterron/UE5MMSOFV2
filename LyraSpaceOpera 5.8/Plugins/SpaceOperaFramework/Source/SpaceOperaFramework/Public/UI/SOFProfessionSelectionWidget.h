#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

struct FSOFProfessionEntry
{
	FString DisplayName;
	FName ProfessionId;
	FString Description;
	TSoftObjectPtr<UTexture2D> Portrait;
};

class SSOFProfessionSelectionWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SSOFProfessionSelectionWidget) {}
		SLATE_ARGUMENT(TArray<FSOFProfessionEntry>, Professions)
		SLATE_EVENT(FSimpleDelegate, OnBack)
		SLATE_EVENT(FSimpleDelegate, OnContinue)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	FName GetSelectedProfessionId() const;

	FSimpleDelegate OnBackDelegate;
	FSimpleDelegate OnContinueDelegate;

private:
	TArray<FSOFProfessionEntry> Professions;
	int32 SelectedIndex = 0;
	FName SelectedId;

	TSharedPtr<SVerticalBox> ProfessionListBox;
	TSharedPtr<STextBlock> SelectedNameText;
	TSharedPtr<STextBlock> SelectedDescriptionText;

	void RebuildList();
	TSharedRef<SWidget> MakeProfessionButton(int32 Index);
	void SelectProfession(int32 Index);

	FReply OnBackClicked();
	FReply OnContinueClicked();
};