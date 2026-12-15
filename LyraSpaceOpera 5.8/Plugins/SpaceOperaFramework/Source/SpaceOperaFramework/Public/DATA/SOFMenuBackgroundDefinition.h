#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFMenuBackgroundDefinition.generated.h"

UENUM(BlueprintType)
enum class ESOFMenuBackgroundType : uint8
{
	FrontEnd            UMETA(DisplayName = "Front End"),
	Startup				UMETA(DisplayName = "Startup"),
	CharacterSelection  UMETA(DisplayName = "Character Selection"),
	ProfessionSelection UMETA(DisplayName = "Profession Selection"),
	ModManager          UMETA(DisplayName = "Mod Manager"),
	Credits             UMETA(DisplayName = "Credits"),
	Loading             UMETA(DisplayName = "Loading")
};

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFMenuBackgroundDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Background")
	FName BackgroundId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Background")
	ESOFMenuBackgroundType BackgroundType = ESOFMenuBackgroundType::FrontEnd;

	/** Soft Path zum Level (z.B. /Game/Maps/Menu/L_Background_SpaceStation) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Background")
	TSoftObjectPtr<UWorld> BackgroundLevel;

	/** Optional: Priorität, falls mehrere Mods denselben Typ liefern */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Background")
	int32 Priority = 0;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("SOFMenuBackground", BackgroundId);
	}
};