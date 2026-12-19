// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"

#include "INTERACTABLES/SOFInteractableActor.h"
#include "DATA/SOFInteractableDefinition.h"

#include "SOFDoor.generated.h"

UCLASS()
class SPACEOPERAFRAMEWORK_API ASOFDoor : public ASOFInteractableActor
{
	GENERATED_BODY()

public:
	ASOFDoor();

	virtual void OnInteract_Implementation(AActor* Interactor) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	bool bIsOpen = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	float OpenAngle = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	float OpenSpeed = 2.f;

	// Das sichtbare Mesh der Tür
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	TObjectPtr<UStaticMeshComponent> DoorMesh;
	//TSoftObjectPtr<UStaticMesh> Mesh;

	void InitializeFromDefinition_Implementation(USOFInteractableDefinition* Definition);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	FRotator ClosedRotation;
	FRotator TargetRotation;
	bool bIsMoving = false;

	//FTimerHandle DoorTimerHandle;
	//void UpdateDoorRotation();
};