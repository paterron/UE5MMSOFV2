#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class SSOFButton : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SSOFButton) {}
		SLATE_ARGUMENT(FText, Text)
		SLATE_EVENT(FOnClicked, OnClicked)
		SLATE_ARGUMENT(bool, bPrimary) // true = hervorgehobener Button
	SLATE_END_ARGS()

		void Construct(const FArguments& InArgs);

private:
	FReply OnButtonClicked();
	FOnClicked OnClickedDelegate;
	bool bIsPrimary = false;
};