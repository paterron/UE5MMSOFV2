#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SOFInteractableActor.generated.h"

UCLASS(Blueprintable)
class SPACEOPERAFRAMEWORK_API ASOFInteractableActor : public AActor
{
	GENERATED_BODY()

public:
	ASOFInteractableActor();

	UFUNCTION(BlueprintCallable, Category = "SOF|Interactable")
	virtual void Interact(AActor* Interactor);

	UFUNCTION(BlueprintNativeEvent, Category = "SOF|Interactable")
	void OnInteract(AActor* Interactor);
	virtual void OnInteract_Implementation(AActor* Interactor);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Interactable")
	FText InteractionPrompt = FText::FromString(TEXT("Interact"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Interactable")
	bool bCanInteract = true;

protected:
	virtual void BeginPlay() override;
};