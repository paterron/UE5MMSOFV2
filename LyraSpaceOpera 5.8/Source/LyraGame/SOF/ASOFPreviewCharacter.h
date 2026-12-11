#pragma once

#include "CoreMinimal.h"
#include "Character/LyraCharacter.h"
#include "ASOFPreviewCharacter.generated.h"

UCLASS()
class LYRAGAME_API ASOFPreviewCharacter : public ALyraCharacter
{
	GENERATED_BODY()

public:
	ASOFPreviewCharacter();

	/** Setzt Character Parts und startet Idle-Animation */
	UFUNCTION(BlueprintCallable, Category = "SOF|Preview")
	void SetupPreview(const TArray<TSoftClassPtr<UObject>>& CharacterParts);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Preview")
	TSoftObjectPtr<UAnimSequence> IdleAnimation;
};