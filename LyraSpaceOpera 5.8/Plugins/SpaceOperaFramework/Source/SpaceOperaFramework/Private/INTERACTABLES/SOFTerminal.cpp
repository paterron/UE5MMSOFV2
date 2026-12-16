#include "INTERACTABLES/SOFTerminal.h"

ASOFTerminal::ASOFTerminal()
{
	PrimaryActorTick.bCanEverTick = false;
	InteractionPrompt = FText::FromString(TEXT("Use Terminal"));
}

void ASOFTerminal::BeginPlay()
{
	Super::BeginPlay();
}

void ASOFTerminal::OnInteract_Implementation(AActor* Interactor)
{
	if (bHasBeenUsed)
	{
		UE_LOG(LogTemp, Log, TEXT("SOF: Terminal '%s' already used"), *TerminalTitle.ToString());
		return;
	}

	bHasBeenUsed = true;
	bCanInteract = false;
	InteractionPrompt = FText::FromString(TEXT("Already used"));

	UE_LOG(LogTemp, Log, TEXT("SOF: Terminal '%s' used by %s"), 
		*TerminalTitle.ToString(),
		Interactor ? *Interactor->GetName() : TEXT("Unknown"));

	// Hier später z. B. Quest-Fortschritt, Dialog oder UI öffnen
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, 
			FString::Printf(TEXT("%s: %s"), *TerminalTitle.ToString(), *TerminalMessage.ToString()));
	}
}