#pragma once
#include "CoreMinimal.h"
#include "Styling/SlateStyle.h"

class SPACEOPERAFRAMEWORK_API FSOFMenuStyle
{
public:
    static void Initialize();
    static void Shutdown();
    static const ISlateStyle& Get();
    static FName GetStyleSetName();
    static const ISlateStyle& GetSOFStyle();
    static FName GetSOFStyleSetName();

private:
    static TSharedPtr<FSlateStyleSet> StyleInstance;
    static TSharedPtr<FSlateStyleSet> SOFStyleInstance;
    static void Create();
};