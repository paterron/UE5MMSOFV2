#pragma once

#include "CoreMinimal.h"
#include "INTERACTABLES/SOFInteractableActor.h"
#include "SOFTerminal.generated.h"

UCLASS()
class SPACEOPERAFRAMEWORK_API ASOFTerminal : public ASOFInteractableActor
{
	GENERATED_BODY()

public:
	ASOFTerminal();

	virtual void OnInteract_Implementation(AActor* Interactor) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Terminal")
	FText TerminalTitle = FText::FromString(TEXT("Terminal"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Terminal", meta = (MultiLine = true))
	FText TerminalMessage = FText::FromString(TEXT("Access granted."));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Terminal")
	bool bHasBeenUsed = false;

protected:
	virtual void BeginPlay() override;
};