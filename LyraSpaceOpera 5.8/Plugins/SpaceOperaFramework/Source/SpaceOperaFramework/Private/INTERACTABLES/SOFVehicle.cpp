#include "INTERACTABLES/SOFVehicle.h"

ASOFVehicle::ASOFVehicle()
{
	PrimaryActorTick.bCanEverTick = false;
	InteractionPrompt = FText::FromString(TEXT("Enter Vehicle"));
}

void ASOFVehicle::BeginPlay()
{
	Super::BeginPlay();
}

void ASOFVehicle::OnInteract_Implementation(AActor* Interactor)
{
	if (bIsOccupied) return;

	bIsOccupied = true;
	bCanInteract = false;
	InteractionPrompt = FText::FromString(TEXT("Occupied"));

	UE_LOG(LogTemp, Log, TEXT("SOF: %s entered vehicle %s (Type: %d)"), 
		Interactor ? *Interactor->GetName() : TEXT("Unknown"),
		*GetName(),
		(int32)VehicleType);

	// Hier später: Spieler possessieren / Steuerung übernehmen
}