// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#include "INTERACTABLES/SOFInteractableActor.h"
#include "DATA/SOFInteractableDefinition.h"
//#include "Interaction/InteractionOption.h"
//#include "Interaction/InteractionQuery.h"

ASOFInteractableActor::ASOFInteractableActor()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASOFInteractableActor::BeginPlay()
{
	Super::BeginPlay();
}

void ASOFInteractableActor::Interact(AActor* Interactor)
{
	if (!bCanInteract) return;
	OnInteract(Interactor);
}

void ASOFInteractableActor::OnInteract_Implementation(AActor* Interactor)
{
	// Override in child classes
	UE_LOG(LogTemp, Log, TEXT("SOF: %s interacted with %s"), 
		Interactor ? *Interactor->GetName() : TEXT("Unknown"),
		*GetName());
}

void ASOFInteractableActor::InitializeFromDefinition_Implementation(USOFInteractableDefinition* Definition)
{
	// Basis-Implementierung (leer oder mit gemeinsamen Daten)
	if (!Definition) return;

	UE_LOG(LogTemp, Log, TEXT("SOF: Interactable '%s' initialized from definition"),
		*Definition->InteractableId.ToString());
}

/*
void ASOFInteractableActor::GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& OptionBuilder)
{
	if (!bCanInteract) return;

	FInteractionOption Option;
	Option.Text = InteractionPrompt;
	Option.InteractionAbilityToGrant = nullptr; // Wir nutzen CustomizeInteractionEventData

	OptionBuilder.AddInteractionOption(Option);
}

void ASOFInteractableActor::CustomizeInteractionEventData(const FGameplayTag& InteractionEventTag, FGameplayEventData& InOutEventData)
{
	// Hier kannst du zusätzliche Daten mitgeben, falls nötig
	InOutEventData.Target = this;
}*/
