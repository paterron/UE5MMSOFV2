#include "UI/SOFGenericSlateWrapper.h"
#include "Widgets/SWidget.h"

void USOFGenericSlateWrapper::SetSlateContent(TSharedRef<SWidget> InContent)
{
    SlateContent = InContent;

    if (GetCachedWidget().IsValid())
    {
        SynchronizeProperties();
    }
}

void USOFGenericSlateWrapper::ClearSlateContent()
{
    SlateContent.Reset();
    DesiredFocusTarget.Reset();

    if (GetCachedWidget().IsValid())
    {
        SynchronizeProperties();
    }
}

void USOFGenericSlateWrapper::SetDesiredFocusTargetWidget(TSharedPtr<SWidget> InFocusTarget)
{
    DesiredFocusTarget = MoveTemp(InFocusTarget);
}

void USOFGenericSlateWrapper::SetDesiredInputConfigOverride(const FUIInputConfig& InInputConfig)
{
    DesiredInputConfigOverride = InInputConfig;
}

TSharedRef<SWidget> USOFGenericSlateWrapper::RebuildWidget()
{
    return SlateContent.IsValid()
        ? SlateContent.ToSharedRef()
        : SNullWidget::NullWidget;
}

void USOFGenericSlateWrapper::NativeOnActivated()
{
    Super::NativeOnActivated();

    if (DesiredFocusTarget.IsValid() && FSlateApplication::IsInitialized())
    {
        FSlateApplication::Get().SetKeyboardFocus(DesiredFocusTarget.ToSharedRef(), EFocusCause::SetDirectly);
    }
}

UWidget* USOFGenericSlateWrapper::NativeGetDesiredFocusTarget() const
{
    return nullptr;
}

TOptional<FUIInputConfig> USOFGenericSlateWrapper::GetDesiredInputConfig() const
{
    if (DesiredInputConfigOverride.IsSet())
    {
        return DesiredInputConfigOverride;
    }

    return Super::GetDesiredInputConfig();
}