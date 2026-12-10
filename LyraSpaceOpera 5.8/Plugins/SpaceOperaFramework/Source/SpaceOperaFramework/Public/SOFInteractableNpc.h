#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SOFInteractableNpc.generated.h"

class APlayerController;

UCLASS()
class SPACEOPERAFRAMEWORK_API ASOFInteractableNpc : public AActor
{
	GENERATED_BODY()

public:
	ASOFInteractableNpc();

	/** Die NpcId aus der SOFNpcDefinition */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|NPC")
	FName NpcId;

	/** Wird aufgerufen, wenn der Spieler mit dem NPC interagiert */
	UFUNCTION(BlueprintCallable, Category = "SOF|NPC")
	void Interact(APlayerController* InteractingPlayer);

protected:
	virtual void BeginPlay() override;
};