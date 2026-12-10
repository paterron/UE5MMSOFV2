#include "UI/SOFProfessionSelectionWidget.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/SBoxPanel.h"          // enthält SVerticalBox und SHorizontalBox
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"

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
		SNew(SBorder)
		.Padding(20)
		[
			SNew(SHorizontalBox)

			// Linke Seite: Liste
			+ SHorizontalBox::Slot()
			.FillWidth(0.4f)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(0, 0, 0, 10)
				[
					SNew(STextBlock)
					.Text(FText::FromString(TEXT("Choose Profession")))
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
				]
				+ SVerticalBox::Slot()
				.FillHeight(1.f)
				[
					SAssignNew(ProfessionListBox, SVerticalBox)
				]
			]

			// Rechte Seite: Beschreibung
			+ SHorizontalBox::Slot()
			.FillWidth(0.6f)
			.Padding(20, 0, 0, 0)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot()
				.AutoHeight()
				[
					SAssignNew(SelectedNameText, STextBlock)
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
				]
				+ SVerticalBox::Slot()
				.FillHeight(1.f)
				.Padding(0, 10, 0, 0)
				[
					SAssignNew(SelectedDescriptionText, STextBlock)
					.AutoWrapText(true)
				]
				+ SVerticalBox::Slot()
				.AutoHeight()
				.HAlign(HAlign_Right)
				.Padding(0, 20, 0, 0)
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(0, 0, 10, 0)
					[
						SNew(SButton)
						.Text(FText::FromString(TEXT("Back")))
						.OnClicked(this, &SSOFProfessionSelectionWidget::OnBackClicked)
					]
					+ SHorizontalBox::Slot()
					.AutoWidth()
					[
						SNew(SButton)
						.Text(FText::FromString(TEXT("Continue")))
						.OnClicked(this, &SSOFProfessionSelectionWidget::OnContinueClicked)
					]
				]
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
		.Padding(0, 2)
		[
			MakeProfessionButton(i)
		];
	}
}

TSharedRef<SWidget> SSOFProfessionSelectionWidget::MakeProfessionButton(int32 Index)
{
	return SNew(SButton)
		.Text(FText::FromString(Professions[Index].DisplayName))
		.OnClicked_Lambda([this, Index]()
		{
			SelectProfession(Index);
			return FReply::Handled();
		});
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