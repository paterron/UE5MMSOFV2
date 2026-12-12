#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Widgets/SNullWidget.h"
#include "SOFGenericSlateWrapper.generated.h"

/**
 * Ein einziger wiederverwendbarer UCommonActivatableWidget-Wrapper
 * für beliebige Slate-Widgets (SCompoundWidget).
 */
UCLASS()
class SPACEOPERAFRAMEWORK_API USOFGenericSlateWrapper : public UCommonActivatableWidget
{
    GENERATED_BODY()

public:
    void SetSlateContent(TSharedRef<SWidget> InContent);
    void ClearSlateContent();

    void SetDesiredFocusTargetWidget(TSharedPtr<SWidget> InFocusTarget);
    void SetDesiredInputConfigOverride(const FUIInputConfig& InInputConfig);

protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;
    virtual void NativeOnActivated() override;
    virtual UWidget* NativeGetDesiredFocusTarget() const override;
    virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

private:
    TSharedPtr<SWidget> SlateContent;
    TSharedPtr<SWidget> DesiredFocusTarget;
    TOptional<FUIInputConfig> DesiredInputConfigOverride;
};