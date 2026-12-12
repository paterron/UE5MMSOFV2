#include "UI/SOFButton.h"
#include "UI/SOFMenuStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Layout/SBorder.h"

void SSOFButton::Construct(const FArguments& InArgs)
{
	OnClickedDelegate = InArgs._OnClicked;
	bIsPrimary = InArgs._bPrimary;

	const FButtonStyle* ButtonStyle = bIsPrimary
		? &FSOFMenuStyle::GetSOFStyle().GetWidgetStyle<FButtonStyle>("SOFButtonPrimary")
		: &FSOFMenuStyle::GetSOFStyle().GetWidgetStyle<FButtonStyle>("SOFButton");

	ChildSlot
		[
			SNew(SButton)
				.ButtonStyle(ButtonStyle)
				.OnClicked(this, &SSOFButton::OnButtonClicked)
				.ContentPadding(FMargin(24, 10))
				[
					SNew(STextBlock)
						.Text(InArgs._Text)
						.Justification(ETextJustify::Center)
						.ColorAndOpacity(FLinearColor::White)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
				]
		];
}

FReply SSOFButton::OnButtonClicked()
{
	if (OnClickedDelegate.IsBound())
	{
		return OnClickedDelegate.Execute();
	}
	return FReply::Handled();
}