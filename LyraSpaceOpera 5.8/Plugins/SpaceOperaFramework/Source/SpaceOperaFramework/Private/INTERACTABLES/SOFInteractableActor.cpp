#include "INTERACTABLES/SOFInteractableActor.h"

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