#include "UI/SOFModManagerWidget.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"
#include "UI/SOFMenuStyle.h"

#include "SOFSubsystemAccess.h"
#include "SOFModManager.h"
//#include "SOFModInfo.h"

#include "Misc/FileHelper.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Dom/JsonObject.h"

// Init & Destroy
void SSOFModManagerWidget::Construct(const FArguments& InArgs)
{
    Mods = InArgs._InitialMods;
    OnCloseDelegate = InArgs._OnClose;

    ChildSlot
    [
        SNew(SBorder)
        .Padding(16.f)
        .BorderBackgroundColor(FLinearColor(0.02f, 0.04f, 0.08f, 0.92f))
        .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
        [
            SNew(SVerticalBox)

            + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 12)
            [
                SNew(STextBlock)
                .Text(FText::FromString("Mod Manager - SOF 1.0"))
                .Font(FCoreStyle::GetDefaultFontStyle("Bold", 28)) // Text size !!!
                .ColorAndOpacity(FLinearColor::White)
            ]

            + SVerticalBox::Slot().FillHeight(1.f)
            [
                SNew(SScrollBox)
                + SScrollBox::Slot()
                [
                    SAssignNew(ModListBox, SVerticalBox)
                ]
            ]

            + SVerticalBox::Slot().AutoHeight().Padding(0, 12, 0, 0)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot().FillWidth(1.f).Padding(4)
                [ SNew(SButton).Text(FText::FromString("Re-Scan")).OnClicked(this, &SSOFModManagerWidget::OnRescanClicked) ]
                + SHorizontalBox::Slot().FillWidth(1.f).Padding(4)
                [ SNew(SButton).Text(FText::FromString("Mount - checked mod")).OnClicked(this, &SSOFModManagerWidget::OnMountClicked) ]
                + SHorizontalBox::Slot().FillWidth(1.f).Padding(4)
                [ SNew(SButton).Text(FText::FromString("Unmount - all mods")).OnClicked(this, &SSOFModManagerWidget::OnUnmountClicked) ]
                + SHorizontalBox::Slot().FillWidth(1.f).Padding(4)
                [ SNew(SButton).Text(FText::FromString("Close")).OnClicked(this, &SSOFModManagerWidget::OnCloseClicked) ]
            ]
        ]
    ];

    RebuildList();
}

void SSOFModManagerWidget::RebuildList()
{
    if (!ModListBox.IsValid()) return;

    ModListBox->ClearChildren();

    for (int32 i = 0; i < Mods.Num(); ++i)
    {
        ModListBox->AddSlot()
        .AutoHeight()
        .Padding(0, 2)
        [
            MakeModRow(i)
        ];
    }
}

TSharedRef<SWidget> SSOFModManagerWidget::MakeModRow(int32 Index)
{
    return SNew(SHorizontalBox)
        + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(4, 0)
        [
            SNew(SCheckBox)
            .IsChecked(Mods[Index].bIsEnabled ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
            .OnCheckStateChanged(this, &SSOFModManagerWidget::OnCheckStateChanged, Index)
        ]
        + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center).Padding(8, 0)
        [
            SNew(STextBlock)
            .Text(FText::FromString(Mods[Index].DisplayName))
            .Font(FCoreStyle::GetDefaultFontStyle("Regular", 16)) // Text size !!!
            .ColorAndOpacity(FLinearColor::White)
        ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ SNew(SButton).Text(FText::FromString("Up")).OnClicked(this, &SSOFModManagerWidget::OnUpClicked, Index) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ SNew(SButton).Text(FText::FromString("Down")).OnClicked(this, &SSOFModManagerWidget::OnDownClicked, Index) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ SNew(SButton).Text(FText::FromString("Info")).OnClicked(this, &SSOFModManagerWidget::OnInfoClicked, Index) ];
}

void SSOFModManagerWidget::OnCheckStateChanged(ECheckBoxState NewState, int32 Index)
{
    if (Mods.IsValidIndex(Index))
    {
        Mods[Index].bIsEnabled = (NewState == ECheckBoxState::Checked);

        if (USOFModManager* ModManager = FSOFSubsystemAccess::GetModManager())
        {
            if (Mods[Index].bIsEnabled)
                ModManager->EnableMod(Mods[Index].ModId);
            else
                ModManager->DisableMod(Mods[Index].ModId);

            ModManager->SaveModConfiguration();
        }
    }
}

FReply SSOFModManagerWidget::OnUpClicked(int32 Index)
{
    /*if (Index > 0 && Mods.IsValidIndex(Index))
    {
        Mods.Swap(Index, Index - 1);
        RebuildList();
    }

    if (USOFModManager* ModManager = FSOFSubsystemAccess::GetModManager())
    {
        if (ModManager->MoveModUp(Mods[Index].ModId))
        {
            ModManager->SaveModConfiguration(); // falls du die Order auch speichern willst
            //RefreshModList();
        }
    }

    return FReply::Handled();*/

    
    if (Index > 0 && Mods.IsValidIndex(Index))
    {
        if (USOFModManager* ModManager = FSOFSubsystemAccess::GetModManager())
        {
            if (ModManager->MoveModUp(Mods[Index].ModId))
            {
                // Liste aus dem ModManager neu holen (mit korrekter Order)
                Mods = ModManager->GetFoundModsOrdered();
                RebuildList();
                ModManager->SaveModConfiguration();
            }
        }
    }
    return FReply::Handled();
}

FReply SSOFModManagerWidget::OnDownClicked(int32 Index)
{
    /*if (Index < Mods.Num() - 1 && Mods.IsValidIndex(Index))
    {
        Mods.Swap(Index, Index + 1);
        RebuildList();
    }
    return FReply::Handled();*/

    if (Index < Mods.Num() - 1 && Mods.IsValidIndex(Index))
    {
        if (USOFModManager* ModManager = FSOFSubsystemAccess::GetModManager())
        {
            if (ModManager->MoveModDown(Mods[Index].ModId))
            {
                Mods = ModManager->GetFoundModsOrdered();
                RebuildList();
                ModManager->SaveModConfiguration();
            }
        }
    }
    return FReply::Handled();
}

FReply SSOFModManagerWidget::OnInfoClicked(int32 Index)
{
    if (Mods.IsValidIndex(Index))
    {
        UE_LOG(LogTemp, Log, TEXT("Mod Info: %s - %s"), *Mods[Index].DisplayName, *Mods[Index].PakPath);
    }
    return FReply::Handled();
}

FReply SSOFModManagerWidget::OnRescanClicked()
{
    UE_LOG(LogTemp, Log, TEXT("Re-Scan clicked"));
    // TODO: Mods neu scannen
    return FReply::Handled();
}

FReply SSOFModManagerWidget::OnMountClicked()
{
    UE_LOG(LogTemp, Log, TEXT("Mount clicked"));
    return FReply::Handled();
}

FReply SSOFModManagerWidget::OnUnmountClicked()
{
    UE_LOG(LogTemp, Log, TEXT("Unmount clicked"));
    return FReply::Handled();
}

FReply SSOFModManagerWidget::OnCloseClicked()
{
    OnCloseDelegate.ExecuteIfBound();
    return FReply::Handled();
}
