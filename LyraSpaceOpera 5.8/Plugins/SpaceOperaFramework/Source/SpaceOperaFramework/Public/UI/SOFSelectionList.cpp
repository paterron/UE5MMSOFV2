#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class SSOFSelectionList : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SSOFSelectionList) {}
		SLATE_ARGUMENT(TArray<FString>, Items)
		SLATE_EVENT(FSimpleDelegate, OnSelectionChanged)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	int32 GetSelectedIndex() const { return SelectedIndex; }

private:
	TArray<FString> Items;
	int32 SelectedIndex = 0;
	TSharedPtr<SVerticalBox> ListBox;

	void Rebuild();
	void OnItemClicked(int32 Index);
	FSimpleDelegate OnSelectionChangedDelegate;
};