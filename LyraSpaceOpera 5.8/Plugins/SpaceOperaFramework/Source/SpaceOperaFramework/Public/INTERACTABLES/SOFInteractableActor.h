// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
//#include "Interaction/IInteractableTarget.h"   // Lyra
#include "SOFInteractableActor.generated.h"

class USOFInteractableDefinition;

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

	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Interactable")
	//FText InteractionPrompt = FText::FromString(TEXT("Interact"));

	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Interactable")
	//bool bCanInteract = true;

	// Lyra Interaction
	//virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& OptionBuilder) override;
	//virtual void CustomizeInteractionEventData(const FGameplayTag& InteractionEventTag, FGameplayEventData& InOutEventData) override;

	// SOF
	UFUNCTION(BlueprintNativeEvent, Category = "SOF")
	void InitializeFromDefinition(USOFInteractableDefinition* Definition);
	virtual void InitializeFromDefinition_Implementation(USOFInteractableDefinition* Definition);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Interactable")
	FText InteractionPrompt = FText::FromString(TEXT("Interact"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Interactable")
	bool bCanInteract = true;

protected:
	virtual void BeginPlay() override;
};