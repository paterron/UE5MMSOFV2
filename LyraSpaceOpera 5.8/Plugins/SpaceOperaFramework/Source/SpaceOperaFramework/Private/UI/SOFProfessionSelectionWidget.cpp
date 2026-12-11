#include "UI/SOFProfessionSelectionWidget.h"
#include "UI/SOFButton.h"
#include "UI/SOFMenuStyle.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

void SSOFProfessionSelectionWidget::Construct(const FArguments& InArgs)
{
	Professions = InArgs._Professions;
	OnBackDelegate = InArgs._OnBack;
	OnContinueDelegate = InArgs._OnContinue;

	if (Professions.Num() > 0)
	{
		SelectedId = Professions[0].ProfessionId;
	}

	ChildSlot
		[
			SNew(SOverlay)

				// Linkes Panel
				+ SOverlay::Slot()
				.HAlign(HAlign_Left)
				.VAlign(VAlign_Center)
				.Padding(40, 0, 0, 0)
				[
					SNew(SBox)
						.WidthOverride(300)
						[
							SNew(SBorder)
								.BorderImage(FSOFMenuStyle::GetSOFStyle().GetBrush("SOFPanel"))
								.Padding(12)
								[
									SNew(SVerticalBox)

										+ SVerticalBox::Slot()
										.AutoHeight()
										.Padding(0, 0, 0, 10)
										[
											SNew(STextBlock)
												.Text(FText::FromString(TEXT("Select Profession")))
												.Font(FCoreStyle::GetDefaultFontStyle("Bold", 14))
												.ColorAndOpacity(FLinearColor::White)
										]

										+ SVerticalBox::Slot()
										.AutoHeight()
										[
											SAssignNew(ProfessionListBox, SVerticalBox)
										]

										+ SVerticalBox::Slot()
										.AutoHeight()
										.Padding(0, 12, 0, 4)
										[
											SAssignNew(SelectedNameText, STextBlock)
												.Font(FCoreStyle::GetDefaultFontStyle("Bold", 12))
												.ColorAndOpacity(FLinearColor::White)
										]

										+ SVerticalBox::Slot()
										.AutoHeight()
										[
											SAssignNew(SelectedDescriptionText, STextBlock)
												.AutoWrapText(true)
												.ColorAndOpacity(FLinearColor(0.75f, 0.75f, 0.75f))
										]
								]
						]
				]

			// Buttons unten rechts
			+ SOverlay::Slot()
				.HAlign(HAlign_Right)
				.VAlign(VAlign_Bottom)
				.Padding(0, 0, 40, 40)
				[
					SNew(SHorizontalBox)

						+ SHorizontalBox::Slot()
						.AutoWidth()
						.Padding(0, 0, 8, 0)
						[
							SNew(SSOFButton)
								.Text(FText::FromString(TEXT("BACK")))
								.OnClicked(this, &SSOFProfessionSelectionWidget::OnBackClicked)
						]

						+ SHorizontalBox::Slot()
						.AutoWidth()
						[
							SNew(SSOFButton)
								.Text(FText::FromString(TEXT("CONTINUE")))
								.bPrimary(true)
								.OnClicked(this, &SSOFProfessionSelectionWidget::OnContinueClicked)
						]
				]
		];

	RebuildList();
	if (Professions.Num() > 0)
	{
		SelectProfession(0);
	}
}

void SSOFProfessionSelectionWidget::RebuildList()
{
	if (!ProfessionListBox.IsValid()) return;

	ProfessionListBox->ClearChildren();

	for (int32 i = 0; i < Professions.Num(); ++i)
	{
		ProfessionListBox->AddSlot()
			.AutoHeight()
			.Padding(0, 3)
			[
				SNew(SSOFButton)
					.Text(FText::FromString(Professions[i].DisplayName.ToUpper()))
					.OnClicked_Lambda([this, i]()
						{
							SelectProfession(i);
							return FReply::Handled();
						})
			];
	}
}

void SSOFProfessionSelectionWidget::SelectProfession(int32 Index)
{
	if (!Professions.IsValidIndex(Index)) return;

	SelectedIndex = Index;
	SelectedId = Professions[Index].ProfessionId;

	if (SelectedNameText.IsValid())
	{
		SelectedNameText->SetText(FText::FromString(Professions[Index].DisplayName));
	}
	if (SelectedDescriptionText.IsValid())
	{
		SelectedDescriptionText->SetText(FText::FromString(Professions[Index].Description));
	}
}

FName SSOFProfessionSelectionWidget::GetSelectedProfessionId() const
{
	return SelectedId;
}

FReply SSOFProfessionSelectionWidget::OnBackClicked()
{
	OnBackDelegate.ExecuteIfBound();
	return FReply::Handled();
}

FReply SSOFProfessionSelectionWidget::OnContinueClicked()
{
	OnContinueDelegate.ExecuteIfBound();
	return FReply::Handled();
}